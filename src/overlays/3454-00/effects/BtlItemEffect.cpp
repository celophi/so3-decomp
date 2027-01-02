#include "overlays/3454-00/effects/BtlItemEffect.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_models.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_effect_body.h"
#include "overlays/3454-00/battle_tail_line.h"
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3454-00/battle_sounds.h"
#include "overlays/3454-00/battle_tail_line_grid.h"
#include "overlays/3454-00/characters/character_damage.h"
#include "overlays/3454-00/characters/character_element.h"
#include "overlays/3454-00/characters/character_element3.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/status_effect.h"
#include "overlays/3454-00/system/Init.h"

#define SHOT_GROUND_GAP 20.0f

extern FieldVec4A g_fire_trail_size;
extern FieldVec4A g_fire_burst_size;
extern FieldVec4A g_thunder_trail_size;
extern FieldVec4A g_thunder_ground_size;
extern FieldVec4A g_ice_trail_size;
extern FieldVec4A g_ice_blast_size;
extern const char g_star_text[];

/**
 * @brief Get one of the emitters of the effect.
 * @param index Emitter.
 * @return The emitter, or null.
 */
inline LibParticleEmitter* BattleAddedAttackShot::get_shot_emitter(s32 index) const
{
    return emitters == 0 ? 0 : emitters[index];
}

/**
 * @brief Draw the particle of a shot no longer.
 * @param cell Particle of the shot, which is forgotten.
 * @param index Number of the particle.
 */
inline void BattleAddedAttackShot::remove_shot_cell(LibParticleCell*& cell, u32 index)
{
    LibParticleEmitter* emitter = get_shot_emitter(0);

    if (emitter != 0)
    {
        LibImageModel* particles = emitter->source;

        if (particles != 0)
        {
            LibGrid* grid = particles->reference;

            if (grid != 0)
            {
                clear_slot_used(grid->get_live_cells(), index);
            }
        }

        cell = 0;
    }
}

/**
 * @brief Fade the light of a shot and destroy it at the end.
 * @param light Light of the shot, which is forgotten at the end.
 * @param speed Strength lost per frame.
 * @param is_gone Receives whether the light is gone.
 */
static inline void fade_shot_light(LibLight*& light, float speed, bool& is_gone)
{
    LibLight* fading_light = light;
    is_gone = 0;

    if (fading_light != 0)
    {
        float strength = fading_light->color.w - speed * g_frame_ticks;

        if (strength > 0.0f)
        {
            fading_light->color.w = strength;
        }
        else
        {
            fading_light->color.w = 0.0f;
            fading_light->destroy();
            light = 0;
            is_gone = 1;
        }
    }
    else
    {
        is_gone = 1;
    }
}

/**
 * @brief Fade the particle of a shot and remove it at the end.
 * @param cell Particle of the shot, which is forgotten at the end.
 * @param index Number of the particle.
 * @param speed Opacity lost per frame.
 * @param is_gone Receives whether the particle is gone.
 */
inline void BattleAddedAttackShot::fade_shot_cell(LibParticleCell*& cell, u32 index, float speed, bool& is_gone)
{
    LibParticleCell* fading_cell = cell;
    is_gone = 0;

    if (fading_cell != 0)
    {
        FieldVec4A color = fading_cell->color;
        float opacity = color.w;
        opacity -= speed * g_frame_ticks;

        if (opacity <= 0.0f)
        {
            opacity = 0.0f;
            is_gone = 1;
            remove_shot_cell(cell, index);
        }

        color.w = opacity;
        fading_cell->color = color;
    }
    else
    {
        is_gone = 1;
    }
}

/**
 * @brief Get the heights between which the ground of the battle lies. Heights grow downward.
 * @param top Receives the highest place of the ground.
 * @param bottom Receives the lowest place of the ground.
 */
static inline void get_ground_range(float& top, float& bottom)
{
    BattleState* battle = g_battle;
    bottom = battle->ground_max_y;
    top = battle->ground_y;
}

/**
 * @brief Keep a shot above the ground.
 * @param position Position of the shot.
 * @param has_landed Set to one if the shot touched the ground, otherwise left alone.
 */
static inline void stop_shot_at_ground(FieldVec4A* position, u8& has_landed)
{
    float ground_top;
    float ground_bottom;
    get_ground_range(ground_top, ground_bottom);

    if (position->y >= ground_top - SHOT_GROUND_GAP)
    {
        float lowest_height = get_ground_height(position) - SHOT_GROUND_GAP;

        if (position->y >= lowest_height)
        {
            position->y = lowest_height;
            has_landed = 1;
        }
    }
}

/**
 * @brief Let new particles appear on the surface of a sphere.
 * @param emitter Emitter of the particles.
 * @param size Size of the sphere.
 */
static inline void emit_from_shell(LibParticleEmitter* emitter, const FieldVec4A& size)
{
    FieldVec4A emitter_size = size;
    set_sphere_shell_emission(emitter, &emitter_size, 0.0f);
}

/**
 * @brief Let new particles appear anywhere in an upright cylinder.
 * @param emitter Emitter of the particles.
 * @param size Size of the cylinder.
 */
static inline void emit_from_cylinder(LibParticleEmitter* emitter, const FieldVec4A& size)
{
    FieldVec4A emitter_size = size;
    set_cylinder_emission(emitter, &emitter_size, 0.0f);
}

/**
 * @brief Let new particles appear anywhere in a sphere.
 * @param emitter Emitter of the particles.
 * @param size Size of the sphere.
 */
static inline void emit_from_sphere(LibParticleEmitter* emitter, const FieldVec4A& size)
{
    FieldVec4A emitter_size = size;
    set_sphere_emission(emitter, &emitter_size, 0.0f);
}

/**
 * @brief Hit an actor with a shot. Each hit does up to a sixteenth more than the damage of the effect.
 * @param actor Actor that is hit.
 * @param origin Position the hit comes from.
 * @param place Place of the hit.
 * @param element A BattleElement.
 */
inline void BattleAddedAttackShot::hit_actor_with_shot(BattleActor* actor, FieldVec4A* origin, FieldVec4A* place, s32 element)
{
    s32 hp_damage = this->hp_damage > 0 ? this->hp_damage + resident_random_below(this->hp_damage >> 4) : 0;
    s32 mp_damage = this->mp_damage > 0 ? this->mp_damage + resident_random_below(this->mp_damage >> 4) : 0;

    apply_effect_hit(attacker, actor, hp_damage, mp_damage, origin, place, element, source_attack_number);
}

/**
 * @brief Hit the actor that was found last and play the sound of the hit at it.
 * @param origin Position the hit comes from.
 * @param element A BattleElement.
 * @param sound Sound number.
 */
inline void BattleAddedAttackShot::hit_found_actor(FieldVec4A* origin, s32 element, s32 sound)
{
    s32 hp_damage = this->hp_damage > 0 ? this->hp_damage + resident_random_below(this->hp_damage >> 4) : 0;
    s32 mp_damage = this->mp_damage > 0 ? this->mp_damage + resident_random_below(this->mp_damage >> 4) : 0;

    apply_effect_hit(attacker, hit_actor, hp_damage, mp_damage, origin, &hit_place, element, source_attack_number);
    resident_sound_play_at(g_sound, sound, hit_actor->sound_emitter, 0, 0, 0x7F, 0);
}

/**
 * @brief Make room for the sounds of the effect.
 * @param count Number of sounds that can play at once.
 */
inline void BattleAddedAttackShot::make_sound_slots(s32 count)
{
    sounds = new (0) s32[count];

    if (sounds != 0)
    {
        for (s32 i = 0; i < count; i++)
        {
            sounds[i] = -1;
        }

        sound_count = count;
    }
}

/** @brief Stop the sequencer and the sounds of the effect and free its sound list. */
inline void BattleAddedAttackShot::stop_shot_sounds()
{
    release_sequencer(0);

    if (sounds != 0)
    {
        for (s32 i = 0; i < sound_count; i++)
        {
            if (sounds[i] >= 0)
            {
                resident_sound_stop(g_sound, sounds[i], sound_fade_time);
                sounds[i] = -1;
            }
        }

        delete[] sounds;
        sounds = 0;
    }
}

/**
 * @brief Play a sound from the effect, unless all of its sounds are still playing.
 * @param sound Sound number.
 * @param pitch Pitch offset.
 */
inline void BattleAddedAttackShot::play_shot_sound(s32 sound, s32 pitch)
{
    s32 index = find_free_sound(sounds, sound_count);

    if (index >= 0)
    {
        s32 handle = play_emitter_sound(sound_emitter, sound, 0x7F, pitch);

        if (sounds != 0)
        {
            sounds[index] = handle;
        }
    }
}

/**
 * @brief Load the model of the effect from the common battle file.
 * @param model A BattleItemAttackModel.
 * @return Whether it could be loaded.
 */
inline bool BattleAddedAttackShot::load_shot_model(s32 model)
{
    BattleIndexedData files;
    set_indexed_data(&files, (BattleIndexedDataBlock*)g_battle->status->common_file);
    return BattleModelEffect::load((void*)battle_get_indexed_entry(&files, model), 0, 0) != 0;
}

