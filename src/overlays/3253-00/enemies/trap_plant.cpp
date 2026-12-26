#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/system/battle_setup.h"
#include "overlays/3253-00/effects/breath_object.h"
#include "overlays/3253-00/characters/enemy_character.h"
#include "overlays/3253-00/characters/enemy_plan.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3253-00/enemies/trap_plant.h"

extern const char D_3E79B8[];
extern const char D_3E79D0[];

struct BattleIndexedData;

class BattleEnemyActor;
struct Obj27E060;

struct Battle34CCA0Object5
{
    u8 unk00[0xB8];
    s32 unkb8;
    u8 unkbc[0x68];
    BattleTrapPlantActor* unk124;
    s32 unk128;
    s32 unk12c;
    u8 unk130[0x30];
};

/** @brief Run skill 1: breathe on the characters while the hit window is open. */
void BattleTrapPlantActor::update_skill_1()
{
    Battle34CCA0Object5 settings;
    BattleBreathObject* breath2;

    if (g_battle->status->phase >= 5)
    {
        BattleBreathObject* breath = this->breath;

        if (breath != 0)
        {
            breath->stop();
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
        float start_time = (float)(u32)start_frame;

        if (!(frame < start_time))
        {
            s32 node = (s32)control_joint3;

            if (node != 0)
            {
                breath2 = (BattleBreathObject*)&effect_records;
                memcpy(&settings, (void*)battle_get_indexed_entry((BattleIndexedData*)breath2, 0xE), 0x160);
                settings.unkb8 = battle_get_indexed_entry((BattleIndexedData*)breath2, 0xD);
                settings.unk124 = this;
                settings.unk128 = 1;
                settings.unk12c = action;
                this->breath = battle_create_breath(this, &settings, node, 2, 1, 300.0f);

                if (this->breath != 0)
                {
                    start_breath_sequencer((BattleBreathObject*)this->breath, (void*)battle_get_indexed_entry((BattleIndexedData*)breath2, 0x11));
                }

                if (this->breath == 0)
                {
                    battle_show_debug_text(new (133, D_3E79B8) BattleDebugText, D_3E79D0);
                }
            }

            action_step++;
        }

        break;
    case 1:
        BattleActionTiming* timing2 = &action_data[action]->timings[0];
        float frame2 = battle_get_part_frame(&part_set);
        u16 end_frame = timing2->end_frame;
        float end_time = (float)(u32)end_frame;

        if (!(frame2 < end_time))
        {
            breath2 = this->breath;

            if (breath2 != 0)
            {
                breath2->stop();
                this->breath = 0;
            }

            action_step++;
        }

        break;
    }

    battle_enemy_update_action(this);
}

/**
 * @brief Handle a state change: stop the breath.
 * @param new_state State it enters.
 * @param previous_state State it leaves.
 */
void BattleTrapPlantActor::on_state_change(u8 new_state, u8 previous_state)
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

/** @brief Pick the variant from the character id, then look up the joints. */
void BattleTrapPlantActor::on_model_created()
{
    switch (record->character_id)
    {
    case 0x30:
        variant = 0;
        break;
    case 0x142:
        variant = 1;
        break;
    case 0x143:
        variant = 2;
        break;
    case 0x144:
        variant = 3;
        break;
    case 0x145:
        variant = 4;
        break;
    }

    find_model_joints((Battle2A1390Object4*)this);
}
