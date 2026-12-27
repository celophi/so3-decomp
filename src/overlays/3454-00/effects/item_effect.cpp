#include "overlays/3454-00/effects/item_effect.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_models.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_records.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_effect_body.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_tail_line.h"
#include "overlays/3454-00/characters/character_damage.h"
#include "overlays/3454-00/characters/character_element.h"
#include "overlays/3454-00/characters/character_element3.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/base_polygon_object.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/effect_owner.h"
#include "overlays/3454-00/effects/multi_wave_object.h"
#include "overlays/3454-00/effects/status_effect.h"
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3454-00/skills/might_discharge_object.h"
#include "overlays/3454-00/system/battle_setup.h"
#include "overlays/3454-00/system/character_classes_create.h"
#include "overlays/3454-00/battle_tail_line_grid.h"

class BattleActor;
struct BattleIndexedData;
class LibTransform;

struct BattleIndexedDataBlock;

struct Battle3BFB60Object10;
struct Battle3BFB60Object8;
struct Battle3C0670Object2;
class Battle3C0ED0Object;
class LibLight;

struct Battle3C1200Object5;
struct Battle3C1B60Object2;
class LibParticleCell;

struct Battle3C3010Object2;
class Battle3C37C0Object;
struct Battle3C3A10Object3;
struct Battle3C3FC0Object15;
class Battle3C45D0Object2;
struct Battle3C4E70Object2;
struct Battle3C5190Object3;
struct Battle3C5190Object4;
struct Battle3C58C0Object2;
struct Battle3C5BB0Object;
struct Battle3C5F40Object2;
struct Battle3C5F40Object4;
struct Battle3C5F40Object6;

extern u8 D_15EDC0[];
extern u8 D_15EDE0[];
extern u8 D_16FE80[];
extern u8 D_16FEA0[];
extern u8 D_16FEE0[];
extern u8 D_16FF00[];
extern u8 D_16FF40[];
extern u8 D_16FF60[];
extern u8 D_16FFA0[];
extern u8 D_16FFC0[];
extern FieldVec4A D_3E4200[];
extern FieldVec4A D_3E4210[];
extern FieldVec4A D_3E4220[];
extern FieldVec4A D_3E4230[];
extern FieldVec4A D_3E4240[];
extern FieldVec4A D_3E4250[];
extern const char g_star_text[];

void func_0043AF80(void* object0, void* object1, float value2);

struct Battle3BFB60Object8
{
    s32 unk00[1];
};

struct Battle3BFB60Object10
{
    LibParticleEmitter* unk00;
    LibParticleEmitter* unk04;
    LibParticleEmitter* unk08;
};

struct Battle3BFB60Object17
{
    FieldVec4A unk0;
};

/**
 * @brief Update one of the three shots that explode.
 *
 * A shot drifts to a random point, picks a random enemy, homes in on it and explodes. The explosion hits every
 * enemy around it.
 *
 * @param shot The shot.
 * @param index Index of the shot.
 */
