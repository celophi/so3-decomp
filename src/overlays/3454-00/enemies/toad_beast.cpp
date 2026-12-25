#include "overlays/3454-00/enemies/toad_beast.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/enemy_character.h"
#include "overlays/3454-00/characters/enemy_plan.h"
#include "overlays/3454-00/effects/breath_object.h"
#include "overlays/3454-00/enemies/killer_wasp.h"
#include "overlays/3454-00/system/battle_setup.h"

class BattleActor;
class BattleGeneralAttack;
struct BattleIndexedData;

class BattleEnemyActor;
class BattleKillerWaspActor;
struct BattlePartSet;
struct Obj27E060;

class Battle343750Object9;
struct Battle344350Object2;
struct Battle344350Object3;
struct Battle344350Object7;
struct Battle344740Object3;
struct Battle344740Object4;
struct Battle344740Object6;

extern u8 D_3E1F00[];
extern u8 D_3E1F10[];
extern u8 D_3E1F20[];

float func_004CCBE0(void* object0, void* object1);

struct Battle343310Object5
{
    u8 unk00[0xB8];
    s32 unkb8;
    u8 unkbc[0x68];
    BattleToadBeastActor* unk124;
    s32 unk128;
    s32 unk12c;
    u8 unk130[0x30];
};

/** @brief Run skill 2: breathe. */
void BattleToadBeastActor::update_skill_2()
{
    Battle343310Object5 settings;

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

    u8 step = action_step;

    switch (step)
    {
    case 0:
        BattleActionTiming* timing = &action_data[action]->timings[0];
        float frame = battle_get_part_frame(&part_set);
        u16 start_frame = timing->start_frame;
        float hit_frame = (float)(u32)start_frame;

        if (!(frame < hit_frame))
        {
            BattleIndexedData* records = &effect_records;
            action_step++;
            s32 joint = (s32)control_joint3;
            memcpy(&settings, (void*)battle_get_indexed_entry(records, 20), 0x160);
            settings.unkb8 = battle_get_indexed_entry(records, 0x11);
            settings.unk124 = this;
            settings.unk128 = 1;
            settings.unk12c = action;
            this->breath = battle_create_breath(this, &settings, joint, 2, 1, 180.0f);

            if (this->breath != 0)
            {
                start_breath_sequencer((Battle3B6630Object*)this->breath, (void*)battle_get_indexed_entry(records, 0x15));
            }
        }

        break;
    case 1:
        BattleActionTiming* timing2 = &action_data[action]->timings[0];
        float frame2 = battle_get_part_frame(&part_set);
        u16 end_frame = timing2->end_frame;
        float last_hit_frame = (float)(u32)end_frame;

        if (!(frame2 < last_hit_frame))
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

    battle_enemy_update_action(this);
}

/** @brief Run skill 1: play its sound at the start frame. */
void BattleToadBeastActor::update_skill_1()
{
    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        BattleActionTiming* timing = &action_data[action]->timings[0];

        if (!(battle_get_part_frame(&part_set) < (float)(u32)timing->start_frame))
        {
            action_step++;
            resident_sound_play_at(g_sound, 0x20D, sound_emitter, 0, 0, 80, 0x1388);
        }

        break;
    }

    battle_enemy_update_action(this);
}

/**
 * @brief End the breath.
 * @param new_state State that starts.
 * @param previous_state State that ended.
 */
void BattleToadBeastActor::on_state_change(u8 new_state, u8 previous_state)
{
    if ((previous_state & 0xFF) == 0xC)
    {
        BattleBreathObject* breath = this->breath;

        if (breath != 0)
        {
            breath->stop();
            this->breath = 0;
        }
    }

    reset_enemy_plan_on_state_change((BattleEnemyActor*)(Obj27E060*)this, new_state, previous_state);
}

/** @brief Pick the variant from the character number. */
void BattleToadBeastActor::on_model_created()
{
    switch (record->character_id)
    {
    case 0x10:
        variant = 0;
        break;
    case 0xB6:
        variant = 1;
        break;
    case 0xB7:
        variant = 2;
        break;
    case 0xB8:
        variant = 3;
        break;
    case 0xB9:
        variant = 4;
        break;
    }

    find_model_joints((Battle2A1390Object4*)this);
}
