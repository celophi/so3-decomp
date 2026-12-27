#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3253-00/system/battle_setup.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_effect_body.h"
#include "overlays/3454-00/battle_sequencer.h"
#include "overlays/3253-00/magic/gremlin_lair_object.h"
#include "overlays/lib/vector.h"

class BattleActor;
struct BattleIndexedData;

/**
 * @brief Open the gate of Gremlin Lair in front of the caster. The level of the spell gives the number of creatures.
 */
void BattleMagicScript::create_gremlin_lair_gate()
{
    FieldVec4A position;
    FieldVec4A direction;
    s32 creature_count;
    BattleGremlinLairGate* gate = new (109, g_gremlin_lair_cpp_name) BattleGremlinLairGate;

    if (gate != 0)
    {
        BattleActor* target_actor = targets[0];
        BattleActor* caster = this->caster;
        gate->set_actors(target_actor, caster);
        gate->set_attack(0, SPELL_GREMLIN_LAIR);
        gate->unk458[0] = 0;
        s32 level = this->caster->get_ability_mastery(SPELL_GREMLIN_LAIR);

        if (level < 0)
        {
            level = -level;
        }

        switch (level)
        {
        case 0:
            creature_count = 1;
            break;
        case 3:
        case 2:
        case 1:
            creature_count = 6;
            break;
        case 7:
        case 6:
        case 5:
        case 4:
            creature_count = 8;
            break;
        default:
            creature_count = 10;
            break;
        }

        gate->creature_count = creature_count;
        gate->release_interval = 40.0f / creature_count;
        ((FieldVec4B*)&caster->rotation)->lib_quaternion_inverse_z_direction(&direction);
        vu0_move_along_xyz_vf4(&position, &caster->position, &direction, 100.0f + caster->radius);
        BattleIndexedData* file_index = &data;
        position.y -= 200.0f;
        gate->position = position;
        gate->file_index = (s32)file_index;
        gate->living_count = &step_count;
        step_count++;
        u8 has_failed = 1;

        if (gate->load((void*)(battle_get_indexed_entry(file_index, 0)),
                              battle_get_indexed_entry(file_index, 1), 0, 0) &
            0xFF)
        {
            s32 slot = g_battle->app->effects->add(gate, 1, 2);

            if (slot >= 0)
            {
                if (state.is_chained != 0)
                {
                }

                gate->pool = 2;
                has_failed = 0;
                gate->slot = slot;
            }
        }

        if (has_failed)
        {
            gate->destroy();
            gate = 0;
            FlushCache(0);
        }
    }

    if (gate == 0)
    {
        battle_show_debug_text(new (190, g_gremlin_lair_cpp_name) BattleDebugText, g_gremlin_lair_gate_text);
    }

    if (state.is_file_borrowed == 0)
    {
        sequencer = battle_start_sequencer(caster, (void*)battle_get_indexed_entry(&data, 12));

        if (sequencer == 0)
        {
            battle_show_debug_text(new (195, g_gremlin_lair_cpp_name) BattleDebugText, g_gremlin_lair_sequencer_text);
        }
    }
}

/**
 * @brief Run the spell Gremlin Lair. It ends when the gate and all creatures are gone; the caster is free after 180 ticks.
 */
void BattleMagicScript::update_gremlin_lair_spell()
{
    if (g_battle->status->pause_flags == 0)
    {
        switch (step)
        {
        case 0:
            if (state.is_file_borrowed == 0)
            {
                create_magic_start_rings(3.0f);
            }

            create_gremlin_lair_gate();
            step = 2;
            break;
        case 2:
            if (state.is_caster_free != 0 && step_count == 0)
            {
                state.is_finished = 1;
                file_data = 0;
                state.is_running = 0;
            }

            break;
        default:
            step = 2;
            break;
        }

        if (state.is_caster_free == 0)
        {
            float time = timer;
            time += g_frame_ticks;

            if (!(time < 180.0f))
            {
                state.is_caster_free = 1;
            }

            timer = time;
        }
    }
}
