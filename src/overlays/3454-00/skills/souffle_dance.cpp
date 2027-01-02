#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_effect_body.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/effect_owner.h"
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3454-00/skills/peppita.h"
#include "overlays/3454-00/skills/souffle_dance_object.h"
#include "overlays/3454-00/system/Init.h"

struct BattleIndexedData;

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
    release_sequencer(3);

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
                            ((BattleEffectOwner*)(member_effect + 0xD0))->stop_effect_emitters();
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
    effect->set_attack(kind, index);
}

/**
 * @brief Update the abilities in which Peppita dances. The first moments protect her from hits.
 *
 * The four dances raise the attack, restore HP, restore MP and confuse the opponents.
 *
 */
void BattlePeppitaActor::update_souffle_dance_skill()
{
    FieldVec4A position;
    FieldVec4A rotation;

    switch (action_step)
    {
    case 0:
        ability_active = 1;
        set_motion(find_ability_slot(ability) * 8 + 0xB8, 0.0f, 0, 0);
        action_step++;
        release_sequencer(3);

        void* record = &ability_data[find_ability_slot(ability)];
        sequencer = (BattleSequencer*)((s32)battle_start_sequencer(this, (void*)battle_get_indexed_entry((BattleIndexedData*)record, (s32)4)));

        if (func_slot7C() != 0)
        {
            if (brief_invincibility_timer < 120.0f)
            {
                brief_invincibility_timer = 120.0f;
                has_dodge_invincibility = 0;
            }
        }
        else if (brief_invincibility_timer < 60.0f)
        {
            brief_invincibility_timer = 60.0f;
            has_dodge_invincibility = 0;
        }

        BattleSouffleDanceEffect* new_effect = new (0) BattleSouffleDanceEffect;
        BattleSouffleDanceEffect* effect = new_effect;

        if (effect != 0)
        {
            effect->set_actors(this, this);
            s32 dance_kind;
            set_origin(effect, 2, ability);
            position = this->position;
            position.y -= 40.0f;
            effect->position = position;
            effect->rotation = rotation = this->rotation;

            switch (ability)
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
            effect->loops_motion = 0;
            bool has_failed = 1;
            effect->model->linked = (LibEntryManager*)model;

            if (effect->load((void*)(battle_get_indexed_entry((BattleIndexedData*)record, (s32)0)), battle_get_indexed_entry((BattleIndexedData*)record, (s32)1),
                                    0, 0) &
                0xFF)
            {
                BattleEffectManager* manager = g_battle->app->effects;
                s32 slot = manager->add(effect, (s32)1, (s32)4);

                if (slot >= 0)
                {
                    effect->pool = 4;
                    has_failed = 0;
                    effect->slot = slot;
                    ability_effect.pool = 4;
                    ability_effect.slot = slot;
                    ability_effect.serial = manager->get_serial((s32)4, slot);
                }
            }

            if (has_failed)
            {
                effect->destroy();
                effect = 0;
                FlushCache(0);
            }
        }

        ability_effect.object = effect;
        break;
    default:
        if (motion_player.is_finished())
        {
            ability_active = 0;
            ability_effect.object = 0;
            battle_actor_set_state((Battle2A0720Object4*)this, (u8)0);
            release_sequencer(3);
        }

        break;
    }
}
