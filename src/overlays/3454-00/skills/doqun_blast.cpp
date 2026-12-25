#include "overlays/3454-00/skills/doqun_blast.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_element.h"
#include "overlays/3454-00/characters/character_element3.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/effect_owner.h"
#include "overlays/3454-00/skills/peppita.h"
#include "overlays/3454-00/system/battle_setup.h"

class BattleActor;
struct ResidentSoundEmitter;

struct BattlePartSet;
class BattlePlayerActor;

struct Battle2B9CC0Object2;
struct Battle3ACC50Object;
struct Battle3ACC50Object2;

struct Battle2B9CC0Object7
{
    u8 unk00[0x8];
};

class Battle2B9CC0Object3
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

    virtual void func_slot30();

    virtual void func_slot34();

    virtual void func_slot38();

    virtual void func_slot3C();

    virtual void func_slot40();

    virtual void func_slot44();

    virtual void func_slot48();

    virtual void func_slot4C();

    virtual void func_slot50();

    virtual void func_slot54();

    virtual void func_slot58();

    virtual void func_slot5C();

    virtual void func_slot60();

    virtual void func_slot64();

    virtual void func_slot68();

    virtual void func_slot6C();

    virtual void func_slot70();

    virtual void func_slot74();

    virtual void func_slot78();

    virtual void func_slot7C();

    virtual void func_slot80();

    virtual void func_slot84();

    virtual void func_slot88();

    virtual void func_slot8C();

    virtual void func_slot90();

    virtual void func_slot94();

    virtual void func_slot98();

    virtual void func_slot9C();

    virtual void func_slotA0();

    virtual void func_slotA4();

    virtual void func_slotA8();

    virtual void func_slotAC();

    virtual void func_slotB0();

    virtual void func_slotB4();

    virtual void func_slotB8();

    virtual void func_slotBC();

    virtual void func_slotC0();

    virtual void func_slotC4();

    virtual s32 func_slotC8();

    u8 unk04[0x5C];
    FieldVec4A unk60;
    u8 unk70[3183];
    u8 unkcdf;
    u8 unkce0[0xC4];
    Battle2B9CC0Object7 unkda4[1];
};

struct Battle2B9CC0Object5
{
    FieldVec4A unk00;
};

struct Battle2B9CC0Object6
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0c;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1c;
    Battle2B9CC0Object3* unk20;
    BattleActor* unk24;
    u8 unk28[0x8];
    s8 unk30;
    u8 unk31[0xF];
};

struct Battle2B9CC0Object
{
    u8 unk00[0x58];
    u32 unk58;
    u8 unk5c[0x234];
    u8 unk290[8];
    s32 unk298;
    float unk29c;
    u8 unk2a0[0xA4];
    Battle2B9CC0Object2* unk344;
};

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
void hit_actor_with_doqun_blast(Battle2B9CC0Object3* self, BattleActor* target, Battle2B9CC0Object5* contact)
{
    FieldVec4A position;
    FieldVec4A point;
    FieldVec4A offset;
    Battle2B9CC0Object6 settings;
    position = self->unk60;
    point = target->position;
    float height = target->height;
    point.y -= 0.5f * height;
    vu0_subtract_xyz(&offset, &self->unk60, &point);
    offset.y = 0.0f;
    func_004CF5E0(&offset);
    bool is_main_target = 0;
    float reach = target->radius;
    float distance = 1.15f * reach;
    point.x += offset.x * distance;
    point.z += offset.z * distance;

    if (contact != 0)
    {
        is_main_target = 1;
        contact->unk00 = point;
    }

    float power = self->func_slotC8();
    power *= 0.0625f;
    battle_apply_attack_hit(self, target, &point, 2, self->unkcdf, 0, (s32)(256.0f * power), 0, 0);
    settings.unk1c = 0;
    settings.unk18 = 0;
    settings.unk10 = 0;
    settings.unk14 = 0;
    settings.unk30 = 0;
    s32 record = (s32)&self->unkda4[find_ability_slot((BattlePlayerActor*)self, self->unkcdf)];
    settings.unk24 = target;
    settings.unk20 = self;
    settings.unk00 = record;
    settings.unk04 = 0;
    settings.unk08 = 1;
    settings.unk30 = 0;
    settings.unk0c = (s32)&point;
    Battle2B9CC0Object* effect = (Battle2B9CC0Object*)create_effect_from_settings((Battle3AC3F0Object5*)&settings);

    if (effect != 0)
    {
        effect->unk298 = 1;
        effect->unk29c = 1.0f;

        if (is_main_target && allocate_sound_slots((Battle3B5AC0Object2*)effect->unk290, 2) != 0)
        {
            s32 sound = play_emitter_sound((ResidentSoundEmitter*)effect->unk58, 0x1B7, 100, 0);
            Battle2B9CC0Object2* sounds = effect->unk344;

            if (sounds != 0)
            {
                sounds->unk00 = sound;
            }

            s32 sound2 = play_emitter_sound((ResidentSoundEmitter*)effect->unk58, 0x1C6, 0x7F, 0);
            Battle2B9CC0Object2* sounds2 = effect->unk344;

            if (sounds2 != 0)
            {
                sounds2->unk04 = sound2;
            }
        }
    }
}

/**
 * @brief Update the ability that hits the target with a blast. From level 4 on it also hits other opponents near the target.
 * @param self Peppita.
 */
void update_doqun_blast(BattlePeppitaActor* self)
{
    Battle2B9CC0Object5 contact;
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
        break;
    case 1:
        if (!(battle_get_part_frame((BattlePartSet*)self->part_set.parts) < 40.0f))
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

        if (!(battle_get_part_frame((BattlePartSet*)self->part_set.parts) < 55.0f))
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
                hit_actor_with_doqun_blast((Battle2B9CC0Object3*)self, self->target, &contact);
                has_hit = 1;
            }

            if (has_hit && reach != 0.0f)
            {
                s32 side = battle_get_side(self->target, self) & 0xFF;
                s32 i = 0;
                BattleCharacterManager* characters = g_battle->app->characters;

                do
                {
                    void* other = characters->actors[0];

                    if (other != 0 && other != self->target && side == (battle_get_side((BattleActor*)other, self) & 0xFF) &&
                        !battle_actor_is_down((BattleActor*)other) && !is_out_of_battle((const BattleObjectB84*)other) &&
                        battle_point_near_actor((Battle3ACC50Object*)&contact, (Battle3ACC50Object2*)other, reach) != 0)
                    {
                        hit_actor_with_doqun_blast((Battle2B9CC0Object3*)self, (BattleActor*)other, 0);
                    }

                    i++;
                    characters = (BattleCharacterManager*)((u8*)characters + 4);
                } while (i < 0xB);

                return;
            }
        }

        break;
    default:
        if (battle_part_is_finished((BattlePartSet*)self->part_set.parts))
        {
            self->ability_active = 0;
            battle_actor_set_state((Battle2A0720Object4*)self, 0);
            void* sequencer2 = self->sequencer;

            if (sequencer2 != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, sequencer2, 3);
                self->sequencer = 0;
            }
        }

        break;
    }
}