/**
 * @brief Move the effect and the place its sounds come from.
 * @param place New position.
 */
inline void BattleAddedAttackShot::place_effect(const FieldVec4A* place)
{
    position = *place;
    sound_emitter->set_translation_vector((const LibVector4*)place);
}

/**
 * @brief Create the light of a shot.
 * @param light Receives the light, or null.
 * @param position Position of the light.
 * @param red Red.
 * @param green Green.
 * @param blue Blue.
 * @param strength Strength.
 * @param range Range.
 * @param cutoff Distance at which the light ends.
 */
static inline void create_shot_light(LibLight*& light, const FieldVec4A* position, float red, float green, float blue, float strength, float range,
                                     float cutoff)
{
    light = new (0) LibLight;

    if (light != 0)
    {
        light->set_translation_vector((const LibVector4*)position);
        light->kind = LIB_LIGHT_KIND_POINT;
        light->set_falloff(2);
        light->color.x = red;
        light->color.y = green;
        light->color.z = blue;
        light->color.w = strength;
        light->set_range(range);
        light->mask = 3;
        light->unk289 = 1;
        light->unk288 = 1;
        light->unk28e = 1;
        light->has_cutoff = 1;
        light->set_cutoff_distance(cutoff);
        g_light_list->append_node(light, -1);
    }
}

/**
 * @brief Set the colors and sizes of the tail line behind a ball of light.
 * @param source Settings of the line.
 * @param cell Particle of the ball.
 * @param particles Model that draws the balls.
 */
static inline void set_up_light_ball_tail(BattleCellTailSource* source, LibParticleCell* cell, LibImageModel* particles)
{
    source->cell = cell;
    source->model = particles;
    source->start_color.x = 122.88f;
    source->start_color.y = 128.0f;
    source->start_color.z = 70.4f;
    source->start_color.w = 96.0f;
    source->end_color.x = 122.88f;
    source->end_color.y = 128.0f;
    source->end_color.z = 70.4f;
    source->end_color.w = 0.0f;
    source->start_width = 5.0f;
    source->end_width = 2.0f;
    source->point_count = 7;
}

/**
 * @brief Let the tail line of a ball of light fade out.
 * @param shot The ball.
 */
static inline void fade_light_ball_tail(BattleLightBall* shot)
{
    BattleTailLineGrid* lines;
    s32 tail_index = shot->tail_index;

    if (tail_index >= 0)
    {
        BattleTailLineEmitter* tail_lines = g_battle->app->tail_lines;

        if (tail_lines != 0)
        {
            lines = tail_lines->get_lines();
            lines->cells[tail_index].fade_out();
        }

        shot->tail_index = -1;
    }
}

/**
 * @brief Update one ball of ice.
 * @param shot The ball.
 * @param index Number of the ball, which is also the number of its particle.
 */
void BattleItemIceBullet::update_shot(BattleIceShot* shot, u32 index)
{
    FieldVec4A drift_position;
    FieldVec4A drift_direction;
    BattleActor* targets[BattleCharacterManager::ACTOR_COUNT];
    FieldVec4A shot_position;
    FieldVec4A shot_direction;
    FieldVec4A target_position;
    FieldVec4A blast_center;
    FieldVec4A hit_position;
    bool emits_splinters = 0;
    u8 mist;

    switch (shot->state)
    {
    case ICE_SHOT_DRIFTS:
        mist = ICE_SHOT_MIST_TRAIL;
        drift_position = shot->cell->position;
        drift_direction = shot->direction;
        turn_direction_toward(&drift_position, &shot->drift_target, &drift_direction, 0.08726646f * g_frame_ticks, 0);
        shot->direction = drift_direction;
        const FieldVec4A* drift_start = &drift_position;
        vu0_move_along_xyz(&drift_position, drift_start, &drift_direction, 20.0f * g_frame_ticks);
        shot->cell->position.set(drift_position);

        if (shot->light != 0)
        {
            shot->light->set_translation_vector((const LibVector4*)&drift_position);
        }

        shot->timer += g_frame_ticks;

        if (shot->timer >= shot->drift_time)
        {
            s32 target_count = 0;
            u8 target_side = battle_get_side(target, attacker);
            BattleCharacterManager* characters = g_battle->app->characters;

            for (s32 i = 0; i < BattleCharacterManager::ACTOR_COUNT; i++)
            {
                BattleActor* actor = characters->actors[i];

                if (actor != 0 && target_side == battle_get_side(actor, attacker) && !actor->is_down() && !is_out_of_battle((const BattleObjectB84*)actor))
                {
                    targets[target_count] = actor;
                    target_count++;
                }
            }

            if (target_count > 0)
            {
                shot->timer = 0.0f;
                shot->state++;
                shot->target = targets[resident_random_below(target_count)];
            }
            else
            {
                shot->cell = 0;
                shot->is_active = 0;

                if (shot->light != 0)
                {
                    shot->light->destroy();
                    shot->light = 0;
                }
            }
        }

        break;
    case ICE_SHOT_HOMES_IN:
        mist = ICE_SHOT_MIST_TRAIL;
        BattleState* battle = g_battle;
        shot_position = shot->cell->position;
        shot_direction = shot->direction;
        u8 has_hit = 0;

        if (battle->status->phase <= BATTLE_PHASE_FIGHT)
        {
            u8 target_side = battle_get_side(target, attacker);
            has_hit = find_shot_hit(&shot_position, target_side, 100.0f);
        }

        if (!has_hit)
        {
            BattleActor* shot_target = shot->target;

            if (!shot_target->is_down() && !is_out_of_battle((const BattleObjectB84*)shot_target))
            {
                LibTransform* target_node = shot_target->body_joint;

                if (!target_node->matrix_ready)
                {
                    target_node->update_transform_matrix();
                }

                target_position.x = target_node->transform.m[0][3];
                target_position.y = target_node->transform.m[1][3];
                target_position.z = target_node->transform.m[2][3];
                target_position.w = 1.0f;
                turn_direction_toward(&shot_position, &target_position, &shot_direction, 0.1308997f * g_frame_ticks, 0);
                shot->direction = shot_direction;
            }

            const FieldVec4A* start = &shot_position;
            const FieldVec4A* heading = &shot_direction;
            vu0_move_along_xyz(&shot_position, start, heading, 35.0f * g_frame_ticks);

            stop_shot_at_ground(&shot_position, has_hit);

            shot->cell->position.set(shot_position);

            if (shot->light != 0)
            {
                shot->light->set_translation_vector((const LibVector4*)&shot_position);
            }

            shot->timer += g_frame_ticks;

            if (shot->timer >= 60.0f)
            {
                has_hit = 1;
            }
        }

        if (has_hit)
        {
            shot->timer = 0.0f;
            mist = ICE_SHOT_MIST_BLAST;
            shot->state++;
            emits_splinters = 1;

            if (shot->light != 0)
            {
                shot->light->color.w = 1.0f;
            }

            play_shot_sound(SOUND_ITEM_ICE_BULLET_BLAST, 0x1F40);
        }

        break;
    case ICE_SHOT_EXPLODES:
        mist = ICE_SHOT_MIST_BLAST;
        emits_splinters = 1;
        blast_center = shot->cell->position;
        float* hit_timer = hit_timers;
        u8 blast_side = battle_get_side(target, attacker);
        BattleCharacterManager* blast_characters = g_battle->app->characters;

        for (s32 i = 0; i < BattleCharacterManager::ACTOR_COUNT; i++)
        {
            BattleActor* actor = blast_characters->actors[i];

            if (actor != 0 && blast_side == battle_get_side(actor, attacker) && *hit_timer <= 0.0f && !actor->is_down() &&
                !is_out_of_battle((const BattleObjectB84*)actor) && battle_point_near_actor(&blast_center, actor, 200.0f) != 0)
            {
                get_near_side_of_actor(actor, &hit_position, &blast_center);
                hit_actor_with_shot(actor, &blast_center, &hit_position, ELEMENT_WATER);
                *hit_timer = hit_interval;
            }

            hit_timer++;
        }

        shot->timer += g_frame_ticks;

        if (shot->timer >= 8.0f)
        {
            shot->timer = 0.0f;
            shot->state++;
        }

        break;
    default:
        mist = ICE_SHOT_NO_MIST;
        bool is_light_gone;
        fade_shot_light(shot->light, 0.05f, is_light_gone);
        bool is_cell_gone;
        fade_shot_cell(shot->cell, index, 6.4f, is_cell_gone);

        if (is_light_gone && is_cell_gone)
        {
            shot->is_active = 0;
        }

        break;
    }

    if (shot->cell != 0)
    {
        if (mist != ICE_SHOT_NO_MIST)
        {
            LibParticleEmitter* mist_emitter = get_shot_emitter(1);

            if (mist_emitter != 0)
            {
                if (mist == ICE_SHOT_MIST_TRAIL)
                {
                    emit_from_shell(mist_emitter, g_ice_trail_size);
                    FieldVec4B* position = &shot->cell->position;
                    mist_emitter->emit_entries(1, (const LibVector4*)position, 0, 0, 0, 0, 0, 0, 0, 0, 0);
                }
                else
                {
                    s32 particle_count = 5.0f * g_frame_ticks;
                    emit_from_sphere(mist_emitter, g_ice_blast_size);
                    FieldVec4B* position = &shot->cell->position;
                    mist_emitter->emit_entries(particle_count, (const LibVector4*)position, 0, 0, 0, 0, 0, 0, 0, 0, 0);
                }
            }
        }

        if (emits_splinters)
        {
            LibParticleEmitter* splinter_emitter = get_shot_emitter(2);

            if (splinter_emitter != 0)
            {
                FieldVec4B* position = &shot->cell->position;
                splinter_emitter->emit_entries((s32)(7.5f * g_frame_ticks), (const LibVector4*)position, 0, 0, 0, 0, 0, 0, 0, 0, 0);
            }
        }
    }
}

