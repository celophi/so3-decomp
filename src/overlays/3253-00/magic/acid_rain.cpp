#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_sequencer.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3253-00/magic/acid_rain_object.h"
#include "overlays/3253-00/system/battle_setup.h"

struct Battle394790ObjectBase
{
    u8 unk00[0x18];
};

class Battle394790Object : public Battle394790ObjectBase
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();
};

/** @brief Let go of the smoke of the rain. */
BattleAcidRainEffect::~BattleAcidRainEffect()
{
    s32 value250 = (s32)smoke;

    if (value250 != 0)
    {
        ((Battle394790Object*)(value250 + 0xD0))->func_slot0C();
        smoke = 0;
    }
}

/**
 * @brief Start the rain on the first target, with its sequence.
 */
void BattleMagicScript::create_acid_rain()
{
    BattleModelObject* target_actor = targets[0];
    BattleAcidRainEffect* effect = new (132, D_3E93B0) BattleAcidRainEffect;

    if (effect != 0)
    {
        effect->target = target_actor;
        effect->attacker = caster;
        static_cast<BattleEffectOwner&>(*effect).link_owner();
        effect->set_attack(0, SPELL_ACID_RAIN);
        bool has_failed = true;
        effect->smoke_data = battle_get_indexed_entry(&data, 1);

        if (effect->load((void*)battle_get_indexed_entry(&data, 0), 0, 0) & 0xFF)
        {
            s32 slot = g_battle->app->effects->add(effect, 1, 2);

            if (slot >= 0)
            {
                effects[0].slot = slot;
                effects[0].pool = 2;
                has_failed = false;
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

    if (effect == 0)
    {
        battle_show_debug_text(new (157, D_3E93B0) BattleDebugText, D_3E93C0);
    }

    sequencer = battle_start_sequencer(caster, (void*)battle_get_indexed_entry(&data, 2));

    if (sequencer == 0)
    {
        battle_show_debug_text(new (161, D_3E93B0) BattleDebugText, D_3E93E0);
    }

    BattleSequencer* sequencer = this->sequencer;

    if (sequencer != 0 && effect != 0)
    {
        sequencer->transform = effect->sound_emitter;
        sequencer->owns_transform = 0;
    }
}
