#include "overlays/3454-00/effects/GutsGuardEffect.h"
#include "align.h"
#include "overlays/3253-00/system/Init.h"
#include "overlays/3253-00/characters/character_manager.h"
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3454-00/battle_breath_grid.h"
#include "overlays/3253-00/characters/character_element.h"
#include "overlays/3454-00/effects/GutsGuardObject.h"
#include "overlays/3253-00/characters/character_element3.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3454-00/battle_models.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_records.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_effect_body.h"
#include "overlays/3454-00/battle_emitters.h"
#include "overlays/3454-00/battle_root_particle.h"
#include "overlays/3454-00/battle_sprites.h"
#include "overlays/3253-00/effects/breath_object.h"
#include "overlays/3454-00/effects/counter_aura_object.h"

/** Place of a direction on the guard sphere. */
struct BattleGuardCellPlace
{
    u8 sector;
    u8 cell;
};

/** Bits of an entry of g_guard_cell_neighbors: the neighbor's number, and which sector it is in. */
enum
{
    NEIGHBOR_CELL_MASK = 0x1F,
    NEIGHBOR_SECTOR_SHIFT = 6,
    NEIGHBOR_SAME_SECTOR = 0,
    NEIGHBOR_PREVIOUS_SECTOR = 1,
    NEIGHBOR_NEXT_SECTOR = 2,
    NO_NEIGHBOR = 0xFF,
    SAME_HEADING = 0xFF
};

/** A cell has six sides; a glow spreads to all of them at first, then only to the three ahead. */
enum
{
    CELL_SIDES = 6,
    SIDES_AHEAD = 3
};

/** Number of steps in which a glow spreads. */
enum
{
    GLOW_STEPS = 4,
    BREAKING_GLOW_STEPS = 9
};

extern BattleGuardCellPlace* g_guard_cell_places;
extern u8 g_guard_cell_neighbors[BattleGuardGlow::CELL_COUNT * CELL_SIDES];
extern u8 g_guard_neighbor_headings[BattleGuardGlow::CELL_COUNT * CELL_SIDES];
extern u16 g_guard_octant_cells[8];

/** @brief Create a guard sphere with no lit cells. */
BattleGutsGuardModel::BattleGutsGuardModel()
{
    for (s32 sector = 0; sector < SECTOR_COUNT; sector++)
    {
        BattleGuardCell* cell = cells[sector];

        for (s32 i = 0; i < CELL_COUNT; i++, cell++)
        {
            cell->time = 0;
            cell->is_lit = 0;
            cell->step = 0;
            cell->is_breaking = 0;
        }
    }

    is_shown = 0;
    palette_memory = 0;
    fragments = 0;
}

/**
 * @brief Create the particles that all shots of an aura leave behind. They end once the last shot lets them go.
 * @param archive Archive with the files of the battle.
 * @return The particles, or null.
 */
static inline BattleRootParticle* create_shot_particles(BattleIndexedData* archive)
{
    BattleRootParticle* particles = new (1000, g_guts_guard_effect_cpp_name) BattleRootParticle(0);

    if (particles != 0)
    {
        bool has_failed = true;

        if (particles->load((void*)battle_get_indexed_entry(archive, ARCHIVE_AURA_SHOT_PARTICLES), 0, 0) & 0xFF)
        {
            s32 slot = g_battle->app->effects->add(particles, BattleEffectManager::LIST_UPDATE, 2);

            if (slot >= 0)
            {
                particles->pool = 2;
                particles->slot = slot;
                particles->is_finished = 1;
                has_failed = false;
            }
        }

        if (has_failed)
        {
            particles->destroy();
            particles = 0;
            FlushCache(0);
        }
    }

    if (particles == 0)
    {
        battle_show_debug_text(new (1018, g_guts_guard_effect_cpp_name) BattleDebugText, g_counter_aura_root_emitter_text);
    }

    return particles;
}

/**
 * @brief Pick one of the possible targets at random.
 * @return The target.
 */
inline BattleActor* BattleCounterAuraMaker::pick_target()
{
    s32 count = target_count;
    s32 index = count * battle_random_fraction();

    if (index >= count)
    {
        index = count - 1;
    }

    BattleCharacterManager* characters = (BattleCharacterManager*)actor->owner;
    return characters->actors[target_slots[index]];
}

