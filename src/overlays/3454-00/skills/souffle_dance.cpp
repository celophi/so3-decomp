
class LibScene;

#include "overlays/3454-00/skills/souffle_dance.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/effect_owner.h"
#include "overlays/3454-00/interface/effect_manager.h"
#include "overlays/3454-00/skills/peppita.h"
#include "overlays/3454-00/skills/souffle_dance_object.h"
#include "overlays/3454-00/system/battle_setup.h"

struct BattleIndexedData;

struct BattlePartSet;
class BattlePlayerActor;

struct Battle2B7C80Object4
{
    s32 unk00;
    u8 unk04[0x4];
    u8 unk08;
    u8 unk09[0x7];
};

struct Battle2B7C80Object2
{
    u8 unk00[0x4];
    Battle2B7C80Object4 unk04[1];
};

/**
 * @brief Stop the dance and the effects on everybody it works on.
 */
void BattlePeppitaActor::stop_souffle_dance()
{
    ability_active = 0;
    void* sequencer = (void*)(s32)this->sequencer;

    if (sequencer != 0)
    {
        schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
        this->sequencer = 0;
    }

    if (g_battle->status->phase <= 5)
    {
        BattleSouffleDanceEffect* effect = (BattleSouffleDanceEffect*)ability_effect.object;

        if (effect != 0)
        {
            bool is_loaded = ability_effect.is_registered();

            if (is_loaded != 0)
            {
                Battle2B7C80Object2* members = (Battle2B7C80Object2*)&effect->unk470;
                effect->is_ending = 1;
                s32 member_count = effect->member_count;

                for (s32 i = 0; i < member_count; i++)
                {
                    if (members->unk04[i].unk08 != 0)
                    {
                        s32 member_effect = members->unk04[i].unk00;

                        if (member_effect != 0)
                        {
                            stop_effect_emitters((void*)(member_effect + 0xD0));
                        }

                        members->unk04[i].unk08 = 0;
                    }
                }
            }

            ability_effect.clear();
        }
    }
    else
    {
        ability_effect.object = 0;
    }
}

/**
 * @brief Store which attack an effect belongs to.
 * @param effect Effect to change.
 * @param kind Kind of the attack.
 * @param index Attack or ability number.
 */
static inline void set_origin(BattleSouffleDanceEffect* effect, s32 kind, s32 index)
{
    effect->attack_kind = kind;
    effect->attack_index = index;
}

/**
 * @brief Update the abilities in which Peppita dances. The first moments protect her from hits.
 *
 * The four dances raise the attack, restore HP, restore MP and confuse the opponents.
 *
 * @param self Peppita.
 */
void update_souffle_dance_skill(BattlePeppitaActor* self)
{
    FieldVec4A position;
    FieldVec4A rotation;

    switch (self->action_step)
    {
    case 0:
        self->ability_active = 1;
        self->set_motion(((BattlePlayerActor*)self)->find_ability_slot((s32)self->ability) * 8 + 0xB8, 0.0f, 0, 0);
        self->action_step++;
        void* sequencer = (void*)(s32)self->sequencer;

        if (sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
            self->sequencer = 0;
        }

        void* record = &self->ability_data[((BattlePlayerActor*)self)->find_ability_slot((s32)self->ability)];
        self->sequencer = (BattleSequencer*)((s32)battle_start_sequencer(self, (void*)battle_get_indexed_entry((BattleIndexedData*)record, (s32)4)));

        if (self->func_slot7C() != 0)
        {
            if (self->brief_invincibility_timer < 120.0f)
            {
                self->brief_invincibility_timer = 120.0f;
                self->has_dodge_invincibility = 0;
            }
        }
        else if (self->brief_invincibility_timer < 60.0f)
        {
            self->brief_invincibility_timer = 60.0f;
            self->has_dodge_invincibility = 0;
        }

        BattleSouffleDanceEffect* new_effect = (BattleSouffleDanceEffect*)new (0) BattleSouffleDanceEffect;
        BattleSouffleDanceEffect* effect = new_effect;

        if (effect != 0)
        {
            effect->target = (void*)self;
            effect->attacker = (void*)self;
            ((Battle2B2F50Object2*)&effect->pool)->func_slot2C();
            s32 dance_kind;
            set_origin(effect, 2, self->ability);
            position = self->position;
            position.y -= 40.0f;
            effect->position = position;
            effect->rotation = rotation = self->rotation;

            switch (self->ability)
            {
            case 0x61:
                dance_kind = 0;
                break;
            case 0x62:
                dance_kind = 1;
                break;
            case 0x63:
                dance_kind = 2;
                break;
            default:
                dance_kind = 3;
                break;
            }

            effect->dance_kind = dance_kind;
            effect->unk500 = battle_get_indexed_entry((BattleIndexedData*)record, (s32)5);
            effect->unk458[0] = 0;
            bool has_failed = 1;
            effect->model->linked = (LibEntryManager*)self->model;

            if (effect->load((void*)(battle_get_indexed_entry((BattleIndexedData*)record, (s32)0)), battle_get_indexed_entry((BattleIndexedData*)record, (s32)1),
                                    0, 0) &
                0xFF)
            {
                void* manager = (void*)(s32)g_battle->app->effects;
                s32 slot = battle_add_effect((Battle243E90Object3*)manager, effect, (s32)1, (s32)4);

                if (slot >= 0)
                {
                    effect->pool = 4;
                    has_failed = 0;
                    effect->slot = slot;
                    self->ability_effect.pool = 4;
                    self->ability_effect.slot = slot;
                    self->ability_effect.serial = battle_get_effect_serial((Battle243E00Object2*)manager, (s32)4, slot);
                }
            }

            if (has_failed)
            {
                effect->destroy();
                effect = 0;
                func_00121FE0(0);
            }
        }

        self->ability_effect.object = effect;
        break;
    default:
        if (battle_part_is_finished((BattlePartSet*)&self->part_set))
        {
            self->ability_active = 0;
            self->ability_effect.object = 0;
            battle_actor_set_state((Battle2A0720Object4*)self, (u8)0);
            void* sequencer2 = (void*)(s32)self->sequencer;

            if (sequencer2 != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, sequencer2, 3);
                self->sequencer = 0;
            }
        }

        break;
    }
}
