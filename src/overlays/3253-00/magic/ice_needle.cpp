#include "overlays/3253-00/outside_functions.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_effect_body.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3253-00/characters/vibration_sound_sequencer.h"
#include "overlays/3253-00/effects/base_polygon_object.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3253-00/magic/fire_bolt_object.h"
#include "overlays/3253-00/magic/ice_needle_object.h"
#include "overlays/3253-00/system/battle_setup.h"
#include "overlays/3454-00/battle_root_particle.h"
#include "overlays/lib/camera_context.h"
#include "overlays/lib/quaternion.h"
#include "overlays/lib/vector.h"

class BattleEffect;
struct BattleIndexedData;

/** @brief Destroy the object. */
BattleIceNeedleEffect::~BattleIceNeedleEffect()
{
}

/**
 * @brief Store where the effect manager keeps an effect.
 * @param slot Slot of the script to fill.
 * @param value Slot number in the manager.
 * @param kind Pool of the manager.
 */
static inline void set_slot(BattleMagicScriptEffect* slot, s32 value, s32 kind)
{
    slot->slot = value;
    slot->pool = kind;
}

/**
 * @brief Shoot the next needle. The first one flies straight at the target and brings the particles for all; the others stray a little.
 */
void BattleMagicScript::create_ice_needle()
{
    FieldVec4A position;
    FieldVec4A angles;
    FieldVec4A direction;
    FieldVec4A sine_cosine;
    FieldVec4A goal;

    if (g_battle->status->phase <= 5)
    {
        u8 needle_index = step_count;
        BattleIndexedData* files = &data;

        if (needle_index == 0)
        {
            BattleRootParticle* tail = new (224, g_ice_needle_cpp_name) BattleRootParticle;

            if (tail != 0)
            {
                bool tail_failed = 1;

                if (tail->load((void*)battle_get_indexed_entry(files, 2), 0, 0) & 0xFF)
                {
                    s32 tail_slot = g_battle->app->effects->add(tail, 1, 2);

                    if (tail_slot >= 0)
                    {
                        effects[11].slot = tail_slot;
                        tail_failed = 0;
                        effects[11].pool = 2;
                    }
                }

                if (tail_failed)
                {
                    tail->destroy();
                    tail = 0;
                    FlushCache(0);
                }
            }

            effects[11].effect = (BattleEffect*)tail;

            if (tail == 0)
            {
                battle_show_debug_text(new (243, g_ice_needle_cpp_name) BattleDebugText, g_ice_needle_ice_tail_text);
            }
        }

        if (!(needle_index & 0xFF))
        {
            BattleRootParticle* hit_particles = new (250, g_ice_needle_cpp_name) BattleRootParticle;

            if (hit_particles != 0)
            {
                bool hit_failed = 1;

                if (hit_particles->load((void*)battle_get_indexed_entry(files, 3), 0, 0) & 0xFF)
                {
                    s32 hit_slot = g_battle->app->effects->add(hit_particles, 1, 0);

                    if (hit_slot >= 0)
                    {
                        effects[10].slot = hit_slot;
                        hit_failed = 0;
                        effects[10].pool = 0;
                    }
                }

                if (hit_failed)
                {
                    hit_particles->destroy();
                    hit_particles = 0;
                    FlushCache(0);
                }
            }

            effects[10].effect = (BattleEffect*)hit_particles;

            if (hit_particles == 0)
            {
                battle_show_debug_text(new (269, g_ice_needle_cpp_name) BattleDebugText, g_ice_needle_ice_hit_text);
            }
        }

        BattleIceNeedleEffect* needle = new (275, g_ice_needle_cpp_name) BattleIceNeedleEffect;

        if (needle != 0)
        {
            BattleActor* target_actor = targets[0];
            needle->target = target_actor;
            needle->attacker = caster;
            static_cast<BattleEffectOwner&>(*needle).link_owner();
            needle->set_attack(0, SPELL_ICE_NEEDLE);
            LibTransform* hand = (LibTransform*)caster->control_joint2;

            if (hand == 0)
            {
                debug_report_error(286, g_ice_needle_cpp_name, 0x18A88, 0, 0, 0, 0);
            }

            if (hand->matrix_ready == 0)
            {
                hand->update_transform_matrix();
            }

            position.x = hand->transform.m[0][3];
            position.y = hand->transform.m[1][3];
            position.z = hand->transform.m[2][3];
            position.w = 1.0f;
            clear_vector((LibVector4*)&angles);

            if (needle_index & 0xFF)
            {
                direction = directions[0];
                float yaw = battle_get_angle_between(&angles, &direction, 0);
                yaw += 0.017453292f * (15.0f - 30.0f * battle_random_fraction());
                lib_compute_sine_cosine_pair_degree9(yaw, (LibVector4*)&sine_cosine);
                direction.x = sine_cosine.z;
                direction.z = sine_cosine.w;
                float pitch = battle_get_angle_between(&angles, &direction, 1);
                pitch += 0.017453292f * (5.0f - 10.0f * battle_random_fraction());
                direction.y = lib_sine_degree9(pitch);
                lib_normalize_vector3((float*)&direction);
            }
            else
            {
                ((FieldVec4B*)&caster->rotation)->lib_quaternion_inverse_z_direction(&direction);
                goal = target_actor->position;
                float distance = vector_distance(&position, &goal);
                goal.x = position.x + direction.x * distance;
                float height = target_actor->height;
                goal.y -= 0.75f * height;
                goal.z = position.z + direction.z * distance;
                void* out = &direction;
                vu0_subtract_xyz(out, &goal, &position);
                lib_normalize_vector3((float*)&direction);
                directions[0] = direction;
            }

            lib_direction_angles_xz((LibVector4*)&angles, (const LibVector4*)&direction, 0.0f);
            lib_quaternion_from_euler((FieldVec4B*)&needle->rotation, (const float*)&angles);
            vu0_move_along_xyz(&position, &position, &direction, 20.0f);
            needle->position = position;
            s32 shape_data = battle_get_indexed_entry(files, 1);
            shape_data = battle_copy_aligned(shape_data, battle_get_indexed_entry(files, 2) - shape_data);
            bool has_failed = true;

            if (needle->load((void*)battle_get_indexed_entry(files, 0), shape_data, 1) & 0xFF)
            {
                s32 slot = g_battle->app->effects->add(needle, 1, 2);

                if (slot >= 0)
                {
                    needle->tail_line = (Battle387660Object3*)effects[11].effect;
                    set_slot(&effects[needle_index & 0xFF], slot, 2);
                    has_failed = false;
                    ((BattleFireBoltEffect*)needle)->start_model_effect_sequencer((void*)battle_get_indexed_entry(files, 4), 1);
                }
            }

            if (has_failed)
            {
                needle->destroy();
                needle = 0;
                FlushCache(0);
            }
        }

        effects[needle_index & 0xFF].effect = (BattleEffect*)needle;

        if (needle == 0)
        {
            battle_show_debug_text(new (397, g_ice_needle_cpp_name) BattleDebugText, g_ice_needle_object_text);
        }

    }
}