/**
 * @brief Shoot one shot.
 * @param index Number of the shot.
 * @param user Actor with the aura.
 * @param target Actor to shoot at, or null to pick one.
 * @param particles Particles that the shot leaves behind, or null.
 * @param position Where the shot starts.
 * @param direction Direction of the shot.
 * @param model_data Model file.
 * @param animation_data Animation file.
 * @param shape_data Shape file; every shot gets its own copy.
 * @param shape_size Size of the shape file in bytes.
 * @return The shot, or null.
 */
inline BattleCounterAura* BattleCounterAuraMaker::create_shot(s32 index, BattleActor* user, BattleActor* target, BattleRootParticle* particles,
                                                              const FieldVec4A* position, const FieldVec4A* direction, s32 model_data,
                                                              s32 animation_data, s32 shape_data, s32 shape_size)
{
    BattleCounterAura* shot = new (1038, g_guts_guard_effect_cpp_name) BattleCounterAura;

    if (shot != 0)
    {
        shot->aura_kind = aura_kind;

        if (target != 0)
        {
            shot->target = target;
        }
        else
        {
            shot->target = pick_target();
        }

        shot->attacker = user;
        static_cast<BattleEffectOwner&>(*shot).link_owner();
        shot->deletes_itself = 1;
        shot->position = *position;
        shot->direction = *direction;
        shot->takes_rotation_direction = 0;
        shot->set_damage(hp_damage, mp_damage);

        if (aura_kind == AURA_TWO_WAY)
        {
            shot->pair_index = index;
        }

        shot->trail = particles;
        shot->trail_particle_count = 1;
        shot->trail_interval = 1.0f;

        if (particles != 0)
        {
            particles->user_count++;
        }

        s32 shape_copy = copy_aligned(shape_data, shape_size);
        bool has_failed = true;

        if (shape_copy != 0 && shot->load((void*)model_data, animation_data, shape_copy, 1) & 0xFF)
        {
            s32 slot = g_battle->app->effects->add(shot, BattleEffectManager::LIST_UPDATE, 2);

            if (slot >= 0)
            {
                shot->hit_mode = HIT_FIRST;
                shot->pool = 2;
                shot->slot = slot;
                has_failed = false;
            }
        }

        if (has_failed)
        {
            shot->destroy();
            shot = 0;
            FlushCache(0);
        }
    }

    return shot;
}

/**
 * @brief Create the ring that grows where the shots start.
 * @param position Middle of the ring.
 * @param direction Direction the ring faces.
 */
inline void BattleCounterAuraMaker::create_ring(const FieldVec4A* position, const FieldVec4A* direction)
{
    FieldVec4A velocity;
    FieldVec4A acceleration;
    BattleShockWaveModel* ring = new (1099, g_guts_guard_effect_cpp_name) BattleShockWaveModel;

    if (ring != 0)
    {
        s16 palette = ring_palette;
        ring->texture = (void*)get_effect_texture();
        BattleImageRegion* region = find_effect_image(EFFECT_IMAGE_AURA_RING);
        ring->uv_start = region->uv_start;
        ring->uv_end = region->uv_end;

        if (palette >= 0)
        {
            ring->palette = palette;
        }
        else
        {
            ring->palette = region->palette_row;
        }

        ring->outer_radius = 100.0f;
        ring->outer_color = 0x80808080;
        ring->outer_alpha = 128.0f;
        ring->inner_radius = -50.0f;
        ring->inner_color = 0x80808080;
        ring->inner_alpha = 128.0f;
        ring->height = 0;
        ring->facing = *direction;
        ring->set_translation_vector((const LibVector4*)position);
        velocity.x = 450.0f;
        velocity.y = 450.0f;
        velocity.z = -400.0f;
        velocity.w = 1.0f;
        acceleration.x = 250.0f;
        acceleration.y = 250.0f;
        acceleration.z = -300.0f;
        acceleration.w = 1.0f;
        BattleWaveMotion* outer = &ring->outer;
        outer->set(velocity, acceleration, -150.0f, -2000.0f);
        BattleWaveMotion* inner = &ring->inner;
        velocity.z = 0.0f;
        acceleration.z = 0.0f;
        inner->set(velocity, acceleration, -150.0f, -2000.0f);
        bool is_added = false;

        if (ring->owner_slot08())
        {
            s32 slot = g_battle->app->effects->add(ring, BattleEffectManager::LIST_RENDERER, 2);

            if (slot >= 0)
            {
                is_added = true;
                ring->pool = 2;
                ring->slot = slot;
            }
        }

        if (!is_added)
        {
            ring->destroy();
            ring = 0;
            FlushCache(0);
        }
    }

    if (ring == 0)
    {
        battle_show_debug_text(new (1127, g_guts_guard_effect_cpp_name) BattleDebugText, g_counter_aura_start_shock_wave_text);
    }
}

