#include "overlays/3253-00/enemies/soldier06.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3253-00/enemies/enemy_helpers.h"
#include "overlays/3454-00/battle_flight.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_element2.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/enemy_character.h"
#include "overlays/3253-00/characters/enemy_plan.h"
#include "overlays/3253-00/effects/breath_object.h"
#include "overlays/3253-00/system/battle_setup.h"

/** @brief Run the special attack and take over the direction of the model at its end. */
void BattleSoldier06Actor::update_special_attack_1()
{
    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        store_model_direction(this);
        resident_sound_play_at(g_sound, 0x20E, sound_emitter, 0, 0, 0x7F, 0);
        action_step++;
        break;
    }

    battle_enemy_update_action(this);
}

class BattleGeneralAttack;
struct BattleIndexedData;

class BattleEnemyActor;
struct BattlePartSet;
struct Obj27E060;

struct Battle324870Object2;

extern u8 D_3E66D0[];
extern u8 D_3E66E0[];

struct Battle324870Object2
{
    u8 unk00[0x2];
    u16 unk02;
};

struct Battle324870Object3
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
};

struct Battle324870Object6
{
    u8 unk00[0xB8];
    s32 unkb8;
    u8 unkbc[0x68];
    BattleSoldier06Actor* unk124;
    s32 unk128;
    s32 unk12c;
    u8 unk130[0x30];
};

/** @brief Run the attacks: a sound for the short attack, a breath for the long one. */
void BattleSoldier06Actor::update_attack()
{
    Battle324870Object6 settings;

    if (g_battle->status->phase >= 5)
    {
        BattleBreathObject* target = this->breath;

        if (target != 0)
        {
            target->stop();
            this->breath = 0;
        }

        action_step = 100;
    }

    u8 action = this->action;

    if (action == 0)
    {
        switch (action_step)
        {
        case 0:
            resident_sound_play_at(g_sound, 0x20E, sound_emitter, 0, 0, 0x7F, 0);
            action_step++;
            break;
        }
    }
    else if (action == 6)
    {
        switch (action_step)
        {
        case 0:
            Battle324870Object2* target3 = (Battle324870Object2*)((s32)action_data[action] + 0x20);

            if (!(battle_get_part_frame(&part_set) < (float)(u32)target3->unk02))
            {
                BattleIndexedData* records = &effect_records;
                action_step++;
                target3 = (Battle324870Object2*)control_joint3;
                Battle324870Object3* breath_entries = (Battle324870Object3*)((s32)D_3E66E0 + variant * 0xC);

                if (target3 == 0)
                {
                    func_115C20(135, D_3E7408, 0x18A89, 0, 0, 0, 0);
                }

                memcpy(&settings, (void*)battle_get_indexed_entry(records, breath_entries->unk00), 0x160);
                settings.unkb8 = battle_get_indexed_entry(records, breath_entries->unk04);
                settings.unk124 = this;
                settings.unk128 = 1;
                settings.unk12c = this->action;
                this->breath = battle_create_breath(this, &settings, (s32)target3, 1, 1, 300.0f);

                if (this->breath != 0)
                {
                    start_breath_sequencer((BattleBreathObject*)this->breath, (void*)battle_get_indexed_entry(records, breath_entries->unk08));
                }

                if (this->breath == 0)
                {
                    battle_show_debug_text(new (153, D_3E7408) BattleDebugText, D_3E7420);
                }
            }

            break;
        case 1:
            BattleActionTiming* timing = &action_data[action]->timings[0];

            if (!(battle_get_part_frame(&part_set) < (float)(u32)timing->end_frame))
            {
                action_step++;
                BattleBreathObject* breath = this->breath;

                if (breath != 0)
                {
                    breath->stop();
                    this->breath = 0;
                }
            }

            break;
        }
    }

    battle_enemy_update_action(this);
}

/**
 * @brief End the breath.
 * @param new_state State that starts.
 * @param previous_state State that ended.
 */
void BattleSoldier06Actor::on_state_change(u8 new_state, u8 previous_state)
{
    if (previous_state == 13)
    {
        unk545_2 = 1;
        aligns_to_model = 1;
    }

    BattleBreathObject* breath = this->breath;

    if (breath != 0)
    {
        breath->stop();
        this->breath = 0;
    }

    reset_enemy_plan_on_state_change((BattleEnemyActor*)(Obj27E060*)this, new_state, previous_state);
}

/** @brief Pick the variant from the character number. */
void BattleSoldier06Actor::on_model_created()
{
    switch (record->character_id)
    {
    case 0x20B:
        variant = 0;
        break;
    case 0x233:
        variant = 1;
        break;
    case 0x234:
        variant = 2;
        break;
    }

    find_model_joints((Battle2A1390Object4*)this);
}