/**
 * @brief Run the spell Ice Needles: shoot 5 to 10 needles by the level of the spell, show where they break and end when all are gone.
 */
void BattleMagicScript::update_ice_needle_spell()
{
    if (g_battle->status->pause_flags == 0)
    {
        switch (step)
        {
        case 0:
            create_magic_start_rings(1.0f);
            sequencer = 0;
            step = 1;
            s32 level = caster->get_ability_mastery(SPELL_ICE_NEEDLE);

            if (level < 0)
            {
                level = -level;
            }

            switch (level)
            {
            case 0:
                shot_total = 0;
                break;
            case 3:
            case 2:
            case 1:
                shot_total = 5;
                break;
            case 7:
            case 6:
            case 5:
            case 4:
                shot_total = 7;
                break;
            default:
                shot_total = 10;
                break;
            }
        case 1:
            s32 needle_count = shot_total;

            if (step_count < needle_count)
            {
                float delay = second_timer - g_frame_ticks;
                second_timer = delay;

                if (delay <= 0.0f)
                {
                    create_ice_needle();
                    step_count++;
                    second_timer = 5.0f;
                }
            }

            bool all_finished = 1;

            for (s32 index = 0; index < needle_count; index++)
            {
                BattleIceNeedleEffect* needle = (BattleIceNeedleEffect*)effects[index].effect;

                if (needle != 0)
                {
                    if (needle->is_finished != 0)
                    {
                        g_battle->app->effects->remove(effects[index].pool, effects[index].slot);
                        effects[index].effect = 0;

                        if (needle->has_broken != 0 && g_battle->status->phase < 6)
                        {
                            BattleRootParticle* hit_particles = (BattleRootParticle*)effects[10].effect;

                            if (hit_particles != 0)
                            {
                                hit_particles->queue_particle_request(&needle->hit_position, 4);
                            }

                            LibTransform* hit_place = new (140, g_ice_needle_cpp_name) LibTransform;

                            if (hit_place != 0)
                            {
                                FieldVec4A position = needle->position;
                                hit_place->set_translation_vector((const LibVector4*)&position);
                                BattleSequencer* hit_sequencer = (BattleSequencer*)start_transform_sequencer(hit_place,
                                                                            (void*)battle_get_indexed_entry(&data, 5), 1);

                                if (hit_sequencer == 0)
                                {
                                    battle_show_debug_text(new (146, g_ice_needle_cpp_name) BattleDebugText, g_ice_needle_sequencer_hit_text);
                                }

                                if (hit_sequencer != 0)
                                {
                                    g_battle->app->sequencers->schedule_release(hit_sequencer, 20);
                                }
                            }
                        }
                    }
                    else
                    {
                        all_finished = 0;
                    }
                }
            }

            if ((all_finished && step_count >= needle_count) || g_battle->status->phase >= 6)
            {
                step = 2;
            }

            break;
        case 2:
            if (!(step_delay < 120.0f))
            {
                step = 3;

                if (effects[10].effect != 0)
                {
                    g_battle->app->effects->remove(effects[10].pool, effects[10].slot);
                    effects[10].effect = 0;
                }

                if (effects[11].effect != 0)
                {
                    g_battle->app->effects->remove(effects[11].pool, effects[11].slot);
                    effects[11].effect = 0;
                }
            }

            step_delay += g_frame_ticks;
            break;
        case 3:
            if (state.is_caster_free != 0)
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
            float time = timer;
            time += g_frame_ticks;

            if (!(time < 60.0f))
            {
                state.is_caster_free = 1;
            }

            timer = time;
        }
    }
}