/** @brief Play the sound, shoot the shots with their common particles, make a ring, and end. */
void BattleCounterAuraMaker::update()
{
    BattleIndexedData archive;
    // Auras with four shots write past the end, over the archive, which is no longer needed by then. The original has this bug too.
    BattleCounterAura* shots[2];
    FieldVec4A position;
    FieldVec4A direction;
    s32 model_data;
    s32 animation_data;
    s32 shot_count;
    set_indexed_data(&archive, (BattleIndexedDataBlock*)g_battle->status->common_file);
    model_data = battle_get_indexed_entry(&archive, ARCHIVE_AURA_SHOT_MODEL);
    animation_data = battle_get_indexed_entry(&archive, ARCHIVE_AURA_SHOT_ANIMATION);
    s32 shape_data = battle_get_indexed_entry(&archive, ARCHIVE_AURA_SHOT_SHAPE);
    s32 shape_size = battle_get_indexed_entry(&archive, ARCHIVE_AURA_SHOT_SHAPE + 1) - shape_data;
    BattleRootParticle* particles = create_shot_particles(&archive);
    BattleActor* user = actor;
    resident_sound_play_at(g_sound, sound, user->sound_emitter, 0, 0, 0x7F, 0);
    s32 shot_index = 0;
    position = this->position;
    direction = this->direction;
    BattleActor* target = this->target;
    shot_count = this->shot_count;

    while (shot_index < shot_count)
    {
        BattleCounterAura* shot = create_shot(shot_index, user, target, particles, &position, &direction, model_data, animation_data, shape_data, shape_size);
        shots[shot_index] = shot;

        if (shot == 0)
        {
            battle_show_debug_text(new (1089, g_guts_guard_effect_cpp_name) BattleDebugText, g_counter_aura_object_text);
        }

        shot_index++;
    }

    if (aura_kind == AURA_TWO_WAY)
    {
        if (shots[0] != 0)
        {
            BattleCounterAura* second_shot = shots[1];
            shots[0]->other_shot = second_shot;
        }

        if (shots[1] != 0)
        {
            shots[1]->other_shot = shots[0];
        }
    }

    create_ring(&position, &direction);
    release();
}

/**
 * @brief Turn the sector bits of an entry of g_guard_cell_neighbors into the number of a sector.
 * @param next_sector The sector bits; receives the number.
 * @param sector Sector of the cell that the entry belongs to.
 */
static inline void resolve_neighbor_sector(u8& next_sector, u8 sector)
{
    switch (next_sector)
    {
    case NEIGHBOR_PREVIOUS_SECTOR:
        if (sector > 0)
        {
            next_sector = sector - 1;
        }
        else
        {
            next_sector = BattleGuardGlow::SECTOR_COUNT - 1;
        }

        break;
    case NEIGHBOR_NEXT_SECTOR:
        next_sector = sector + 1;

        if (next_sector > BattleGuardGlow::SECTOR_COUNT - 1)
        {
            next_sector = 0;
        }

        break;
    case NEIGHBOR_SAME_SECTOR:
        next_sector = sector;
        break;
    }
}

/**
 * @brief Add a cell to the end of a glow's new edge.
 * @param first_cell First cell of the edge.
 * @param last_cell Last cell of the edge.
 * @param sector Sector of the new cell.
 * @param cell Number of the new cell in its sector.
 * @param heading Direction in which the glow spreads from it.
 */
static inline void add_edge_cell(BattleGlowEdgeCell*& first_cell, BattleGlowEdgeCell*& last_cell, u8 sector, u8 cell, u8 heading)
{
    BattleGlowEdgeCell* new_cell = new (914, g_guts_guard_effect_cpp_name) BattleGlowEdgeCell;

    if (new_cell != 0)
    {
        new_cell->sector = sector;
        new_cell->cell = cell;
        new_cell->heading = heading;
        new_cell->previous = last_cell;

        if (last_cell != 0)
        {
            last_cell->next = new_cell;
        }
        else
        {
            first_cell = new_cell;
        }

        last_cell = new_cell;
    }

    if (new_cell == 0)
    {
        battle_show_debug_text(new (925, g_guts_guard_effect_cpp_name) BattleDebugText, g_guts_guard_effect_connection_data_text);
    }
}

/**
 * @brief Delete the cells of an edge.
 * @param edge_cell First cell of the edge, or null.
 */