/** @brief Update the balls, and end the effect once all of them and their particles are gone. */
void BattleItemIceBullet::update()
{
    if (!has_missing_bits(g_battle->status->pause_flags, effect_pause_mask))
    {
        BattleModelEffect::update();

        if (is_finished != 0)
        {
            release();
            return;
        }

        bool all_finished = 1;

        for (s32 i = 0; i < ICE_SHOT_COUNT; i++)
        {
            BattleIceShot* shot = &shots[i];

            if (shot->is_active != 0)
            {
                if (g_battle->status->phase >= BATTLE_PHASE_END_SCREEN && shot->state < ICE_SHOT_FADES)
                {
                    shot->state = SHOT_ENDS_NOW;
                }

                all_finished = 0;
                update_shot(shot, i);
            }
        }

        if (all_finished && !has_live_particles())
        {
            release();
        }
    }
}

/**
 * @brief Load the model and throw the balls out in a ring.
 * @param settings Who attacks whom, from where and how hard.
 * @return Whether the effect was started.
 */
s32 BattleItemIceBullet::start(const BattleAddedAttackSettings* settings)
{
    target = settings->target;
    attacker = settings->attacker;
    hp_damage = settings->hp_damage;
    mp_damage = settings->mp_damage;

    if (!load_shot_model(ICE_BULLET_MODEL))
    {
        return 0;
    }

    FieldVec4A origin;
    clear_vector((LibVector4*)&origin);
    origin.w = 1.0f;
    place_effect(&origin);

    s32 slot = g_battle->app->effects->add(this, 1, BattleEffectManager::EFFECT_POOL);

    if (slot >= 0)
    {
        pool = BattleEffectManager::EFFECT_POOL;
        this->slot = slot;
    }
    else
    {
        return 0;
    }

    FieldVec4A unused_direction;
    clear_vector((LibVector4*)&unused_direction);
    float step = 2.0943952f;
    float angle = 0.0f;
    LibParticleEmitter* emitter = get_shot_emitter(0);

    if (emitter != 0)
    {
        LibImageModel* particles = emitter->source;

        if (particles != 0)
        {
            LibGrid* grid = particles->reference;

            if (grid != 0 && grid->has_cells())
            {
                BattleIceShot* shot = shots;

                for (s32 i = 0; i < ICE_SHOT_COUNT; i++)
                {
                    LibVector4 sine_cosine;
                    FieldVec4A shot_direction;
                    FieldVec4A shot_position;
                    FieldVec4A drift_target;
                    lib_compute_sine_cosine_pair_degree9(angle, &sine_cosine);
                    clear_vector((LibVector4*)&shot_direction);
                    shot_direction.y = -0.4f;
                    shot_direction.x = sine_cosine.z;
                    shot_direction.z = sine_cosine.w;
                    lib_normalize_vector3((float*)&shot_direction);
                    shot->direction = shot_direction;
                    vu0_begin_move_along_xyz(settings->position, &shot_direction, 20.0f);
                    angle += step;
                    vu0_end_move_along_xyz(&shot_position);
                    drift_target = shot_position;
                    drift_target.x += 500.0f - 1000.0f * battle_random_fraction();
                    drift_target.y -= 250.0f + 300.0f * battle_random_fraction();
                    drift_target.z += 500.0f - 1000.0f * battle_random_fraction();
                    shot->drift_target = drift_target;
                    emitter->emit_entries(1, (const LibVector4*)&shot_position, 0, 0, 0, 0, 0, 0, 0, 0, 0);
                    shot->cell = grid->get_cell(i);
                    shot->is_active = 1;
                    shot->drift_time = 20.0f + 10.0f * i;
                    shot->timer = 0.0f;
                    shot->state = ICE_SHOT_DRIFTS;
                    LibLight* new_light;
                    create_shot_light(new_light, &shot_position, 0.55f, 1.0f, 0.98f, 0.75f, 140.0f, 350.0f);
                    shot->light = new_light;
                    shot++;
                }

                make_sound_slots(4);
                play_shot_sound(SOUND_ITEM_ICE_BULLET, 0);
            }
        }
    }

    hit_mode = HIT_EVERY_ACTOR;
    hit_interval = 10.0f;
    return 1;
}

// TODO: Find out why only one level of the base destructors is inlined here.
#pragma push
#pragma inline_depth(1)
/** @brief Destroy the lights of the balls. */
BattleItemIceBullet::~BattleItemIceBullet()
{
    for (s32 i = 0; i < ICE_SHOT_COUNT; i++)
    {
        if (shots[i].light != 0)
        {
            shots[i].light->destroy();
            shots[i].light = 0;
        }
    }
}
#pragma pop

/** @brief Create the effect without balls. */
BattleItemIceBullet::BattleItemIceBullet()
{
    for (s32 i = 0; i < ICE_SHOT_COUNT; i++)
    {
        shots[i].light = 0;
        shots[i].cell = 0;
        shots[i].is_active = 0;
    }
}

/**
 * @brief Get one of the emitters of the effect.
 * @param index Emitter.
 * @return The emitter, or null.
 */
// TODO: This does the same as get_shot_emitter, but the thunder only matches with the test written this way round.
inline LibParticleEmitter* BattleItemThunder::get_emitter(s32 index) const
{
    return emitters != 0 ? emitters[index] : 0;
}

/**
 * @brief Draw the particle of a ball no longer.
 * @param shot The ball.
 * @param index Number of the ball, which is also the number of its particle.
 */
inline void BattleItemThunder::remove_cell(BattleThunderShot* shot, u32 index)
{
    LibParticleEmitter* emitter = get_emitter(0);

    if (emitter != 0)
    {
        LibImageModel* particles = emitter->source;

        if (particles != 0)
        {
            LibGrid* grid = particles->reference;

            if (grid != 0)
            {
                clear_slot_used(grid->get_live_cells(), index);
            }
        }

        shot->cell = 0;
    }
}

/**
 * @brief Hit every enemy inside an upright cylinder. The same enemy is only hit again after a pause.
 * @param center Center of the cylinder.
 * @param radius Radius.
 * @param height Greatest distance above or below the center.
 */
void BattleItemThunder::hit_actors_in_cylinder(FieldVec4A* center, float radius, float height)
{
    FieldVec4A hit_position;
    float* hit_timer = hit_timers;
    u8 target_side = battle_get_side(target, attacker);
    BattleCharacterManager* characters = g_battle->app->characters;

    for (s32 i = 0; i < BattleCharacterManager::ACTOR_COUNT; i++)
    {
        s32 hp_damage;
        BattleActor* actor = characters->actors[i];

        if (actor != 0 && target_side == battle_get_side(actor, attacker) && *hit_timer <= 0.0f && !actor->is_down() &&
            !is_out_of_battle((const BattleObjectB84*)actor) && is_actor_in_cylinder(center, actor, radius, height) != 0)
        {
            get_near_side_of_actor(actor, &hit_position, center);
            hp_damage = this->hp_damage > 0 ? this->hp_damage + resident_random_below(this->hp_damage >> 4) : 0;
            s32 mp_damage = this->mp_damage > 0 ? this->mp_damage + resident_random_below(this->mp_damage >> 4) : 0;
            apply_effect_hit(attacker, actor, hp_damage, mp_damage, center, &hit_position, ELEMENT_WIND, source_attack_number);
            *hit_timer = hit_interval;
        }

        hit_timer++;
    }
}

/**
 * @brief Update one ball of lightning.
 * @param shot The ball.
 * @param index Number of the ball. The first one also moves the light and makes the sounds.
 */
