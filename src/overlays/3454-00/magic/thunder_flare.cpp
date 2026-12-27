#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_sequencer.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3454-00/magic/thunder_flare_object.h"
#include "overlays/3454-00/system/battle_setup.h"
#include "overlays/3454-00/effects/spark_object.h"
#include "overlays/3454-00/effects/thunder_object.h"

class LibLight;

class BattleActor;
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
    LibLight* target4 = light;

    if (target4 != 0)
    {
        target4->destroy();
        light = 0;
    }

    FlushCache(0);
}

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
void BattleMagicScript::create_thunder_flare()
{
    BattleThunderFlareEffect* made = (BattleThunderFlareEffect*)new (0) BattleThunderFlareEffect;
    BattleThunderFlareEffect* effect = made;

    if (effect != 0)
    {
        effect->target = (void*)((s32)(void*)targets[0]);
        effect->attacker = caster;
        ((Battle37FE70Object2*)&effect->pool)->func_slot2C();
        effect->attack_kind = 0;
        effect->attack_index = 2;
        s32 shape_entry = battle_get_indexed_entry(&data, 2);
        s32 shape_data = battle_copy_aligned(shape_entry, battle_get_indexed_entry(&data, 3) - shape_entry);
        bool has_failed = 1;

        if (effect->load((void*)battle_get_indexed_entry(&data, 0), battle_get_indexed_entry(&data, 1), shape_data, 1) & 0xFF)
        {
            void* image_data = (void*)battle_get_indexed_entry(&data, 4);
            effect->thunder_texture = battle_get_indexed_entry(&data, 3);
            ((LibChunkData*)effect->thunder_image)->func_00456D60((LibResourceChunkHeader*)image_data);
            s32 slot = g_battle->app->effects->add(effect, 1, 2);

            if (slot >= 0)
            {
                if (state.is_chained != 0)
                {
                    effect->power_rate = from_sixteenths(caster->get_chain_bonus());
                }

                effects[0].slot = slot;
                has_failed = 0;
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

    effects[0].effect = (BattleEffect*)effect;
    sequencer = (BattleSequencer*)(s32)battle_start_sequencer(targets[0], (void*)battle_get_indexed_entry(&data, 5));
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
            create_magic_start_rings(0, 2.5f);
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