static inline void delete_edge(BattleGlowEdgeCell* edge_cell)
{
    while (edge_cell != 0)
    {
        BattleGlowEdgeCell* next_cell = edge_cell->next;
        delete edge_cell;
        edge_cell = next_cell;
    }
}

/**
 * @brief Spread the glow to the neighbors of its edge every few ticks. In the later steps some cells stay dark at random.
 * @return Whether the glow has ended.
 */
bool BattleGuardGlow::spread()
{
    u8 is_breaking = this->is_breaking;
    float time = this->time;
    bool is_step_due = is_breaking ? time >= 2.0f : time >= 4.0f;

    if (is_step_due)
    {
        s32 step = this->step;
        s32 side_count = step != 1 ? SIDES_AHEAD : CELL_SIDES;
        this->step = step + 1;
        bool goes_on = is_breaking ? step + 1 < BREAKING_GLOW_STEPS : step + 1 < GLOW_STEPS;
        BattleGlowEdgeCell* new_edge = 0;
        BattleGlowEdgeCell* edge_cell = edge;
        BattleGlowEdgeCell* last_cell = 0;

        for (; edge_cell != 0; edge_cell = edge_cell->next)
        {
            u8 side;

            if (edge_cell->heading > 0)
            {
                side = edge_cell->heading - 1;
            }
            else
            {
                side = CELL_SIDES - 1;
            }

            u8 sector = edge_cell->sector;
            u8* neighbors = &g_guard_cell_neighbors[edge_cell->cell * CELL_SIDES];
            u8* headings = &g_guard_neighbor_headings[edge_cell->cell * CELL_SIDES];

            for (s32 i = 0; i < side_count; i++)
            {
                u8 neighbor = neighbors[side];

                if (neighbor != NO_NEIGHBOR)
                {
                    u8 next_sector = neighbor >> NEIGHBOR_SECTOR_SHIFT;
                    u8 cell = neighbor & NEIGHBOR_CELL_MASK;
                    resolve_neighbor_sector(next_sector, sector);
                    u8 heading = headings[side];

                    if (heading == SAME_HEADING)
                    {
                        heading = side;
                    }

                    u8* reached = &is_reached[next_sector][cell];

                    if (*reached == 0)
                    {
                        if (is_breaking || step + 1 <= 2 || (battle_random() & 0xFF) < 0xFF - (step + 1) * (step + 1) * 20)
                        {
                            if (goes_on)
                            {
                                add_edge_cell(new_edge, last_cell, next_sector, cell, heading);
                            }

                            if (sphere != 0)
                            {
                                sphere->light_cell(next_sector, cell, is_breaking);
                            }
                        }

                        *reached = 1;
                    }
                }

                side++;

                if (side > CELL_SIDES - 1)
                {
                    side = 0;
                }
            }
        }

        delete_edge(edge);
        FlushCache(0);
        edge = new_edge;
        time = 0.0f;

        if (new_edge == 0)
        {
            return true;
        }
    }
    else
    {
        time += g_frame_ticks;
    }

    this->time = time;
    return false;
}

/**
 * @brief Light the cell where the glow starts.
 * @param sector Sector of the cell.
 * @param cell Number of the cell in its sector.
 */
void BattleGuardGlow::light_first_cell(u8 sector, u8 cell)
{
    BattleGlowEdgeCell* edge_cell = new (807, g_guts_guard_effect_cpp_name) BattleGlowEdgeCell;

    if (edge_cell != 0)
    {
        edge_cell->sector = sector;
        edge_cell->cell = cell;
        edge_cell->heading = 1;
        edge = edge_cell;
    }

    if (edge_cell == 0)
    {
        battle_show_debug_text(new (815, g_guts_guard_effect_cpp_name) BattleDebugText, g_guts_guard_effect_connection_data_text);
    }

    if (sphere != 0)
    {
        sphere->light_cell(sector, cell, is_breaking);
    }

    is_reached[sector][cell] |= 1;
    step = 1;
}

/** @brief Free the cells at the edge. */
BattleGuardGlow::~BattleGuardGlow()
{
    BattleGlowEdgeCell* next_cell;
    BattleGlowEdgeCell* edge_cell = edge;

    if (edge_cell != 0)
    {
        do
        {
            next_cell = edge_cell->next;
            delete edge_cell;
            edge_cell = next_cell;
        } while (next_cell != 0);
    }

    FlushCache(0);
    edge = 0;
}

/**
 * @brief Point the settings of an aura's breath away from its user.
 * @param settings Settings to fill.
 * @param direction Direction of the breath.
 * @param user Actor with the aura.
 */
