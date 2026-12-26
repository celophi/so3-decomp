#include "overlays/3253-00/skills/doqun_blast.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_element.h"
#include "overlays/3253-00/characters/character_element3.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/player_character.h"
#include "overlays/3253-00/characters/vibration_sound_sequencer.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/effects/effect_owner.h"
#include "overlays/3253-00/skills/peppita.h"
#include "overlays/3253-00/system/battle_setup.h"
#include "overlays/3253-00/skills/skill_inlines.h"

class BattleActor;
class LibTransform;

struct BattlePartSet;
class BattlePlayerActor;

struct Battle3ACC50Object;
struct Battle2B9CC0Object2
{
    s32 unk00;
    s32 unk04;
};

/**
 * @brief Hit one actor with the blast and show the effect at the point of contact.
 * @param target Actor to hit.
 * @param contact Output point of contact, or null to create no sound.
 */
void BattlePeppitaActor::hit_actor_with_doqun_blast(BattleActor* target, FieldVec4A* contact)
{
    FieldVec4A position;
    FieldVec4A point;
    FieldVec4A offset;
    position = this->position;
    point = target->position;
    float height = target->height;
    point.y -= 0.5f * height;
    vu0_subtract_xyz(&offset, &this->position, &point);
    offset.y = 0.0f;
    func_004EA000(&offset);
    bool is_main_target = 0;
    float reach = target->radius;
    float distance = 1.15f * reach;
    point.x += offset.x * distance;
    point.z += offset.z * distance;

    if (contact != 0)
    {
        is_main_target = 1;
        *contact = point;
    }

    battle_apply_attack_hit(this, target, &point, 2, this->ability, 0, 0x100, 0, 0);
    BattleEffect* effect = new (199, D_3E2628) BattleEffect;

    if (effect != 0)
    {
        effect->target = target;
        effect->attacker = this;
        static_cast<BattleEffectOwner&>(*effect).link_owner();
        s32 ability = this->ability;
        effect->attack_kind = 2;
        effect->attack_index = ability;
        effect->position = point;
        BattleIndexedData* record = &ability_data[find_ability_slot(this->ability)];
        bool has_failed = 1;

        if (effect->load((void*)battle_get_indexed_entry(record, 0), battle_get_indexed_entry(record, 1), 0, 0) & 0xFF)
        {
            s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, effect, 1, 2);

            if (slot >= 0)
            {
                effect->ends_itself = 1;
                effect->end_mode = 1;
                *&effect->end_limit = 1.0f;
                effect->waits_for_particles = 1;
                effect->pool = 2;
                has_failed = 0;
                effect->slot = slot;

                if (is_main_target)
                {
                    if (((BattleEffectOwner*)(&effect->pool))->allocate_sound_slots(2) != 0)
                    {
                        s32 sound = play_sound_at_emitter(effect->sound_emitter, 0x17D, 100);
                        set_effect_sound(*effect, 0, sound);
                        s32 sound2 = play_sound_at_emitter(effect->sound_emitter, 0x18C, 0x7F);
                        set_effect_sound(*effect, 1, sound2);
                    }
                }
            }
        }

        if (has_failed)
        {
            delete effect;
            effect = 0;
            FlushCache(0);
        }
    }

    if (effect == 0)
    {
        battle_show_debug_text(new (237, D_3E2628) BattleDebugText, D_3E2640);
    }
}

/**
 * @brief Update the ability that hits the target with a blast. From level 4 on it also hits other opponents near the target.
 */
void BattlePeppitaActor::update_doqun_blast()
{
    FieldVec4A contact;
    float reach;
    u8 step = action_step;

    switch (step)
    {
    case 0:
        ability_active = 1;
        set_motion(find_ability_slot(ability) * 8 + 0xB8, 0.0f, 0, 0);
        action_step++;
        void* sequencer = this->sequencer;

        if (sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
            this->sequencer = 0;
        }

        this->sequencer = battle_start_sequencer(this, (void*)battle_get_indexed_entry((&ability_data[find_ability_slot(ability)]), 4));

        if (this->sequencer == 0)
        {
            battle_show_debug_text(new (65, D_3E2628) BattleDebugText, D_3E2660);
        }

        break;
    case 1:
        if (!(battle_get_part_frame(&part_set) < 40.0f))
        {
            turn_to_actor(target, 0.2f);
            action_step++;
        }

        break;
    case 2:
        if (g_battle->status->phase >= 6)
        {
            action_step = step + 1;
            return;
        }

        if (!(battle_get_part_frame(&part_set) < 55.0f))
        {
            action_step++;
            s32 level = get_ability_level(0x67);

            if (level < 0)
            {
                level = -level;
            }

            switch (level)
            {
            case 0:
                reach = -100.0f;
                break;
            case 3:
            case 2:
            case 1:
                reach = 0.0f;
                break;
            case 7:
            case 6:
            case 5:
            case 4:
                reach = 200.0f;
                break;
            default:
                reach = 500.0f;
                break;
            }

            bool has_hit = 0;

            if (!(reach < 0.0f) && !target->is_down() && !is_out_of_battle((const BattleObjectB84*)target))
            {
                hit_actor_with_doqun_blast(target, &contact);
                has_hit = 1;
            }

            if (has_hit && reach != 0.0f)
            {
                u8 side = get_actor_side(target);
                s32 i;
                BattleCharacterManager* characters = g_battle->app->characters;

                for (i = 0; i < 0xB; i++)
                {
                    BattleActor* other = characters->actors[i];

                    if (other != 0 && other != target && side == get_actor_side(other) && !other->is_down() &&
                        !is_out_of_battle((const BattleObjectB84*)other) &&
                        (battle_point_near_actor((Battle3ACC50Object*)&contact, (BattleActor*)other, reach) & 0xFF))
                    {
                        hit_actor_with_doqun_blast(other, 0);
                    }
                }

                return;
            }
        }

        break;
    default:
        if (battle_part_is_finished(&part_set))
        {
            ability_active = 0;
            battle_actor_set_state((Battle2A0720Object4*)this, 0);
            void* last_sequencer = this->sequencer;

            if (last_sequencer != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, last_sequencer, 3);
                this->sequencer = 0;
            }
        }

        break;
    }
}