void BattleItemThunder::update_shot(BattleThunderShot* shot, u32 index)
{
    bool is_cell_gone;
    FieldVec4A shot_position;
    FieldVec4A velocity;
    FieldVec4A light_position;
    FieldVec4A landing_color;
    FieldVec4A fire_position;

    if (g_battle->status->phase >= BATTLE_PHASE_END_SCREEN && shot->state < THUNDER_SHOT_FADES)
    {
        shot->state = SHOT_ENDS_NOW;

        if (index == 0)
        {
            stop_shot_sounds();
        }
    }

    bool emits_bolts = 1;
    bool emits_sparks = 0;

    switch (shot->state)
    {
    case THUNDER_SHOT_FALLS:
        shot->timer += g_frame_ticks;
        float flight_time = shot->timer;
        float fall_time = 0.016666668f * flight_time;
        shot_position = shot->position;

        if (flight_time >= 15.0f)
        {
            hit_actors_in_cylinder(&shot_position, 40.0f, 40.0f);
        }

        velocity = shot->velocity;
        shot_position.x += velocity.x * g_frame_ticks;
        shot_position.y += velocity.y + 25.0f * fall_time;
        shot_position.z += velocity.z * g_frame_ticks;

        if (shot_position.y >= g_battle->ground_y - SHOT_GROUND_GAP)
        {
            float lowest_height = get_ground_height(&shot_position) - SHOT_GROUND_GAP;

            if (shot_position.y >= lowest_height)
            {
                shot_position.y = lowest_height;
                shot->timer = 0.0f;
                shot->bolt_interval = 1.0f;
                shot->state++;
                shot->has_landed = 1;

                if (index == 0)
                {
                    play_shot_sound(SOUND_ITEM_THUNDER_LANDING, 0x9C4);
                }
            }
        }

        shot->position = shot_position;
        shot->cell->position.set(shot_position);

        if (index == 0)
        {
            LibLight* moving_light = light;

            if (moving_light != 0)
            {
                light_position = *(FieldVec4A*)&moving_light->translation;
                light_position.y -= 5.0f;
                moving_light->set_translation_vector((const LibVector4*)&light_position);
            }
        }

        emits_sparks = 1;
        break;
    case THUNDER_SHOT_LANDS:
        LibParticleCell* cell = shot->cell;

        if (cell != 0)
        {
            landing_color = cell->color;
            float opacity = landing_color.w;
            opacity -= 8.533334f * g_frame_ticks;

            if (opacity <= 0.0f)
            {
                shot->state++;
                opacity = 0.0f;
                remove_cell(shot, index);
            }

            landing_color.w = opacity;
            cell->color = landing_color;
        }
        else
        {
            shot->state++;
        }
    case THUNDER_SHOT_BURNS:
        fire_position = shot->position;
        hit_actors_in_cylinder(&fire_position, 160.0f, 40.0f);
        shot->timer += g_frame_ticks;

        if (shot->timer >= 60.0f)
        {
            shot->timer = 0.0f;
            shot->state++;

            if (index == 0)
            {
                stop_shot_sounds();
            }
        }

        break;
    default:
        emits_bolts = 0;
        bool is_light_gone = 1;

        if (index == 0)
        {
            LibLight* fading_light = light;

            if (fading_light != 0)
            {
                float strength = fading_light->color.w - 0.025f * g_frame_ticks;

                if (strength > 0.0f)
                {
                    fading_light->color.w = strength;
                    is_light_gone = 0;
                }
                else
                {
                    fading_light->color.w = 0.0f;
                    fading_light->destroy();
                    light = 0;
                }
            }
        }

        LibParticleCell* fading_cell = shot->cell;
        is_cell_gone = 0;

        if (fading_cell != 0)
        {
            FieldVec4A fading_color = fading_cell->color;
            float opacity = fading_color.w;
            opacity -= 4.266667f * g_frame_ticks;

            if (opacity <= 0.0f)
            {
                opacity = 0.0f;
                is_cell_gone = 1;
                remove_cell(shot, index);
            }

            fading_color.w = opacity;
            fading_cell->color = fading_color;
        }
        else
        {
            is_cell_gone = 1;
        }

        if (is_light_gone && is_cell_gone)
        {
            shot->is_active = 0;
        }

        break;
    }

    if (emits_bolts)
    {
        LibParticleEmitter* bolt_emitter = get_emitter(1);

        if (bolt_emitter != 0)
        {
            shot->bolt_timer -= g_frame_ticks;

            if (shot->bolt_timer <= 0.0f)
            {
                shot->bolt_timer += shot->bolt_interval;

                if (shot->has_landed == 0)
                {
                    emit_from_shell(bolt_emitter, g_thunder_trail_size);
                }
                else
                {
                    emit_from_cylinder(bolt_emitter, g_thunder_ground_size);
                }

                bolt_emitter->emit_entries(1, (const LibVector4*)&shot->position, 0, 0, 0, 0, 0, 0, 0, 0, 0);
            }
        }
    }

    if (emits_sparks)
    {
        LibParticleEmitter* spark_emitter = get_emitter(2);

        if (spark_emitter != 0)
        {
            shot->spark_timer -= g_frame_ticks;

            if (shot->spark_timer <= 0.0f)
            {
                shot->spark_timer += 5.0f;
                spark_emitter->emit_entries(1, (const LibVector4*)&shot->position, 0, 0, 0, 0, 0, 0, 0, 0, 0);
            }
        }
    }
}

/** @brief Update the balls, and end the effect once all of them and their particles are gone. */
void BattleItemThunder::update()
{
    if (!has_missing_bits(g_battle->status->pause_flags, effect_pause_mask))
    {
        BattleModelEffect::update();

        if (is_finished != 0)
        {
            release();
            return;
        }

        bool all_finished = 1;

        for (s32 i = 0; i < THUNDER_SHOT_COUNT; i++)
        {
            BattleThunderShot* shot = &shots[i];

            if (shot->is_active != 0)
            {
                if (g_battle->status->phase >= BATTLE_PHASE_END_SCREEN && shot->state < THUNDER_SHOT_FADES)
                {
                    shot->state = SHOT_ENDS_NOW;
                }

                all_finished = 0;
                update_shot(shot, i);
            }
        }

        if (all_finished && !has_live_particles())
        {
            release();
        }
    }
}

/**
 * @brief Load the model and throw the balls into the air.
 * @param settings Who attacks whom, from where and how hard.
 * @return Whether the effect was started.
 */
s32 BattleItemThunder::start(const BattleAddedAttackSettings* settings)
{
    target = settings->target;
    attacker = settings->attacker;
    hp_damage = settings->hp_damage;
    mp_damage = settings->mp_damage;

    if (!load_shot_model(THUNDER_MODEL))
    {
        return 0;
    }

    FieldVec4A origin;
    clear_vector((LibVector4*)&origin);
    origin.w = 1.0f;
    place_effect(&origin);

    s32 slot = g_battle->app->effects->add(this, 1, BattleEffectManager::EFFECT_POOL);

    if (slot >= 0)
    {
        pool = BattleEffectManager::EFFECT_POOL;
        this->slot = slot;
    }
    else
    {
        return 0;
    }

    LibParticleEmitter* emitter = get_emitter(0);

    if (emitter != 0)
    {
        LibImageModel* particles = emitter->source;

        if (particles != 0)
        {
            LibGrid* grid = particles->reference;

            if (grid != 0 && grid->has_cells())
            {
                FieldVec4A start_position = *settings->position;

                BattleThunderShot* shot = shots;

                for (s32 i = 0; i < THUNDER_SHOT_COUNT; i++)
                {
                    set_shot_direction(SHOT_FLIES_ANYWHERE, &start_position);
                    FieldVec4A velocity = direction;
                    velocity.x *= 2.0f + 12.0f * resident_random_fraction();
                    velocity.y = -14.0f + 8.0f * resident_random_fraction();
                    velocity.z *= 2.0f + 12.0f * resident_random_fraction();
                    shot->velocity = velocity;
                    emitter->emit_entries(1, (const LibVector4*)&start_position, 0, 0, 0, 0, 0, 0, 0, 0, 0);
                    shot->position = start_position;
                    shot->cell = grid->get_cell(i);
                    shot->timer = 0.0f;
                    shot->bolt_timer = 0.0f;
                    shot->bolt_interval = 3.0f;
                    shot->spark_timer = 0.0f;
                    shot->state = THUNDER_SHOT_FALLS;
                    shot->has_landed = 0;
                    shot->is_active = 1;
                    shot++;
                }

                LibLight* new_light;
                create_shot_light(new_light, &start_position, 0.65f, 1.0f, 0.3f, 0.75f, 200.0f, 500.0f);
                light = new_light;
                make_sound_slots(2);
                play_shot_sound(SOUND_ITEM_THUNDER, 0x9C4);
            }
        }
    }

    hit_mode = HIT_EVERY_ACTOR;
    hit_interval = 20.0f;
    return 1;
}

// TODO: Find out why only one level of the base destructors is inlined here.
#pragma push
#pragma inline_depth(1)
/** @brief Destroy the light of the balls. */
BattleItemThunder::~BattleItemThunder()
{
    if (light != 0)
    {
        light->destroy();
        light = 0;
    }
}
#pragma pop

/** @brief Create the effect without balls. */
BattleItemThunder::BattleItemThunder()
{
    for (s32 i = 0; i < THUNDER_SHOT_COUNT; i++)
    {
        shots[i].cell = 0;
        shots[i].is_active = 0;
    }

    light = 0;
}

/**
 * @brief Update one ball of a counterattack. It flies straight and hits the first enemy it meets.
 * @param shot The ball.
 * @param index Number of the ball, which is also the number of its particle.
 */
