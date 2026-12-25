#include "overlays/3454-00/magic/thunder_flare.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_sequencer.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/interface/effect_manager.h"
#include "overlays/3454-00/magic/magic_start_effect.h"
#include "overlays/3454-00/magic/thunder_flare_object.h"
#include "overlays/3454-00/system/battle_setup.h"

class Battle37E5E0Object3;
class BattleActor;
class BattleEffect;

struct Battle2440D0Object3;

struct Battle37FD20ObjectBase
{
    u8 unk00[0x18];
};

class Battle37FD20Object : public Battle37FD20ObjectBase
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();
};

struct Battle37FD20Object2Base
{
    u8 unk00[0xC];
};

class Battle37FD20Object2 : public Battle37FD20Object2Base
{
public:
    virtual void func_slot08(s32 value0);
};

struct Battle37FD20Object3Base
{
    u8 unk00[0xC];
};

class Battle37FD20Object3 : public Battle37FD20Object3Base
{
public:
    virtual void func_slot08(s32 value0);
};

struct Battle37FD20Object4Base
{
    u8 unk00[0xC];
};

class Battle37FD20Object4 : public Battle37FD20Object4Base
{
public:
    virtual void func_slot08(s32 value0);
};

/** @brief Let go of the glow, the thunder, the bolts, the sparks and the light of Thunder Flare. */
BattleThunderFlareEffect::~BattleThunderFlareEffect()
{
    s32 value470 = (s32)glow;

    if (value470 != 0)
    {
        ((Battle37FD20Object*)(value470 + 0x820))->func_slot0C();
        glow = 0;
    }

    Battle37FD20Object2* target = inner_thunder;

    if (target != 0)
    {
        target->func_slot08(1);
    }

    inner_thunder = 0;
    Battle37FD20Object3* target2 = bolts;

    if (target2 != 0)
    {
        target2->func_slot08(1);
    }

    bolts = 0;
    Battle37FD20Object4* target3 = sparks;

    if (target3 != 0)
    {
        target3->func_slot08(1);
    }

    sparks = 0;
    Battle37E5E0Object3* target4 = light;

    if (target4 != 0)
    {
        target4->func_slot10();
        light = 0;
    }

    FlushCache(0);
}

class Battle37FE70Object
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

    u8 unk04[0x28C];
    u8 unk290[24];
    s32 unk2a8;
    u8 unk2ac[0x88];
    s32 unk334;
    BattleActor* unk338;
    u8 unk33c[0x1C];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0xC];
    s8 unk36c;
    u8 unk36d[0x27];
    float unk394;
    u8 unk398[0xD8];
    s32 unk470;
    s32 unk474;
    s32 unk478;
    s32 unk47c;
    s32 unk480;
    s32 unk484;
    u8 unk488[0x4];
    u8 unk48c[8];
    s8 unk494;
};

struct Battle37FE70Object2Base
{
    u8 unk00[0x18];
};

class Battle37FE70Object2 : public Battle37FE70Object2Base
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
 * @brief Start the ball of lightning of Thunder Flare on the first target.
 * @param self Spell script.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void create_thunder_flare(BattleMagicScript* self)
{
    Battle37FE70Object* made = (Battle37FE70Object*)new (0) BattleThunderFlareEffect;
    Battle37FE70Object* effect = made;

    if (effect != 0)
    {
        effect->unk334 = (s32)(void*)self->targets[0];
        effect->unk338 = self->caster;
        ((Battle37FE70Object2*)effect->unk290)->func_slot2C();
        effect->unk358 = 0;
        effect->unk35c = 2;
        s32 shape_entry = battle_get_indexed_entry(&self->data, 2);
        s32 shape_data = battle_copy_aligned(shape_entry, battle_get_indexed_entry(&self->data, 3) - shape_entry);
        bool has_failed = 1;

        if (effect->func_slot54(battle_get_indexed_entry(&self->data, 0), battle_get_indexed_entry(&self->data, 1), shape_data, 1) & 0xFF)
        {
            void* image_data = (void*)battle_get_indexed_entry(&self->data, 4);
            effect->unk484 = battle_get_indexed_entry(&self->data, 3);
            ((LibChunkData*)effect->unk48c)->func_00456D60((LibResourceChunkHeader*)image_data);
            s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, effect, 1, 2);

            if (slot >= 0)
            {
                if (self->unkd6_bits.touches_ground != 0)
                {
                    effect->unk394 = from_sixteenths(self->caster->get_chain_bonus());
                }

                self->effects[0].slot = slot;
                has_failed = 0;
                self->effects[0].pool = 2;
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
    self->sequencer = (BattleSequencer*)(s32)battle_start_sequencer(self->targets[0], (void*)battle_get_indexed_entry(&self->data, 5));
}

/**
 * @brief Run the spell Thunder Flare. It ends when the effect is over; the caster is free after 150 ticks.
 * @param self Spell script.
 */
void update_thunder_flare_spell(BattleMagicScript* self)
{
    if (g_battle->status->pause_flags == 0)
    {
        switch (self->step)
        {
        case 0:
            create_magic_start_rings(self, 0, 2.5f);
            create_thunder_flare(self);
            self->step = 1;
            break;
        case 1:
            BattleEffect* effect = self->effects[0].effect;

            if (effect != 0)
            {
                if (effect->is_finished != 0 || g_battle->status->phase >= 6)
                {
                    battle_remove_effect((Battle2440D0Object3*)g_battle->app->effects, self->effects[0].pool, self->effects[0].slot);
                    self->effects[0].effect = 0;
                    self->step = 2;
                }
            }
            else
            {
                self->step = 2;
            }

            break;
        case 2:
            if (self->unkd6_bits.overrides_silent_hit == 0)
            {
                if (g_battle->status->phase >= 6)
                {
                    goto block_16;
                }
            }
            else
            {
            block_16:
                self->unkd6_bits.slows_in_air = 1;
                self->file_index = 0;
                self->unkd6_bits.ignores_invincibility = 0;
            }

            break;
        }

        if (self->unkd6_bits.overrides_silent_hit == 0)
        {
            float time = self->timer + g_frame_ticks;
            self->timer = time;

            if (!(time < 150.0f))
            {
                self->unkd6_bits.overrides_silent_hit = 1;
            }
        }
    }
}
