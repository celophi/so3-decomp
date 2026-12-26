#include "overlays/3253-00/magic/angel_feather.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/interface/effect_manager.h"
#include "overlays/3253-00/magic/angel_feather_object.h"
#include "overlays/3253-00/magic/magic_start_effect.h"
#include "overlays/3253-00/system/battle_setup.h"

class BattleEffect;

/**
 * @brief Start the effect of Angel Feather on every target and apply the spell to it.
 */
void BattleMagicScript::create_angel_feather_effects()
{
    for (s32 index = 0; index < target_count; index++)
    {
        BattleModelObject* target_actor = targets[index];
        FieldVec4A position = *(FieldVec4A*)&target_actor->sound_emitter->translation;
        BattleAngelFeatherEffect* effect = new (137, D_3E9310) BattleAngelFeatherEffect;

        if (effect != 0)
        {
            effect->target = target_actor;
            effect->attacker = caster;
            static_cast<BattleEffectOwner&>(*effect).link_owner();
            effect->attack_kind = 0;
            effect->attack_index = 0x17;
            bool has_failed = true;
            effect->position = position;
            effect->unk458[0] = 0;

            if (effect->load((void*)battle_get_indexed_entry(&data, 0), battle_get_indexed_entry(&data, 1), 0, 0) & 0xFF)
            {
                s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, effect, 1, 2);

                if (slot >= 0)
                {
                    effects[index].slot = slot;
                    has_failed = false;
                    effects[index].pool = 2;
                }
            }

            if (has_failed)
            {
                effect->destroy();
                effect = 0;
                FlushCache(0);
            }
        }

        effects[index].effect = effect;

        if (effect == 0)
        {
            battle_show_debug_text(new (164, D_3E9310) BattleDebugText, D_3E9330);
        }

        battle_apply_attack_hit((void*)caster, target_actor, &position, 0, 0x17, 0, 0x100, 0, 0);
    }

    sequencer = battle_start_sequencer(caster, (void*)battle_get_indexed_entry(&data, 2));

    if (sequencer == 0)
    {
        battle_show_debug_text(new (171, D_3E9310) BattleDebugText, D_3E9350);
    }
}

/**
 * @brief Run the spell Angel Feather. It ends when the effects of all targets are over; the caster is free after 60 ticks.
 */
void BattleMagicScript::update_angel_feather_spell()
{
    if (g_battle->status->pause_flags == 0)
    {
        switch (step)
        {
        case 0:
            ::create_magic_start_rings(this, 1.0f);
            create_angel_feather_effects();
            step = 1;
            break;
        case 1:
            s32 all_finished = 1;
            all_finished &= 0xFF;

            for (s32 index = 0; index < target_count; index++)
            {
                BattleEffect* effect = effects[index].effect;

                if (effect != 0)
                {
                    if (effect->is_finished != 0)
                    {
                        battle_remove_effect((Battle2440D0Object3*)g_battle->app->effects, effects[index].pool, effects[index].slot);
                        effects[index].effect = 0;
                    }
                    else
                    {
                        all_finished = 0;
                    }
                }
            }

            if (all_finished != 0)
            {
                step = 2;
            }

            break;
        case 2:
            if (state.is_caster_free != 0)
            {
                state.is_finished = 1;
                file_index = 0;
                state.is_running = 0;
            }

            break;
        default:
            step = 2;
            break;
        }

        if (state.is_caster_free == 0)
        {
            float time = timer + g_frame_ticks;
            timer = time;

            if (!(time < 60.0f))
            {
                state.is_caster_free = 1;
            }
        }
    }
}
