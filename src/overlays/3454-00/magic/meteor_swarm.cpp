#include "overlays/3454-00/magic/meteor_swarm.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_stage.h"
#include "overlays/3454-00/characters/battle_field.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/effect_owner.h"
#include "overlays/3454-00/effects/general_attack_object.h"
#include "overlays/3454-00/effects/general_flight_object.h"
#include "overlays/3454-00/interface/camera_motion.h"
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3454-00/system/battle_setup.h"

class BattleActor;
class BattleGeneralAttack;
struct BattleIndexedData;
class LibTransform;

struct Battle3B41F0Object2;

extern u8 D_16C320[];
extern u8 D_16C340[];
extern u8 D_16C37C[];
extern u8 D_170260[];
extern u8 D_170280[];
extern u8 D_1702BC[];

/**
 * @brief Run the spell Meteor Swarm: dim the field, let 12 to 20 meteors fall by the level of the spell, light the field up again and end.
 */
void BattleMagicScript::update_meteor_swarm_spell()
{
    BattleStatus* status = g_battle->status;

    if (status->pause_flags != 0)
    {
        return;
    }

    switch (step)
    {
    case 0:
    {
        FieldVec4A direction;
        clear_vector((LibVector4*)&direction);
        direction.w = 1.0f;
        direction.y = -1.0f;
        create_magic_start_rings(&direction, 3.0f);
        step = 1;
        chain_bonus = caster->get_chain_bonus();
        g_battle->app->stage_holder->stage->set_field_dimmed(1);
        step_delay = 45.0f;
        s32 level = caster->get_ability_mastery(SPELL_METEOR_SWARM);

        if (level < 0)
        {
            level = -level;
        }

        switch (level)
        {
        case 0:
            shot_total = 0;
            shot_interval = 484.0f;
            break;
        case 1:
        case 2:
        case 3:
            shot_total = 12;
            shot_interval = 52.0f;
            break;
        case 4:
        case 5:
        case 6:
        case 7:
            shot_total = 16;
            shot_interval = 36.0f;
            break;
        default:
            shot_total = 20;
            shot_interval = 28.0f;
            break;
        }

        break;
    }
    case 1:
    {
        float delay = step_delay - g_frame_ticks;

        if (delay <= 0.0f)
        {
            if (status->phase <= 4)
            {
                BattleMeteorSwarmMeteor* meteor = new (0) BattleMeteorSwarmMeteor;

                if (meteor != 0)
                {
                    meteor->target = targets[0];
                    meteor->attacker = caster;
                    static_cast<BattleEffectOwner&>(*meteor).link_owner();
                    meteor->set_attack(0, SPELL_METEOR_SWARM);
                    meteor->set_homing(0, 0, 0.0f);
                    meteor->deletes_itself = 1;
                    FieldVec4A size;
                    size.x = 130.0f;
                    size.y = 0.5f;
                    size.z = 160.0f;
                    size.w = 0.0f;
                    meteor->speed = size;
                    FieldVec4A direction;
                    clear_vector((LibVector4*)&direction);
                    direction.y = 0.70710677f;
                    direction.z = -0.70710677f;
                    FieldVec4A rotation;
                    clear_vector((LibVector4*)&rotation);
                    lib_direction_angles_xz((LibVector4*)&rotation, (const LibVector4*)&direction, 0.0f);
                    lib_quaternion_from_euler((FieldVec4B*)&meteor->rotation, (const float*)&rotation);
                    meteor->direction = direction;
                    meteor->takes_rotation_direction = 0;
                    vu0_load_vf2(&direction);
                    BattleStage* stage = g_battle->app->stage_holder->stage;
                    float left = stage->min_x;
                    float right = stage->max_x;
                    float top = stage->min_z;
                    float bottom = stage->max_z;
                    float width = 0.5f * (right - left);
                    float depth = 0.5f * (bottom - top);
                    FieldVec4A landing_position;
                    clear_vector((LibVector4*)&landing_position);
                    landing_position.w = 1.0f;

                    u8 meteor_index = step_count;

                    switch (meteor_index)
                    {
                    case 0:
                    case 5:
                    case 9:
                    case 12:
                    case 16:
                        landing_position.x = left + width * resident_random_fraction();
                        landing_position.z = top + depth * resident_random_fraction();
                        break;
                    case 1:
                    case 4:
                    case 10:
                    case 15:
                    case 17:
                        landing_position.x = left + width + width * resident_random_fraction();
                        landing_position.z = top + depth + depth * resident_random_fraction();
                        break;
                    case 2:
                    case 6:
                    case 8:
                    case 14:
                    case 18:
                        landing_position.x = left + width * resident_random_fraction();
                        landing_position.z = top + depth + depth * resident_random_fraction();
                        break;
                    case 3:
                    case 7:
                    case 11:
                    case 13:
                    case 19:
                        landing_position.x = left + width + width * resident_random_fraction();
                        landing_position.z = top + depth * resident_random_fraction();
                        break;
                    }

                    vu0_move_back_along_vf2(&landing_position, 3000.0f, &meteor->position);
                    BattleIndexedData* file_index = &data;
                    meteor->file_index = file_index;
                    s32 shape_entry = battle_get_indexed_entry(file_index, 1);
                    s32 shape_data = battle_copy_aligned(shape_entry, battle_get_indexed_entry(file_index, 2) - shape_entry);
                    bool has_failed = true;

                    if (shape_data != 0 && meteor->load((void*)battle_get_indexed_entry(file_index, 0), shape_data, 1) & 0xFF)
                    {
                        s32 slot = g_battle->app->effects->add(meteor, 1, 2);

                        if (slot >= 0)
                        {
                            if (state.is_chained != 0)
                            {
                                meteor->power_rate = from_sixteenths(chain_bonus);
                            }

                            meteor->hit_interval = 20.0f;
                            meteor->hit_mode = 2;
                            has_failed = false;
                            meteor->pool = 2;
                            meteor->slot = slot;

                            if (((BattleEffectOwner*)(&meteor->pool))->allocate_sound_slots(1) != 0)
                            {
                                LibTransform* emitter = meteor->sound_emitter;
                                s32 sound = resident_sound_play_at(g_sound, 0x1DB, emitter, 0, 0, 0x7F, 0);

                                if (meteor->sounds != 0)
                                {
                                    meteor->sounds[0] = sound;
                                }
                            }
                        }
                    }

                    if (has_failed)
                    {
                        delete meteor;
                        FlushCache(0);
                    }
                }
            }
            else
            {
                step = 2;
            }

            step_count++;

            if (step_count < shot_total - 4)
            {
                delay = shot_interval;
            }
            else
            {
                delay = 0.33333334f * shot_interval;
            }
        }

        step_delay = delay;

        if (state.is_caster_free != 0 && step_count >= shot_total)
        {
            step = 2;
        }

        break;
    }
    case 2:
        second_timer += g_frame_ticks;

        if (second_timer >= 60.0f)
        {
            second_timer = 0.0f;
            g_battle->app->stage_holder->stage->set_field_dimmed(0);
            step = 3;
        }

        break;
    case 3:
        second_timer += g_frame_ticks;

        if (second_timer >= 180.0f)
        {
            state.is_finished = 1;
            file_data = 0;
            state.is_running = 0;
        }

        break;
    default:
        step = 3;
        break;
    }

    if (state.is_caster_free == 0)
    {
        timer += g_frame_ticks;

        if (timer >= 180.0f || g_battle->status->phase >= 6)
        {
            state.is_caster_free = 1;
        }
    }
}

