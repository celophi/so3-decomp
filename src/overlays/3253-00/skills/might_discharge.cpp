#include "overlays/3253-00/skills/might_discharge.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/player_character.h"
#include "overlays/3253-00/characters/vibration_sound_sequencer.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/effects/effect_owner.h"
#include "overlays/3253-00/interface/effect_manager.h"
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

struct Battle2DE2C0Object
{
    u8 unk00[0x50];
    LibEntryManager* unk50;
    u8 unk54[0x97];
    s8 unkeb;
    u8 unkec[0x1A4];
    u8 unk290[216];
    float unk368;
    u8 unk36c;
    u8 unk36d[0x1];
    s8 unk36e;
    u8 unk36f[0xF1];
    s32 unk470;
};

/**
 * @brief Stop Might Discharge early. The effect only fades if the charge is not complete.
 * @param self Actor to work on.
 */
void stop_cliff_might_discharge(BattleCliffActor* self)
{
    self->ability_active = 0;
    void* sequencer = (void*)(s32)self->sequencer;

    if (sequencer != 0)
    {
        schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
        self->sequencer = 0;
    }

    if (g_battle->status->phase <= 5)
    {
        Battle2DE2C0Object* effect = (Battle2DE2C0Object*)self->skill_effect.object;

        if (effect != 0)
        {
            bool is_loaded = self->skill_effect.is_registered();

            if (is_loaded && effect->unk36c == 0)
            {
                effect->unk36e = 1;
                effect->unkeb = 0;
                stop_effect_emitters(effect->unk290);

                if (!(effect->unk368 < 14.0f))
                {
                    effect->unk470 = (s32)lib_find_named_entry(effect->unk50, (char*)D_3E3FC8);
                }

                effect->unk368 = 0.0f;
            }

            self->skill_effect.object = 0;
            self->skill_effect.pool = -1;
            self->skill_effect.slot = -1;
            self->skill_effect.serial = -1;
        }
    }
    else
    {
        self->skill_effect.object = 0;
    }
}

/**
 * @brief Run Cliff's Might Discharge: play the motion and create the effect that does the damage.
 * @param self Actor to work on.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void update_cliff_might_discharge(BattleCliffActor* self)
{
    switch (self->action_step)
    {
    case 0:
    {
        self->ability_active = 1;
        self->set_motion(find_ability_slot(self, self->ability) * 8 + 0xB8, 0.0f, 0, 0);
        self->action_step++;

        if (self->sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, self->sequencer, 3);
            self->sequencer = 0;
        }

        BattleIndexedData* data = &self->ability_data[find_ability_slot(self, self->ability)];
        self->sequencer = battle_start_sequencer(self, (void*)battle_get_indexed_entry(data, 5));

        if (self->sequencer == 0)
        {
            battle_show_debug_text(new (56, D_3E4060) BattleDebugText, D_3E4080);
        }

        BattleMightDischargeEffect* effect = new (59, D_3E4060) BattleMightDischargeEffect;

        if (effect != 0)
        {
            set_effect_actors(*effect, self->target, self);
            set_effect_attack(*effect, 2, self->ability);
            FieldVec4A rotation = self->rotation;
            effect->rotation = rotation;
            FieldVec4A position = self->position;
            effect->position = position;
            s32 shape_source = battle_get_indexed_entry(data, 2);
            s32 shape_data = battle_copy_aligned(shape_source, battle_get_indexed_entry(data, 3) - shape_source);
            bool has_failed = 1;

            if (shape_data != 0 && effect->load((void*)battle_get_indexed_entry(data, 0), battle_get_indexed_entry(data, 1), shape_data, 1) & 0xFF)
            {
                void* manager = g_battle->app->effects;
                s32 slot = battle_add_effect((Battle243E90Object3*)manager, effect, 1, 2);

                if (slot >= 0)
                {
                    effect->unk290 = 2;
                    has_failed = 0;
                    effect->unk294 = slot;
                    self->skill_effect.pool = 2;
                    self->skill_effect.slot = slot;
                    self->skill_effect.serial = battle_get_effect_serial((Battle243E00Object2*)manager, 2, slot);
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
            battle_show_debug_text(new (104, D_3E4060) BattleDebugText, D_3E40A0);
        }

        self->skill_effect.object = effect;
        break;
    }
    default:
        if (battle_part_is_finished(&self->part_set))
        {
            self->ability_active = 0;
            self->skill_effect.object = 0;
            battle_actor_set_state((Battle2A0720Object4*)self, 0);

            if (self->sequencer != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, self->sequencer, 3);
                self->sequencer = 0;
            }
        }

        break;
    }
}
