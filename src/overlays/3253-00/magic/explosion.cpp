#include "overlays/3253-00/magic/explosion.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_sequencer.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/interface/effect_manager.h"
#include "overlays/3253-00/magic/magic_start_effect.h"
#include "overlays/3253-00/system/battle_setup.h"

class BattleEffect;
class BattleGeneralAttack;
class LibTransform;

extern u8 D_166500[];
extern u8 D_166524[];

struct Battle3907D0Object
{
    s32 unk00;
    u8 unk04[0x2A4];
    s32 unk2a8;
    u8 unk2ac[0xC0];
    s8 unk36c;
    u8 unk36d[0xE3];
    s32 unk460[11];
    s32 unk48c;
    u8 unk490[0x8];
    s32 unk498;
    s32 unk49c;
    s32 unk4a0;
    s8 unk4a4;
    u8 unk4a5[0x1];
    s8 unk4a6;
};

/**
 * @brief Set the effect up without its helpers and with no actors hit.
 * @param self Memory of the effect.
 * @return The effect.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* construct_explosion(Battle3907D0Object* self)
{
    func_003AE200(self);
    self->unk00 = (s32)D_166500;
    self->unk2a8 = (s32)D_166524;
    self->unk36c = 0;
    self->unk48c = 0;
    self->unk498 = 0;
    self->unk49c = 0;
    self->unk4a0 = 0;

    for (s32 index = 0; index < 0xB; index++)
    {
        self->unk460[index] = 0;
    }

    self->unk4a4 = 0;
    self->unk4a6 = 0;
    return self;
}

/**
 * @brief Start the explosion on the ground below the first target, with its own copy of the hit shape and with its sequence.
 */
void BattleMagicScript::create_explosion()
{
    BattleGeneralAttack* effect = (BattleGeneralAttack*)operator new(0x4A0, 128, D_3E8FE0);

    if (effect != 0)
    {
        effect = (BattleGeneralAttack*)construct_explosion((Battle3907D0Object*)effect);
    }

    if (effect != 0)
    {
        BattleModelObject* target_actor = targets[0];
        effect->target = target_actor;
        effect->attacker = caster;
        static_cast<BattleEffectOwner&>(*effect).link_owner();
        effect->attack_kind = 0;
        effect->attack_index = 0xC;
        effect->unk458[0] = 0;
        FieldVec4A position = target_actor->position;
        position.y = get_ground_height(&position);
        effect->position = position;
        s32 shape_entry = battle_get_indexed_entry(&data, 0);
        s32 shape_data = battle_copy_aligned(shape_entry, battle_get_indexed_entry(&data, 1) - shape_entry);
        bool has_failed = 1;

        if (effect->load((void*)battle_get_indexed_entry(&data, 1), battle_get_indexed_entry(&data, 2), shape_data, 1) & 0xFF)
        {
            s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, effect, 1, 2);

            if (slot >= 0)
            {
                if (state.is_chained != 0)
                {
                }

                effect->hit_mode = 2;
                has_failed = 0;
                effects[0].slot = slot;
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
        battle_show_debug_text(new (167, D_3E8FE0) BattleDebugText, D_3E8FF0);
    }

    this->sequencer = battle_start_sequencer(caster, (void*)battle_get_indexed_entry(&data, 3));

    if (this->sequencer == 0)
    {
        battle_show_debug_text(new (171, D_3E8FE0) BattleDebugText, D_3E9010);
    }

    BattleSequencer* sequencer = this->sequencer;

    if (sequencer != 0 && effect != 0)
    {
        sequencer->transform = effect->sound_emitter;
        sequencer->owns_transform = 0;
    }
}

/**
 * @brief Run the spell Explosion. It ends when the effect is over; the caster is free after 120 ticks, or at once when the script has no start rings.
 */
void BattleMagicScript::update_explosion_spell()
{
    if (g_battle->status->pause_flags == 0)
    {
        switch (step)
        {
        case 0:
            if (state.is_file_borrowed == 0)
            {
                ::create_magic_start_rings(this, 2.0f);
            }
            else
            {
                state.is_caster_free = 1;
            }

            create_explosion();
            step = 1;
            break;
        case 1:
            BattleEffect* effect = effects[0].effect;
            BattleMagicScriptEffect* first_entry = (BattleMagicScriptEffect*)&effects[0].effect;
            BattleMagicScriptEffect* entry = first_entry;

            if (effect != 0)
            {
                if (effects[0].effect->is_finished != 0)
                {
                    battle_remove_effect((Battle2440D0Object3*)g_battle->app->effects, entry->pool, entry->slot);
                    first_entry->effect = 0;
                    step = 2;
                }
            }
            else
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
            float time = timer;
            time += g_frame_ticks;
            float new_time = time;

            if (!(new_time < 120.0f))
            {
                state.is_caster_free = 1;
            }

            timer = new_time;
        }
    }
}