static inline void aim_breath(BattleBreathSettings* settings, const FieldVec4A* direction, BattleActor* user)
{
    BattleState* battle = g_battle;
    settings->direction = *direction;
    settings->image_file = battle->app->effect_textures->model->texture;
    settings->target_side = get_actor_side(user) == 0 ? 1 : 0;
    settings->attacker = user;
    settings->attack_kind = -1;
    settings->attack_index = -1;
    vu0_move_along_xyz(&settings->hit_center, &settings->position, &settings->direction, 300.0f);
}

/**
 * @brief Answer with the star guard, a short breath.
 * @param position Where the breath starts.
 * @param direction Direction of the breath.
 */
void BattleGutsGuard::shoot_star_guard(const FieldVec4A* position, const FieldVec4A* direction)
{
    BattleIndexedData archive;
    BattleBreathSettings settings;
    set_indexed_data(&archive, (BattleIndexedDataBlock*)g_battle->status->common_file);
    memcpy(&settings, (void*)battle_get_indexed_entry(&archive, ARCHIVE_STAR_GUARD_BREATH), sizeof(settings));
    BattleActor* user = actor;
    settings.position = *position;
    aim_breath(&settings, direction, user);
    BattleBreathObject* breath = new (730, g_guts_guard_effect_cpp_name) BattleBreathObject;

    if (breath != 0)
    {
        BattleAuraRequest* request = &this->request;
        bool has_failed = true;

        if (breath->create_model(&settings) != 0)
        {
            s32 slot = g_battle->app->effects->add(breath, BattleEffectManager::LIST_UPDATE, 2);

            if (slot >= 0)
            {
                BattleBreathGrid* grid = (BattleBreathGrid*)breath->grid;
                has_failed = false;
                grid->set_aura_damage(request->hp_damage, request->mp_damage);
                breath->node = 0;
                breath->lifetime = 15.0f;
                breath->pool = 2;
                breath->slot = slot;
            }
        }

        if (has_failed)
        {
            breath->destroy();
            breath = 0;
            FlushCache(0);
        }
    }

    if (breath == 0)
    {
        battle_show_debug_text(new (751, g_guts_guard_effect_cpp_name) BattleDebugText, g_counter_aura_star_guard_text);
    }
}

/** @brief Answer with the ring wave: waves around the actor and a breath that rises from it. */
void BattleGutsGuard::start_ring_wave()
{
    BattleIndexedData archive;
    FieldVec4A center;
    BattleBreathSettings settings;
    FieldVec4A up;
    BattleAuraRequest* request = &this->request;
    center = actor->position;
    float height = actor->height;
    center.y -= 0.5f * height;
    BattleCounterAuraAroundEffect* waves = new (599, g_guts_guard_effect_cpp_name) BattleCounterAuraAroundEffect;

    if (waves != 0)
    {
        waves->position = center;
        waves->opponent = request->attacker;
        waves->user = actor;
        waves->set_damage(request->hp_damage, request->mp_damage);
        s32 slot = g_battle->app->effects->add(waves, BattleEffectManager::LIST_UPDATE, 2);

        if (slot >= 0)
        {
            waves->pool = 2;
            waves->slot = slot;
        }
        else
        {
            waves->destroy();
            waves = 0;
            FlushCache(0);
        }
    }

    if (waves == 0)
    {
        battle_show_debug_text(new (615, g_guts_guard_effect_cpp_name) BattleDebugText, g_counter_aura_around_effect_text);
    }

    set_indexed_data(&archive, (BattleIndexedDataBlock*)g_battle->status->common_file);
    memcpy(&settings, (void*)battle_get_indexed_entry(&archive, ARCHIVE_RING_WAVE_BREATH), sizeof(settings));
    BattleActor* user = actor;
    settings.position = center;
    clear_vector((LibVector4*)&up);
    up.y = -1.0f;
    aim_breath(&settings, &up, user);
    BattleBreathObject* breath = new (659, g_guts_guard_effect_cpp_name) BattleBreathObject;

    if (breath != 0)
    {
        BattleAuraRequest* request = &this->request;
        bool has_failed = true;

        if (breath->create_model(&settings) != 0)
        {
            s32 slot = g_battle->app->effects->add(breath, BattleEffectManager::LIST_UPDATE, 2);

            if (slot >= 0)
            {
                BattleBreathGrid* grid = (BattleBreathGrid*)breath->grid;
                has_failed = false;
                grid->set_aura_damage(request->hp_damage >> 2, request->mp_damage >> 2);
                breath->node = 0;
                breath->lifetime = 20.0f;
                breath->pool = 2;
                breath->slot = slot;
            }
        }

        if (has_failed)
        {
            breath->destroy();
            breath = 0;
            FlushCache(0);
        }
    }

    if (breath == 0)
    {
        battle_show_debug_text(new (680, g_guts_guard_effect_cpp_name) BattleDebugText, g_counter_aura_around_particle_text);
    }
}

