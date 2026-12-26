#include "overlays/3454-00/magic/gravitation.h"
#include "overlays/3454-00/system/battle_setup.h"
#include "overlays/3454-00/interface/effect_manager.h"
#include "overlays/3454-00/characters/battle_field.h"
#include "overlays/3454-00/magic/magic_start_effect.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_sequencer.h"
#include "overlays/3454-00/battle_stage.h"
#include "overlays/3454-00/magic/gravitation_object.h"

struct Battle265660Object2;

struct Battle389510Object3Base
{
    u8 unk00[0x18];
};

class Battle389510Object3 : public Battle389510Object3Base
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
 * @brief Start the gravity field on the ground below the first target.
 * @param self Spell script.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void BattleMagicScript::create_gravitation_effect()
{
    float ground;
    FieldVec4A position;
    bool has_failed;
    BattleModelObject* target_actor = targets[0];
    BattleGravitationEffect* effect = new (0) BattleGravitationEffect;

    if (effect != 0)
    {
        effect->target = target_actor;
        effect->attacker = (void*)((s32)(void*)caster);
        ((Battle389510Object3*)&effect->pool)->func_slot2C();
        effect->attack_kind = 0;
        effect->attack_index = 0x18;
        effect->has_filters = 1;
        position = target_actor->position;
        ((BattleStage*)((Battle265660Object2*)g_battle->app->stage_holder->stage))->sample_ground_height(&position, (Battle265660Object3*)&ground);
        position.y = ground - 20.0f;
        effect->position = position;
        s32 shape_entry = battle_get_indexed_entry(&data, 1);
        s32 shape_data = battle_copy_aligned(shape_entry, battle_get_indexed_entry(&data, 2) - shape_entry);
        has_failed++;

        if (shape_data != 0)
        {
            if (effect->load((void*)battle_get_indexed_entry(&data, 0), battle_get_indexed_entry(&data, 2), shape_data, 1) & 0xFF)
            {
                s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, effect, 1, 2);

                if (slot >= 0)
                {
                    has_failed = 0;
                    effect->pool = 2;
                    effect->slot = slot;
                }
            }
        }

        if (has_failed)
        {
            delete effect;

            FlushCache(0);
        }
    }

    sequencer = (BattleSequencer*)(s32)battle_start_sequencer(caster, (void*)battle_get_indexed_entry(&data, 3));
}

/** @brief Destroy the object. */
BattleGravitationEffect::~BattleGravitationEffect()
{
}

/**
 * @brief Run the spell Gravitation. The caster is free after 120 ticks and the spell ends after 720.
 */
void BattleMagicScript::update_gravitation_spell()
{
    BattleStatus* status = g_battle->status;

    if (status->pause_flags == 0)
    {
        switch (step)
        {
        case 0:
            ::create_magic_start_rings(this, 0, 2.0f);
            create_gravitation_effect();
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
            if (!(timer < 720.0f))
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
