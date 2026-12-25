#include "overlays/3454-00/magic/lightning_bind.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_sequencer.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/interface/effect_manager.h"
#include "overlays/3454-00/magic/magic_start_effect.h"
#include "overlays/3454-00/system/battle_setup.h"

class BattleActor;
class BattleEffect;

struct Battle3AE190Object;

float func_004CCBE0(void* object0, void* object1);

class Battle386850Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual s32 func_slot1C();

    s32 unk04;
    s32 unk08;
    u8 unk0c[0x2];
    s8 unk0e;
    s8 unk0f;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1c;
    s32 unk20;
    u8 unk24[0x1];
    s8 unk25;
    u8 unk26[0xA];
    FieldVec4A unk30;
    FieldVec4A unk40;
    BattleActor* unk50;
    BattleActorBody* unk54;
    s32 unk58;
    s32 unk5c;
    float unk60;
    s32 unk64;
    s32 unk68;
    float unk6c;
    s8 unk70;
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
    void* allocated = (void*)func_00100AC0(0x80, 0);
    Battle386850Object* blast = (Battle386850Object*)allocated;

    if (allocated != 0)
    {
        *(s32*)((u8*)blast) = (s32)D_15BE40;
        *(s32*)((u8*)blast) = (s32)D_15BE50;
        blast->unk04 = 0;
        blast->unk08 = 0;
        *(s32*)((u8*)blast) = (s32)D_15BE60;
        blast->unk0e = 0;
        blast->unk0f = 0;
        blast->unk10 = 0;
        *(s32*)((u8*)blast) = (s32)D_15ED70;
        blast->unk14 = -1;
        blast->unk18 = -1;
        blast->unk1c = 0;
        blast->unk20 = 0;
        blast->unk25 = 0;
        *(s32*)((u8*)blast) = (s32)D_16C3B0;
        blast->unk5c = 0;
        blast->unk60 = 6.0f;
        blast->unk6c = 1.0f;
        blast->unk70 = 0;
    }

    if (blast != 0)
    {
        Battle386850Object2* hand = (Battle386850Object2*)self->caster->control_joint2;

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
        func_004CCBE0(((u8*)&self->caster->rotation), &direction);
        turn_direction_by_yaw_pitch(&position, &goal, (Battle3AE190Object*)&direction, 0.5235988f, 0.7853982f);
        direction.w = 0.0f;
        position.x += 20.0f * direction.x;
        position.z += 20.0f * direction.z;
        blast->unk40 = direction;
        blast->unk30 = position;
        blast->unk54 = target_actor;
        blast->unk50 = self->caster;
        blast->unk64 = 0;
        blast->unk68 = 4;
        blast->unk58 = battle_get_indexed_entry(&self->data, (s32)0);
        bool has_failed = 1;

        if (blast->func_slot1C() != 0)
        {
            s32 slot = battle_add_effect((Battle243E90Object3*)(g_battle->app->effects), blast, 1, 2);

            if (slot >= 0)
            {
                if (self->unkd6_bits.touches_ground != 0)
                {
                    blast->unk6c = from_sixteenths(self->caster->get_chain_bonus());
                }

                self->effects[0].slot = slot;
                has_failed = 0;
                self->effects[0].pool = 2;
            }
        }

        if (has_failed)
        {
            blast->func_slot10();
            blast = 0;
            func_00121FE0(0);
        }
    }

    self->effects[0].effect = (BattleEffect*)blast;
    self->sequencer = (BattleSequencer*)(int)battle_start_sequencer(self->caster, (void*)battle_get_indexed_entry(&self->data, (s32)1));
}

struct Battle386B50Object2
{
    u8 unk00[0x70];
    u8 unk70;
};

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
            LibCharacterRecord* record = (LibCharacterRecord*)((s32)self->caster->record + 0);
            s32 character_id = record->character_id;

            if (self->unkd6_bits.has_experience_bonus == 0 || character_id != 2)
            {
                create_magic_start_rings(self, 0, 0.75f);
            }

            if (self->unkd6_bits.has_experience_bonus != 0)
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

            Battle386B50Object2* blast = (Battle386B50Object2*)self->effects[0].effect;

            if (blast != 0 && blast->unk70 != 0)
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