void BattleItemLightBall::update_counter_shot(BattleLightBall* shot, u32 index)
{
    FieldVec4A shot_position;

    switch (shot->state)
    {
    case COUNTER_BALL_FLIES:
        u8 has_hit;
        BattleState* battle = g_battle;
        shot_position = shot->cell->position;
        has_hit = 0;

        if (battle->status->phase <= BATTLE_PHASE_FIGHT)
        {
            u8 target_side = battle_get_side(target, attacker);
            has_hit = find_shot_hit(&shot_position, target_side, 35.0f);
        }

        if (has_hit)
        {
            hit_found_actor(&shot_position, ELEMENT_NONE, SOUND_ITEM_SHOT_HIT);
            shot->timer = 0.0f;
            shot->state++;
            remove_shot_cell(shot->cell, index);
            fade_light_ball_tail(shot);
        }
        else
        {
            shot->timer += g_frame_ticks;

            if (shot->timer >= 25.0f)
            {
                shot->timer = 0.0f;
                shot->state++;
            }
        }

        break;
    default:
        bool is_light_gone;
        fade_shot_light(shot->light, 0.05f, is_light_gone);
        bool is_cell_gone;
        fade_shot_cell(shot->cell, index, 8.533334f, is_cell_gone);

        if (is_light_gone && is_cell_gone)
        {
            shot->is_active = 0;
        }

        break;
    }

    if (shot->cell != 0)
    {
        vu0_begin_move_along_xyz(&shot->cell->position, &shot->direction, 24.0f * g_frame_ticks);
        vu0_end_move_along_xyz(&shot->cell->position);
    }
}

/**
 * @brief Update one ball that flies out, waits, and homes in on the target.
 * @param shot The ball.
 * @param index Number of the ball, which is also the number of its particle.
 */
void BattleItemLightBall::update_shot(BattleLightBall* shot, u32 index)
{
    FieldVec4A shot_position;

    switch (shot->state)
    {
    case LIGHT_BALL_SPREADS:
        LibParticleCell* cell = shot->cell;
        vu0_begin_move_along_xyz(&cell->position, &shot->direction, 12.0f * g_frame_ticks);
        vu0_end_move_along_xyz(&shot->cell->position);
        shot->timer += g_frame_ticks;

        if (shot->timer >= 36.0f)
        {
            shot->timer = 0.0f;
            shot->wait_time = 8.0f + 6.0f * battle_random_fraction();
            shot->state++;
        }

        break;
    case LIGHT_BALL_WAITS:
        shot->timer += g_frame_ticks;

        if (shot->timer >= shot->wait_time)
        {
            shot->timer = 0.0f;
            shot->state++;
            set_shot_direction(SHOT_FLIES_AT_TARGET, (FieldVec4A*)&shot->cell->position);
            shot->direction = direction;
            LibParticleEmitter* emitter = get_shot_emitter(0);

            if (emitter != 0)
            {
                LibImageModel* particles = emitter->source;

                if (particles != 0)
                {
                    BattleTailLineEmitter* tail_lines = g_battle->app->tail_lines;

                    if (tail_lines != 0)
                    {
                        BattleCellTailSource* source = new (0) BattleCellTailSource;

                        if (source != 0)
                        {
                            set_up_light_ball_tail(source, shot->cell, particles);
                            shot->tail_index = tail_lines->get_model()->add_line(source);
                        }
                    }
                }
            }
        }

        break;
    case LIGHT_BALL_HOMES_IN:
        BattleState* battle = g_battle;
        bool has_ended = 0;
        shot_position = shot->cell->position;
        u8 has_hit = 0;

        if (battle->status->phase <= BATTLE_PHASE_FIGHT)
        {
            u8 target_side = battle_get_side(target, attacker);
            has_hit = find_shot_hit(&shot_position, target_side, 20.0f);

            if (has_hit)
            {
                hit_found_actor(&shot_position, ELEMENT_NONE, SOUND_ITEM_SHOT_HIT);
                has_ended = 1;
            }

            shot->timer += g_frame_ticks;

            if (shot->timer >= 45.0f)
            {
                has_ended = 1;
            }
        }

        if (!has_ended)
        {
            turn_shot_toward_target(0.05235988f, &shot_position, &shot->direction);
            shot->direction = direction;
            const FieldVec4A* start = &shot_position;
            vu0_move_along_xyz(&shot_position, start, &shot->direction, 50.0f * g_frame_ticks);

            float ground_top;
            float ground_bottom;
            get_ground_range(ground_top, ground_bottom);

            if (shot_position.y >= ground_top - SHOT_GROUND_GAP)
            {
                float lowest_height = get_ground_height(&shot_position) - SHOT_GROUND_GAP;

                if (shot_position.y >= lowest_height)
                {
                    shot_position.y = lowest_height;
                    has_ended = 1;
                    has_hit = 1;
                }
            }

            shot->cell->position.set(shot_position);

            if (shot->light != 0)
            {
                shot->light->set_translation_vector((const LibVector4*)&shot_position);
            }
        }

        if (has_ended)
        {
            shot->timer = 0.0f;
            shot->state++;

            if (has_hit)
            {
                remove_shot_cell(shot->cell, index);
            }

            fade_light_ball_tail(shot);
        }

        break;
    default:
        bool is_light_gone;
        fade_shot_light(shot->light, 0.025f, is_light_gone);
        bool is_cell_gone;
        fade_shot_cell(shot->cell, index, 4.266667f, is_cell_gone);

        if (is_light_gone && is_cell_gone)
        {
            shot->is_active = 0;
        }

        break;
    }
}

/** @brief Update the balls, and end the effect once all of them are gone. */
void BattleItemLightBall::update()
{
    if (!has_missing_bits(g_battle->status->pause_flags, effect_pause_mask))
    {
        BattleModelEffect::update();

        if (is_finished != 0)
        {
            release();
            return;
        }

        bool all_finished = 1;
        s32 count = shot_count;
        BattleLightBall* balls = shots;
        u8 counters = is_counter;

        for (s32 i = 0; i < count; i++)
        {
            if (balls[i].is_active != 0)
            {
                all_finished = 0;

                if (g_battle->status->phase >= BATTLE_PHASE_END_SCREEN && balls[i].state < LIGHT_BALL_FADES)
                {
                    balls[i].state = SHOT_ENDS_NOW;
                    fade_light_ball_tail(&balls[i]);
                }

                if (counters == 0)
                {
                    update_shot(&balls[i], i);
                }
                else
                {
                    update_counter_shot(&balls[i], i);
                }
            }
        }

        if (all_finished)
        {
            release();
        }
    }
}

/**
 * @brief Load the model and send the balls off in a ring.
 * @param settings Who attacks whom, from where and how hard.
 * @param count Number of balls, at most LIGHT_BALL_COUNT.
 * @param counters One for a counterattack, whose balls start around the attacker and fly straight.
 * @return Whether the effect was started.
 */
s32 BattleItemLightBall::start(const BattleAddedAttackSettings* settings, s32 count, u8 counters)
{
    shot_count = count;
    is_counter = counters;
    target = settings->target;
    attacker = settings->attacker;
    hp_damage = settings->hp_damage;
    mp_damage = settings->mp_damage;

    if (!load_shot_model(LIGHT_BALL_MODEL))
    {
        return 0;
    }

    FieldVec4A origin;
    clear_vector((LibVector4*)&origin);
    origin.w = 1.0f;
    place_effect(&origin);

    s32 slot = g_battle->app->effects->add(this, 1, BattleEffectManager::EFFECT_POOL);

    if (slot >= 0)
    {
        pool = BattleEffectManager::EFFECT_POOL;
        this->slot = slot;
    }
    else
    {
        return 0;
    }

    FieldVec4A unused_direction;
    clear_vector((LibVector4*)&unused_direction);
    float step = 6.2831855f / count;
    float angle = 0.0f;
    LibParticleEmitter* emitter = get_shot_emitter(0);

    if (emitter != 0)
    {
        LibImageModel* particles = emitter->source;

        if (particles != 0)
        {
            LibGrid* grid = particles->reference;

            if (grid != 0 && grid->has_cells())
            {
                BattleLightBall* shot = shots;

                for (s32 i = 0; i < count; i++)
                {
                    LibVector4 sine_cosine;
                    FieldVec4A shot_direction;
                    FieldVec4A shot_position;
                    lib_compute_sine_cosine_pair_degree9(angle, &sine_cosine);
                    clear_vector((LibVector4*)&shot_direction);
                    shot_direction.x = sine_cosine.z;
                    shot_direction.z = sine_cosine.w;
                    float distance;

                    if (counters == 0)
                    {
                        shot_direction.y = -0.4f;
                        distance = 20.0f;
                    }
                    else
                    {
                        distance = 10.0f + attacker->radius;
                    }

                    lib_normalize_vector3((float*)&shot_direction);
                    shot->direction = shot_direction;
                    vu0_begin_move_along_xyz(settings->position, &shot_direction, distance);
                    angle += step;
                    vu0_end_move_along_xyz(&shot_position);
                    emitter->emit_entries(1, (const LibVector4*)&shot_position, 0, 0, 0, 0, 0, 0, 0, 0, 0);
                    shot->cell = grid->get_cell(i);

                    if (shot->cell != 0)
                    {
                        shot->is_active = 1;
                        shot->timer = 0.0f;
                        shot->state = LIGHT_BALL_SPREADS;

                        if (counters == 1)
                        {
                            LibParticleEmitter* tail_emitter = get_shot_emitter(0);

                            if (tail_emitter != 0)
                            {
                                LibImageModel* tail_particles = tail_emitter->source;

                                if (tail_particles != 0)
                                {
                                    BattleTailLineEmitter* tail_lines = g_battle->app->tail_lines;

                                    if (tail_lines != 0)
                                    {
                                        BattleCellTailSource* source = new (0) BattleCellTailSource;

                                        if (source != 0)
                                        {
                                            set_up_light_ball_tail(source, shot->cell, tail_particles);
                                            shot->tail_index = tail_lines->get_model()->add_line(source);
                                        }
                                    }
                                }
                            }
                        }

                        LibLight* new_light;
                        create_shot_light(new_light, &shot_position, 0.96f, 1.0f, 0.55f, 0.75f, 140.0f, 360.0f);
                        shot->light = new_light;
                    }

                    shot++;
                }

                make_sound_slots(1);
                play_shot_sound(SOUND_ITEM_LIGHT_BALL, 0);
            }
        }
    }

    return 1;
}