/**
 * @brief Get an actor's position.
 * @param actor The actor.
 * @return Its position.
 */
static inline const FieldVec4A& position_of(const BattleActor* actor)
{
    return actor->position;
}

/**
 * @brief Get an actor's height.
 * @param actor The actor.
 * @return Its height.
 */
static inline float height_of(const BattleActor* actor)
{
    return actor->height;
}

/**
 * @brief Get the middle of an actor.
 * @param out Receives the point.
 * @param actor The actor.
 */
static inline void get_center(FieldVec4A* out, const BattleActor* actor)
{
    *out = position_of(actor);
    out->y -= 0.5f * height_of(actor);
}

/**
 * @brief Aim from the middle of an actor at the middle of another one.
 * @param position Receives the start.
 * @param direction Receives the direction.
 * @param actor Actor to aim from.
 * @param target Actor to aim at.
 */
static inline void aim_at(FieldVec4A* position, FieldVec4A* direction, const BattleActor* actor, const BattleActor* target)
{
    FieldVec4A center;
    get_center(position, actor);
    get_center(&center, target);
    vu0_difference_xyz_vf1(direction, position, &center);
    lib_normalize_vector3((float*)direction);
}

/**
 * @brief Move a point from the middle of the guard sphere to its surface, without changing its height.
 * @param position Point to move.
 * @param direction Direction to move in.
 * @param sphere Guard sphere.
 */
static inline void move_to_surface(FieldVec4A* position, const FieldVec4A* direction, const BattleGutsGuardModel* sphere)
{
    float radius = sphere->radius;
    position->x += direction->x * radius;
    position->z += direction->z * radius;
}

/** @brief Start the anti-attack aura that the actor has set. Its kind decides how many shots fly, at whom, and how they look. */
void BattleGutsGuard::start_aura()
{
    u8 target_slots[BattleCounterAuraMaker::MAX_TARGETS];
    FieldVec4A position;
    FieldVec4A direction;
    s32 shot_count;
    u8 target_count;
    s32 ring_palette;
    s32 sound;
    BattleAuraRequest* request = &this->request;
    BattleActor* user = actor;
    s32 kind = user->get_tactical_skill_state(TACTICAL_SKILL_ANTI_ATTACK_AURA);

    if (kind <= 0)
    {
        return;
    }

    BattleActor* target = request->attacker;

    switch (kind)
    {
    case AURA_STANDARD:
        shot_count = 1;
        aim_at(&position, &direction, user, target);
        ring_palette = 8;
        sound = SOUND_STRAIGHT_AURA;
        move_to_surface(&position, &direction, sphere);
        break;
    case AURA_TWO_WAY:
        shot_count = 2;
        aim_at(&position, &direction, user, target);
        ring_palette = 3;
        sound = SOUND_STRAIGHT_AURA;
        move_to_surface(&position, &direction, sphere);
        break;
    case AURA_RING_WAVE:
        start_ring_wave();
        return;
    case AURA_HOMING:
        shot_count = 1;
        ring_palette = 1;
        sound = SOUND_HOMING_AURA;
        direction = g_guard_cell_directions[request->direction_index];
        position = request->position;
        break;
    case AURA_WIDE_AREA_HOMING:
    {
        target = 0;
        shot_count = BattleCounterAuraMaker::MAX_SHOTS;
        target_count = 0;
        direction = g_guard_cell_directions[request->direction_index];
        position = request->position;
        u8 side = get_actor_side(actor);
        BattleCharacterManager* characters = (BattleCharacterManager*)actor->owner;

        for (s32 i = 0; i < BattleCharacterManager::ACTOR_COUNT; i++)
        {
            BattleActor* candidate = characters->actors[i];

            if (candidate != 0 && side != get_actor_side(candidate) && !candidate->is_down() && !is_out_of_battle((const BattleObjectB84*)candidate))
            {
                target_slots[target_count++] = i;
            }
        }

        if (target_count == 0)
        {
            shot_count = 0;
        }

        ring_palette = 10;
        sound = SOUND_HOMING_AURA;
        break;
    }
    case AURA_REGENERATION:
        target = user;
        shot_count = BattleCounterAuraMaker::MAX_SHOTS;
        ring_palette = 2;
        sound = SOUND_HOMING_AURA;
        direction = g_guard_cell_directions[request->direction_index];
        position = request->position;
        break;
    default:
        aim_at(&position, &direction, user, target);
        shoot_star_guard(&position, &direction);
        return;
    }

    BattleCounterAuraMaker* maker = new (556, g_guts_guard_effect_cpp_name) BattleCounterAuraMaker;

    if (maker != 0)
    {
        s32 slot = g_battle->app->effects->add(maker, BattleEffectManager::LIST_UPDATE, 2);

        if (slot >= 0)
        {
            maker->pool = 2;
            maker->slot = slot;
            maker->position = position;
            maker->direction = direction;
            maker->actor = user;
            maker->target = target;
            maker->shot_count = shot_count;
            maker->aura_kind = kind;
            maker->ring_palette = ring_palette;
            maker->sound = sound;
            maker->set_damage(request->hp_damage, request->mp_damage);

            if (target == 0)
            {
                maker->target_count = target_count;

                for (s32 i = 0; i < target_count; i++)
                {
                    maker->target_slots[i] = target_slots[i];
                }
            }
        }
        else
        {
            maker->destroy();
            maker = 0;
            FlushCache(0);
        }
    }

    if (maker == 0)
    {
        battle_show_debug_text(new (573, g_guts_guard_effect_cpp_name) BattleDebugText, g_counter_aura_make_class_text);
    }
}

