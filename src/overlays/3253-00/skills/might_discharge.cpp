#include "overlays/3454-00/battle_effect.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_effect_body.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/player_character.h"
#include "overlays/3253-00/characters/vibration_sound_sequencer.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/effects/effect_owner.h"
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3253-00/skills/cliff.h"
#include "overlays/3253-00/skills/might_discharge_object.h"
#include "overlays/3253-00/skills/skill_checks.h"
#include "overlays/3253-00/system/battle_setup.h"

struct BattleIndexedData;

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

            skill_effect.object = 0;
            skill_effect.pool = -1;
            skill_effect.slot = -1;
            skill_effect.serial = -1;
        }
    }
    else
    {
        skill_effect.object = 0;
    }
}

/**
 * @brief Run Cliff's Might Discharge: play the motion and create the effect that does the damage.
 * @param self Actor to work on.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void BattleCliffActor::update_cliff_might_discharge()
{
    switch (action_step)
    {
    case 0:
    {
        ability_active = 1;
        set_motion(find_ability_slot(ability) * 8 + 0xB8, 0.0f, 0, 0);
        action_step++;

        release_sequencer(3);

        BattleIndexedData* data = &ability_data[find_ability_slot(ability)];
        sequencer = battle_start_sequencer(this, (void*)battle_get_indexed_entry(data, 5));

        if (sequencer == 0)
        {
            battle_show_debug_text(new (56, g_might_discharge_cpp_name) BattleDebugText, g_might_discharge_sequencer_text);
        }

        BattleMightDischargeEffect* effect = new (59, g_might_discharge_cpp_name) BattleMightDischargeEffect;

        if (effect != 0)
        {
            effect->set_actors(target, this);
            effect->set_attack(2, ability);
            FieldVec4A rotation = this->rotation;
            effect->rotation = rotation;
            FieldVec4A position = this->position;
            effect->position = position;
            s32 shape_source = battle_get_indexed_entry(data, 2);
            s32 shape_data = battle_copy_aligned(shape_source, battle_get_indexed_entry(data, 3) - shape_source);
            bool has_failed = 1;

            if (shape_data != 0 && effect->load((void*)battle_get_indexed_entry(data, 0), battle_get_indexed_entry(data, 1), shape_data, 1) & 0xFF)
            {
                BattleEffectManager* manager = g_battle->app->effects;
                s32 slot = manager->add(effect, 1, 2);

                if (slot >= 0)
                {
                    effect->pool = 2;
                    has_failed = 0;
                    effect->slot = slot;
                    skill_effect.pool = 2;
                    skill_effect.slot = slot;
                    skill_effect.serial = manager->get_serial(2, slot);
                }
            }

            if (has_failed)
            {
                effect->destroy();
                effect = 0;
                FlushCache(0);
            }
        }

        if (effect == 0)
        {
            battle_show_debug_text(new (104, g_might_discharge_cpp_name) BattleDebugText, g_might_discharge_object_text);
        }

        skill_effect.object = effect;
        break;
    }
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