// TODO: Find out why only one level of the base destructors is inlined here.
#pragma push
#pragma inline_depth(1)
/** @brief Destroy the lights of the balls and let their tail lines fade. */
BattleItemLightBall::~BattleItemLightBall()
{
    s32 count = shot_count;

    for (s32 i = 0; i < count; i++)
    {
        if (shots[i].light != 0)
        {
            shots[i].light->destroy();
            shots[i].light = 0;
        }

        s32 tail_index = shots[i].tail_index;

        if (tail_index >= 0)
        {
            BattleTailLineEmitter* tail_lines = g_battle->app->tail_lines;

            if (tail_lines != 0)
            {
                ((BattleTailLineGrid*)tail_lines->grid)->cells[tail_index].fade_out();
            }

            shots[i].tail_index = -1;
        }
    }
}
#pragma pop

/** @brief Create the effect without balls. */
BattleItemLightBall::BattleItemLightBall()
{
    for (s32 i = 0; i < LIGHT_BALL_COUNT; i++)
    {
        shots[i].light = 0;
        shots[i].cell = 0;
        shots[i].tail_index = -1;
        shots[i].is_active = 0;
    }
}

/** @brief Update the balls, and end the effect once all of them and their particles are gone. */
void BattleItemFire::update()
{
    FieldVec4A shot_position;
    FieldVec4A trail_size;
    FieldVec4A burst_size;
    FieldVec4A new_position;

    if (!has_missing_bits(g_battle->status->pause_flags, effect_pause_mask))
    {
        BattleModelEffect::update();

        if (is_finished != 0)
        {
            release();
            return;
        }

        bool can_hit = g_battle->status->phase < BATTLE_PHASE_DECIDED;
        u8 target_side = battle_get_side(target, attacker);
        LibParticleEmitter* emitter = get_shot_emitter(0);
        s32 count = shot_count;
        bool all_finished = 1;

        for (s32 i = 0; i < count; i++)
        {
            BattleFireShot* shot = &shots[i];

            if (shot->is_active != 0)
            {
                all_finished = 0;
                bool can_turn = 1;

                switch (shot->state)
                {
                case FIRE_SHOT_RISES:
                    can_turn = 0;
                    shot->timer += g_frame_ticks;

                    if (shot->timer >= 16.0f)
                    {
                        shot->timer = 0.0f;
                        shot->state++;
                    }

                    break;
                case FIRE_SHOT_HOMES_IN:
                    shot_position = shot->position;

                    if (can_hit)
                    {
                        if (find_shot_hit(&shot_position, target_side, 25.0f) != 0)
                        {
                            hit_found_actor(&shot_position, ELEMENT_FIRE, SOUND_ITEM_FIRE_HIT);
                            shot->flames = FIRE_SHOT_BURST;
                            shot->is_flying = 0;
                            shot->timer = 0.0f;
                            shot->state++;
                        }

                        shot->timer += g_frame_ticks;

                        if (shot->timer >= 100.0f)
                        {
                            shot->flames = FIRE_SHOT_NO_FLAMES;
                            shot->timer = 0.0f;
                            shot->state++;
                        }
                    }

                    break;
                default:
                    LibLight* fading_light = shot->light;

                    if (fading_light != 0)
                    {
                        float strength = fading_light->color.w - 0.033333335f * g_frame_ticks;

                        if (strength > 0.0f)
                        {
                            fading_light->color.w = strength;
                        }
                        else
                        {
                            shot->flames = FIRE_SHOT_NO_FLAMES;
                            shot->is_flying = 0;
                            shot->is_active = 0;
                            shot->timer = 0.0f;
                            fading_light->color.w = 0.0f;
                            fading_light->destroy();
                            shot->light = 0;
                        }
                    }
                    else
                    {
                        shot->flames = FIRE_SHOT_NO_FLAMES;
                        shot->is_flying = 0;
                        shot->is_active = 0;
                        shot->timer = 0.0f;
                    }

                    break;
                }

                if (emitter != 0)
                {
                    switch (shot->flames)
                    {
                    case FIRE_SHOT_TRAIL:
                        trail_size = g_fire_trail_size;
                        set_sphere_shell_emission(emitter, &trail_size, 0.0f);
                        emitter->emit_entries(2, (const LibVector4*)&shot->position, 0, 0, 0, 0, 0, 0, 0, 0, 0);
                        break;
                    case FIRE_SHOT_BURST:
                        burst_size = g_fire_burst_size;
                        set_sphere_emission(emitter, &burst_size, 0.0f);
                        emitter->emit_entries(5, (const LibVector4*)&shot->position, 0, 0, 0, 0, 0, 0, 0, 0, 0);
                        break;
                    }
                }

                if (shot->is_flying != 0)
                {
                    if (can_turn)
                    {
                        float turn_speed = shot->turn_speed + 0.008726646f * g_frame_ticks;
                        turn_speed = ee_min(turn_speed, shot->max_turn_speed);
                        turn_shot_toward_target(turn_speed, &shot->position, &shot->direction);
                        shot->direction = direction;
                        shot->turn_speed = turn_speed;
                    }

                    const FieldVec4A* heading = &shot->direction;
                    vu0_move_along_xyz(&new_position, &shot->position, heading, 30.0f * g_frame_ticks);

                    float ground_top;
                    float ground_bottom;
                    get_ground_range(ground_top, ground_bottom);

                    if (new_position.y >= ground_top - SHOT_GROUND_GAP)
                    {
                        float lowest_height = get_ground_height(&new_position) - SHOT_GROUND_GAP;

                        if (new_position.y >= lowest_height)
                        {
                            new_position.y = lowest_height;
                            shot->flames = FIRE_SHOT_BURST;
                            shot->is_flying = 0;
                            shot->timer = 0.0f;
                            shot->state = SHOT_ENDS_NOW;
                        }
                    }

                    shot->position = new_position;

                    if (shot->light != 0)
                    {
                        shot->light->set_translation_vector((const LibVector4*)&new_position);
                    }
                }
            }
        }

        if (all_finished && !has_live_particles())
        {
            release();
        }
    }
}

/**
 * @brief Load the model and send the balls up.
 * @param settings Who attacks whom, from where and how hard.
 * @param count Number of balls, at most FIRE_SHOT_COUNT.
 * @return Whether the effect was started.
 */
s32 BattleItemFire::start(const BattleAddedAttackSettings* settings, s32 count)
{
    LibLight* light;
    FieldVec4A origin;
    BattleActor* enemies[BattleCharacterManager::ACTOR_COUNT];
    shot_count = count;
    target = settings->target;
    attacker = settings->attacker;
    hp_damage = settings->hp_damage;
    mp_damage = settings->mp_damage;

    if (!load_shot_model(FIRE_MODEL))
    {
        return 0;
    }

    clear_vector((LibVector4*)&origin);
    origin.w = 1.0f;
    place_effect(&origin);
    s32 enemy_count = 0;
    u8 side = battle_get_side(settings->attacker, attacker);

    BattleCharacterManager* characters = g_battle->app->characters;

    for (s32 i = 0; i < BattleCharacterManager::ACTOR_COUNT; i++)
    {
        BattleActor* actor = characters->actors[i];

        if (actor != 0 && side != battle_get_side(actor, attacker) && !actor->is_down() && !is_out_of_battle((const BattleObjectB84*)actor))
        {
            enemies[enemy_count] = actor;
            enemy_count++;
        }
    }

    if (enemy_count <= 0)
    {
        return 0;
    }

    BattleFireShot* shot = shots;

    for (s32 i = 0; i < count; i++)
    {
        set_shot_direction(i > 0 ? SHOT_FLIES_ANYWHERE : SHOT_FLIES_AWAY_RISING, settings->position);
        shot->direction = direction;
        shot->position = *settings->position;
        shot->target = enemies[resident_next_random_word() % enemy_count];
        shot->turn_speed = 0.05235988f * resident_random_fraction();
        shot->max_turn_speed = 0.1308997f + 0.06981317f * resident_random_fraction();
        shot->timer = 0.0f;
        shot->state = FIRE_SHOT_RISES;
        shot->is_flying = 1;
        shot->is_active = 1;
        shot->flames = FIRE_SHOT_TRAIL;
        create_shot_light(light, &position, 1.0f, 0.5f, 0.0f, 1.0f, 250.0f, 600.0f);
        shot->light = light;
        shot++;
    }

    make_sound_slots(2);
    play_shot_sound(SOUND_ITEM_FIRE, 0);

    s32 slot = g_battle->app->effects->add(this, 1, BattleEffectManager::EFFECT_POOL);

    if (slot >= 0)
    {
        pool = BattleEffectManager::EFFECT_POOL;
        this->slot = slot;
    }
    else
    {
        return 0;
    }

    return 1;
}

