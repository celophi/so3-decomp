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

class Battle389930Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20();

    virtual void func_slot24();

    virtual void func_slot28();

    virtual void func_slot2C();

    virtual void func_slot30();

    virtual void func_slot34();

    virtual void func_slot38();

    virtual void func_slot3C();

    virtual void func_slot40();

    virtual void func_slot44();

    virtual void func_slot48();

    virtual void func_slot4C();

    virtual void func_slot50();

    virtual u8 func_slot54(s32 value0, s32 value1, s32 value2, s32 value3);

    u8 unk04[0x5C];
    FieldVec4A unk60;
    u8 unk70[0x220];
    s32 unk290;
    s32 unk294;
    u8 unk298[0x10];
    s32 unk2a8;
    u8 unk2ac[0x88];
    s32 unk334;
    BattleActor* unk338;
    u8 unk33c[0x1C];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0x28];
    float unk394;
    u8 unk398[0xBC];
    s8 unk458;
    u8 unk459[0x7];
    s32 unk460;
    s32 unk464;
    u8 unk468[0x4];
    s32 unk46c;
    float unk470;
};

class Battle389930Object3
{
public:
    u8 unk00[0x18];

    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20();

    virtual void func_slot24();

    virtual void func_slot28();

    virtual void func_slot2C();
};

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
    Battle389930Object* gate = (Battle389930Object*)new (109, D_3E8C00) BattleGremlinLairGate;

    if (gate != 0)
    {
        s32 target_actor = (s32)self->targets[0];
        BattleActor* caster = self->caster;
        gate->unk334 = target_actor;
        gate->unk338 = caster;
        ((Battle389930Object3*)&gate->unk290)->func_slot2C();
        gate->unk358 = 0;
        gate->unk35c = 7;
        gate->unk458 = 0;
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

        gate->unk46c = creature_count;
        gate->unk470 = 40.0f / creature_count;
        func_004E7600(((u8*)&caster->rotation), &direction);
        vu0_move_along_xyz_vf4(&position, ((u8*)&caster->position), &direction, 100.0f + caster->radius);
        void* file_index = ((u8*)&self->data);
        position.y -= 200.0f;
        gate->unk60 = position;
        gate->unk460 = (s32)file_index;
        gate->unk464 = (s32)&self->step_count;
        self->step_count++;
        u8 has_failed = 1;

        if (gate->func_slot54(battle_get_indexed_entry((BattleIndexedData*)file_index, (s32)0),
                              battle_get_indexed_entry((BattleIndexedData*)file_index, (s32)1), 0, 0) &
            0xFF)
        {
            s32 slot = battle_add_effect((Battle243E90Object3*)(g_battle->app->effects), gate, 1, 2);

            if (slot >= 0)
            {
                if (self->unkd6_bits.touches_ground != 0)
                {
                }

                gate->unk290 = 2;
                has_failed = 0;
                gate->unk294 = slot;
            }
        }

        if (has_failed)
        {
            gate->func_slot10();
            gate = 0;
            func_0013DAA0(0);
        }
    }

    if (gate == 0)
    {
        battle_show_debug_text(new (190, D_3E8C00) BattleDebugText, D_3E8C10);
    }

    if (self->unkd6_bits.has_experience_bonus == 0)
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
            if (self->unkd6_bits.has_experience_bonus == 0)
            {
                create_magic_start_rings(self, 3.0f);
            }

            create_gremlin_lair_gate(self);
            self->step = 2;
            break;
        case 2:
            if (self->unkd6_bits.overrides_silent_hit != 0 && self->step_count == 0)
            {
                self->unkd6_bits.slows_in_air = 1;
                self->file_index = 0;
                self->unkd6_bits.ignores_invincibility = 0;
            }

            break;
        default:
            self->step = 2;
            break;
        }

        if (self->unkd6_bits.overrides_silent_hit == 0)
        {
            float time = self->timer;
            time += g_frame_ticks;

            if (!(time < 180.0f))
            {
                self->unkd6_bits.overrides_silent_hit = 1;
            }

            self->timer = time;
        }
    }
}