/** @brief Create a glow that has not reached any cell. */
inline BattleGuardGlow::BattleGuardGlow()
{
    previous = 0;
    next = 0;
    edge = 0;
    memset(is_reached, 0, sizeof(is_reached));
    time = 0;
    step = 0;
    is_breaking = 0;
}

/**
 * @brief Find the octant a direction points to.
 * @param direction The direction.
 * @return Its index in g_guard_octant_cells.
 */
static inline s32 find_octant(const FieldVec4A& direction)
{
    s32 octant;

    if (!(direction.x < 0.0f))
    {
        if (!(direction.y < 0.0f))
        {
            if (!(direction.z < 0.0f))
            {
                octant = 0;
            }
            else
            {
                octant = 1;
            }
        }
        else
        {
            if (!(direction.z < 0.0f))
            {
                octant = 2;
            }
            else
            {
                octant = 3;
            }
        }
    }
    else if (!(direction.y < 0.0f))
    {
        if (!(direction.z < 0.0f))
        {
            octant = 4;
        }
        else
        {
            octant = 5;
        }
    }
    else
    {
        if (!(direction.z < 0.0f))
        {
            octant = 6;
        }
        else
        {
            octant = 7;
        }
    }

    return octant;
}

/**
 * @brief Light the sphere where a hit landed. A guarded hit also gets an answer.
 * @param hit_point Where the hit landed.
 * @param attacker Actor that attacked.
 * @param hit_kind One of HitKind.
 * @param hp_damage HP damage of the attack.
 * @param mp_damage MP damage of the attack.
 */
void BattleGutsGuard::show_hit(const FieldVec4A* hit_point, BattleActor* attacker, u8 hit_kind, s32 hp_damage, s32 mp_damage)
{
    if (g_battle->status->phase <= BATTLE_PHASE_END_SCREEN)
    {
        BattleGutsGuardModel* sphere = this->sphere;
        BattleGuardGlow* glow = new (255, g_guts_guard_effect_cpp_name) BattleGuardGlow;

        if (glow != 0)
        {
            FieldVec4A direction;
            FieldVec4A center;
            glow->sphere = sphere;
            center = actor->position;
            center.y -= center_height;
            vu0_subtract_xyz(&direction, hit_point, &center);
            lib_normalize_vector3((float*)&direction);
            u16 octant_cells = g_guard_octant_cells[find_octant(direction)];
            u8 direction_count = octant_cells;
            u8 first_direction = octant_cells >> 8;

            if (hit_kind == HIT_BREAKS_GUARD)
            {
                glow->is_breaking = 1;
            }

            s32 nearest = find_nearest_point(&direction, &g_guard_cell_directions[first_direction], direction_count, 0);
            nearest += first_direction;
            BattleGuardCellPlace* place = &g_guard_cell_places[nearest];
            glow->light_first_cell(place->sector, place->cell);

            if (glows != 0)
            {
                glows->previous = glow;
                glow->next = glows;
            }

            glows = glow;

            if (hit_kind == HIT_GUARDED)
            {
                is_aura_waiting = 1;

                if (actor->get_tactical_skill_state(TACTICAL_SKILL_ANTI_ATTACK_AURA) != AURA_STAR_GUARD)
                {
                    aura_delay = 20.0f;
                }
                else
                {
                    aura_delay = 5.0f;
                }

                aura_time = 0.0f;
                FieldVec4A position;
                FieldVec4A* sphere_position = &sphere->position;
                position = *sphere_position;
                float radius = sphere->radius;
                position.y -= radius;
                vu0_move_along_xyz(&position, &position, &g_guard_cell_directions[nearest], radius);
                BattleAuraRequest* request = &this->request;
                request->set(position, attacker, nearest, hp_damage, mp_damage);
            }
        }

        if (glow == 0)
        {
            battle_show_debug_text(new (372, g_guts_guard_effect_cpp_name) BattleDebugText, g_guts_guard_effect_wave_data_text);
        }
    }
}