// TODO: Find out why only one level of the base destructors is inlined here.
#pragma push
#pragma inline_depth(1)
/** @brief Destroy the lights of the balls. */
BattleItemFire::~BattleItemFire()
{
    s32 count = shot_count;

    for (s32 i = 0; i < count; i++)
    {
        if (shots[i].light != 0)
        {
            shots[i].light->destroy();
            shots[i].light = 0;
        }
    }
}
#pragma pop

/** @brief Create the effect without balls. */
BattleItemFire::BattleItemFire()
{
    for (s32 i = 0; i < FIRE_SHOT_COUNT; i++)
    {
        shots[i].light = 0;
        shots[i].is_active = 0;
    }

    shot_count = 0;
}

/** @brief Stop the shock wave at once: no new particles, and the living ones are removed. */
inline void BattleItemShockWave::end()
{
    timer = 0.0f;
    stop_each_emitter(emitters, emitter_count);
    LibParticleEmitter* emitter = get_shot_emitter(0);

    if (emitter != 0)
    {
        LibImageModel* particles = emitter->source;

        if (particles != 0)
        {
            LibGridBitset* live_cells = particles->reference->get_live_cells();

            if (live_cells != 0)
            {
                live_cells->clear();
            }
        }
    }

    state++;
}

/** @brief Fly to a point above the target, then dive until the wave hits something. */
void BattleItemShockWave::update()
{
    FieldVec4A flight_direction;
    FieldVec4A new_position;
    FieldVec4A angles;
    FieldVec4A dive_position;

    if (!has_missing_bits(g_battle->status->pause_flags, effect_pause_mask))
    {
        BattleModelEffect::update();

        if (is_finished != 0)
        {
            release();
            return;
        }

        switch (state)
        {
        case SHOCK_WAVE_RISES:
            flight_direction = direction;
            turn_direction_toward(&position, &dive_start, &flight_direction, 0.08726646f, 0);
            direction = flight_direction;
            const FieldVec4A* rise_start = &position;
            vu0_move_along_xyz(&new_position, rise_start, &flight_direction, 16.0f * g_frame_ticks);
            bool has_arrived = 0;
            position = new_position;

            if (vector_distance(&new_position, &dive_start) <= 50.0f)
            {
                has_arrived = 1;
            }
            else
            {
                timer += g_frame_ticks;

                if (timer >= 120.0f)
                {
                    has_arrived = 1;
                }
            }

            if (has_arrived)
            {
                set_shot_direction(SHOT_FLIES_AT_TARGET, 0);
                flight_direction = direction;
                timer = 0.0f;
                state++;
            }

            clear_vector((LibVector4*)&angles);
            lib_direction_angles_xz((LibVector4*)&angles, (const LibVector4*)&flight_direction, 0.0f);
            lib_quaternion_from_euler((FieldVec4B*)&rotation, (const float*)&angles);
            break;
        case SHOCK_WAVE_DIVES:
            BattleState* battle = g_battle;
            dive_position = position;

            if (battle->status->phase <= BATTLE_PHASE_FIGHT)
            {
                u8 target_side = battle_get_side(target, attacker);

                if (find_shot_hit(&dive_position, target_side, 20.0f) != 0)
                {
                    hit_found_actor(&dive_position, ELEMENT_WIND, SOUND_ITEM_SHOT_HIT);
                    end();
                }

                timer += g_frame_ticks;

                if (timer >= 40.0f)
                {
                    end();
                }
            }

            turn_shot_toward_target(0.06981317f, 0, 0);
            const FieldVec4A* start = &dive_position;
            const FieldVec4A* heading = &direction;
            vu0_move_along_xyz(&dive_position, start, heading, 60.0f * g_frame_ticks);

            float ground_top;
            float ground_bottom;
            get_ground_range(ground_top, ground_bottom);

            if (dive_position.y >= ground_top - SHOT_GROUND_GAP)
            {
                float lowest_height = get_ground_height(&dive_position) - SHOT_GROUND_GAP;

                if (dive_position.y >= lowest_height)
                {
                    dive_position.y = lowest_height;
                    end();
                }
            }

            position = dive_position;
            break;
        default:
            if (!has_live_particles() && !has_playing_sound(sounds, sound_count))
            {
                release();
            }

            break;
        }
    }
}

// TODO: This only matches at level 4. At level 3 two registers swap in the random offsets; I tried ten ways to write them.
#pragma push
#pragma optimization_level 4
/**
 * @brief Load the model and choose a random point above the target.
 * @param settings Who attacks whom, from where and how hard.
 * @return Whether the effect was started.
 */
s32 BattleItemShockWave::start(const BattleAddedAttackSettings* settings)
{
    target = settings->target;
    attacker = settings->attacker;
    position = *settings->position;
    hp_damage = settings->hp_damage;
    mp_damage = settings->mp_damage;

    if (!load_shot_model(SHOCK_WAVE_MODEL))
    {
        return 0;
    }

    s32 slot = g_battle->app->effects->add(this, 1, BattleEffectManager::EFFECT_POOL);

    if (slot >= 0)
    {
        pool = BattleEffectManager::EFFECT_POOL;
        this->slot = slot;
    }
    else
    {
        return 0;
    }

    set_shot_direction(SHOT_FLIES_AWAY_UPWARD, 0);
    dive_start = target->position;
    dive_start.x += 200.0f - battle_random_below(400.0f);
    dive_start.y -= target->height + 400.0f;
    dive_start.z += 200.0f - battle_random_below(400.0f);
    make_sound_slots(2);
    play_shot_sound(SOUND_ITEM_SHOCK_WAVE, 0);
    return 1;
}
#pragma pop

/**
 * @brief Turn the star around its axis by one step.
 * @param orientation Orientation of its node.
 * @param angles Receives the new orientation as angles.
 */
inline void BattleItemStar::spin(LibVector4* orientation, LibVector4* angles)
{
    angles->set_angles_from_quaternion(orientation);
    angles->z += spin_speed * g_frame_ticks;

    // The game wraps y here although it is z that turns.
    if (angles->y >= 6.2831855f)
    {
        angles->y -= 6.2831855f;
    }

    lib_quaternion_from_euler((FieldVec4B*)orientation, (const float*)angles);
}