/** @brief Destroy the object. */
BattleMeteorSwarmMeteor::~BattleMeteorSwarmMeteor()
{
}

/**
 * @brief Hit an actor and let the meteor fly on.
 * @param meteor Meteor to work on.
 * @param origin Place where the hit comes from.
 * @param emitter Emitter that hit.
 * @param target Actor that was hit.
 * TODO: The last parameters follow my guess about the arguments of func_003B41F0.
 */
void hit_actor_with_meteor(void* meteor, s32 origin, void* emitter, void* target)
{
    hit_actor_with_effect((Battle3B41F0Object2*)((u8*)meteor + 0xD0), origin, (s32)emitter, (s32)target);
    ((u8*)meteor)[0x1DD] = 0;
    ((u8*)meteor)[0x2BC] = 1;
}

/** @brief Move the meteor. On the ground it shakes the camera and explodes. */
void BattleMeteorSwarmMeteor::update()
{
    FieldVec4A position;
    FieldVec4A shake;

    if (!has_missing_bits(g_battle->status->pause_flags, effect_pause_mask))
    {
        BattleGeneralFlightModel::update();

        if (is_finished == 0)
        {
            position = this->position;
            float ground = get_ground_height(&position);

            if (!(position.y < ground))
            {
                position.y = ground;
                is_finished = 1;
                shake.x = 15.0f;
                shake.w = 1.0f;
                shake.y = 15.0f;
                shake.z = 15.0f;
                g_battle->app->camera->start_battle_camera_shake((FieldVec4A*)&shake, (FieldVec4A*)&position, 90.0f, 0.0f);
                BattleAttackSettings settings;
                settings.data = file_index;
                settings.model_entry = 2;
                settings.animation_entry = 4;
                settings.shape_entry = 3;
                settings.position = &position;
                settings.attacker = (BattleActor*)attacker;
                settings.target = (BattleActor*)this->target;
                settings.attack_kind = attack_kind;
                settings.attack_index = attack_index;
                settings.hit_interval = 20.0f;
                BattleGeneralAttack* explosion = create_attack_from_settings(&settings);

                if (explosion != 0)
                {
                    explosion->power_rate = power_rate;
                    explosion->add_window(4, 0.0f, 50.0f);

                    if (((BattleEffectOwner*)(&explosion->pool))->allocate_sound_slots(1) != 0)
                    {
                        s32 sound = resident_sound_play_at(g_sound, 0x1BE, explosion->sound_emitter, 0, 0, 0x7F, 0);
                        s32* sounds = explosion->sounds;

                        if (sounds != 0)
                        {
                            sounds[0] = sound;
                        }
                    }
                }
            }
        }
    }
}
