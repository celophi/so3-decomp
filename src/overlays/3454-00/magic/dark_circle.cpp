#include "overlays/3454-00/magic/dark_circle.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_sequencer.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/interface/effect_manager.h"
#include "overlays/3454-00/magic/cure_condition.h"
#include "overlays/3454-00/magic/dark_circle_object.h"
#include "overlays/3454-00/magic/magic_start_effect.h"
#include "overlays/3454-00/system/battle_setup.h"

struct Battle3912B0Object3Base
{
    u8 unk00[0x18];
};

class Battle3912B0Object3 : public Battle3912B0Object3Base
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
 * @brief Start the dark circle on the ground below the first target, with its sequence.
 * @param self Spell script.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void BattleMagicScript::create_dark_circle()
{
    bool has_failed;
    BattleModelObject* target_actor = targets[0];
    BattleDarkCircleEffect* effect = new (0) BattleDarkCircleEffect;

    if (effect != 0)
    {
        effect->target = target_actor;
        effect->attacker = (void*)((s32)(void*)caster);
        ((Battle3912B0Object3*)&effect->pool)->func_slot2C();
        effect->attack_kind = 0;
        effect->attack_index = 0xE;
        effect->emitter_count = 8;
        effect->spell_data = (BattleIndexedData*)((s32)&data);
        FieldVec4A position = target_actor->position;
        position.y = get_ground_height(&position);
        has_failed = 1;
        effect->position = position;

        if (effect->load((void*)battle_get_indexed_entry(&data, 0), battle_get_indexed_entry(&data, 2), 0, 0) & 0xFF)
        {
            s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, effect, 1, 2);

            if (slot >= 0)
            {
                has_failed = 0;
                effect->pool = 2;
                effect->slot = slot;
            }
        }

        if (has_failed)
        {
            effect->destroy();
            FlushCache(0);
        }
    }

    sequencer = (BattleSequencer*)(s32)battle_start_sequencer(caster, (void*)battle_get_indexed_entry(&data, 4));
}

/**
 * @brief Run the spell Dark Circle. The caster is free after 120 ticks, or earlier when the battle is over, and the spell ends after 420.
 */
void BattleMagicScript::update_dark_circle_spell()
{
    BattleStatus* status = g_battle->status;

    if (status->pause_flags == 0)
    {
        switch (step)
        {
        case 0:
            ::create_magic_start_rings(this, 0, 2.0f);
            create_dark_circle();
            step = 1;
            break;
        case 1:
            if (!(timer < 120.0f) || status->phase >= 6)
            {
                state.is_caster_free = 1;
                step = 2;
            }

            break;
        case 2:
            if (!(timer < 420.0f))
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
