#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_sequencer.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3253-00/magic/thunder_flare_object.h"
#include "overlays/3253-00/system/battle_setup.h"
#include "overlays/3253-00/effects/spark_object.h"
#include "overlays/3253-00/effects/thunder_object.h"

class Battle37E5E0Object3;
class BattleEffect;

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

/** @brief Let go of the glow, the thunder, the bolts, the sparks and the light of Thunder Flare. */
BattleThunderFlareEffect::~BattleThunderFlareEffect()
{
    s32 value470 = (s32)glow;

    if (value470 != 0)
    {
        ((Battle37FD20Object*)(value470 + 0x820))->func_slot0C();
        glow = 0;
    }

    delete inner_thunder;
    inner_thunder = 0;
    delete bolts;
    bolts = 0;
    delete sparks;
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
    BattleThunderFlareEffect* effect = new (128, g_thunder_flare_cpp_name) BattleThunderFlareEffect;

    if (effect != 0)
    {
        effect->target = targets[0];
        effect->attacker = caster;
        static_cast<BattleEffectOwner&>(*effect).link_owner();
        effect->set_attack(0, 2);
        s32 shape_data = battle_get_indexed_entry(&data, 2);
        shape_data = battle_copy_aligned(shape_data, battle_get_indexed_entry(&data, 3) - shape_data);
        bool has_failed = true;

        if (effect->load((void*)battle_get_indexed_entry(&data, 0), battle_get_indexed_entry(&data, 1), shape_data, 1) & 0xFF)
        {
            void* image_data = (void*)battle_get_indexed_entry(&data, 4);
            effect->thunder_texture = battle_get_indexed_entry(&data, 3);
            ((LibChunkData*)effect->thunder_image)->func_00456D60((LibResourceChunkHeader*)image_data);
            s32 slot = g_battle->app->effects->add(effect, 1, 2);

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
        battle_show_debug_text(new (159, g_thunder_flare_cpp_name) BattleDebugText, g_thunder_flare_object_text);
    }

    this->sequencer = battle_start_sequencer(caster, (void*)battle_get_indexed_entry(&data, 5));

    if (this->sequencer == 0)
    {
        battle_show_debug_text(new (163, g_thunder_flare_cpp_name) BattleDebugText, g_thunder_flare_sequencer_text);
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
            create_magic_start_rings(2.5f);
            create_thunder_flare();
            step = 1;
            break;
        case 1:
            BattleEffect* effect = effects[0].effect;

            if (effect != 0)
            {
                if (effect->is_finished != 0 || g_battle->status->phase >= 6)
                {
                    g_battle->app->effects->remove(effects[0].pool, effects[0].slot);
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
                file_data = 0;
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
