#include "overlays/3253-00/magic/acid_rain.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_sequencer.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/interface/effect_manager.h"
#include "overlays/3253-00/magic/acid_rain_object.h"
#include "overlays/3253-00/system/battle_setup.h"

class LibTransform;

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
 * @param self Spell script.
 */
void create_acid_rain(BattleMagicScript* self)
{
    BattleModelObject* target_actor = self->targets[0];
    BattleAcidRainEffect* effect = new (132, D_3E93B0) BattleAcidRainEffect;

    if (effect != 0)
    {
        effect->target = target_actor;
        effect->unk338 = self->caster;
        static_cast<BattleEffectOwner&>(*effect).link_owner();
        effect->attack_kind = 0;
        effect->attack_index = 28;
        bool has_failed = true;
        effect->smoke_data = battle_get_indexed_entry(&self->data, 1);

        if (effect->load((void*)battle_get_indexed_entry(&self->data, 0), 0, 0) & 0xFF)
        {
            s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, effect, 1, 2);

            if (slot >= 0)
            {
                self->effects[0].slot = slot;
                self->effects[0].pool = 2;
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

    self->effects[0].effect = (BattleEffect*)effect;

    if (effect == 0)
    {
        battle_show_debug_text(new (157, D_3E93B0) BattleDebugText, D_3E93C0);
    }

    self->sequencer = battle_start_sequencer(self->caster, (void*)battle_get_indexed_entry(&self->data, 2));

    if (self->sequencer == 0)
    {
        battle_show_debug_text(new (161, D_3E93B0) BattleDebugText, D_3E93E0);
    }

    BattleSequencer* sequencer = self->sequencer;

    if (sequencer != 0 && effect != 0)
    {
        sequencer->transform = (LibTransform*)effect->sound_emitter;
        sequencer->owns_transform = 0;
    }
}
