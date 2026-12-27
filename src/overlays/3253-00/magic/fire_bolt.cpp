#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_models.h"
#include "overlays/3454-00/battle_effect_body.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/effects/ring_object.h"
#include "overlays/3253-00/effects/sphere_object.h"
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3253-00/magic/fire_bolt_object.h"
#include "overlays/3253-00/system/battle_setup.h"
#include "overlays/lib/camera_context.h"
#include "overlays/lib/quaternion.h"
#include "overlays/lib/vector.h"

class BattleActor;
class BattleEffect;

/**
 * @brief Shoot one to four bolts by the level of the spell. They leave the hand of the caster in different directions.
 */
void BattleMagicScript::create_fire_bolts()
{
    s32 shape_entry = battle_get_indexed_entry(&data, 1);
    s32 shape_size = battle_get_indexed_entry(&data, 2) - shape_entry;
    LibTransform* hand = (LibTransform*)caster->control_joint2;

    if (hand == 0)
    {
        debug_report_error(201, g_fire_bolt_cpp_name, 0x18A88, 0, 0, 0, 0);
    }

    if (hand->matrix_ready == 0)
    {
        hand->update_transform_matrix();
    }

    FieldVec4A hand_position;
    hand_position.x = hand->transform.m[0][3];
    hand_position.y = hand->transform.m[1][3];
    hand_position.z = hand->transform.m[2][3];
    hand_position.w = 1.0f;
    u8 made_count = 0;
    s32 level = caster->get_ability_mastery(SPELL_FIRE_BOLT);

    if (level < 0)
    {
        level = -level;
    }

    s32 count;

    switch (level)
    {
    case 0:
        count = 0;
        break;
    case 2:
    case 1:
        count = 1;
        break;
    case 5:
    case 4:
    case 3:
        count = 2;
        break;
    case 8:
    case 7:
    case 6:
        count = 3;
        break;
    default:
        count = 4;
        break;
    }

    step_count = count;
    BattleActor* target_actor = targets[0];

    for (s32 index = 0; index < count; index++)
    {
        BattleFireBoltEffect* bolt = new (245, g_fire_bolt_cpp_name) BattleFireBoltEffect;

        if (bolt != 0)
        {
            bolt->target = target_actor;
            bolt->attacker = caster;
            static_cast<BattleEffectOwner&>(*bolt).link_owner();
            bolt->set_attack(0, SPELL_FIRE_BOLT);

            if (count == 1 || index == 3)
            {
                bolt->rotation = *(FieldVec4A*)&caster->sound_emitter->orientation;
            }
            else
            {
                FieldVec4A angles;
                clear_vector((LibVector4*)&angles);
                FieldVec4A direction;
                ((FieldVec4B*)&caster->sound_emitter->orientation)->lib_quaternion_inverse_z_direction(&direction);

                if (index <= 1)
                {
                    float angle = battle_get_angle_between(&angles, &direction, (u8)0);

                    if (index == 0)
                    {
                        angle += 0.43633232f;
                    }
                    else
                    {
                        angle -= 0.43633232f;
                    }

                    FieldVec4A sine_cosine;
                    lib_compute_sine_cosine_pair_degree9(angle, (LibVector4*)&sine_cosine);
                    direction.x = sine_cosine.z;
                    direction.z = sine_cosine.w;
                }
                else
                {
                    direction.y -= lib_sine_degree9(0.43633232f);
                }

                lib_normalize_vector3((float*)&direction);
                lib_direction_angles_xz((LibVector4*)&angles, (const LibVector4*)&direction, 0.0f);
                lib_quaternion_from_euler((FieldVec4B*)&bolt->rotation, (const float*)&angles);
            }

            FieldVec4A position = hand_position;
            FieldVec4A facing;
            ((FieldVec4B*)&caster->rotation)->lib_quaternion_inverse_z_direction(&facing);
            position.x += 20.0f * facing.x;
            position.z += 20.0f * facing.z;
            bolt->position = position;
            s32 shape_data = battle_copy_aligned(shape_entry, shape_size);
            bool has_failed = true;

            if (bolt->load((void*)battle_get_indexed_entry(&data, 0), shape_data, 1) & 0xFF)
            {
                s32 sequence_data = battle_get_indexed_entry(&data, 4);
                bolt->explosion_data = battle_get_indexed_entry(&data, 2);
                bolt->explosion_sequence = sequence_data;
                s32 slot = g_battle->app->effects->add(bolt, 1, 2);

                if (slot >= 0)
                {
                    effects[index].slot = slot;
                    effects[index].pool = 2;
                    has_failed = false;
                    made_count++;
                }
            }

            if (has_failed)
            {
                bolt->destroy();
                bolt = 0;
                FlushCache(0);
            }
        }

        effects[index].effect = (BattleEffect*)bolt;

        if (bolt == 0)
        {
            battle_show_debug_text(new (315, g_fire_bolt_cpp_name) BattleDebugText, g_fire_bolt_object_text);
        }
    }

    if (!(made_count & 0xFF))
    {
        step = 3;
    }

    sequencer = battle_start_sequencer(caster, (void*)battle_get_indexed_entry(&data, 3));

    if (sequencer == 0)
    {
        battle_show_debug_text(new (324, g_fire_bolt_cpp_name) BattleDebugText, g_fire_bolt_sequencer_text);
    }
}

