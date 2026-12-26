#include "overlays/3253-00/magic/thunder_flare.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_sequencer.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/interface/effect_manager.h"
#include "overlays/3253-00/magic/magic_start_effect.h"
#include "overlays/3253-00/magic/thunder_flare_object.h"
#include "overlays/3253-00/system/battle_setup.h"

class Battle37E5E0Object3;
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

/**
 * @brief Start the ball of lightning of Thunder Flare on the first target.
 */
void BattleMagicScript::create_thunder_flare()
{
    BattleThunderFlareEffect* effect = new (128, D_3E83B0) BattleThunderFlareEffect;

    if (effect != 0)
    {
        effect->target = targets[0];
        effect->attacker = caster;
        static_cast<BattleEffectOwner&>(*effect).link_owner();
        effect->attack_kind = 0;
        effect->attack_index = 2;
        s32 shape_data = battle_get_indexed_entry(&data, 2);
        shape_data = battle_copy_aligned(shape_data, battle_get_indexed_entry(&data, 3) - shape_data);
        bool has_failed = true;

        if (effect->load((void*)battle_get_indexed_entry(&data, 0), battle_get_indexed_entry(&data, 1), shape_data, 1) & 0xFF)
        {
            void* image_data = (void*)battle_get_indexed_entry(&data, 4);
            effect->thunder_texture = battle_get_indexed_entry(&data, 3);
            ((LibChunkData*)effect->thunder_image)->func_00456D60((LibResourceChunkHeader*)image_data);
            s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, effect, 1, 2);

            if (slot >= 0)
            {
                effects[0].slot = slot;
                has_failed = false;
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
        battle_show_debug_text(new (159, D_3E83B0) BattleDebugText, D_3E83D0);
    }

    this->sequencer = battle_start_sequencer(caster, (void*)battle_get_indexed_entry(&data, 5));

    if (this->sequencer == 0)
    {
        battle_show_debug_text(new (163, D_3E83B0) BattleDebugText, D_3E83F0);
    }

    BattleSequencer* sequencer = this->sequencer;

    if (sequencer != 0 && effect != 0)
    {
        sequencer->transform = effect->sound_emitter;
        sequencer->owns_transform = 0;
    }
}

/**
 * @brief Run the spell Thunder Flare. It ends when the effect is over; the caster is free after 150 ticks.
 */
void BattleMagicScript::update_thunder_flare_spell()
{
    if (g_battle->status->pause_flags == 0)
    {
        switch (step)
        {
        case 0:
            ::create_magic_start_rings(this, 2.5f);
            create_thunder_flare();
            step = 1;
            break;
        case 1:
            BattleEffect* effect = effects[0].effect;

            if (effect != 0)
            {
                if (effect->is_finished != 0 || g_battle->status->phase >= 6)
                {
                    battle_remove_effect((Battle2440D0Object3*)g_battle->app->effects, effects[0].pool, effects[0].slot);
                    effects[0].effect = 0;
                    step = 2;
                }
            }
            else
            {
                step = 2;
            }

            break;
        case 2:
            if (!(state.is_caster_free == 0) || g_battle->status->phase >= 6)
            {
                state.is_finished = 1;
                file_index = 0;
                state.is_running = 0;
            }

            break;
        }

        if (state.is_caster_free == 0)
        {
            float time = timer + g_frame_ticks;
            timer = time;

            if (!(time < 150.0f))
            {
                state.is_caster_free = 1;
            }
        }
    }
}