void BattleAddedBlastShots::update_added_blast_shot(BattleBlastShot* shot, u32 index)
{
    FieldVec4A drift_position;
    FieldVec4A drift_direction;
    void* targets[11];
    FieldVec4A shot_position;
    FieldVec4A shot_direction;
    FieldVec4A target_position;
    FieldVec4A blast_center;
    Battle3BFB60Object17 hit_position;
    FieldVec4A fading_color;
    FieldVec4A trail_color;
    FieldVec4A blast_color;

    u8 trail_mode;

    LibParticleEmitter* fading_emitter;
    bool emits_smoke = 0;

    switch (shot->state)
    {
    case 0:
        trail_mode = 1;
        drift_position = shot->cell->position;
        drift_direction = shot->direction;
        turn_direction_toward(&drift_position, shot, &drift_direction, 0.08726646f * g_frame_ticks, 0);
        shot->direction = drift_direction;
        const void* operand775_1 = &drift_position;
        vu0_move_along_xyz(&drift_position, operand775_1, &drift_direction, 20.0f * g_frame_ticks);
        shot->cell->position.set(drift_position);
        LibLight* drift_light = shot->light;

        if (drift_light != 0)
        {
            drift_light->set_translation_vector((const LibVector4*)&drift_position);
        }

        float wait_time = shot->timer + g_frame_ticks;
        shot->timer = wait_time;

        if (!(wait_time < shot->drift_time))
        {
            s32 target_count = 0;
            u8 enemy_side = battle_get_side((BattleActor*)this->target, (BattleActor*)attacker);
            BattleCharacterManager* actor_list = (BattleCharacterManager*)g_battle->app->characters;
            s32 candidate_index = 0;

            while (candidate_index < 0xB)
            {
                void* candidate = (void*)(int)actor_list->actors[candidate_index];

                if (candidate != 0)
                {
                    if (enemy_side == (battle_get_side((BattleActor*)candidate, (BattleActor*)attacker) & 0xFF) &&
                        !((BattleActor*)candidate)->is_down() && !is_out_of_battle((const BattleObjectB84*)candidate))
                    {
                        targets[target_count] = candidate;
                        target_count++;
                    }
                }

                candidate_index++;
            }

            if (target_count > 0)
            {
                shot->timer = 0.0f;
                shot->state++;
                shot->target = (BattleActor*)targets[(s32)resident_random_below(target_count)];
            }
            else
            {
                shot->cell = 0;
                shot->is_active = 0;
                LibLight* unused_light = shot->light;

                if (unused_light != 0)
                {
                    unused_light->destroy();
                    shot->light = 0;
                }
            }
        }

        break;
    case 1:
        trail_mode = 1;
        BattleState* battle = g_battle;
        shot_position = shot->cell->position;
        shot_direction = shot->direction;
        u8 has_hit = 0;

        if (battle->status->phase <= 4)
        {
            has_hit = find_shot_hit(&shot_position, battle_get_side((BattleActor*)this->target, (BattleActor*)attacker) & 0xFF, 100.0f);
        }

        if (!has_hit)
        {
            BattleActor* target = shot->target;

            if (!((BattleActor*)target)->is_down() && !is_out_of_battle((const BattleObjectB84*)target))
            {
                LibTransform* target_node = target->body_joint;

                if (target_node->matrix_ready == 0)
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

            const FieldVec4A* position = &shot_position;
            const FieldVec4A* direction = &shot_direction;
            vu0_move_along_xyz(&shot_position, position, direction, 35.0f * g_frame_ticks);

            BattleState* root = g_battle;
            float ceiling = root->ground_max_y;
            float ground = root->ground_y;

            if (!(shot_position.y < ground - 20.0f))
            {
                float lowest_height = get_ground_height(&shot_position) - 20.0f;

                if (!(shot_position.y < lowest_height))
                {
                    shot_position.y = lowest_height;
                    has_hit = 1;
                }
            }

            shot->cell->position.set(shot_position);
            LibLight* homing_light = shot->light;

            if (homing_light != 0)
            {
                homing_light->set_translation_vector((const LibVector4*)&shot_position);
            }

            float homing_time = shot->timer + g_frame_ticks;
            shot->timer = homing_time;

            if (!(homing_time < 60.0f))
            {
                has_hit = 1;
            }
        }

        if (has_hit)
        {
            shot->timer = 0.0f;
            trail_mode = 2;
            shot->state++;
            LibLight* blast_light = shot->light;
            emits_smoke = 1;

            if (blast_light != 0)
            {
                blast_light->color.w = 1.0f;
            }

            s32 sound_index = find_free_sound((Battle3BFB60Object8*)sounds, sound_count);

            if (sound_index >= 0)
            {
                s32 owner = (s32)sound_emitter;
                s32 sound = resident_sound_play_at(g_sound, 0x1E2, (LibTransform*)owner, 0, 0, 0x7F, 0x1F40);

                if ((Battle3BFB60Object8*)sounds != 0)
                {
                    ((Battle3BFB60Object8*)sounds)->unk00[sound_index] = sound;
                }
            }
        }

        break;
    case 2:
        trail_mode = 2;
        emits_smoke = 1;
        blast_center = shot->cell->position;
        float* timer = hit_timers;
        u8 blast_side = battle_get_side((BattleActor*)this->target, (BattleActor*)attacker);
        s32 actor_index = 0;
        BattleCharacterManager* blast_actor_list = (BattleCharacterManager*)g_battle->app->characters;

        while (actor_index < 0xB)
        {
            void* blast_actor = (void*)(int)blast_actor_list->actors[actor_index];

            if (blast_actor != 0 && blast_side == (battle_get_side((BattleActor*)blast_actor, (BattleActor*)attacker) & 0xFF) && *timer <= 0.0f &&
                !((BattleActor*)blast_actor)->is_down() && !is_out_of_battle((const BattleObjectB84*)blast_actor) &&
                battle_point_near_actor((FieldVec4A*)&blast_center, (BattleActor*)blast_actor, 200.0f) != 0)
            {
                get_near_side_of_actor(this, (Battle3C5BB0Object*)blast_actor, &hit_position, &blast_center);

                s32 hp_damage;
                s32 mp_damage;

                if (this->hp_damage > 0)
                {
                    hp_damage = this->hp_damage + (s32)resident_random_below(this->hp_damage >> 4);
                }
                else
                {
                    hp_damage = 0;
                }

                if (this->mp_damage > 0)
                {
                    mp_damage = this->mp_damage + (s32)resident_random_below(this->mp_damage >> 4);
                }
                else
                {
                    mp_damage = 0;
                }

                apply_effect_hit((BattleActor*)attacker, (BattleActor*)blast_actor, hp_damage, mp_damage, &blast_center, &hit_position, 2, unk23c);
                *timer = hit_interval;
            }

            timer++;
            actor_index++;
        }

        float blast_time = shot->timer + g_frame_ticks;
        shot->timer = blast_time;

        if (!(blast_time < 8.0f))
        {
            shot->timer = 0.0f;
            shot->state++;
        }

        break;
    default:
        LibLight* fading_light = shot->light;
        trail_mode = 0;
        bool is_light_gone = 0;

        if (fading_light != 0)
        {
            float light_strength = fading_light->color.w - 0.05f * g_frame_ticks;

            if (!(light_strength <= 0.0f))
            {
                fading_light->color.w = light_strength;
            }
            else
            {
                fading_light->color.w = 0.0f;
                fading_light->destroy();
                shot->light = 0;
                is_light_gone = 1;
            }
        }
        else
        {
            is_light_gone = 1;
        }

        LibParticleCell* fading_cell = shot->cell;
        bool is_cell_gone = 0;

        if (fading_cell != 0)
        {
            fading_color = fading_cell->color;
            float opacity = fading_color.w;
            opacity -= 6.4f * g_frame_ticks;

            if (opacity <= 0.0f)
            {
                Battle3BFB60Object10* emitters = (Battle3BFB60Object10*)this->emitters;
                opacity = 0.0f;
                is_cell_gone = 1;

                if (emitters == 0)
                {
                    fading_emitter = 0;
                }
                else
                {
                    fading_emitter = emitters->unk00;
                }

                if (fading_emitter != 0)
                {
                    LibImageModel* particles = fading_emitter->source;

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

    if (shot->cell != 0)
    {
        if ((trail_mode & 0xFF) != 0)
        {
            Battle3BFB60Object10* trail_emitters = (Battle3BFB60Object10*)this->emitters;
            LibParticleEmitter* trail_emitter;

            if (trail_emitters == 0)
            {
                trail_emitter = 0;
            }
            else
            {
                trail_emitter = trail_emitters->unk04;
            }

            if (trail_emitter != 0)
            {
                if ((trail_mode) == 1)
                {
                    trail_color = D_3E4240[0];
                    func_0043AF60(trail_emitter, &trail_color, 0.0f);
                    FieldVec4B* position = &shot->cell->position;
                    trail_emitter->emit_entries(1, (const LibVector4*)position, 0, 0, 0, 0, 0, 0, 0, 0, 0);
                }
                else
                {
                    s32 blast_particle_count = 5.0f * g_frame_ticks;
                    blast_color = D_3E4250[0];
                    func_0043AF80(trail_emitter, &blast_color, 0.0f);
                    FieldVec4B* position = &shot->cell->position;
                    trail_emitter->emit_entries(blast_particle_count, (const LibVector4*)position, 0, 0, 0, 0, 0, 0, 0, 0, 0);
                }
            }
        }

        if (emits_smoke)
        {
            Battle3BFB60Object10* smoke_emitters = (Battle3BFB60Object10*)this->emitters;
            LibParticleEmitter* smoke_emitter;

            if (smoke_emitters == 0)
            {
                smoke_emitter = 0;
            }
            else
            {
                smoke_emitter = smoke_emitters->unk08;
            }

            if (smoke_emitter != 0)
            {
                FieldVec4B* position = &shot->cell->position;
                smoke_emitter->emit_entries((s32)(7.5f * g_frame_ticks), (const LibVector4*)position, 0, 0, 0, 0, 0, 0, 0, 0, 0);
            }
        }
    }
}

struct Battle3C0550ObjectBase
{
    u8 unk00[0x18];
};

class Battle3C0550Object : public Battle3C0550ObjectBase
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();
};

/** @brief Update the shots, and end the effect once all of them and their particles are gone. */
void BattleAddedBlastShots::update()
{
    if (!has_missing_bits(g_battle->status->pause_flags, effect_pause_mask))
    {
        BattleModelEffect::update();

        if (is_finished != 0)
        {
            ((Battle3C0550Object*)&pool)->func_slot0C();
            return;
        }

        bool all_finished = 1;
        s32 index = 0;
        BattleAddedBlastShots* shot_owner = this;

        do
        {
            BattleBlastShot* shot = shot_owner->shots;

            if (shot_owner->shots[0].is_active != 0)
            {
                if (g_battle->status->phase >= 6 && shot->state < 3)
                {
                    shot->state = 100;
                }

                all_finished = 0;
                update_added_blast_shot(shot, index);
            }

            index++;
            shot_owner = (BattleAddedBlastShots*)((u8*)shot_owner + 0x40);
        } while (index < 3);

        if (all_finished && !((BattleEffectOwner*)(&pool))->has_live_particles())
        {
            ((Battle3C0550Object*)&pool)->func_slot0C();
        }
    }
}

struct Battle3C0670Object2
{
    LibParticleEmitter* unk00;
};

/**
 * @brief Start three shots that fly off in a ring from the place of the hit.
 * @param self Shot effect.
 * @param params Target, owner, start position and damage.
 * @return One if the effect was started.
 */
s32 start_added_blast_shots(BattleAddedRollingShot* self, BattleAddedAttackSettings* params)
{
    BattleIndexedData resources;
    FieldVec4A origin;
    FieldVec4A unused_direction;
    LibVector4 sine_cosine;
    FieldVec4A direction;
    FieldVec4A shot_position;
    FieldVec4A drift_goal;
    self->target = (void*)params->target;
    self->attacker = (void*)params->attacker;
    self->hp_damage = params->hp_damage;
    self->mp_damage = params->mp_damage;
    set_indexed_data(&resources, (BattleIndexedDataBlock*)g_battle->status->common_file);

    if (load_model_effect((Battle3B3C00Object2*)self, (void*)battle_get_indexed_entry(&resources, 0x3A), 0, 0) == 0)
    {
        return 0;
    }

    clear_vector((LibVector4*)&origin);
    origin.w = 1.0f;
    self->position = origin;
    self->sound_emitter->set_translation_vector((const LibVector4*)&origin);
    s32 slot = g_battle->app->effects->add(self, 1, 2);

    if (slot >= 0)
    {
        self->pool = 2;
        self->slot = slot;
    }
    else
    {
        return 0;
    }

    clear_vector((LibVector4*)&unused_direction);
    LibParticleEmitter* emitter;
    float step = 2.0943952f;
    float angle = 0.0f;

    if ((Battle3C0670Object2*)self->emitters == 0)
    {
        emitter = 0;
    }
    else
    {
        emitter = ((Battle3C0670Object2*)self->emitters)->unk00;
    }

    if (emitter != 0)
    {
        LibImageModel* particles = emitter->source;

        if (particles != 0)
        {
            LibGrid* grid = particles->reference;

            if (grid != 0 && grid->has_cells())
            {
                BattleBlastShot* shot = ((BattleAddedBlastShots*)self)->shots;

                {
                    for (s32 shot_index = 0; shot_index < 3; shot_index++)
                    {
                        lib_compute_sine_cosine_pair_degree9(angle, (LibVector4*)&sine_cosine);
                        clear_vector((LibVector4*)&direction);
                        direction.y = -0.4f;
                        direction.x = sine_cosine.z;
                        direction.z = sine_cosine.w;
                        lib_normalize_vector3((float*)&direction);
                        shot->direction = direction;
                        vu0_begin_move_along_xyz(params->position, &direction, 20.0f);
                        angle += step;
                        vu0_end_move_along_xyz(&shot_position);
                        drift_goal = shot_position;
                        drift_goal.x += 500.0f - 1000.0f * battle_random_fraction();
                        drift_goal.y -= 250.0f + 300.0f * battle_random_fraction();
                        drift_goal.z += 500.0f - 1000.0f * battle_random_fraction();
                        shot->drift_target = drift_goal;
                        emitter->emit_entries(1, (const LibVector4*)&shot_position, 0, 0, 0, 0, 0, 0, 0, 0, 0);
                        shot->cell = grid->get_cell(shot_index);
                        shot->is_active = 1;
                        shot->drift_time = 20.0f + 10.0f * shot_index;
                        shot->timer = 0;
                        shot->state = 0;
                        LibLight* light = new (0) LibLight;

                        if (light != 0)
                        {
                            light->set_translation_vector((const LibVector4*)&shot_position);
                            light->kind = 5;
                            light->set_falloff(2);
                            light->color.x = 0.55f;
                            light->color.y = 1.0f;
                            light->color.z = 0.98f;
                            light->color.w = 0.75f;
                            light->set_range(140.0f);
                            light->mask = 3;
                            light->unk289 = 1;
                            light->unk288 = 1;
                            light->unk28e = 1;
                            light->has_cutoff = 1;
                            light->set_cutoff_distance(350.0f);
                            g_light_list->append_node(light, -1);
                        }

                        shot->light = light;
                        shot++;
                    }

                    self->sounds = new (0) s32[4];

                    if (self->sounds != 0)
                    {
                        for (s32 i = 0; i < 4; i++)
                        {
                            self->sounds[i] = -1;
                        }

                        self->sound_count = 4;
                    }

                    s32 sound_index = find_free_sound(self->sounds, self->sound_count);

                    if (sound_index >= 0)
                    {
                        s32 sound = play_emitter_sound((LibTransform*)self->sound_emitter, 0x1E3, 0x7F, 0);

                        if (self->sounds != 0)
                        {
                            self->sounds[sound_index] = sound;
                        }
                    }
                }
            }
        }
    }

    self->hit_mode = 2;
    self->hit_interval = 10.0f;
    return 1;
}

struct Battle3C0ED0Object3
{
    Battle3C0ED0Object* unk00;
    u8 unk04[0x3C];
};

struct Battle3C0ED0Object2
{
    s32 unk00;
    u8 unk04[0xE4];
    s32 unke8;
    u8 unkec[0x174];
    Battle3C0ED0Object3 unk260[1];
};

class Battle3C0ED0Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();
};

// TODO: Find out why only one level of the base destructors is inlined here.
#pragma push
#pragma inline_depth(1)
/** @brief Free the lights of the shots. */
BattleAddedBlastShots::~BattleAddedBlastShots()
{
    for (s32 i = 0; i < 3; i++)
    {
        Battle3C0ED0Object* light = ((Battle3C0ED0Object2*)this)->unk260[i].unk00;

        if (light != 0)
        {
            light->func_slot10();
            ((Battle3C0ED0Object2*)this)->unk260[i].unk00 = 0;
        }
    }
}
#pragma pop

struct Battle3C0FB0Object
{
    s32 unk00;
    u8 unk04[0xCC];
    u8 unkd0[24];
    s32 unke8;
    u8 unkec[0x150];
    s32 unk23c;
    u8 unk240[0x20];
    s32 unk260;
    s32 unk264;
    u8 unk268[0xD];
    s8 unk275;
    u8 unk276[0x2A];
    s32 unk2a0;
    s32 unk2a4;
    u8 unk2a8[0xD];
    s8 unk2b5;
    u8 unk2b6[0x2A];
    s32 unk2e0;
    s32 unk2e4;
    u8 unk2e8[0xD];
    s8 unk2f5;
};

/**
 * @brief Start the effect with three unused shots.
 * @param self Shot effect.
 * @return The effect.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003C0FB0(Battle3C0FB0Object* self)
{
    construct_battle_model_object(self);
    func_003B60D0((Battle3B60D0Object2*)self->unkd0);
    self->unk00 = (s32)D_16F5E0;
    self->unke8 = (s32)D_16F600;
    self->unk00 = (s32)D_15EDC0;
    self->unke8 = (s32)D_15EDE0;
    self->unk23c = 0x22;
    self->unk00 = (s32)D_16FE80;
    self->unke8 = (s32)D_16FEA0;
    self->unk260 = 0;
    self->unk264 = 0;
    self->unk275 = 0;
    self->unk2a0 = 0;
    self->unk2a4 = 0;
    self->unk2b5 = 0;
    self->unk2e0 = 0;
    self->unk2e4 = 0;
    self->unk2f5 = 0;
    return self;
}

/**
 * @brief Hit every enemy inside an upright cylinder.
 *
 * An actor can be hit again only after a pause.
 *
 * @param center Center of the cylinder.
 * @param radius Radius.
 * @param height Height.
 * TODO: My guess is that the last two numbers of the test are the radius and the height.
 */
void BattleAddedScatterShots::hit_actors_in_cylinder(void* center, float radius, float height)
{
    Battle3BFB60Object17 hit_position;
    Battle3BE7E0Object3* hit_timer = (Battle3BE7E0Object3*)&hit_timers;
    s32 target_side = battle_get_side((BattleActor*)target, attacker) & 0xFF;
    BattleCharacterManager* actor_list = g_battle->app->characters;
    s32 index = 0;

    do
    {
        s32 hp_damage;
        void* actor = actor_list->actors[0];

        if (actor != 0 && target_side == (battle_get_side((BattleActor*)actor, attacker) & 0xFF) && hit_timer->unk00 <= 0.0f &&
            !((BattleActor*)actor)->is_down() && !is_out_of_battle((const BattleObjectB84*)actor) &&
            is_actor_in_cylinder((FieldVec4A*)center, (BattleActor*)actor, radius, height) != 0)
        {
            get_near_side_of_actor(this, (Battle3C5BB0Object*)actor, &hit_position, (FieldVec4A*)center);

            if (this->hp_damage > 0)
            {
                hp_damage = this->hp_damage + resident_random_below(this->hp_damage >> 4);
            }
            else
            {
                hp_damage = 0;
            }

            s32 mp_damage = this->mp_damage > 0 ? this->mp_damage + resident_random_below(this->mp_damage >> 4) : 0;
            apply_effect_hit((BattleActor*)attacker, (BattleActor*)actor, hp_damage, mp_damage, (FieldVec4A*)center, &hit_position, 8, unk23c);
            hit_timer->unk00 = hit_interval;
        }

        index++;
        hit_timer++;
        actor_list = (BattleCharacterManager*)((u8*)actor_list + 4);
    } while (index < 0xB);
}

struct Battle3C1200Object5
{
    LibParticleEmitter* unk00;
    LibParticleEmitter* unk04;
    LibParticleEmitter* unk08;
};

/**
 * @brief Stop the effect and the sounds of an object and free its sound list.
 * @param self The object.
 */
static inline void stop_effects(BattleAddedScatterShots* self)
{
    self->release_sequencer(0);

    if (self->sounds != 0)
    {
        for (s32 i = 0; i < self->sound_count; i++)
        {
            if (self->sounds[i] >= 0)
            {
                resident_sound_stop(g_sound, self->sounds[i], self->sound_fade_time);
                self->sounds[i] = -1;
            }
        }

        operator delete[](self->sounds);
        self->sounds = 0;
    }
}

/**
 * @brief Start a sound at the object if its list has room.
 * @param self The object.
 * @param sound Sound number.
 * @param delay Delay.
 */
static inline void start_sound(BattleAddedScatterShots* self, s32 sound, s32 delay)
{
    s32 index = find_free_sound(self->sounds, self->sound_count);

    if (index >= 0)
    {
        s32 handle = resident_sound_play_at(g_sound, sound, self->sound_emitter, 0, 0, 0x7F, delay);

        if (self->sounds != 0)
        {
            self->sounds[index] = handle;
        }
    }
}

/**
 * @brief Get the first part of an object.
 * @param self The object.
 * @return The part, or null.
 */
static inline LibParticleEmitter* get_target(BattleAddedScatterShots* self)
{
    return (Battle3C1200Object5*)self->emitters != 0 ? ((Battle3C1200Object5*)self->emitters)->unk00 : 0;
}

/**
 * @brief Get the second part of an object.
 * @param self The object.
 * @return The part, or null.
 */
static inline LibParticleEmitter* get_trail(BattleAddedScatterShots* self)
{
    return (Battle3C1200Object5*)self->emitters != 0 ? ((Battle3C1200Object5*)self->emitters)->unk04 : 0;
}

/**
 * @brief Get the third part of an object.
 * @param self The object.
 * @return The part, or null.
 */
static inline LibParticleEmitter* get_smoke(BattleAddedScatterShots* self)
{
    return (Battle3C1200Object5*)self->emitters != 0 ? ((Battle3C1200Object5*)self->emitters)->unk08 : 0;
}

/**
 * @brief Fade a model out and destroy it at the end.
 * @param self Object that owns the model.
 * @param index Number of the model; only 0 has one.
 * @return Whether it is gone.
 */
static inline bool fade_model(BattleAddedScatterShots* self, u32 index)
{
    bool finished = 1;

    if (index == 0)
    {
        LibLight* model = (LibLight*)self->light;

        if (model != 0)
        {
            float alpha = model->color.w - 0.025f * g_frame_ticks;

            if (!(alpha <= 0.0f))
            {
                model->color.w = alpha;
                finished = 0;
            }
            else
            {
                model->color.w = 0.0f;
                model->destroy();
                self->light = 0;
            }
        }
    }

    return finished;
}

/**
 * @brief Update one of the five shots that fall and burn.
 *
 * A shot flies in an arc, stays on the ground and hits the enemies around it for a second, then fades.
 *
 * @param shot The shot.
 * @param index Index of the shot.
 */
void BattleAddedScatterShots::update_added_scatter_shot(BattleScatterShot* shot, u32 index)
{
    bool is_cell_gone;
    FieldVec4A shot_position;
    FieldVec4A velocity;
    FieldVec4A light_position;
    FieldVec4A landing_color;
    FieldVec4A fire_position;
    FieldVec4A fading_color;
    FieldVec4A flight_emitter_size;
    FieldVec4A fire_emitter_size;

    if (g_battle->status->phase >= 6 && shot->state <= 2)
    {
        shot->state = 100;

        if (index == 0)
        {
            stop_effects(this);
        }
    }

    bool emits_trail = 1;
    bool emits_smoke = 0;

    switch (shot->state)
    {
    case 0:
        float flight_time = shot->timer + g_frame_ticks;
        shot->timer = flight_time;
        float fall = 0.016666668f * flight_time;
        shot_position = shot->position;

        if (!(flight_time < 15.0f))
        {
            hit_actors_in_cylinder(&shot_position, 40.0f, 40.0f);
        }

        velocity = shot->velocity;
        shot_position.x += velocity.x * g_frame_ticks;
        shot_position.y += velocity.y + 25.0f * fall;
        shot_position.z += velocity.z * g_frame_ticks;

        if (!(shot_position.y < g_battle->ground_y - 20.0f))
        {
            float lowest_height = get_ground_height(&shot_position) - 20.0f;

            if (!(shot_position.y < lowest_height))
            {
                shot_position.y = lowest_height;
                shot->timer = 0.0f;
                shot->trail_interval = 1.0f;
                shot->state++;
                shot->has_landed = 1;

                if (index == 0)
                {
                    start_sound(this, 0x1EE, 0x9C4);
                }
            }
        }

        shot->position = shot_position;
        shot->cell->position.set(shot_position);

        if (index == 0)
        {
            LibLight* light = (LibLight*)this->light;

            if (light != 0)
            {
                light_position = (*(FieldVec4A*)&light->translation);
                light_position.y -= 5.0f;
                light->set_translation_vector((const LibVector4*)(&light_position));
            }
        }

        emits_smoke = 1;
        break;
    case 1:
        LibParticleCell* landing_cell = shot->cell;

        if (landing_cell != 0)
        {
            landing_color = landing_cell->color;
            float landing_opacity = landing_color.w;
            landing_opacity -= 8.533334f * g_frame_ticks;

            if (landing_opacity <= 0.0f)
            {
                shot->state++;
                landing_opacity = 0.0f;
                LibParticleEmitter* landing_emitter = get_target(this);

                if (landing_emitter != 0)
                {
                    LibImageModel* landing_particles = landing_emitter->source;

                    if (landing_particles != 0)
                    {
                        LibGrid* landing_grid = landing_particles->reference;

                        if (landing_grid != 0)
                        {
                            clear_slot_used(landing_grid->get_live_cells(), index);
                        }
                    }

                    shot->cell = 0;
                }
            }

            landing_color.w = landing_opacity;
            landing_cell->color = landing_color;
        }
        else
        {
            shot->state = shot->state + 1;
        }
    case 2:
        fire_position = shot->position;
        hit_actors_in_cylinder(&fire_position, 160.0f, 40.0f);
        float burn_time = shot->timer + g_frame_ticks;
        shot->timer = burn_time;

        if (!(burn_time < 60.0f))
        {
            shot->timer = 0.0f;
            shot->state++;

            if (index == 0)
            {
                stop_effects(this);
            }
        }

        break;
    default:
        emits_trail = 0;
        bool is_light_gone = fade_model(this, index);
        LibParticleCell* fading_cell = shot->cell;
        is_cell_gone = 0;

        if (fading_cell != 0)
        {
            fading_color = fading_cell->color;
            float opacity = fading_color.w;
            opacity -= 4.266667f * g_frame_ticks;

            if (opacity <= 0.0f)
            {
                opacity = 0.0f;
                is_cell_gone = 1;
                LibParticleEmitter* fading_emitter = get_target(this);

                if (fading_emitter != 0)
                {
                    LibImageModel* fading_particles = fading_emitter->source;

                    if (fading_particles != 0)
                    {
                        LibGrid* fading_grid = fading_particles->reference;

                        if (fading_grid != 0)
                        {
                            clear_slot_used(fading_grid->get_live_cells(), index);
                        }
                    }

                    shot->cell = 0;
                }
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

    if (emits_trail)
    {
        LibParticleEmitter* trail_emitter = get_trail(this);

        if (trail_emitter != 0)
        {
            shot->trail_timer -= g_frame_ticks;

            if (shot->trail_timer <= 0.0f)
            {
                shot->trail_timer += shot->trail_interval;

                if (shot->has_landed == 0)
                {
                    flight_emitter_size = D_3E4220[0];
                    func_0043AF60(trail_emitter, &flight_emitter_size, 0.0f);
                }
                else
                {
                    fire_emitter_size = D_3E4230[0];
                    func_0043AEE0(trail_emitter, &fire_emitter_size, 0.0f);
                }

                trail_emitter->emit_entries(1, (const LibVector4*)shot, 0, 0, 0, 0, 0, 0, 0, 0, 0);
            }
        }
    }

    if (emits_smoke)
    {
        LibParticleEmitter* smoke_emitter = get_smoke(this);

        if (smoke_emitter != 0)
        {
            shot->smoke_timer -= g_frame_ticks;

            if (shot->smoke_timer <= 0.0f)
            {
                shot->smoke_timer += 5.0f;
                smoke_emitter->emit_entries(1, (const LibVector4*)shot, 0, 0, 0, 0, 0, 0, 0, 0, 0);
            }
        }
    }
}

struct FloatScaleStateView
{
    u8 pad00[0x28];
    float unk28;
    float unk2C;
    u8 pad30[0x30];
    float unk60;
    u8 pad64[0x0C];
    float unk70;
};

struct ConstantByteSetterOwnertext_003C1A40
{
    u8 unk00[0x528];
    u8 unk528;
};

struct Battle3C1A40ObjectBase
{
    u8 unk00[0x18];
};

class Battle3C1A40Object : public Battle3C1A40ObjectBase
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();
};

/** @brief Update the shots, and end the effect once all of them and their particles are gone. */
void BattleAddedScatterShots::update()
{
    if (!has_missing_bits(g_battle->status->pause_flags, effect_pause_mask))
    {
        BattleModelEffect::update();

        if (is_finished != 0)
        {
            ((Battle3C1A40Object*)&pool)->func_slot0C();
            return;
        }

        bool all_finished = 1;
        s32 index = 0;
        BattleAddedScatterShots* shot_owner = this;

        do
        {
            BattleScatterShot* shot = shot_owner->shots;

            if (shot_owner->shots[0].is_active != 0)
            {
                if (g_battle->status->phase >= 6 && shot->state <= 2)
                {
                    shot->state = 100;
                }

                all_finished = 0;
                update_added_scatter_shot(shot, index);
            }

            index++;
            shot_owner = (BattleAddedScatterShots*)((u8*)shot_owner + 0x40);
        } while (index < 5);

        if (all_finished && !((BattleEffectOwner*)(&pool))->has_live_particles())
        {
            ((Battle3C1A40Object*)&pool)->func_slot0C();
        }
    }
}

struct Battle3C1B60Object2
{
    LibParticleEmitter* unk00;
};

/**
 * @brief Start five shots that fly from the place of the hit in random arcs.
 * @param self Shot effect.
 * @param params Target, owner, start position and damage.
 * @return One if the effect was started.
 */
s32 start_added_scatter_shots(BattleAddedScatterShots* self, BattleAddedAttackSettings* params)
{
    BattleIndexedData resources;
    FieldVec4A origin;
    FieldVec4A start_position;
    FieldVec4A velocity;
    float set_falloff;
    self->target = (void*)params->target;
    self->attacker = (void*)params->attacker;
    self->hp_damage = params->hp_damage;
    self->mp_damage = params->mp_damage;
    set_indexed_data(&resources, (BattleIndexedDataBlock*)(g_battle->status->common_file));

    if (!(load_model_effect((Battle3B3C00Object2*)self, (void*)battle_get_indexed_entry(&resources, 0x39), 0, 0) & 0xFF))
    {
        return 0;
    }

    clear_vector((LibVector4*)&origin);
    origin.w = 1.0f;
    self->position = origin;
    self->sound_emitter->set_translation_vector((const LibVector4*)&origin);
    s32 slot = g_battle->app->effects->add(self, 1, 2);

    if (slot >= 0)
    {
        self->pool = 2;
        self->slot = slot;
    }
    else
    {
        return 0;
    }

    Battle3C1B60Object2* emitters = (Battle3C1B60Object2*)self->emitters;
    LibParticleEmitter* emitter = 0;

    if (emitters != 0)
    {
        emitter = emitters->unk00;
    }

    if (emitter != 0)
    {
        LibImageModel* particles = emitter->source;

        if (particles != 0)
        {
            LibGrid* grid = particles->reference;

            if (grid != 0 && grid->has_cells())
            {
                BattleScatterShot* shots = self->shots;
                s32 shot_index = 0;
                start_position = *params->position;

                do
                {
                    ((BattleAddedAttackShot*)self)->set_shot_direction(6, &start_position);
                    velocity = self->direction;
                    velocity.x *= 2.0f + 12.0f * resident_random_fraction();
                    velocity.y = -14.0f + 8.0f * resident_random_fraction();
                    velocity.z *= 2.0f + 12.0f * resident_random_fraction();
                    shots[shot_index].velocity = velocity;
                    emitter->emit_entries(1, (const LibVector4*)&start_position, 0, 0, 0, 0, 0, 0, 0, 0, 0);
                    shots[shot_index].position = start_position;
                    shots[shot_index].cell = grid->get_cell(shot_index);
                    shots[shot_index].timer = 0;
                    shots[shot_index].trail_timer = 0;
                    shots[shot_index].trail_interval = 3.0f;
                    shots[shot_index].smoke_timer = 0;
                    shots[shot_index].state = 0;
                    shots[shot_index].has_landed = 0;
                    shots[shot_index].is_active = 1;
                    shot_index++;
                } while (shot_index < 5);

                LibLight* light = (LibLight*)new (0) LibLight;

                if (light != 0)
                {
                    light->set_translation_vector((const LibVector4*)&start_position);
                    light->kind = 5;
                    light->set_falloff(2);

                    light->color.x = 0.65f;
                    light->color.y = 1.0f;
                    light->color.z = 0.3f;
                    light->color.w = 0.75f;
                    light->set_range(200.0f);

                    light->mask = 3;
                    light->unk289 = 1;
                    light->unk288 = 1;
                    light->unk28e = 1;
                    light->has_cutoff = 1;
                    light->set_cutoff_distance(500.0f);

                    g_light_list->append_node(light, -1);
                }

                self->light = (LibLight*)light;
                self->sounds = new (0) s32[2];

                if (self->sounds != 0)
                {
                    self->sounds[0] = -1;
                    self->sounds[1] = -1;
                    self->sound_count = 2;
                }

                s32 sound_index = find_free_sound(self->sounds, self->sound_count);

                if (sound_index >= 0)
                {
                    s32 sound = resident_sound_play_at(g_sound, 0x207, (LibTransform*)self->sound_emitter, 0, 0, 0x7F, 0x9C4);

                    if (self->sounds != 0)
                    {
                        self->sounds[sound_index] = sound;
                    }
                }
            }
        }
    }

    self->hit_mode = 2;
    self->hit_interval = 20.0f;
    return 1;
}

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
// TODO: Find out why only one level of the base destructors is inlined here.
#pragma push
#pragma inline_depth(1)
/** @brief Free the light of the shots. */
BattleAddedScatterShots::~BattleAddedScatterShots()
{
    LibLight* light = this->light;

    if (light != 0)
    {
        light->destroy();
        this->light = 0;
    }
}
#pragma pop

struct Battle3C2260Object
{
    s32 unk00;
    u8 unk04[0xCC];
    u8 unkd0[24];
    s32 unke8;
    u8 unkec[0x150];
    s32 unk23c;
    u8 unk240[0x20];
    s32 unk260;
    u8 unk264[0x12];
    s8 unk276;
    u8 unk277[0x29];
    s32 unk2a0;
    u8 unk2a4[0x12];
    s8 unk2b6;
    u8 unk2b7[0x29];
    s32 unk2e0;
    u8 unk2e4[0x12];
    s8 unk2f6;
    u8 unk2f7[0x29];
    s32 unk320;
    u8 unk324[0x12];
    s8 unk336;
    u8 unk337[0x29];
    s32 unk360;
    u8 unk364[0x12];
    s8 unk376;
    u8 unk377[0x9];
    s32 unk380;
};

/**
 * @brief Start the effect with five unused shots.
 * @param self Shot effect.
 * @return The effect.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003C2260(Battle3C2260Object* self)
{
    construct_battle_model_object(self);
    func_003B60D0((Battle3B60D0Object2*)self->unkd0);
    self->unk00 = (s32)D_16F5E0;
    self->unke8 = (s32)D_16F600;
    self->unk00 = (s32)D_15EDC0;
    self->unke8 = (s32)D_15EDE0;
    self->unk23c = 0x22;
    self->unk00 = (s32)D_16FEE0;
    self->unke8 = (s32)D_16FF00;
    self->unk260 = 0;
    self->unk276 = 0;
    self->unk2a0 = 0;
    self->unk2b6 = 0;
    self->unk2e0 = 0;
    self->unk2f6 = 0;
    self->unk320 = 0;
    self->unk336 = 0;
    self->unk360 = 0;
    self->unk376 = 0;
    self->unk380 = 0;
    return self;
}

/**
 * @brief Update one shot of a counter attack. It flies straight and hits the first enemy it meets.
 * @param shot The shot.
 * @param index Index of the shot.
 */
void BattleAddedRingShots::update_counter_ring_shot(BattleRingShot* shot, u32 index)
{
    FieldVec4A shot_position;
    FieldVec4A fading_color;
    s32 hp_damage;
    s32 mp_damage;
    LibParticleEmitter* emitter;
    LibParticleEmitter* fading_emitter;

    switch (shot->state)
    {
    case 0:
        s32 has_hit;
        LibParticleCell* cell = shot->cell;
        BattleState* battle = g_battle;
        shot_position = cell->position;
        has_hit = 0;

        if (battle->status->phase <= 4)
        {
            has_hit = find_shot_hit(&shot_position, battle_get_side((BattleActor*)target, attacker) & 0xFF, 35.0f) & 0xFF;
        }

        if (has_hit != 0)
        {
            s32 base_hp_damage = this->hp_damage;

            if (base_hp_damage > 0)
            {
                hp_damage = this->hp_damage + (s32)resident_random_below(base_hp_damage >> 4);
            }
            else
            {
                hp_damage = 0;
            }

            s32 base_mp_damage = this->mp_damage;

            if (base_mp_damage > 0)
            {
                mp_damage = this->mp_damage + (s32)resident_random_below(base_mp_damage >> 4);
            }
            else
            {
                mp_damage = 0;
            }

            apply_effect_hit((BattleActor*)attacker, hit_actor, hp_damage, mp_damage, &shot_position, unk220, 0, unk23c);
            resident_sound_play_at(g_sound, 0x18D, (LibTransform*)(s32)(hit_actor)->sound_emitter, 0, 0, 0x7F, 0);
            shot->timer = 0.0f;
            shot->state++;
            Battle3BFB60Object10* emitters = (Battle3BFB60Object10*)this->emitters;

            if (emitters == 0)
            {
                emitter = 0;
            }
            else
            {
                emitter = (LibParticleEmitter*)emitters->unk00;
            }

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

            BattleTailLineGrid* lines;
            s32 tail_index = shot->tail_index;

            if (tail_index >= 0)
            {
                BattleTailLineEmitter* tail_pool = g_battle->app->tail_lines;

                if (tail_pool != 0)
                {
                    lines = tail_pool->get_lines();
                    lines->cells[tail_index].fade_out();
                }

                shot->tail_index = -1;
            }
        }
        else
        {
            float flight_time = shot->timer + g_frame_ticks;
            shot->timer = flight_time;

            if (!(flight_time < 25.0f))
            {
                shot->timer = 0.0f;
                shot->state++;
            }
        }

        break;
    default:
        LibLight* light = shot->light;
        bool is_light_gone = 0;

        if (light != 0)
        {
            float light_strength = light->color.w - 0.05f * g_frame_ticks;

            if (!(light_strength <= 0.0f))
            {
                light->color.w = light_strength;
            }
            else
            {
                light->color.w = 0.0f;
                light->destroy();
                shot->light = 0;
                is_light_gone = 1;
            }
        }
        else
        {
            is_light_gone = 1;
        }

        LibParticleCell* fading_cell = shot->cell;
        bool is_cell_gone = 0;

        if (fading_cell != 0)
        {
            fading_color = fading_cell->color;
            float opacity = fading_color.w;
            opacity -= 8.533334f * g_frame_ticks;
            float new_opacity = opacity;

            if (new_opacity <= 0.0f)
            {
                Battle3BFB60Object10* fading_emitters = (Battle3BFB60Object10*)this->emitters;
                new_opacity = 0.0f;
                is_cell_gone = 1;

                if (fading_emitters == 0)
                {
                    fading_emitter = 0;
                }
                else
                {
                    fading_emitter = (LibParticleEmitter*)fading_emitters->unk00;
                }

                if (fading_emitter != 0)
                {
                    LibImageModel* fading_particles = fading_emitter->source;

                    if (fading_particles != 0)
                    {
                        LibGrid* fading_grid = fading_particles->reference;

                        if (fading_grid != 0)
                        {
                            clear_slot_used(fading_grid->get_live_cells(), index);
                        }
                    }

                    shot->cell = 0;
                }
            }

            fading_color.w = new_opacity;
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

    LibParticleCell* moving_cell = shot->cell;

    if (moving_cell != 0)
    {
        vu0_begin_move_along_xyz((FieldVec4A*)&moving_cell->position, shot, 24.0f * g_frame_ticks);
        vu0_end_move_along_xyz((FieldVec4A*)&shot->cell->position);
    }
}

/**
 * @brief Update one shot of the ring.
 *
 * It flies outward, waits, turns to the target with a tail line behind it and homes in until it hits something.
 *
 * @param shot The shot.
 * @param index Index of the shot.
 */
void BattleAddedRingShots::update_added_ring_shot(BattleRingShot* shot, u32 index)
{
    LibImageModel* particles;

    BattleTailLineEmitter* tail_pool;

    FieldVec4A shot_position;
    FieldVec4A fading_color;
    LibParticleEmitter* emitter;
    LibParticleEmitter* hit_emitter;
    LibParticleEmitter* fading_emitter;
    u8 state = shot->state;

    switch (state)
    {
    case 0:
        LibParticleCell* cell = shot->cell;
        float step = 12.0f * g_frame_ticks;
        vu0_begin_move_along_xyz((FieldVec4A*)&cell->position, shot, step);
        vu0_end_move_along_xyz((FieldVec4A*)&shot->cell->position);
        shot->timer += g_frame_ticks;

        if (!(shot->timer < 36.0f))
        {
            shot->timer = 0.0f;
            shot->unk1c = 8.0f + 6.0f * battle_random_fraction();
            shot->state++;
        }

        break;
    case 1:
        float wait_time = shot->timer + g_frame_ticks;
        shot->timer = wait_time;

        if (!(wait_time < shot->unk1c))
        {
            shot->timer = 0.0f;
            shot->state++;
            set_shot_direction(3, (FieldVec4A*)&shot->cell->position);
            shot->direction = direction;
            Battle3BFB60Object10* emitters = (Battle3BFB60Object10*)this->emitters;

            if (emitters == 0)
            {
                emitter = 0;
            }
            else
            {
                emitter = (LibParticleEmitter*)emitters->unk00;
            }

            if (emitter != 0 && (particles = emitter->source, particles != 0) && (tail_pool = g_battle->app->tail_lines, tail_pool != 0))
            {
                BattleCellTailSource* tail_source = new (0) BattleCellTailSource;

                if (tail_source != 0)
                {
                    tail_source->cell = (LibParticleCell*)shot->cell;
                    tail_source->model = (LibImageModel*)particles;
                    tail_source->start_color.x = 122.88f;
                    tail_source->start_color.y = 128.0f;
                    tail_source->start_color.z = 70.4f;
                    tail_source->start_color.w = 96.0f;
                    tail_source->end_color.x = 122.88f;
                    tail_source->end_color.y = 128.0f;
                    tail_source->end_color.z = 70.4f;
                    tail_source->end_color.w = 0.0f;
                    tail_source->start_width = 5.0f;
                    tail_source->end_width = 2.0f;
                    tail_source->point_count = 7;
                    shot->tail_index = tail_pool->get_model()->add_line(tail_source);
                    return;
                }
            }
        }

        break;
    case 2:
        BattleState* battle = g_battle;
        bool has_ended = 0;
        shot_position = (*(FieldVec4A*)&shot->cell->position);
        u8 has_hit = 0;

        if (battle->status->phase <= 4)
        {
            has_hit = find_shot_hit(&shot_position, battle_get_side((BattleActor*)target, attacker) & 0xFF, 20.0f);

            if (has_hit)
            {
                s32 hp_damage;

                if (this->hp_damage > 0)
                {
                    hp_damage = this->hp_damage + (s32)resident_random_below(this->hp_damage >> 4);
                }
                else
                {
                    hp_damage = 0;
                }

                s32 mp_damage;

                if (this->mp_damage > 0)
                {
                    mp_damage = this->mp_damage + (s32)resident_random_below(this->mp_damage >> 4);
                }
                else
                {
                    mp_damage = 0;
                }

                apply_effect_hit((BattleActor*)((s32)attacker), (BattleActor*)((s32)hit_actor), hp_damage, mp_damage, &shot_position, unk220, 0,
                                 unk23c);
                resident_sound_play_at(g_sound, 0x18D, (LibTransform*)(s32)(hit_actor)->sound_emitter, 0, 0, 0x7F, 0);
                has_ended = 1;
            }

            float homing_time = shot->timer + g_frame_ticks;
            shot->timer = homing_time;

            if (!(homing_time < 45.0f))
            {
                has_ended = 1;
            }
        }

        if (!has_ended)
        {
            ::turn_shot_toward_target(this, 0.05235988f, &shot_position, (FieldVec4A*)shot);
            shot->direction = direction;
            const void* operand4172_1 = &shot_position;
            vu0_move_along_xyz(&shot_position, operand4172_1, shot, 50.0f * g_frame_ticks);

            BattleState* ground_battle = g_battle;
            float ceiling = ground_battle->ground_max_y;
            float ground = ground_battle->ground_y;

            if (!(shot_position.y < ground - 20.0f))
            {
                float lowest_height = get_ground_height(&shot_position) - 20.0f;

                if (!(shot_position.y < lowest_height))
                {
                    has_ended = 1;
                    shot_position.y = lowest_height;
                    has_hit = has_ended;
                }
            }

            (*(FieldVec4A*)&shot->cell->position) = shot_position;
            LibLight* homing_light = shot->light;

            if (homing_light != 0)
            {
                homing_light->set_translation_vector((const LibVector4*)((s32)&shot_position));
            }
        }

        if (has_ended)
        {
            shot->timer = 0.0f;
            shot->state++;

            if (has_hit)
            {
                Battle3BFB60Object10* hit_emitters = (Battle3BFB60Object10*)this->emitters;

                if (hit_emitters == 0)
                {
                    hit_emitter = 0;
                }
                else
                {
                    hit_emitter = (LibParticleEmitter*)hit_emitters->unk00;
                }

                if (hit_emitter != 0)
                {
                    LibImageModel* hit_particles = hit_emitter->source;

                    if (hit_particles != 0)
                    {
                        LibGrid* hit_grid = hit_particles->reference;

                        if (hit_grid != 0)
                        {
                            clear_slot_used(hit_grid->get_live_cells(), index);
                        }
                    }

                    shot->cell = 0;
                }
            }

            BattleTailLineGrid* lines;
            s32 tail_index = shot->tail_index;

            if (tail_index >= 0)
            {
                BattleTailLineEmitter* hit_tail_pool = g_battle->app->tail_lines;

                if (hit_tail_pool != 0)
                {
                    lines = hit_tail_pool->get_lines();
                    lines->cells[tail_index].fade_out();
                }

                shot->tail_index = -1;
                return;
            }
        }

        break;
    default:
        LibLight* light = shot->light;
        bool is_light_gone = 0;

        if (light != 0)
        {
            float light_strength = light->color.w - 0.025f * g_frame_ticks;

            if (!(light_strength <= 0.0f))
            {
                light->color.w = light_strength;
            }
            else
            {
                light->color.w = 0.0f;
                light->destroy();
                shot->light = 0;
                is_light_gone = 1;
            }
        }
        else
        {
            is_light_gone = 1;
        }

        LibParticleCell* fading_cell = shot->cell;
        bool is_cell_gone = 0;

        if (fading_cell != 0)
        {
            fading_color = fading_cell->color;
            float opacity = fading_color.w;
            opacity -= 4.266667f * g_frame_ticks;

            if (opacity <= 0.0f)
            {
                Battle3BFB60Object10* fading_emitters = (Battle3BFB60Object10*)this->emitters;
                opacity = 0.0f;
                is_cell_gone = 1;

                if (fading_emitters == 0)
                {
                    fading_emitter = 0;
                }
                else
                {
                    fading_emitter = (LibParticleEmitter*)fading_emitters->unk00;
                }

                if (fading_emitter != 0)
                {
                    LibImageModel* fading_particles = fading_emitter->source;

                    if (fading_particles != 0)
                    {
                        LibGrid* fading_grid = fading_particles->reference;

                        if (fading_grid != 0)
                        {
                            clear_slot_used(fading_grid->get_live_cells(), index);
                        }
                    }

                    shot->cell = 0;
                }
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
}

struct Battle3C2E70ObjectBase
{
    u8 unk00[0x18];
};

class Battle3C2E70Object : public Battle3C2E70ObjectBase
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();
};

/** @brief Update the shots, and end the effect once all of them are gone. */
void BattleAddedRingShots::update()
{
    if (!has_missing_bits(g_battle->status->pause_flags, effect_pause_mask))
    {
        BattleModelEffect::update();

        if (is_finished != 0)
        {
            ((Battle3C2E70Object*)&pool)->func_slot0C();
            return;
        }

        bool all_finished = 1;
        s32 shot_count = this->shot_count;
        BattleRingShot* shots = this->shots;
        u16 is_counter = this->is_counter;
        is_counter &= 0xFF;

        for (s32 i = 0; i < shot_count; i++)
        {
            if (shots[i].is_active != 0)
            {
                all_finished = 0;

                if (g_battle->status->phase >= 6 && shots[i].state <= 2)
                {
                    shots[i].state = 100;
                    s32 tail_index = shots[i].tail_index;

                    if (tail_index >= 0)
                    {
                        BattleTailLineEmitter* tail_pool = g_battle->app->tail_lines;

                        if (tail_pool != 0)
                        {
                            ((BattleTailLineGrid*)tail_pool->grid)->cells[tail_index].fade_out();
                        }

                        shots[i].tail_index = -1;
                    }
                }

                if (is_counter == 0)
                {
                    update_added_ring_shot(&shots[i], i);
                }
                else
                {
                    update_counter_ring_shot(&shots[i], i);
                }
            }
        }

        if (all_finished)
        {
            ((Battle3C2E70Object*)&pool)->func_slot0C();
        }
    }
}

struct Battle3C3010Object2
{
    LibParticleEmitter* unk00;
};

/**
 * @brief Start shots that fly off in a full ring, from the place of the hit or from around the owner.
 * @param self Shot effect.
 * @param params Target, owner, start position and damage.
 * @param shot_count Number of shots, at most eight.
 * @param is_counter One for a counter attack, whose shots fly straight.
 * @return One if the effect was started.
 */
s32 start_added_ring_shots(BattleAddedRingShots* self, BattleAddedAttackSettings* params, s32 shot_count, u8 is_counter)
{
    BattleIndexedData resources;
    FieldVec4A origin;
    FieldVec4A unused_direction;
    LibVector4 sine_cosine;
    FieldVec4A direction;
    FieldVec4A shot_position;
    self->shot_count = shot_count;
    self->is_counter = is_counter;
    self->target = (void*)params->target;
    self->attacker = (void*)params->attacker;
    self->hp_damage = params->hp_damage;
    self->mp_damage = params->mp_damage;
    set_indexed_data(&resources, (BattleIndexedDataBlock*)g_battle->status->common_file);

    if (load_model_effect((Battle3B3C00Object2*)self, (void*)battle_get_indexed_entry(&resources, 0x38), 0, 0) == 0)
    {
        return 0;
    }

    clear_vector((LibVector4*)&origin);
    origin.w = 1.0f;
    self->position = origin;
    self->sound_emitter->set_translation_vector((const LibVector4*)&origin);
    s32 slot = g_battle->app->effects->add(self, 1, 2);

    if (slot >= 0)
    {
        self->pool = 2;
        self->slot = slot;
    }
    else
    {
        return 0;
    }

    clear_vector((LibVector4*)&unused_direction);
    LibParticleEmitter* emitter;
    float step = 6.2831855f / shot_count;
    float angle = 0.0f;

    if ((Battle3C3010Object2*)self->emitters == 0)
    {
        emitter = 0;
    }
    else
    {
        emitter = ((Battle3C3010Object2*)self->emitters)->unk00;
    }

    if (emitter != 0)
    {
        LibImageModel* particles = emitter->source;

        if (particles != 0)
        {
            LibGrid* grid = particles->reference;

            if (grid != 0 && grid->has_cells())
            {
                BattleRingShot* shot = self->shots;

                {
                    for (s32 shot_index = 0; shot_index < shot_count; shot_index++)
                    {
                        lib_compute_sine_cosine_pair_degree9(angle, (LibVector4*)&sine_cosine);
                        clear_vector((LibVector4*)&direction);
                        direction.x = sine_cosine.z;
                        direction.z = sine_cosine.w;
                        float distance;

                        if (is_counter == 0)
                        {
                            direction.y = -0.4f;
                            distance = 20.0f;
                        }
                        else
                        {
                            distance = 10.0f + ((BattleActor*)self->attacker)->radius;
                        }

                        lib_normalize_vector3((float*)&direction);
                        shot->direction = direction;
                        vu0_begin_move_along_xyz(params->position, &direction, distance);
                        angle += step;
                        vu0_end_move_along_xyz(&shot_position);
                        emitter->emit_entries(1, (const LibVector4*)&shot_position, 0, 0, 0, 0, 0, 0, 0, 0, 0);
                        shot->cell = grid->get_cell(shot_index);

                        if (shot->cell != 0)
                        {
                            shot->is_active = 1;
                            shot->timer = 0;
                            shot->state = 0;

                            if (is_counter == 1)
                            {
                                LibParticleEmitter* tail_emitter;

                                if ((Battle3C3010Object2*)self->emitters == 0)
                                {
                                    tail_emitter = 0;
                                }
                                else
                                {
                                    tail_emitter = ((Battle3C3010Object2*)self->emitters)->unk00;
                                }

                                if (tail_emitter != 0)
                                {
                                    LibImageModel* tail_particles = tail_emitter->source;

                                    if (tail_particles != 0)
                                    {
                                        BattleTailLineEmitter* tail_pool = g_battle->app->tail_lines;

                                        if (tail_pool != 0)
                                        {
                                            BattleCellTailSource* tail_source = new (0) BattleCellTailSource;

                                            if (tail_source != 0)
                                            {
                                                tail_source->cell = (LibParticleCell*)shot->cell;
                                                tail_source->model = (LibImageModel*)tail_particles;
                                                tail_source->start_color.x = 122.88f;
                                                tail_source->start_color.y = 128.0f;
                                                tail_source->start_color.z = 70.4f;
                                                tail_source->start_color.w = 96.0f;
                                                tail_source->end_color.x = 122.88f;
                                                tail_source->end_color.y = 128.0f;
                                                tail_source->end_color.z = 70.4f;
                                                tail_source->end_color.w = 0;
                                                tail_source->start_width = 5.0f;
                                                tail_source->end_width = 2.0f;
                                                tail_source->point_count = 7;
                                                shot->tail_index = tail_pool->get_model()->add_line(tail_source);
                                            }
                                        }
                                    }
                                }
                            }

                            LibLight* light = new (0) LibLight;

                            if (light != 0)
                            {
                                light->set_translation_vector((const LibVector4*)&shot_position);
                                light->kind = 5;
                                light->set_falloff(2);
                                light->color.x = 0.96f;
                                light->color.y = 1.0f;
                                light->color.z = 0.55f;
                                light->color.w = 0.75f;
                                light->set_range(140.0f);
                                light->mask = 3;
                                light->unk289 = 1;
                                light->unk288 = 1;
                                light->unk28e = 1;
                                light->has_cutoff = 1;
                                light->set_cutoff_distance(360.0f);
                                g_light_list->append_node(light, -1);
                            }

                            shot->light = light;
                        }

                        shot++;
                    }

                    self->sounds = new (0) s32[1];

                    if (self->sounds != 0)
                    {
                        for (s32 i = 0; i < 1; i++)
                        {
                            self->sounds[i] = -1;
                        }

                        self->sound_count = 1;
                    }

                    s32 sound_index = find_free_sound(self->sounds, self->sound_count);

                    if (sound_index >= 0)
                    {
                        s32 sound = play_emitter_sound((LibTransform*)self->sound_emitter, 0x20D, 0x7F, 0);

                        if (self->sounds != 0)
                        {
                            self->sounds[sound_index] = sound;
                        }
                    }
                }
            }
        }
    }

    return 1;
}

struct Battle3C37C0Object4
{
    Battle3C37C0Object* unk00;
    u8 unk04[0xC];
    s32 unk10;
    u8 unk14[0x1C];
};

struct Battle3C37C0Object3
{
    s32 unk00;
    u8 unk04[0xE4];
    s32 unke8;
    u8 unkec[0x164];
    Battle3C37C0Object4 unk250[7];
    u8 unk3a0[0x20];
    s32 unk3c0;
};

class Battle3C37C0Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();
};

// TODO: Find out why only one level of the base destructors is inlined here.
#pragma push
#pragma inline_depth(1)
/** @brief Free the lights of the shots and let their tail lines fade. */
BattleAddedRingShots::~BattleAddedRingShots()
{
    Battle3C37C0Object3* self = (Battle3C37C0Object3*)this;
    s32 shot_count = self->unk3c0;

    for (s32 i = 0; i < shot_count; i++)
    {
        Battle3C37C0Object* light = self->unk250[i].unk00;

        if (light != 0)
        {
            light->func_slot10();
            self->unk250[i].unk00 = 0;
        }

        s32 tail_index = self->unk250[i].unk10;

        if (tail_index >= 0)
        {
            BattleTailLineEmitter* tail_pool = g_battle->app->tail_lines;

            if (tail_pool != 0)
            {
                ((BattleTailLineGrid*)tail_pool->grid)->cells[tail_index].fade_out();
            }

            self->unk250[i].unk10 = -1;
        }
    }
}
#pragma pop

struct Battle3C3900Object
{
    s32 unk00;
    u8 unk04[0xCC];
    u8 unkd0[24];
    s32 unke8;
    u8 unkec[0x150];
    s32 unk23c;
    u8 unk240[0x10];
    s32 unk250;
    s32 unk254;
    u8 unk258[0x8];
    s32 unk260;
    u8 unk264[0x1];
    s8 unk265;
    u8 unk266[0x1A];
    s32 unk280;
    s32 unk284;
    u8 unk288[0x8];
    s32 unk290;
    u8 unk294[0x1];
    s8 unk295;
    u8 unk296[0x1A];
    s32 unk2b0;
    s32 unk2b4;
    u8 unk2b8[0x8];
    s32 unk2c0;
    u8 unk2c4[0x1];
    s8 unk2c5;
    u8 unk2c6[0x1A];
    s32 unk2e0;
    s32 unk2e4;
    u8 unk2e8[0x8];
    s32 unk2f0;
    u8 unk2f4[0x1];
    s8 unk2f5;
    u8 unk2f6[0x1A];
    s32 unk310;
    s32 unk314;
    u8 unk318[0x8];
    s32 unk320;
    u8 unk324[0x1];
    s8 unk325;
    u8 unk326[0x1A];
    s32 unk340;
    s32 unk344;
    u8 unk348[0x8];
    s32 unk350;
    u8 unk354[0x1];
    s8 unk355;
    u8 unk356[0x1A];
    s32 unk370;
    s32 unk374;
    u8 unk378[0x8];
    s32 unk380;
    u8 unk384[0x1];
    s8 unk385;
    u8 unk386[0x1A];
    s32 unk3a0;
    s32 unk3a4;
    u8 unk3a8[0x8];
    s32 unk3b0;
    u8 unk3b4[0x1];
    s8 unk3b5;
};

/**
 * @brief Start the effect with eight unused shots.
 * @param self Shot effect.
 * @return The effect.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003C3900(Battle3C3900Object* self)
{
    construct_battle_model_object(self);
    func_003B60D0((Battle3B60D0Object2*)self->unkd0);
    self->unk00 = (s32)D_16F5E0;
    self->unke8 = (s32)D_16F600;
    self->unk00 = (s32)D_15EDC0;
    self->unke8 = (s32)D_15EDE0;
    self->unk23c = 0x22;
    self->unk00 = (s32)D_16FF40;
    self->unke8 = (s32)D_16FF60;
    self->unk250 = 0;
    self->unk254 = 0;
    self->unk260 = -1;
    self->unk265 = 0;
    self->unk280 = 0;
    self->unk284 = 0;
    self->unk290 = -1;
    self->unk295 = 0;
    self->unk2b0 = 0;
    self->unk2b4 = 0;
    self->unk2c0 = -1;
    self->unk2c5 = 0;
    self->unk2e0 = 0;
    self->unk2e4 = 0;
    self->unk2f0 = -1;
    self->unk2f5 = 0;
    self->unk310 = 0;
    self->unk314 = 0;
    self->unk320 = -1;
    self->unk325 = 0;
    self->unk340 = 0;
    self->unk344 = 0;
    self->unk350 = -1;
    self->unk355 = 0;
    self->unk370 = 0;
    self->unk374 = 0;
    self->unk380 = -1;
    self->unk385 = 0;
    self->unk3a0 = 0;
    self->unk3a4 = 0;
    self->unk3b0 = -1;
    self->unk3b5 = 0;
    return self;
}

struct Battle3C3A10Object6
{
    u8 unk00[0xD0];
    u8 unkd0[20];
    u8 unke4;
    u8 unke5[0xB];
    FieldVec4A unkf0;
    u8 unk100[0x24];
    Battle3C3A10Object3* unk124;
    u8 unk128[0x4C];
    BattleActor* unk174;
    BattleActor* unk178;
    u8 unk17c[0x61];
    u8 unk1dd;
    u8 unk1de[0x42];
    u8 unk220[16];
    BattleActor* unk230;
    s32 unk234;
    s32 unk238;
    s32 unk23c;
    BattleHomingShot unk240[3];
    s32 unk300;
};
struct Battle3C3A10Object3
{
    LibParticleEmitter* unk00;
};

/**
 * @brief Update the homing shots, and end the effect once all of them and their particles are gone.
 *
 * A shot turns to the target faster and faster until it hits an actor or the ground.
 *
 */
void BattleAddedHomingShots::update()
{
    Battle3C3A10Object6* self = (Battle3C3A10Object6*)this;
    FieldVec4A shot_position;
    FieldVec4A flight_emitter_size;
    FieldVec4A hit_emitter_size;
    FieldVec4A new_position;
    LibParticleEmitter* emitter;

    if (!has_missing_bits(g_battle->status->pause_flags, self->unke4))
    {
        ((BattleModelEffect*)self)->BattleModelEffect::update();

        if (self->unk1dd != 0)
        {
            ((BattleEffectOwner*)self->unkd0)->release();
            return;
        }

        s32 can_hit = g_battle->status->phase < 5;
        u8 target_side = battle_get_side(self->unk174, self->unk178);
        Battle3C3A10Object3* emitters = self->unk124;

        if (emitters == 0)
        {
            emitter = 0;
        }
        else
        {
            emitter = emitters->unk00;
        }

        s32 shot_count = self->unk300;
        bool all_finished = 1;
        s32 index = 0;

        for (; index < shot_count; index++)
        {
            BattleHomingShot* shot = &self->unk240[index];

            if (shot->is_active != 0)
            {
                all_finished = 0;
                bool can_turn = 1;

                switch (shot->state)
                {
                case 0:
                    can_turn = 0;
                    float wait_time = shot->timer + g_frame_ticks;
                    shot->timer = wait_time;

                    if (!(wait_time < 16.0f))
                    {
                        shot->timer = 0.0f;
                        shot->state++;
                    }

                    break;
                case 1:
                    shot_position = shot->position;

                    if (can_hit != 0)
                    {
                        if (((BattleAddedAttackShot*)self)->find_shot_hit(&shot_position, target_side, (float)25.0f) != 0)
                        {
                            s32 hp_damage;
                            s32 mp_damage;

                            if (self->unk234 > 0)
                            {
                                hp_damage = self->unk234 + (s32)resident_random_below(self->unk234 >> 4);
                            }
                            else
                            {
                                hp_damage = 0;
                            }

                            if (self->unk238 > 0)
                            {
                                mp_damage = self->unk238 + (s32)resident_random_below(self->unk238 >> 4);
                            }
                            else
                            {
                                mp_damage = 0;
                            }

                            apply_effect_hit(self->unk178, (BattleActor*)self->unk230, hp_damage, mp_damage, &shot_position, self->unk220, 4, self->unk23c);
                            resident_sound_play_at(g_sound, 0x1BB, self->unk230->sound_emitter, 0, 0, 0x7F, 0);
                            shot->emission_kind = 1;
                            shot->is_flying = 0;
                            shot->timer = 0.0f;
                            shot->state++;
                        }

                        float flight_time = shot->timer + g_frame_ticks;
                        shot->timer = flight_time;

                        if (!(flight_time < 100.0f))
                        {
                            shot->emission_kind = 2;
                            shot->timer = 0.0f;
                            shot->state++;
                        }
                    }

                    break;
                default:
                    LibLight* fading_light = shot->light;

                    if (fading_light != 0)
                    {
                        float light_strength = fading_light->color.w - 0.033333335f * g_frame_ticks;

                        if (!(light_strength <= 0.0f))
                        {
                            fading_light->color.w = light_strength;
                        }
                        else
                        {
                            shot->emission_kind = 2;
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
                        shot->emission_kind = 2;
                        shot->is_flying = 0;
                        shot->is_active = 0;
                        shot->timer = 0.0f;
                    }

                    break;
                }

                if (emitter != 0)
                {
                    switch (shot->emission_kind)
                    {
                    case 0:
                        flight_emitter_size = D_3E4200[0];
                        func_0043AF60(emitter, &flight_emitter_size, 0.0f);
                        emitter->emit_entries(2, (const LibVector4*)shot, 0, 0, 0, 0, 0, 0, 0, 0, 0);
                        break;
                    case 1:
                        hit_emitter_size = D_3E4210[0];
                        func_0043AF80(emitter, &hit_emitter_size, 0.0f);
                        emitter->emit_entries(5, (const LibVector4*)shot, 0, 0, 0, 0, 0, 0, 0, 0, 0);
                        break;
                    }
                }

                if (shot->is_flying != 0)
                {
                    if (can_turn)
                    {
                        float turn_speed = shot->turn_speed + 0.008726646f * g_frame_ticks;
                        turn_speed = ee_min(turn_speed, shot->max_turn_speed);
                        turn_shot_toward_target((BattleAddedAttackShot*)self, turn_speed, (FieldVec4A*)shot, (FieldVec4A*)&shot->direction);
                        shot->direction = self->unkf0;
                        shot->turn_speed = turn_speed;
                    }

                    FieldVec4A* direction = &shot->direction;
                    vu0_move_along_xyz(&new_position, shot, direction, 30.0f * g_frame_ticks);
                    BattleState* battle = g_battle;
                    float ceiling = battle->ground_max_y;
                    float ground = battle->ground_y;

                    if (!(new_position.y < ground - 20.0f))
                    {
                        float lowest_height = get_ground_height(&new_position) - 20.0f;

                        if (!(new_position.y < lowest_height))
                        {
                            new_position.y = lowest_height;
                            shot->emission_kind = 1;
                            shot->is_flying = 0;
                            shot->timer = 0.0f;
                            shot->state = 100;
                        }
                    }

                    shot->position = new_position;
                    LibLight* light = shot->light;

                    if (light != 0)
                    {
                        light->set_translation_vector((const LibVector4*)((s32)&new_position));
                    }
                }
            }
        }

        if (all_finished && !((BattleEffectOwner*)self->unkd0)->has_live_particles())
        {
            ((BattleEffectOwner*)self->unkd0)->release();
        }
    }
}

struct Battle3C3FC0Object15
{
    u8 unk00[0x78];
    s32 unk78[1];
};

struct Battle3C3FC0Object10
{
    s32 unk00[12];
};

/**
 * @brief Start shots that go up from the place of the hit, each with a random target of the other side.
 * @param self Shot effect.
 * @param params Target, owner, start position and damage.
 * @param shot_count Number of shots, at most three.
 * @return One if the effect was started.
 */
s32 start_added_homing_shots(BattleAddedHomingShots* self, BattleAddedAttackSettings* params, s32 shot_count)
{
    s32 side;
    s32 actor_index;
    s32 candidate_count;
    Battle3C3FC0Object15* actor_list;
    LibLight* light;
    BattleHomingShot* shots;
    void* candidate;
    s32 shot_index;
    s32* next_candidate;
    BattleIndexedData resources;
    FieldVec4A origin;
    Battle3C3FC0Object10 candidates;
    self->shot_count = shot_count;
    self->target = (void*)params->target;
    self->attacker = (void*)params->attacker;
    self->hp_damage = params->hp_damage;
    self->mp_damage = params->mp_damage;
    set_indexed_data(&resources, (BattleIndexedDataBlock*)(g_battle->status->common_file));

    if (load_model_effect((Battle3B3C00Object2*)self, (void*)battle_get_indexed_entry(&resources, 0x36), 0, 0) == 0)
    {
        return 0;
    }

    clear_vector((LibVector4*)&origin);
    origin.w = 1.0f;
    self->position = origin;
    ((LibTransform*)self->sound_emitter)->set_translation_vector((const LibVector4*)&origin);
    candidate_count = 0;
    side = battle_get_side(params->attacker, (BattleActor*)self->attacker) & 0xFF;

    for (actor_index = 0, actor_list = (Battle3C3FC0Object15*)g_battle->app->characters, next_candidate = candidates.unk00; actor_index < 0xB; actor_index++)
    {
        candidate = (void*)actor_list->unk78[actor_index];

        if (candidate != 0 && side != (battle_get_side((BattleActor*)candidate, (BattleActor*)self->attacker) & 0xFF) && !((BattleActor*)candidate)->is_down() &&
            !is_out_of_battle((const BattleObjectB84*)candidate))
        {
            *next_candidate++ = (s32)candidate;
            candidate_count++;
        }
    }

    if (candidate_count <= 0)
    {
        return 0;
    }

    shots = self->shots;

    for (shot_index = 0; shot_index < shot_count; shot_index++)
    {
        s32 direction_mode = shot_index > 0 ? 6 : 5;
        ((BattleAddedAttackShot*)self)->set_shot_direction(direction_mode, params->position);
        shots[shot_index].direction = self->direction;
        shots[shot_index].position = *params->position;
        shots[shot_index].target = (BattleActor*)candidates.unk00[resident_next_random_word() % candidate_count];
        shots[shot_index].turn_speed = 0.05235988f * resident_random_fraction();
        shots[shot_index].max_turn_speed = 0.1308997f + 0.06981317f * resident_random_fraction();
        shots[shot_index].timer = 0;
        shots[shot_index].state = 0;
        shots[shot_index].is_flying = 1;
        shots[shot_index].is_active = 1;
        shots[shot_index].emission_kind = 0;
        light = (LibLight*)new (0) LibLight;

        if (light != 0)
        {
            light->set_translation_vector((const LibVector4*)&self->position);
            light->kind = 5;
            light->set_falloff(2);

            light->color.x = 1.0f;
            light->color.y = 0.5f;
            light->color.z = 0.0f;
            light->color.w = 1.0f;
            light->set_range(250.0f);

            light->mask = 3;
            light->unk289 = 1;
            light->unk288 = 1;
            light->unk28e = 1;
            light->has_cutoff = 1;
            light->set_cutoff_distance(600.0f);

            g_light_list->append_node(light, -1);
        }

        shots[shot_index].light = light;
    }

    self->sounds = new (0) s32[2];

    if (self->sounds != 0)
    {
        self->sounds[0] = -1;
        self->sounds[1] = -1;
        self->sound_count = 2;
    }

    s32 sound_index = find_free_sound(self->sounds, self->sound_count);

    if (sound_index >= 0)
    {
        s32 sound = resident_sound_play_at(g_sound, 0x1D9, (LibTransform*)(LibTransform*)self->sound_emitter, 0, 0, 0x7F, 0);

        if (self->sounds != 0)
        {
            self->sounds[sound_index] = sound;
        }
    }

    s32 slot = g_battle->app->effects->add(self, 1, 2);

    if (slot >= 0)
    {
        self->pool = 2;
        self->slot = slot;
    }
    else
    {
        return 0;
    }

    return 1;
}

struct Battle3C45D0Entry
{
    u8 unk00[0x24];
    Battle3C45D0Object2* unk24;
    u8 unk28[0x18];
};

struct Battle3C45D0Object
{
    u8 unk00[0x240];
    Battle3C45D0Entry unk240[3];
    s32 unk300;
};

class Battle3C45D0Object2
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();
};

// TODO: Find out why only one level of the base destructors is inlined here.
#pragma push
#pragma inline_depth(1)
/** @brief Free the lights of the shots. */
BattleAddedHomingShots::~BattleAddedHomingShots()
{
    Battle3C45D0Object* self = (Battle3C45D0Object*)this;

    s32 shot_count = self->unk300;

    for (s32 i = 0; i < shot_count; i++)
    {
        Battle3C45D0Object2* light = self->unk240[i].unk24;

        if (light != 0)
        {
            light->func_slot10();
            self->unk240[i].unk24 = 0;
        }
    }
}
#pragma pop

struct Battle3C46C0Object
{
    s32 unk00;
    u8 unk04[0xCC];
    u8 unkd0[24];
    s32 unke8;
    u8 unkec[0x150];
    s32 unk23c;
    u8 unk240[0x24];
    s32 unk264;
    u8 unk268[0xE];
    s8 unk276;
    u8 unk277[0x2D];
    s32 unk2a4;
    u8 unk2a8[0xE];
    s8 unk2b6;
    u8 unk2b7[0x2D];
    s32 unk2e4;
    u8 unk2e8[0xE];
    s8 unk2f6;
    u8 unk2f7[0x9];
    s32 unk300;
};

/**
 * @brief Start the effect without shots.
 * @param self Shot effect.
 * @return The effect.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003C46C0(Battle3C46C0Object* self)
{
    construct_battle_model_object(self);
    func_003B60D0((Battle3B60D0Object2*)self->unkd0);
    self->unk00 = (s32)D_16F5E0;
    self->unke8 = (s32)D_16F600;
    self->unk00 = (s32)D_15EDC0;
    self->unke8 = (s32)D_15EDE0;
    self->unk23c = 0x22;
    self->unk00 = (s32)D_16FFA0;
    self->unke8 = (s32)D_16FFC0;
    self->unk264 = 0;
    self->unk276 = 0;
    self->unk2a4 = 0;
    self->unk2b6 = 0;
    self->unk2e4 = 0;
    self->unk2f6 = 0;
    self->unk300 = 0;
    return self;
}

/**
 * @brief Stops all models of the object and clears the slots of the first one's effect list, then goes on to the next state.
 * @param self The object.
 */
static inline void finish_shot(BattleAddedDivingShot* self)
{
    self->timer = 0.0f;
    s32 count;
    LibParticleEmitter** models = (LibParticleEmitter**)self->emitters;

    if (models != 0)
    {
        count = self->emitter_count;

        for (s32 i = 0; i < count; i++)
        {
            LibParticleEmitter* model = *models;

            if (model != 0)
            {
                model->emission_rate = 0.0f;
            }

            models++;
        }
    }

    LibParticleEmitter** list = (LibParticleEmitter**)self->emitters;
    LibParticleEmitter* first;

    if (list == 0)
    {
        first = 0;
    }
    else
    {
        first = *list;
    }

    if (first != 0)
    {
        LibImageModel* owner = first->source;

        if (owner != 0)
        {
            LibGridBitset* live_cells = owner->reference->get_live_cells();

            if (live_cells != 0)
            {
                live_cells->clear();
            }
        }
    }

    self->state++;
}

/** @brief Fly to a point above the target, then dive at the target until the shot hits something. */
void BattleAddedDivingShot::update()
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
            ((BattleEffectOwner*)&pool)->release();
            return;
        }

        switch (state)
        {
        case 0:
            flight_direction = this->direction;
            turn_direction_toward(&this->position, &dive_start, &flight_direction, 0.08726646f, 0);
            this->direction = flight_direction;
            const void* operand766_1 = &this->position;
            vu0_move_along_xyz(&new_position, operand766_1, &flight_direction, 16.0f * g_frame_ticks);
            bool has_arrived = 0;
            this->position = new_position;

            if (vector_distance(&new_position, &dive_start) <= 50.0f)
            {
                has_arrived = 1;
            }
            else
            {
                float climb_time = timer + g_frame_ticks;
                timer = climb_time;

                if (!(climb_time < 120.0f))
                {
                    has_arrived = 1;
                }
            }

            if (has_arrived)
            {
                ((BattleAddedAttackShot*)this)->set_shot_direction(3, 0);
                flight_direction = this->direction;
                timer = 0.0f;
                state++;
            }

            clear_vector((LibVector4*)&angles);
            lib_direction_angles_xz((LibVector4*)&angles, (const LibVector4*)&flight_direction, 0.0f);
            lib_quaternion_from_euler((FieldVec4B*)&rotation, (const float*)&angles);
            break;
        case 1:
            BattleState* battle_state = g_battle;
            dive_position = this->position;

            if (battle_state->status->phase <= 4)
            {
                if (((BattleAddedAttackShot*)this)->find_shot_hit(&dive_position, battle_get_side((BattleActor*)target, (BattleActor*)attacker) & 0xFF, 20.0f) != 0)
                {
                    s32 hp_damage;
                    s32 mp_damage;

                    if (this->hp_damage > 0)
                    {
                        hp_damage = this->hp_damage + (s32)resident_random_below(this->hp_damage >> 4);
                    }
                    else
                    {
                        hp_damage = 0;
                    }

                    if (this->mp_damage > 0)
                    {
                        mp_damage = this->mp_damage + (s32)resident_random_below(this->mp_damage >> 4);
                    }
                    else
                    {
                        mp_damage = 0;
                    }

                    apply_effect_hit((BattleActor*)attacker, hit_actor, hp_damage, mp_damage, &dive_position, unk220,
                                     8, unk23c);
                    resident_sound_play_at(g_sound, 0x18D, hit_actor->sound_emitter, 0, 0, 0x7F, 0);
                    finish_shot(this);
                }

                float dive_time = timer + g_frame_ticks;
                timer = dive_time;

                if (!(dive_time < 40.0f))
                {
                    finish_shot(this);
                }
            }

            turn_shot_toward_target((BattleAddedAttackShot*)this, 0.06981317f, 0, 0);
            const FieldVec4A* position = &dive_position;
            const FieldVec4A* direction = &this->direction;
            vu0_move_along_xyz(&dive_position, position, direction, 60.0f * g_frame_ticks);

            BattleState* battle = g_battle;
            float ceiling = battle->ground_max_y;
            float ground = battle->ground_y;

            if (!(dive_position.y < ground - 20.0f))
            {
                float lowest_height = get_ground_height(&dive_position) - 20.0f;

                if (!(dive_position.y < lowest_height))
                {
                    dive_position.y = lowest_height;
                    finish_shot(this);
                }
            }

            this->position = dive_position;
            break;
        default:
            if (!((BattleEffectOwner*)&pool)->has_live_particles())
            {
                if (!has_playing_sound(sounds, sound_count))
                {
                    ((BattleEffectOwner*)&pool)->release();
                }
            }

            break;
        }
    }
}

struct Battle3C4E70Object2
{
    s32 unk00[2];
};

// TODO: this one only matches with level 4 and inline depth 7; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
/**
 * @brief Start a shot that first rises to a random point above the target.
 * @param params Target, owner, start position and damage.
 * @return One if the effect was started.
 */
s32 BattleAddedDivingShot::start_added_diving_shot(BattleAddedAttackSettings* params)
{
    BattleIndexedData resources;
    target = params->target;
    attacker = params->attacker;
    position = *params->position;
    hp_damage = params->hp_damage;
    mp_damage = params->mp_damage;
    set_indexed_data(&resources, (BattleIndexedDataBlock*)(g_battle->status->common_file));

    if (load_model_effect((Battle3B3C00Object2*)this, (void*)battle_get_indexed_entry(&resources, 0x37), 0, 0) == 0)
    {
        return 0;
    }

    s32 slot = g_battle->app->effects->add(this, 1, 2);

    if (slot >= 0)
    {
        pool = 2;
        this->slot = slot;
    }
    else
    {
        return 0;
    }

    set_shot_direction(4, 0);
    dive_start = ((BattleActor*)target)->position;
    dive_start.x += 200.0f - battle_random_below(400.0f);
    dive_start.y -= ((BattleActor*)target)->height + 400.0f;
    dive_start.z += 200.0f - battle_random_below(400.0f);
    sounds = new (0) s32[2];

    if ((Battle3C4E70Object2*)sounds != 0)
    {
        ((Battle3C4E70Object2*)sounds)->unk00[0] = -1;
        ((Battle3C4E70Object2*)sounds)->unk00[1] = -1;
        sound_count = 2;
    }

    s32 sound_index = find_free_sound((Battle3C4E70Object2*)sounds, sound_count);

    if (sound_index >= 0)
    {
        s32 sound = resident_sound_play_at(g_sound, 0x20D, sound_emitter, 0, 0, 0x7F, 0);

        if ((Battle3C4E70Object2*)sounds != 0)
        {
            ((Battle3C4E70Object2*)sounds)->unk00[sound_index] = sound;
        }
    }

    return 1;
}
#pragma pop

struct Battle3C5190Object3
{
    u8 unk00[0x30];
    u8 unk30[58];
    s16 unk6a;
};

struct Battle3C5190Object4
{
    LibParticleEmitter* unk00;
};

/**
 * @brief Let the shot fall and bounce, then spin it along the ground to the target until it hits.
 *
 * It raises dust where it touches the ground.
 *
 */
void BattleAddedRollingShot::update()
{
    FieldVec4A fall_position;
    FieldVec4A fall_direction;
    FieldVec4A start_angles;
    FieldVec4A angles;
    FieldVec4A roll_position;

    if (!has_missing_bits(g_battle->status->pause_flags, effect_pause_mask))
    {
        BattleModelEffect::update();

        if (is_finished != 0)
        {
            ((BattleModelSettings*)&pool)->release();
            return;
        }

        switch (state)
        {
        case 0:
            float fall_time = timer + g_frame_ticks;
            timer = fall_time;
            BattleState* fall_battle = g_battle;
            fall_position = this->position;
            fall_direction = this->direction;
            float time = 0.016666668f * fall_time;
            fall_position.x += 8.5f * fall_direction.x * g_frame_ticks;
            fall_position.y += -10.0f + 45.0f * time;
            fall_position.z += 8.5f * fall_direction.z * g_frame_ticks;

            float ground2 = fall_battle->ground_y;

            if (!(fall_position.y < ground2 - 20.0f))
            {
                float fall_height = get_ground_height(&fall_position) - 20.0f;

                if (!(fall_position.y < fall_height))
                {
                    fall_position.y = fall_height;
                    timer = 0.0f;
                    state++;
                    func_003BCBE0((Battle3BCBE0Object2*)g_battle->app->dust_bursts, (Battle3BCBE0Object3*)&fall_position, 2, 20.0f);
                }
            }

            this->position = fall_position;
            break;
        case 1:
        case 2:
            if (state == 2)
            {
                Battle3C5190Object3* start_node = this->spin_node;
                void* start_rotation = start_node->unk30;

                if (start_node != 0)
                {
                    ((LibVector4*)&start_angles)->func_004CDA40((const LibVector4*)start_rotation);
                    start_angles.z += spin_speed * g_frame_ticks;

                    if (!(start_angles.y < 6.2831855f))
                    {
                        start_angles.y -= 6.2831855f;
                    }

                    lib_quaternion_from_euler((FieldVec4B*)start_rotation, (const float*)&start_angles);
                    func_003BCBE0((Battle3BCBE0Object2*)g_battle->app->dust_bursts, (Battle3BCBE0Object3*)&this->position, 2, 20.0f);
                }
            }

            float wait_time = timer + g_frame_ticks;
            timer = wait_time;

            if (!(wait_time < 8.0f))
            {
                timer = 0.0f;
                state++;
                set_shot_direction(2, 0);

                if (!(this->direction.x < 0.0f))
                {
                    spin_speed = 0.34906584f;
                }
                else
                {
                    spin_speed = -0.34906584f;
                }

                if (this->spin_node == 0)
                {
                    this->spin_node = ((Battle3C5190Object3*)lib_find_renderable_entry(model, g_star_text));
                    return;
                }
            }

            break;
        case 3:
        case 4:
            Battle3C5190Object3* spin_node = this->spin_node;
            void* rotation = spin_node->unk30;

            if (spin_node != 0)
            {
                ((LibVector4*)&angles)->func_004CDA40((const LibVector4*)rotation);
                angles.z += spin_speed * g_frame_ticks;

                if (!(angles.y < 6.2831855f))
                {
                    angles.y -= 6.2831855f;
                }

                lib_quaternion_from_euler((FieldVec4B*)rotation, (const float*)&angles);
            }

            turn_shot_toward_target((BattleAddedAttackShot*)this, 0.06981317f, 0, 0);
            const FieldVec4A* position = &this->position;
            const FieldVec4A* direction = &this->direction;
            vu0_move_along_xyz(&roll_position, position, direction, 24.0f * g_frame_ticks);

            BattleState* battle = g_battle;
            float ceiling = battle->ground_max_y;
            float ground = battle->ground_y;

            if (!(roll_position.y < ground - 20.0f))
            {
                float lowest_height = get_ground_height(&roll_position) - 20.0f;

                if (!(roll_position.y < lowest_height))
                {
                    roll_position.y = lowest_height;
                    float fall_speed = this->direction.y;

                    if (!(fall_speed <= 0.0f))
                    {
                        this->direction.y = -fall_speed;
                    }

                    func_003BCBE0((Battle3BCBE0Object2*)g_battle->app->dust_bursts, (Battle3BCBE0Object3*)&roll_position, 2, 20.0f);
                }
            }

            this->position = roll_position;

            if (g_battle->status->phase <= 4 && state == 3)
            {
                if (find_shot_hit(&roll_position, battle_get_side((BattleActor*)target, attacker) & 0xFF, 20.0f) != 0)
                {
                    s32 hp_damage;
                    s32 mp_damage;

                    if (this->hp_damage > 0)
                    {
                        hp_damage = this->hp_damage + (s32)resident_random_below(this->hp_damage >> 4);
                    }
                    else
                    {
                        hp_damage = 0;
                    }

                    if (this->mp_damage > 0)
                    {
                        mp_damage = this->mp_damage + (s32)resident_random_below(this->mp_damage >> 4);
                    }
                    else
                    {
                        mp_damage = 0;
                    }

                    apply_effect_hit((BattleActor*)((s32)attacker), (BattleActor*)((s32)hit_actor), hp_damage, mp_damage, &roll_position, unk220,
                                     0, unk23c);
                    resident_sound_play_at(g_sound, 0x18D, hit_actor->sound_emitter, 0, 0, 0x7F, 0);
                    Battle3C5190Object3* hit_node = this->spin_node;

                    if (hit_node != 0)
                    {
                        hit_node->unk6a = 1;
                    }

                    Battle3C5190Object4* emitters = (Battle3C5190Object4*)this->emitters;
                    LibParticleEmitter* emitter;

                    if (emitters == 0)
                    {
                        emitter = 0;
                    }
                    else
                    {
                        emitter = emitters->unk00;
                    }

                    if (emitter != 0)
                    {
                        emitter->emission_rate = 240.0f;
                    }

                    timer = 0.0f;
                    state = 100;
                }

                float roll_time = timer + g_frame_ticks;
                timer = roll_time;

                if (!(roll_time < 35.0f))
                {
                    is_fading = 1;
                    fade_rate = 0.035714287f;
                    state++;
                    return;
                }
            }

            break;
        case 100:
            float end_time = timer + g_frame_ticks;
            timer = end_time;

            if (!(end_time < 10.0f))
            {
                s32 emitter_count;
                Battle3C5190Object4* next_emitter = (Battle3C5190Object4*)this->emitters;

                if (next_emitter != 0)
                {
                    emitter_count = this->emitter_count;

                    for (s32 i = 0; i < emitter_count; i++)
                    {
                        LibParticleEmitter* stopped_emitter = next_emitter->unk00;

                        if (stopped_emitter != 0)
                        {
                            *(s32*)&stopped_emitter->emission_rate = 0;
                        }

                        next_emitter++;
                    }
                }

                state++;
                return;
            }

            break;
        default:
            if (!((BattleEffectOwner*)(&pool))->has_live_particles())
            {
                if (!has_playing_sound(sounds, sound_count))
                {
                    ((BattleModelSettings*)&pool)->release();
                }
            }

            break;
        }
    }
}

struct Battle3C58C0Object2
{
    s32 unk00[2];
};

/**
 * @brief Start a shot that is thrown up from the place of the hit.
 * @param params Target, owner, start position and damage.
 * @return One if the effect was started.
 */
s32 BattleAddedRollingShot::start_added_rolling_shot(BattleAddedAttackSettings* params)
{
    BattleIndexedData resources;
    target = params->target;
    attacker = params->attacker;
    position = *params->position;
    hp_damage = params->hp_damage;
    mp_damage = params->mp_damage;
    spin_node = 0;
    set_indexed_data(&resources, (BattleIndexedDataBlock*)(g_battle->status->common_file));

    if (load_model_effect((Battle3B3C00Object2*)this, (void*)battle_get_indexed_entry(&resources, 0x35), 0, 0) == 0)
    {
        return 0;
    }

    s32 slot = g_battle->app->effects->add(this, 1, 2);

    if (slot >= 0)
    {
        pool = 2;
        this->slot = slot;
    }
    else
    {
        return 0;
    }

    set_shot_direction(1, 0);
    sounds = new (0) s32[2];

    if ((Battle3C58C0Object2*)sounds != 0)
    {
        ((Battle3C58C0Object2*)sounds)->unk00[0] = -1;
        ((Battle3C58C0Object2*)sounds)->unk00[1] = -1;
        sound_count = 2;
    }

    s32 sound_index = find_free_sound((Battle3C58C0Object2*)sounds, sound_count);

    if (sound_index >= 0)
    {
        s32 sound = resident_sound_play_at(g_sound, 0x1C9, sound_emitter, 0, 0, 0x7F, 0);

        if ((Battle3C58C0Object2*)sounds != 0)
        {
            ((Battle3C58C0Object2*)sounds)->unk00[sound_index] = sound;
        }
    }

    return 1;
}

/**
 * @brief Find an actor of one side near a point and remember it together with the place of the hit.
 * @param point Position to test.
 * @param side Side of the actors to test.
 * @param distance Greatest distance.
 * @return One if there is such an actor.
 */
u8 BattleAddedAttackShot::find_shot_hit(void* point, u8 side, float distance)
{
    s32 index;
    BattleCharacterManager* actor_list = (BattleCharacterManager*)g_battle->app->characters;

    for (index = 0; index < 0xB; index++)
    {
        u8 result;
        void* actor = (void*)actor_list->actors[index];

        if (actor != 0)
        {
            result = battle_get_side((BattleActor*)actor, attacker);

            if (side == result && !((BattleActor*)actor)->is_down() && !is_out_of_battle((const BattleObjectB84*)actor))
            {
                result = battle_point_near_actor((FieldVec4A*)point, (BattleActor*)actor, distance);

                if (result != 0)
                {
                    get_near_side_of_actor(this, (Battle3C5BB0Object*)actor, (Battle3BFB60Object17*)unk220, (FieldVec4A*)point);
                    hit_actor = (BattleActor*)actor;
                    return 1;
                }
            }
        }
    }

    return 0;
}

struct Battle3C5BB0Object
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x4B0];
    float unk520;
    u8 unk524[0x174];
    float unk698;

    float get_unk698() const
    {
    return unk698;
    }
};

/**
 * @brief Get the place on the surface of an actor that faces a point.
 * @param self Unused.
 * @param actor The actor.
 * @param output Place on the surface.
 * @param point The point.
 */
void get_near_side_of_actor(void* self, Battle3C5BB0Object* actor, Battle3BFB60Object17* output, FieldVec4A* point)
{
    FieldVec4A from;
    FieldVec4A surface_position;
    from = (*point);
    surface_position = actor->unk60;
    surface_position.y -= 0.5f * actor->get_unk698();
    float offset_x = from.x - surface_position.x;
    float offset_z = from.z - surface_position.z;
    float inverse = ee_rsqrt(1.0f, offset_x * offset_x + offset_z * offset_z);
    float radius = actor->unk520;
    offset_x *= inverse;
    offset_z *= inverse;
    surface_position.x += offset_x * radius;
    surface_position.z += offset_z * radius;
    output->unk0 = surface_position;
}

/**
 * @brief Turn the flight direction toward the target, unless the target is down.
 * @param self Shot effect, which receives the direction.
 * @param turn_speed Greatest turn per frame, in radians.
 * @param position Position of the shot, or null for the effect's own.
 * @param direction Current direction, or null for the effect's own.
 */
void turn_shot_toward_target(BattleAddedAttackShot* self, float turn_speed, FieldVec4A* position, FieldVec4A* direction)
{
    FieldVec4A target_position;
    FieldVec4A start;
    FieldVec4A new_direction;
    BattleActor* target = (BattleActor*)self->target;

    if (!target->is_down() && !is_out_of_battle((const BattleObjectB84*)target))
    {
        LibTransform* target_node = target->body_joint;

        if (!target_node->matrix_ready)
        {
            target_node->update_transform_matrix();
        }

        target_position.x = target_node->transform.m[0][3];
        target_position.y = target_node->transform.m[1][3];
        target_position.z = target_node->transform.m[2][3];
        target_position.w = 1.0f;

        if (position != 0)
        {
            start = (*position);
        }
        else
        {
            start = self->position;
        }

        if (direction != 0)
        {
            new_direction = (*direction);
        }
        else
        {
            new_direction = self->direction;
        }

        turn_direction_toward(&start, &target_position, &new_direction, turn_speed * g_frame_ticks, 0);
        self->direction = new_direction;
    }
}

/**
 * @brief Set the flight direction from where the target is.
 *
 * The modes are: 1 away on the level, 2 toward it but rising or falling the other way, 3 straight at it, 4 away
 * and up, 5 away in a high arc, 6 random and up.
 *
 * @param mode Mode, 1 to 6. Others mean straight away from the target.
 * @param position Position of the shot, or null for the effect's own.
 */
void BattleAddedAttackShot::set_shot_direction(u32 mode, const FieldVec4A* position)
{
    FieldVec4A start;
    FieldVec4A target_position;
    FieldVec4A direction;

    if (position != 0)
    {
        start = (*position);
    }
    else
    {
        start = this->position;
    }

    LibTransform* target_node = (((BattleActor*)target)->body_joint);

    if (!target_node->matrix_ready)
    {
        target_node->update_transform_matrix();
    }

    target_position.x = target_node->transform.m[0][3];
    target_position.y = target_node->transform.m[1][3];
    target_position.z = target_node->transform.m[2][3];
    target_position.w = 1.0f;
    vu0_subtract_xyz(&direction, &start, &target_position);

    switch (mode)
    {
    case 1:
        direction.y = 0.0f;
        break;
    case 2:
        direction.x = -direction.x;
        direction.z = -direction.z;
        break;
    case 3:
        direction.x = -direction.x;
        direction.y = -direction.y;
        direction.z = -direction.z;
        break;
    case 4:
        if (!(direction.y <= 0.0f))
        {
            direction.y = -direction.y;
        }

        break;
    case 5:
        direction.y = 0.0f;
        lib_normalize_vector3((float*)&direction);
        direction.y = -0.5f;
        break;
    case 6:
        float random_value = resident_random_fraction();
        float random_x = 2.0f * random_value;
        random_x = 1.0f - random_x;
        direction.x = random_x;
        direction.y = 0.0f;
        direction.z = 1.0f - 2.0f * resident_random_fraction();
        lib_normalize_vector3((float*)&direction);
        direction.y = -1.25f;
        break;
    }

    lib_normalize_vector3((float*)&direction);
    this->direction = direction;
}

class Battle3C5F40Object5
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20();

    u8 unk04[0x18];
    s32* unk1c;
    s32 unk20;
    u8 unk24[0x4C];
    FieldVec4A unk70;
    FieldVec4A unk80;
    float unk90;
    float unk94;
    float unk98;
    float unk9c;
    s32 unka0;
    u8 unka4[0xC];
    FieldVec4A unkb0;
    FieldVec4A unkc0;
    float unkd0;
    float unkd4;
    float unkd8;
    float unkdc;
    s32 unke0;
    u8 unke4[0xC];
    Battle3C5F40Object6* unkf0;
    float unkf4;
    float unkf8;
    s32 unkfc;
    u8 unk100[0x1];
    u8 unk101;
};

struct Battle3C5F40Object6
{
    u8 unk00[0xA3C];
    Battle3C5F40Object4* unka3c;
    Battle3C5F40Object2* unka40;
    u8 unka44[0xC];
    s32 unka50;
    u8 unka54[0x2];
    s8 unka56;
};

struct Battle3C5F40Object2
{
    FieldVec4A unk00;
    s32 unk10;
    u8 unk14;
    s8 unk15;
    u8 unk16[0xA];
};

struct Battle3C5F40Object4
{
    u8 unk00[0x40];
    float unk40;
    u32 unk44;
    u8 unk48[0x48];
    float unk90;
    u32 unk94;
    u8 unk98[8];
};

/**
 * @brief Find a part that is not in use.
 * @param model Model that owns the parts.
 * @return Its index, or -1 when all are in use.
 */
static inline s32 find_free_part(Battle3C5F40Object6* model)
{
    s32 i;
    Battle3C5F40Object2* part;
    s32 count;
    count = model->unka50;
    i = 0;
    part = model->unka40;

    while (i < count)
    {
        if (part->unk14 == 0)
        {
            return i;
        }

        i++;
        part++;
    }

    return -1;
}

/**
 * @brief Find an empty place in the sound list of an object.
 * @param self The object.
 * @return The place, or -1.
 */
static inline s32 find_free_sound(Battle3C5F40Object5* self)
{
    s32* sounds = self->unk1c;

    if (sounds != 0)
    {
        s32 count = self->unk20;

        for (s32 i = 0; i < count; i++)
        {
            if (sounds[i] < 0)
            {
                return i;
            }
        }
    }

    return -1;
}

/**
 * @brief Start a ring of a wave with a sound at every interval, and release the emitter after the last ring.
 * @param self Wave ring emitter.
 */
void func_003C5F40(Battle3C5F40Object5* self)
{
    float interval;
    float time;
    Battle3C5F40Object6* model;
    s32 ring_index;
    s32 sound_index;
    Battle3C5F40Object2* ring;
    s32 sound;
    BattleWaveRing* ring_settings;
    Battle3C5F40Object4* ring_colors;
    BattleStatus* status;
    status = g_battle->status;

    if (status->pause_flags != 0 || status->phase >= 9)
    {
        return;
    }

    self->unkf8 += g_frame_ticks;
    interval = self->unkf4;
    time = self->unkf8;

    if (!(time < interval))
    {
        self->unkf8 = time - interval;
        model = self->unkf0;

        if (model != 0)
        {
            ring_index = find_free_part(model);

            if (ring_index >= 0)
            {
                ring = &model->unka40[ring_index];

                if (ring != 0)
                {
                    clear_vector((LibVector4*)&ring->unk00);
                    ring->unk00.w = 1.0f;
                    ring->unk10 = 0;
                    ring->unk14 = 0;
                    ring->unk15 = 1;
                }

                ring_settings = ((BattleMultiWaveModel*)model)->reset_wave_ring(ring_index);
                ring_settings->velocity = self->unk70;
                ring_settings->acceleration = self->unk80;
                ring_settings->alpha_speed = self->unk90;
                ring_settings->alpha_acceleration = self->unk94;
                ring_settings->radius = self->unk98;
                ring_settings->height = self->unk9c;
                ring_settings->color = self->unka0;
                ring_settings[1].velocity = self->unkb0;
                ring_settings[1].acceleration = self->unkc0;
                ring_settings[1].alpha_speed = self->unkd0;
                ring_settings[1].alpha_acceleration = self->unkd4;
                ring_settings[1].radius = self->unkd8;
                ring_settings[1].height = self->unkdc;
                ring_settings[1].color = self->unke0;
                model->unka40[ring_index].unk14 = 1;
                s32 first = ring_index * 2;
                ring_colors = (Battle3C5F40Object4*)((u8*)model->unka3c + first * 0x50);
                ring_colors->unk40 = (float)(ring_colors->unk44 >> 0x18);
                ring_colors->unk90 = (float)(ring_colors->unk94 >> 0x18);
            }

            sound_index = find_free_sound(self);

            if (sound_index >= 0)
            {
                sound = resident_sound_play_at(g_sound, 0x221, (LibTransform*)model, 0, 0, 0x7F, 0);

                if (self->unk1c != 0)
                {
                    self->unk1c[sound_index] = sound;
                }
            }
        }

        self->unkfc++;

        if (self->unkfc >= self->unk101)
        {
            model->unka56 = 1;
            self->unkf0 = 0;
            self->func_slot20();
        }
    }
}