/**
 * @brief Run the spell Fire Bolt: shoot the bolts with a wave at the hand of the caster and end when all bolts are gone.
 */
void BattleMagicScript::update_fire_bolt_spell()
{
    bool all_finished;
    s32 bolt_count;
    FieldVec4A direction;
    FieldVec4A position;
    FieldVec4A size;
    FieldVec4A growth;
    BattleStatus* status = g_battle->status;

    if (status->pause_flags == 0)
    {
        switch (step)
        {
        case 0:
            step = 1;
            create_magic_start_rings(1.0f);
            create_fire_bolts();
            break;
        case 1:
            if (status->phase >= 6)
            {
                step = 2;
            }
            else if (!(timer < 12.0f))
            {
                BattleShockWaveModel* wave = new (89, g_fire_bolt_cpp_name) BattleShockWaveModel;

                if (wave != 0)
                {
                    set_shared_texture((BattleBufferedModel*)wave, 0x12, -1);
                    ((FieldVec4B*)(&((LibTransform*)caster->sound_emitter)->orientation))->lib_quaternion_inverse_z_direction(&direction);
                    wave->facing = direction;
                    LibTransform* hand = (LibTransform*)caster->control_joint2;

                    if (hand == 0)
                    {
                        debug_report_error(99, g_fire_bolt_cpp_name, 0x18A88, 0, 0, 0, 0);
                    }

                    if (hand->matrix_ready == 0)
                    {
                        hand->update_transform_matrix();
                    }

                    position.x = hand->transform.m[0][3];
                    position.y = hand->transform.m[1][3];
                    position.z = hand->transform.m[2][3];
                    position.w = 1.0f;
                    position.x += 20.0f * direction.x;
                    position.z += 20.0f * direction.z;
                    wave->set_translation_vector((LibVector4*)&position);
                    set_ring_shape((Battle3AE210Object*)wave, 0x804060FF, 0x804060FF, 80.0f, 40.0f, 0.0f);
                    wave->end_mode = 0;
                    wave->end_limit = 0;
                    clear_vector((LibVector4*)&size);
                    size.x = size.y = 500.0f;
                    clear_vector((LibVector4*)&growth);
                    growth.x = growth.y = 200.0f;
                    BattleWaveMotion* start_shape = &wave->outer;
                    start_shape->set(size, growth, -500.0f, -300.0f);
                    BattleWaveMotion* end_shape = &wave->inner;
                    end_shape->set(size, growth, -500.0f, -300.0f);
                    bool was_added = 0;

                    if (wave->owner_slot08())
                    {
                        s32 slot = g_battle->app->effects->add(wave, 0, 2);

                        if (slot >= 0)
                        {
                            was_added = 1;
                            wave->pool = 2;
                            wave->slot = slot;
                        }
                    }

                    if (!was_added)
                    {
                        wave->destroy();
                        wave = 0;
                        FlushCache(0);
                    }
                }

                if (wave == 0)
                {
                    battle_show_debug_text(new (135, g_fire_bolt_cpp_name) BattleDebugText, g_fire_bolt_start_wave_text);
                }

                step = 2;
            }

            break;
        case 2:
            bolt_count = step_count;
            all_finished = 1;
            s32 index = 0;

            while (index < bolt_count)
            {
                BattleFireBoltEffect* bolt = (BattleFireBoltEffect*)effects[index].effect;

                if (bolt != 0)
                {
                    if (bolt->is_finished == 0)
                    {
                        all_finished = 0;
                    }
                    else
                    {
                        s32 bolt_slot = effects[index].slot;
                        g_battle->app->effects->remove(effects[index].pool, bolt_slot);
                        effects[index].effect = 0;
                    }
                }

                index++;
            }

            if (all_finished)
            {
                step = 3;
            }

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
            float time = timer + g_frame_ticks;
            timer = time;

            if (!(time < 60.0f))
            {
                state.is_caster_free = 1;
            }
        }
    }
}
