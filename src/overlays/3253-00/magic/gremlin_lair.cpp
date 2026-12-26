#include "overlays/3253-00/magic/gremlin_lair.h"
#include "overlays/3253-00/magic/magic_start_effect.h"
#include "overlays/3253-00/interface/effect_manager.h"
#include "overlays/3253-00/system/battle_setup.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_sequencer.h"
#include "overlays/3253-00/magic/gremlin_lair_object.h"

class BattleActor;
struct BattleIndexedData;

float func_004E7600(void* object0, void* object1);

/**
 * @brief Open the gate of Gremlin Lair in front of the caster. The level of the spell gives the number of creatures.
 * @param script Spell script.
 */
void create_gremlin_lair_gate(void* script)
{
    FieldVec4A position;
    FieldVec4A direction;
    s32 creature_count;
    BattleMagicScript* self = (BattleMagicScript*)script;
    BattleGremlinLairGate* gate = new (109, D_3E8C00) BattleGremlinLairGate;

    if (gate != 0)
    {
        s32 target_actor = (s32)self->targets[0];
        BattleActor* caster = self->caster;
        gate->target = (void*)target_actor;
        gate->attacker = caster;
        ((BattleEffectOwner*)&gate->pool)->link_owner();
        gate->attack_kind = 0;
        gate->attack_index = 7;
        gate->unk458[0] = 0;
        s32 level = self->caster->get_ability_mastery(7);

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
        func_004E7600(((u8*)&caster->rotation), &direction);
        vu0_move_along_xyz_vf4(&position, ((u8*)&caster->position), &direction, 100.0f + caster->radius);
        void* file_index = ((u8*)&self->data);
        position.y -= 200.0f;
        gate->position = position;
        gate->file_index = (s32)file_index;
        gate->living_count = (Battle38C150Object9*)((s32)&self->step_count);
        self->step_count++;
        u8 has_failed = 1;

        if (gate->load((void*)(battle_get_indexed_entry((BattleIndexedData*)file_index, (s32)0)),
                              battle_get_indexed_entry((BattleIndexedData*)file_index, (s32)1), 0, 0) &
            0xFF)
        {
            s32 slot = battle_add_effect((Battle243E90Object3*)(g_battle->app->effects), gate, 1, 2);

            if (slot >= 0)
            {
                if (self->state.is_chained != 0)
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
            func_0013DAA0(0);
        }
    }

    if (gate == 0)
    {
        battle_show_debug_text(new (190, D_3E8C00) BattleDebugText, D_3E8C10);
    }

    if (self->state.is_file_borrowed == 0)
    {
        self->sequencer = (BattleSequencer*)(int)battle_start_sequencer(self->caster, (void*)battle_get_indexed_entry(&self->data, (s32)0xC));

        if (self->sequencer == 0)
        {
            battle_show_debug_text(new (195, D_3E8C00) BattleDebugText, D_3E8C30);
        }
    }
}

/**
 * @brief Run the spell Gremlin Lair. It ends when the gate and all creatures are gone; the caster is free after 180 ticks.
 * @param self Spell script.
 */
void update_gremlin_lair_spell(BattleMagicScript* self)
{
    if (g_battle->status->pause_flags == 0)
    {
        switch (self->step)
        {
        case 0:
            if (self->state.is_file_borrowed == 0)
            {
                create_magic_start_rings(self, 3.0f);
            }

            create_gremlin_lair_gate(self);
            self->step = 2;
            break;
        case 2:
            if (self->state.is_caster_free != 0 && self->step_count == 0)
            {
                self->state.is_finished = 1;
                self->file_index = 0;
                self->state.is_running = 0;
            }

            break;
        default:
            self->step = 2;
            break;
        }

        if (self->state.is_caster_free == 0)
        {
            float time = self->timer;
            time += g_frame_ticks;

            if (!(time < 180.0f))
            {
                self->state.is_caster_free = 1;
            }

            self->timer = time;
        }
    }
}