/** @brief Let the star fall, spin up and roll at the target until it hits. */
void BattleItemStar::update()
{
    FieldVec4A fall_position;
    FieldVec4A fall_direction;
    LibVector4 spin_up_angles;
    LibVector4 roll_angles;
    FieldVec4A roll_position;

    if (!has_missing_bits(g_battle->status->pause_flags, effect_pause_mask))
    {
        BattleModelEffect::update();

        if (is_finished != 0)
        {
            release();
            return;
        }

        switch (state)
        {
        case STAR_FALLS:
            timer += g_frame_ticks;
            float new_time = timer;
            BattleState* battle = g_battle;
            fall_position = position;
            fall_direction = direction;
            float fall_time = 0.016666668f * new_time;
            fall_position.x += 8.5f * fall_direction.x * g_frame_ticks;
            fall_position.y += -10.0f + 45.0f * fall_time;
            fall_position.z += 8.5f * fall_direction.z * g_frame_ticks;

            float fall_ground_top = battle->ground_y;

            if (fall_position.y >= fall_ground_top - SHOT_GROUND_GAP)
            {
                float lowest_height = get_ground_height(&fall_position) - SHOT_GROUND_GAP;

                if (fall_position.y >= lowest_height)
                {
                    fall_position.y = lowest_height;
                    timer = 0.0f;
                    state++;
                    g_battle->app->dust_bursts->add_burst(&fall_position, 2, 20.0f);
                }
            }

            position = fall_position;
            break;
        case STAR_LIES:
        case STAR_SPINS:
            if (state == STAR_SPINS)
            {
                LibTransform* lying_star = star_node;
                LibVector4* orientation = &lying_star->orientation;

                if (lying_star != 0)
                {
                    spin(orientation, &spin_up_angles);
                    g_battle->app->dust_bursts->add_burst(&position, 2, 20.0f);
                }
            }

            timer += g_frame_ticks;

            if (timer >= 8.0f)
            {
                timer = 0.0f;
                state++;
                set_shot_direction(SHOT_FLIES_TOWARD_MIRRORED, 0);

                if (direction.x >= 0.0f)
                {
                    spin_speed = 0.34906584f;
                }
                else
                {
                    spin_speed = -0.34906584f;
                }

                if (star_node == 0)
                {
                    star_node = (LibTransform*)lib_find_renderable_entry(model, g_star_text);
                }
            }

            break;
        case STAR_ROLLS:
        case STAR_FADES:
            LibTransform* rolling_star = star_node;
            LibVector4* rolling_orientation = &rolling_star->orientation;

            if (rolling_star != 0)
            {
                spin(rolling_orientation, &roll_angles);
            }

            turn_shot_toward_target(0.06981317f, 0, 0);
            const FieldVec4A* start = &position;
            const FieldVec4A* heading = &direction;
            vu0_move_along_xyz(&roll_position, start, heading, 24.0f * g_frame_ticks);

            float ground_top;
            float ground_bottom;
            get_ground_range(ground_top, ground_bottom);

            if (roll_position.y >= ground_top - SHOT_GROUND_GAP)
            {
                float lowest_height = get_ground_height(&roll_position) - SHOT_GROUND_GAP;

                if (roll_position.y >= lowest_height)
                {
                    roll_position.y = lowest_height;

                    if (direction.y > 0.0f)
                    {
                        direction.y = -direction.y;
                    }

                    g_battle->app->dust_bursts->add_burst(&roll_position, 2, 20.0f);
                }
            }

            position = roll_position;

            if (g_battle->status->phase <= BATTLE_PHASE_FIGHT && state == STAR_ROLLS)
            {
                u8 target_side = battle_get_side(target, attacker);

                if (find_shot_hit(&roll_position, target_side, 20.0f) != 0)
                {
                    hit_found_actor(&roll_position, ELEMENT_NONE, SOUND_ITEM_SHOT_HIT);

                    if (star_node != 0)
                    {
                        star_node->draw_flags = LIB_DRAW_HIDDEN;
                    }

                    LibParticleEmitter* emitter = get_shot_emitter(0);

                    if (emitter != 0)
                    {
                        emitter->emission_rate = 240.0f;
                    }

                    timer = 0.0f;
                    state = STAR_HAS_HIT;
                }

                timer += g_frame_ticks;

                if (timer >= 35.0f)
                {
                    is_fading = 1;
                    fade_rate = 0.035714287f;
                    state++;
                }
            }

            break;
        case STAR_HAS_HIT:
            timer += g_frame_ticks;

            if (timer >= 10.0f)
            {
                stop_each_emitter(emitters, emitter_count);
                state++;
            }

            break;
        default:
            if (!has_live_particles() && !has_playing_sound(sounds, sound_count))
            {
                release();
            }

            break;
        }
    }
}

/**
 * @brief Load the model and throw the star away from the target.
 * @param settings Who attacks whom, from where and how hard.
 * @return Whether the effect was started.
 */
s32 BattleItemStar::start(const BattleAddedAttackSettings* settings)
{
    target = settings->target;
    attacker = settings->attacker;
    position = *settings->position;
    hp_damage = settings->hp_damage;
    mp_damage = settings->mp_damage;
    star_node = 0;

    if (!load_shot_model(STAR_MODEL))
    {
        return 0;
    }

    s32 slot = g_battle->app->effects->add(this, 1, BattleEffectManager::EFFECT_POOL);

    if (slot >= 0)
    {
        pool = BattleEffectManager::EFFECT_POOL;
        this->slot = slot;
    }
    else
    {
        return 0;
    }

    set_shot_direction(SHOT_FLIES_AWAY_LEVEL, 0);
    make_sound_slots(2);
    play_shot_sound(SOUND_ITEM_STAR, 0);
    return 1;
}

/**
 * @brief Find an actor of one side near a point and remember it together with the place of the hit.
 * @param point Position to test.
 * @param side Side of the actors to test.
 * @param distance Greatest distance.
 * @return One if there is such an actor.
 */
u8 BattleAddedAttackShot::find_shot_hit(FieldVec4A* point, u8 side, float distance)
{
    s32 i;
    BattleCharacterManager* characters = g_battle->app->characters;

    for (i = 0; i < BattleCharacterManager::ACTOR_COUNT; i++)
    {
        u8 actor_side;
        BattleActor* actor = characters->actors[i];

        if (actor != 0)
        {
            actor_side = battle_get_side(actor, attacker);

            if (side == actor_side && !actor->is_down() && !is_out_of_battle((const BattleObjectB84*)actor))
            {
                if (battle_point_near_actor(point, actor, distance) != 0)
                {
                    get_near_side_of_actor(actor, &hit_place, point);
                    hit_actor = actor;
                    return 1;
                }
            }
        }
    }

    return 0;
}

/**
 * @brief Get the place on the surface of an actor that faces a point, at half its height.
 * @param actor The actor.
 * @param output Receives the place.
 * @param point The point.
 */
void BattleAddedAttackShot::get_near_side_of_actor(const BattleActor* actor, FieldVec4A* output, const FieldVec4A* point)
{
    FieldVec4A from = *point;
    FieldVec4A surface_position = actor->position;
    surface_position.y -= 0.5f * actor->get_height();
    float offset_x = from.x - surface_position.x;
    float offset_z = from.z - surface_position.z;
    float inverse = ee_rsqrt(1.0f, offset_x * offset_x + offset_z * offset_z);
    float radius = actor->radius;
    offset_x *= inverse;
    offset_z *= inverse;
    surface_position.x += offset_x * radius;
    surface_position.z += offset_z * radius;
    *output = surface_position;
}

/**
 * @brief Turn the flight direction toward the target, unless the target is down.
 * @param turn_speed Greatest turn per frame, in radians.
 * @param shot_position Position of the shot, or null for the effect's own.
 * @param shot_direction Current direction, or null for the effect's own.
 */
void BattleAddedAttackShot::turn_shot_toward_target(float turn_speed, const FieldVec4A* shot_position, const FieldVec4A* shot_direction)
{
    FieldVec4A target_position;
    FieldVec4A start;
    FieldVec4A new_direction;
    BattleActor* actor = target;

    if (!actor->is_down() && !is_out_of_battle((const BattleObjectB84*)actor))
    {
        LibTransform* target_node = actor->body_joint;

        if (!target_node->matrix_ready)
        {
            target_node->update_transform_matrix();
        }

        target_position.x = target_node->transform.m[0][3];
        target_position.y = target_node->transform.m[1][3];
        target_position.z = target_node->transform.m[2][3];
        target_position.w = 1.0f;

        if (shot_position != 0)
        {
            start = *shot_position;
        }
        else
        {
            start = position;
        }

        if (shot_direction != 0)
        {
            new_direction = *shot_direction;
        }
        else
        {
            new_direction = direction;
        }

        turn_direction_toward(&start, &target_position, &new_direction, turn_speed * g_frame_ticks, 0);
        direction = new_direction;
    }
}

/**
 * @brief Set the flight direction from where the target is.
 * @param mode A BattleShotDirection.
 * @param shot_position Position of the shot, or null for the effect's own.
 */
void BattleAddedAttackShot::set_shot_direction(u32 mode, const FieldVec4A* shot_position)
{
    FieldVec4A start;
    FieldVec4A target_position;
    FieldVec4A new_direction;

    if (shot_position != 0)
    {
        start = *shot_position;
    }
    else
    {
        start = position;
    }

    LibTransform* target_node = target->body_joint;

    if (!target_node->matrix_ready)
    {
        target_node->update_transform_matrix();
    }

    target_position.x = target_node->transform.m[0][3];
    target_position.y = target_node->transform.m[1][3];
    target_position.z = target_node->transform.m[2][3];
    target_position.w = 1.0f;
    vu0_subtract_xyz(&new_direction, &start, &target_position);

    switch (mode)
    {
    case SHOT_FLIES_AWAY_LEVEL:
        new_direction.y = 0.0f;
        break;
    case SHOT_FLIES_TOWARD_MIRRORED:
        new_direction.x = -new_direction.x;
        new_direction.z = -new_direction.z;
        break;
    case SHOT_FLIES_AT_TARGET:
        new_direction.x = -new_direction.x;
        new_direction.y = -new_direction.y;
        new_direction.z = -new_direction.z;
        break;
    case SHOT_FLIES_AWAY_UPWARD:
        if (new_direction.y > 0.0f)
        {
            new_direction.y = -new_direction.y;
        }

        break;
    case SHOT_FLIES_AWAY_RISING:
        new_direction.y = 0.0f;
        lib_normalize_vector3((float*)&new_direction);
        new_direction.y = -0.5f;
        break;
    case SHOT_FLIES_ANYWHERE:
        new_direction.x = 1.0f - 2.0f * resident_random_fraction();
        new_direction.y = 0.0f;
        new_direction.z = 1.0f - 2.0f * resident_random_fraction();
        lib_normalize_vector3((float*)&new_direction);
        new_direction.y = -1.25f;
        break;
    }

    lib_normalize_vector3((float*)&new_direction);
    direction = new_direction;
}
