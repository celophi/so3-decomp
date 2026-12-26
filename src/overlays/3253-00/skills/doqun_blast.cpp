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
struct ResidentSoundEmitter;

struct BattlePartSet;
class BattlePlayerActor;

struct Battle3ACC50Object;
struct Battle3ACC50Object2;

struct Battle2B9CC0Object2
{
    s32 unk00;
    s32 unk04;
};

/**
 * @brief Hit one actor with the blast and show the effect at the point of contact.
 * @param self Peppita.
 * @param target Actor to hit.
 * @param contact Output point of contact, or null to create no sound.
 */
void hit_actor_with_doqun_blast(BattlePeppitaActor* self, BattleActor* target, FieldVec4A* contact)
{
    FieldVec4A position;
    FieldVec4A point;
    FieldVec4A offset;
    position = self->position;
    point = target->position;
    float height = target->height;
    point.y -= 0.5f * height;
    vu0_subtract_xyz(&offset, &self->position, &point);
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

    battle_apply_attack_hit(self, target, &point, 2, self->ability, 0, 0x100, 0, 0);
    BattleEffect* effect = new (199, D_3E2628) BattleEffect;

    if (effect != 0)
    {
        effect->target = target;
        effect->unk338 = self;
        static_cast<BattleEffectOwner&>(*effect).link_owner();
        s32 ability = self->ability;
        effect->attack_kind = 2;
        effect->attack_index = ability;
        effect->position = point;
        BattleIndexedData* record = &self->ability_data[find_ability_slot(self, self->ability)];
        bool has_failed = 1;

        if (effect->load((void*)battle_get_indexed_entry(record, 0), battle_get_indexed_entry(record, 1), 0, 0) & 0xFF)
        {
            s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, effect, 1, 2);

            if (slot >= 0)
            {
                effect->ends_itself = 1;
                effect->unk298 = 1;
                *(float*)&effect->unk29c = 1.0f;
                effect->waits_for_particles = 1;
                effect->unk290 = 2;
                has_failed = 0;
                effect->unk294 = slot;

                if (is_main_target)
                {
                    if (allocate_sound_slots((Battle3B5AC0Object2*)&effect->unk290, 2) != 0)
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
 * @param self Peppita.
 */
void update_doqun_blast(BattlePeppitaActor* self)
{
    FieldVec4A contact;
    float reach;
    u8 step = self->action_step;

    switch (step)
    {
    case 0:
        self->ability_active = 1;
        self->set_motion(find_ability_slot(self, self->ability) * 8 + 0xB8, 0.0f, 0, 0);
        self->action_step++;
        void* sequencer = self->sequencer;

        if (sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
            self->sequencer = 0;
        }

        self->sequencer = battle_start_sequencer(self, (void*)battle_get_indexed_entry((&self->ability_data[find_ability_slot(self, self->ability)]), 4));

        if (self->sequencer == 0)
        {
            battle_show_debug_text(new (65, D_3E2628) BattleDebugText, D_3E2660);
        }

        break;
    case 1:
        if (!(battle_get_part_frame(&self->part_set) < 40.0f))
        {
            battle_actor_turn_to_actor(self, self->target, 0.2f);
            self->action_step++;
        }

        break;
    case 2:
        if (g_battle->status->phase >= 6)
        {
            self->action_step = step + 1;
            return;
        }

        if (!(battle_get_part_frame(&self->part_set) < 55.0f))
        {
            self->action_step++;
            s32 level = self->get_ability_level(0x67);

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

            if (!(reach < 0.0f) && !battle_actor_is_down(self->target) && !is_out_of_battle((const BattleObjectB84*)self->target))
            {
                hit_actor_with_doqun_blast(self, self->target, &contact);
                has_hit = 1;
            }

            if (has_hit && reach != 0.0f)
            {
                u8 side = get_actor_side(self->target);
                s32 i;
                BattleCharacterManager* characters = g_battle->app->characters;

                for (i = 0; i < 0xB; i++)
                {
                    BattleActor* other = characters->actors[i];

                    if (other != 0 && other != self->target && side == get_actor_side(other) && !battle_actor_is_down(other) &&
                        !is_out_of_battle((const BattleObjectB84*)other) &&
                        (battle_point_near_actor((Battle3ACC50Object*)&contact, (Battle3ACC50Object2*)other, reach) & 0xFF))
                    {
                        hit_actor_with_doqun_blast(self, other, 0);
                    }
                }

                return;
            }
        }

        break;
    default:
        if (battle_part_is_finished(&self->part_set))
        {
            self->ability_active = 0;
            battle_actor_set_state((Battle2A0720Object4*)self, 0);
            void* last_sequencer = self->sequencer;

            if (last_sequencer != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, last_sequencer, 3);
                self->sequencer = 0;
            }
        }

        break;
    }
}
