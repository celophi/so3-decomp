#include "overlays/3253-00/magic/lightning_bind.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_sequencer.h"
#include "overlays/3253-00/characters/vibration_sound_sequencer.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/interface/effect_manager.h"
#include "overlays/3253-00/magic/lightning_blast_object.h"
#include "overlays/3253-00/magic/magic_start_effect.h"
#include "overlays/3253-00/system/battle_setup.h"

class BattleActor;
class BattleEffect;

struct Battle3AE190Object;

float func_004E7600(void* object0, void* object1);

class Battle386850Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual s32 func_slot1C();
};

class Battle386850Object2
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

    virtual void func_slot54();

    virtual void func_slot58();

    virtual void func_slot5C();

    virtual void func_slot60();

    u8 unk04[0x5D];
    u8 unk61;
    u8 unk62[0x3A];
    float unk9c;
    u8 unka0[0xC];
    float unkac;
    u8 unkb0[0xC];
    float unkbc;
};

/**
 * @brief Shoot the lightning of Lightning Blast from the hand of the caster toward the first target.
 * @param self Spell script.
 */
void create_lightning_blast(BattleMagicScript* self)
{
    FieldVec4A position;
    FieldVec4A goal;
    FieldVec4A direction;
    BattleLightningBlast* blast = new (133, D_3E88F0) BattleLightningBlast;

    if (blast != 0)
    {
        Battle386850Object2* hand = (Battle386850Object2*)self->caster->control_joint2;

        if (hand == 0)
        {
            func_115C20(136, D_3E88F0, 0x18A88, 0, 0, 0, 0);
        }

        if (hand->unk61 == 0)
        {
            hand->func_slot60();
        }

        position.x = hand->unk9c;
        position.y = hand->unkac;
        position.z = hand->unkbc;
        position.w = 1.0f;
        BattleActorBody* target_actor = (BattleActorBody*)self->targets[0];
        goal = target_actor->position;
        goal.y -= 0.5f * target_actor->height;
        func_004E7600(((u8*)&self->caster->rotation), &direction);
        turn_direction_by_yaw_pitch(&position, &goal, (Battle3AE190Object*)&direction, 0.5235988f, 0.7853982f);
        direction.w = 0.0f;
        position.x += 20.0f * direction.x;
        position.z += 20.0f * direction.z;
        blast->direction = direction;
        blast->position = position;
        blast->target = (BattleActor*)target_actor;
        blast->caster = self->caster;
        blast->attack_kind = 0;
        blast->attack_index = 4;
        blast->texture = battle_get_indexed_entry(&self->data, 0);
        bool has_failed = true;

        if (((Battle386850Object*)blast)->func_slot1C() != 0)
        {
            s32 slot = battle_add_effect((Battle243E90Object3*)(g_battle->app->effects), blast, 1, 2);

            if (slot >= 0)
            {
                self->effects[0].slot = slot;
                has_failed = false;
                self->effects[0].pool = 2;
            }
        }

        if (has_failed)
        {
            blast->destroy();
            blast = 0;
            FlushCache(0);
        }
    }

    self->effects[0].effect = (BattleEffect*)blast;

    if (blast == 0)
    {
        battle_show_debug_text(new (185, D_3E88F0) BattleDebugText, D_3E8910);
    }

    self->sequencer = battle_start_sequencer(self->caster, (void*)battle_get_indexed_entry(&self->data, 1));

    if (self->sequencer == 0)
    {
        battle_show_debug_text(new (189, D_3E88F0) BattleDebugText, D_3E8930);
    }
}

/**
 * @brief Run the spell Lightning Blast. It ends when the lightning is over; the caster is free after 45 ticks.
 * @param self Spell script.
 */
void update_lightning_blast_spell(BattleMagicScript* self)
{
    if (g_battle->status->pause_flags == 0)
    {
        switch (self->step)
        {
        case 0:
            self->step = 1;

            if (self->unkd6_bits.has_experience_bonus == 0)
            {
                create_magic_start_rings(self, 0.75f);
            }
            else
            {
                self->unkd6_bits.overrides_silent_hit = 1;
            }

            create_lightning_blast(self);
            break;
        case 1:
            if (self->sequencer != 0)
            {
                float sequence_time = self->second_timer + g_frame_ticks;
                self->second_timer = sequence_time;

                if (!(sequence_time < 35.0f))
                {
                    void* sequencer = self->sequencer;

                    if (sequencer != 0)
                    {
                        schedule_sequencer_release(g_battle->app->sequencers, sequencer, 20);
                        self->sequencer = 0;
                    }
                }
            }

            BattleLightningBlast* blast = (BattleLightningBlast*)self->effects[0].effect;

            if (blast != 0 && blast->is_finished != 0)
            {
                battle_remove_effect((Battle2440D0Object3*)g_battle->app->effects, self->effects[0].pool, self->effects[0].slot);
                self->effects[0].effect = 0;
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
            float time = self->timer + g_frame_ticks;
            self->timer = time;

            if (!(time < 45.0f))
            {
                self->unkd6_bits.overrides_silent_hit = 1;
            }
        }
    }
}
