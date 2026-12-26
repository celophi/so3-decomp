#include "overlays/3454-00/magic/blood_scylla.h"
#include "overlays/3454-00/effects/base_polygon_object.h"
#include "overlays/3454-00/system/battle_setup.h"
#include "overlays/3454-00/interface/effect_manager.h"
#include "overlays/3454-00/magic/magic_start_effect.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_sequencer.h"
#include "overlays/3454-00/magic/blood_scylla_object.h"

class BattleActor;

/**
 * @brief Start the effect at the caster, facing the same way, with a second model attached to it. The sequence only starts when the script has start rings.
 * @param self Spell script.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void BattleMagicScript::create_blood_scylla()
{
    FieldVec4A position;
    FieldVec4A rotation;
    bool has_failed;
    s32 slot;
    BattleBloodScyllaEffect* effect = new (0) BattleBloodScyllaEffect;

    if (effect != 0)
    {
        effect->target = (void*)((s32)targets[0]);
        effect->attacker = caster;
        ((BattleEffectOwner*)&effect->pool)->link_owner();
        effect->attack_kind = 0;
        effect->attack_index = 0xF;
        has_failed++;
        effect->position = position = caster->position;
        effect->rotation = rotation = caster->rotation;
        effect->unk458[0] = 0;

        if (effect->load((void*)battle_get_indexed_entry(&data, 0), battle_get_indexed_entry(&data, 1), 0, 0) & 0xFF)
        {
            slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, effect, 1, 2);

            if (slot >= 0)
            {
                if (state.is_chained != 0)
                {
                    effect->power_rate = from_sixteenths(caster->get_chain_bonus());
                }

                attach_child_effect((Battle3B2F80Object*)effect, 0, battle_get_indexed_entry(&data, 2), battle_get_indexed_entry(&data, 3));
                s32 cure_animation_data = battle_get_indexed_entry(&data, 5);
                effect->cure_model_data = battle_get_indexed_entry(&data, 4);
                effect->cure_animation_data = cure_animation_data;
                effect->pool = 2;
                effect->slot = slot;
                effect->end_mode = 3;
                effect->end_limit = 0.0f;
                has_failed = 0;
            }
        }

        if (has_failed)
        {
            effect->destroy();
            FlushCache(0);
        }
    }

    if (state.is_file_borrowed == 0)
    {
        sequencer = (BattleSequencer*)(s32)battle_start_sequencer(caster, (void*)battle_get_indexed_entry(&data, 6));
    }
}

/**
 * @brief Run the spell Blood Scylla. The caster is free after 360 ticks, or earlier when the battle is over, and the spell ends after 570.
 */
void BattleMagicScript::update_blood_scylla_spell()
{
    BattleStatus* status = g_battle->status;

    if (status->pause_flags == 0)
    {
        switch (step)
        {
        case 0:
            if (state.is_file_borrowed == 0)
            {
                ::create_magic_start_rings(this, 0, 6.0f);
            }

            create_blood_scylla();
            step = 1;
            break;
        case 1:
            if (!(timer < 360.0f) || status->phase >= 6)
            {
                state.is_caster_free = 1;
                step = 2;
            }

            break;
        case 2:
            if (!(timer < 570.0f))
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

        timer += g_frame_ticks;
    }
}
