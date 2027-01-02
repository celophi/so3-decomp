#include "overlays/3253-00/magic/magic_common.h"
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3253-00/system/Init.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_effect_body.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_sequencer.h"
#include "overlays/3253-00/magic/press_object.h"
#include "overlays/lib/matrix.h"

/**
 * @brief Drop the weight of Press on the first target.
 */
void BattleMagicScript::create_press_effect()
{
    BattlePressEffect* effect = new (211, g_press_cpp_name) BattlePressEffect;

    if (effect != 0)
    {
        effect->target = targets[0];
        effect->attacker = caster;
        static_cast<BattleEffectOwner&>(*effect).link_owner();
        effect->set_attack(0, SPELL_PRESS);
        bool has_failed = true;
        effect->loops_motion = 0;

        if (effect->load((void*)battle_get_indexed_entry(&data, 0), battle_get_indexed_entry(&data, 1),
                                battle_get_indexed_entry(&data, 2), 0) & 0xFF)
        {
            s32 slot = g_battle->app->effects->add(effect, 1, 2);

            if (slot >= 0)
            {
                s32 smoke_data = battle_get_indexed_entry(&data, 4);
                effect->smoke_model_data = battle_get_indexed_entry(&data, 3);
                effect->smoke_animation_data = smoke_data;
                effect->hit_mode = HIT_EVERY_ACTOR;
                has_failed = false;
                effects[0].slot = slot;
                effects[0].pool = 2;
            }
        }

        if (has_failed)
        {
            effect->destroy();
            effect = 0;
            FlushCache(0);
        }
    }

    effects[0].effect = effect;

    if (effect == 0)
    {
        battle_show_debug_text(new (240, g_press_cpp_name) BattleDebugText, g_press_object_text);
    }

    sequencer = battle_start_sequencer(caster, (void*)battle_get_indexed_entry(&data, 7));

    if (sequencer == 0)
    {
        battle_show_debug_text(new (244, g_press_cpp_name) BattleDebugText, g_press_sequencer_text);
    }

    BattleSequencer* sequencer = this->sequencer;

    if (sequencer != 0 && effect != 0)
    {
        sequencer->transform = effect->sound_emitter;
        sequencer->owns_transform = 0;
    }
}

/**
 * @brief Run the spell Press: drop the weight, send three bunnies away from where it landed and end when they are gone.
 */
void BattleMagicScript::update_press_spell()
{
    if (g_battle->status->pause_flags == 0)
    {
        switch (step)
        {
        case 0:
            create_magic_start_rings(1.5f);
            create_press_effect();
            step = 1;
            break;
        case 1:
        {
            BattleMagicScriptEffect* slot = &effects[0];
            BattleEffect* first = slot->effect;

            if (first != 0)
            {
                if (first->is_finished != 0)
                {
                    release_slot(slot);

                    if (g_battle->status->phase <= 5)
                    {
                        step = 2;
                        FieldVec4A position = first->position;
                        position.y -= 50.0f;
                        float heading = battle_random_below(3.1415927f);

                        for (s32 bunny_index = 0; bunny_index < 3; bunny_index++)
                        {
                            BattlePressBunny* bunny = new (98, g_press_cpp_name) BattlePressBunny;

                            if (bunny != 0)
                            {
                                FieldVec4A heading_vector;
                                FieldVec4A direction;
                                bunny->target = caster;
                                bunny->position = position;
                                lib_compute_sine_cosine_pair_degree9(heading, (LibVector4*)&heading_vector);
                                heading += 2.0943952f + battle_random_below(0.37699112f);
                                clear_vector((LibVector4*)&direction);
                                direction.w = 1.0f;
                                direction.x = heading_vector.w;
                                direction.z = heading_vector.z;
                                lib_quaternion_from_direction_xz((float*)&bunny->rotation, (const LibVector4*)&direction, 0.0f);
                                bunny->direction = direction;
                                bunny->takes_rotation_direction = 0;
                                bool has_failed = true;

                                if (bunny->load((void*)battle_get_indexed_entry(&data, 5),
                                                       battle_get_indexed_entry(&data, 6), 0, 0) &
                                    0xFF)
                                {
                                    s32 slot_index = g_battle->app->effects->add(bunny, 1, 2);

                                    if (slot_index >= 0)
                                    {
                                        bunny->advances_motion = 0;
                                        effects[bunny_index].slot = slot_index;
                                        has_failed = false;
                                        effects[bunny_index].pool = 2;
                                    }
                                }

                                if (has_failed)
                                {
                                    bunny->destroy();
                                    bunny = 0;
                                    FlushCache(0);
                                }
                            }

                            effects[bunny_index].effect = bunny;

                            if (bunny == 0)
                            {
                                battle_show_debug_text(new (144, g_press_cpp_name) BattleDebugText, g_press_barnny_text);
                            }
                        }
                    }
                    else
                    {
                        step = 3;
                    }
                }
            }
            else
            {
                step = 3;
            }

            break;
        }
        case 2:
        {
            bool all_finished = true;

            for (s32 index = 0; index < 3; index++)
            {
                BattleMagicScriptEffect* slot = &effects[index];

                if (effects[index].effect != 0)
                {
                    if (effects[index].effect->is_finished != 0)
                    {
                        release_slot(slot);
                    }
                    else
                    {
                        all_finished = false;
                    }
                }
            }

            if (all_finished)
            {
                step = 3;
            }

            break;
        }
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
            float new_time = time;

            if (!(new_time < 90.0f))
            {
                state.is_caster_free = 1;
            }

            timer = new_time;
        }
    }
}
