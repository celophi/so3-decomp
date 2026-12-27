#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_effect_body.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/effect_owner.h"
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3454-00/skills/cliff.h"
#include "overlays/3454-00/skills/might_discharge_object.h"
#include "overlays/3454-00/system/battle_setup.h"

struct BattleIndexedData;

class BattleMightDischargeEffect;

struct Battle2DE1B0ObjectBase
{
    u8 unk00[0x18];
};

class Battle2DE1B0Object : public Battle2DE1B0ObjectBase
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();
};

/** @brief Destroy the effect with its glows and light. */
BattleMightDischargeEffect::~BattleMightDischargeEffect()
{
    for (s32 i = 0; i < 2; i++)
    {
        s32 glow = glows[i];

        if (glow != 0)
        {
            ((Battle2DE1B0Object*)(glow + 0x820))->func_slot0C();
            glows[i] = 0;
        }
    }

    BattleObject* light = this->light;

    if (light != 0)
    {
        light->destroy();
        this->light = 0;
    }
}

/**
 * @brief Stop Might Discharge early. The effect only fades if the charge is not complete.
 */
void BattleCliffActor::stop_cliff_might_discharge()
{
    ability_active = 0;
    release_sequencer(3);

    if (g_battle->status->phase <= 5)
    {
        BattleMightDischargeEffect* effect = (BattleMightDischargeEffect*)skill_effect.object;

        if (effect != 0)
        {
            bool is_loaded = skill_effect.is_registered();

            if (is_loaded && effect->state == 0)
            {
                effect->unk36e = 1;
                effect->advances_motion = 0;
                stop_effect_emitters(&effect->pool);

                if (!(effect->timer < 14.0f))
                {
                    effect->wave_filter = (void*)((s32)lib_find_named_entry((LibEntryManager*)effect->model, g_sp_wave_filter01_text));
                }

                effect->timer = 0.0f;
            }

            skill_effect.clear();
        }
    }
    else
    {
        skill_effect.object = 0;
    }
}

/**
 * @brief Run Cliff's Might Discharge: play the motion and create the effect that does the damage.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void BattleCliffActor::update_cliff_might_discharge()
{
    FieldVec4A rotation;
    FieldVec4A position;

    switch (action_step)
    {
    case 0:
        ability_active = 1;
        set_motion(find_ability_slot(this->ability) * 8 + 0xB8, 0.0f, 0, 0);
        action_step++;
        release_sequencer(3);

        void* data_or_effects = &ability_data[find_ability_slot(this->ability)];
        sequencer = battle_start_sequencer(this, (void*)battle_get_indexed_entry((BattleIndexedData*)data_or_effects, 5));
        BattleMightDischargeEffect* new_effect = new (0) BattleMightDischargeEffect;
        BattleMightDischargeEffect* effect = new_effect;

        if (effect != 0)
        {
            effect->set_actors(target, this);
            s32 ability = this->ability;
            effect->set_attack(2, ability);
            effect->rotation = rotation = this->rotation;
            effect->position = position = this->position;
            s32 shape_start = battle_get_indexed_entry((BattleIndexedData*)data_or_effects, 2);
            s32 shape_data = battle_copy_aligned(shape_start, battle_get_indexed_entry((BattleIndexedData*)data_or_effects, 3) - shape_start);
            bool has_failed = 1;

            if (shape_data != 0)
            {
                if (effect->load((void*)battle_get_indexed_entry((BattleIndexedData*)data_or_effects, 0),
                                        battle_get_indexed_entry((BattleIndexedData*)data_or_effects, 1), shape_data, 1) &
                    0xFF)
                {
                    s32 slot;
                    BattleEffectManager* effects = g_battle->app->effects;
                    slot = effects->add(effect, 1, 2);

                    if (slot >= 0)
                    {
                        float chain_rate = from_sixteenths(get_chain_bonus());
                        has_failed = 0;
                        effect->power_rate = chain_rate;
                        effect->pool = 2;
                        effect->slot = slot;
                        skill_effect.pool = 2;
                        skill_effect.slot = slot;
                        skill_effect.serial = effects->get_serial(2, slot);
                    }
                }
            }

            if (has_failed)
            {
                effect->destroy();
                effect = 0;
                FlushCache(0);
            }
        }

        skill_effect.object = effect;
        break;
    default:
        if (motion_player.is_finished())
        {
            ability_active = 0;
            skill_effect.object = 0;
            battle_actor_set_state((Battle2A0720Object4*)this, 0);
            release_sequencer(3);
        }

        break;
    }
}
