#include "overlays/3454-00/magic/raze_dead.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_sequencer.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/effect_owner.h"
#include "overlays/3454-00/interface/effect_manager.h"
#include "overlays/3454-00/magic/magic_start_effect.h"
#include "overlays/3454-00/system/battle_setup.h"

class BattleEffect;

/**
 * @brief Update the effect and apply the spell to the target after 140 ticks. Finish once the particles are gone.
 */
void BattleRazeDeadEffect::update()
{
    u8 pause_mask = unk2a4;
    BattleStatus* status = g_battle->status;

    if (has_missing_bits(status->pause_flags, pause_mask) || status->phase >= 9)
    {
        return;
    }

    func_003B2750((Battle3B2750Object11*)this);

    switch (state)
    {
    case 0:
        float time = timer + g_frame_ticks;
        timer = time;

        if (!(time < 140.0f))
        {
            state++;
            battle_apply_attack_hit(unk338, this->target, &position, attack_kind, attack_index, 0, 0x100, 0, 0);
        }

        break;
    case 1:
        if (battle_part_is_finished(&part_set))
        {
            stop_effect_emitters(&unk290);
            state++;
            return;
        }

        break;
    default:
        if (!has_live_particles((Battle3B5CC0Object7*)&unk290))
        {
            is_finished = 1;
        }

        break;
    }
}

/** @brief Destroy the object. */
BattleRazeDeadEffect::~BattleRazeDeadEffect()
{
}

class Battle3822C0Object2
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
    u8 unk70[0x20];
    FieldVec4A unk90;
    u8 unka0[0x1F0];
    s32 unk290;
    s32 unk294;
    u8 unk298[0x10];
    s32 unk2a8;
    u8 unk2ac[0x88];
    BattleModelObject* unk334;
    s32 unk338;
    u8 unk33c[0x1C];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0xC];
    s8 unk36c;
    u8 unk36d[0xEB];
    s8 unk458;
};

struct Battle3822C0Object3Base
{
    u8 unk00[0x18];
};

class Battle3822C0Object3 : public Battle3822C0Object3Base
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
};

/**
 * @brief Start the effect of Raze Dead on the first target. If it cannot be made, the spell is applied right away.
 * @param self Spell script.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void create_raze_dead_effect(BattleMagicScript* self)
{
    BattleModelObject* target_actor = self->targets[0];
    FieldVec4A position = target_actor->position;
    Battle3822C0Object2* made = (Battle3822C0Object2*)new (0) BattleRazeDeadEffect;
    Battle3822C0Object2* effect = made;

    if (effect != 0)
    {
        effect->unk334 = target_actor;
        effect->unk338 = (s32)(void*)self->caster;
        ((Battle3822C0Object3*)&effect->unk290)->func_slot2C();
        effect->unk358 = 0;
        effect->unk35c = 0x1B;
        effect->unk458 = 0;
        bool has_failed = 1;
        effect->unk60 = position;
        effect->unk90 = target_actor->rotation;

        if (effect->func_slot54(battle_get_indexed_entry(&self->data, 0), battle_get_indexed_entry(&self->data, 1), 0, 0) & 0xFF)
        {
            s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, effect, 1, 2);

            if (slot >= 0)
            {
                self->effects[0].slot = slot;
                self->effects[0].pool = 2;
                has_failed = 0;
                effect->unk290 = 2;
                effect->unk294 = slot;
            }
        }

        if (has_failed)
        {
            effect->func_slot10();
            effect = 0;
            FlushCache(0);
        }
    }

    self->effects[0].effect = (BattleEffect*)effect;

    if (effect == 0)
    {
        battle_apply_attack_hit((void*)self->caster, target_actor, &position, 0, 0x1B, 0, 0x100, 0, 0);
    }

    self->sequencer = (BattleSequencer*)(s32)battle_start_sequencer(target_actor, (void*)battle_get_indexed_entry(&self->data, 2));
}

/**
 * @brief Run the spell Raze Dead. It ends when its effect is over; the caster is free after 60 ticks.
 * @param self Spell script.
 */
void update_raze_dead_spell(BattleMagicScript* self)
{
    if (g_battle->status->pause_flags == 0)
    {
        switch (self->step)
        {
        case 0:
            create_magic_start_rings(self, 0, 1.0f);
            create_raze_dead_effect(self);
            self->step = 1;
            break;
        case 1:
            u8 is_finished = 1 & 0xFF;
            BattleEffect* effect = self->effects[0].effect;

            if (effect != 0)
            {
                if (effect->is_finished == 0)
                {
                    is_finished = 0;
                }
                else
                {
                    battle_remove_effect((Battle2440D0Object3*)g_battle->app->effects, self->effects[0].pool, self->effects[0].slot);
                    self->effects[0].effect = 0;
                }
            }

            if (!!is_finished)
            {
                self->step = 2;
            }

            break;
        case 2:
            if (self->unkd6_bits.overrides_silent_hit != 0)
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

            if (!(time < 60.0f))
            {
                self->unkd6_bits.overrides_silent_hit = 1;
            }

            self->timer = time;
        }
    }
}