/** @brief Spread the glows, and start a waiting aura when its delay is over. */
void BattleGutsGuard::update()
{
    if (g_battle->status->phase <= BATTLE_PHASE_FADE_OUT)
    {
        bool has_freed = false;
        BattleGuardGlow* glow = glows;

        while (glow != 0)
        {
            BattleGuardGlow* next_glow = glow->next;

            if (glow->spread())
            {
                BattleGuardGlow* previous_glow = glow->previous;

                if (previous_glow != 0)
                {
                    previous_glow->next = next_glow;
                }
                else
                {
                    glows = next_glow;
                }

                if (next_glow != 0)
                {
                    next_glow->previous = previous_glow;
                }

                delete glow;
                has_freed = true;
            }

            glow = next_glow;
        }

        if (has_freed)
        {
            FlushCache(0);
        }

        if (is_aura_waiting)
        {
            aura_time += g_frame_ticks;

            if (aura_time >= aura_delay)
            {
                start_aura();
                is_aura_waiting = 0;
            }
        }
    }
}

/**
 * @brief Create the sphere of the actor.
 * @return Always one.
 */
s32 BattleGutsGuard::create()
{
    BattleIndexedData archive;
    FieldVec4A position;
    BattleGutsGuardModel* sphere = new (121, g_guts_guard_effect_cpp_name) BattleGutsGuardModel;

    if (sphere != 0)
    {
        sphere->target = actor;
        set_indexed_data(&archive, (BattleIndexedDataBlock*)g_battle->status->common_file);
        s32 shape_data = battle_get_indexed_entry(&archive, ARCHIVE_GUARD_SPHERE_SHAPE);
        s32 shape_copy = copy_aligned(shape_data, battle_get_indexed_entry(&archive, ARCHIVE_GUARD_SPHERE_SHAPE + 1) - shape_data);
        u8 is_loaded = sphere->load((void*)battle_get_indexed_entry(&archive, ARCHIVE_GUARD_SPHERE_MODEL), shape_copy, 1);
        center_height = 106.232f * sphere->model_scale.x;

        if (is_loaded)
        {
            sphere->position = position = actor->position;
            s32 slot = g_battle->app->effects->add(sphere, BattleEffectManager::LIST_UPDATE, 0);

            if (slot >= 0)
            {
                this->sphere = sphere;
                sphere_slot = slot;
            }
            else
            {
                sphere->destroy();
                sphere = 0;
                FlushCache(0);
            }
        }
        else
        {
            sphere->destroy();
            sphere = 0;
            FlushCache(0);
        }
    }

    if (sphere == 0)
    {
        battle_show_debug_text(new (158, g_guts_guard_effect_cpp_name) BattleDebugText, g_guts_guard_effect_object_text);
    }

    object_kind |= LIB_OBJECT_UPDATES_ON_SCRATCHPAD;
    return 1;
}

/** @brief Delete the glows and remove the sphere. */
BattleGutsGuard::~BattleGutsGuard()
{
    BattleGuardGlow* next_glow;

    for (BattleGuardGlow* glow = glows; glow != 0; glow = next_glow)
    {
        next_glow = glow->next;
        delete glow;
    }

    FlushCache(0);
    glows = 0;

    if (sphere != 0)
    {
        g_battle->app->effects->remove(0, sphere_slot);
        sphere = 0;
    }
}

/**
 * @brief Set up the guard of an actor and create its sphere.
 * @param owner Actor that guards.
 */
BattleGutsGuard::BattleGutsGuard(BattleActor* owner)
{
    glows = 0;
    actor = owner;
    sphere = 0;
    center_height = 0.0f;
    is_aura_waiting = 0;
    create();
}
