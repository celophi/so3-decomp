#ifndef SO3_OVERLAYS_3454_00_INTERFACE_BATTLE_END_H
#define SO3_OVERLAYS_3454_00_INTERFACE_BATTLE_END_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"

struct Battle253C80Object2;

class BattleActor;
class BattleEndVoiceQueue;
struct Battle252280Object4;
struct Battle252280Object5;
struct Battle252280Object;
struct Battle252870Object;
struct Battle252F50Object5;
struct Battle2532D0Object4;

/** Runs the end of a battle: victory pose, experience and items, with vtable D_15E9C0 in main data. */
class BattleEnd : public LibListObject
{
public:
    BattleEnd();

    virtual ~BattleEnd();

    /** @brief Advance the object. */
    virtual void update();

    /** @brief Give the party its money, items and recovered HP and MP, then open the window that shows the result. */
    void give_battle_rewards();

    /** @brief Put the standing party members on free ground, let them celebrate and hide those who are out of the battle. */
    void place_winning_party();

    /** @brief Point the camera at a random fallen party member after a lost battle and stop any shake. */
    void start_defeat_camera();

    /** @brief Pick a random close view of the winner and point the camera at it, avoiding walls near the winner. */
    void start_victory_camera();

    /**
     * @brief Let all standing actors stop what they are doing at the end of the battle.
     * @param is_final 1 to stop every action and end stun, freeze and temporary conditions too, 0 for the first pass.
     */
    void stop_battle_actors(s32 is_final);

    s32 step;
    s32 report_step;
    s32 step_frames;
    s32 unk20;
    s32 music_step;
    s32 music_frames;
    u8 victory_voice_requests[0x4];
    s32 unk30;
    s32 added_exit_frames;
    s32 victory_voice_step;
    s32 level_voice_step;
    s32 speaker_count;
    s32 standing_count;
    s32 ready_victory_voices;
    s32 ready_level_voices;
    s32 party_hp;
    s32 leveled_count;
    s32 pressed_buttons;
    float delay;
    float wait_time;
    float report_time;
    float music_fade_frames;
    float display_scale[5];
    s32 experience;
    s32 experience_percent;
    s32 icon_step;
    s32 icon_try_count[2];
    s32 trophy_count;
    s32 icon_allocation;
    s32 icon_data;
    Battle253C80Object2* result_window;
    s32 save_task;
    s32 defeat_menu;
    s32 file_reader;
    class BattleEndVoiceQueue* voice_queue;
    LibListObject* unkb4;
    BattleActor* speakers[3];
    s32 victory_voice_data[3];
    BattleActor* leveled_actors[3];
    s32 level_voice_data[3];
    s32 level_voice_requests[3];
    void* unkf4;
    struct Battle252F50Object5* rewards;
    u16 confirm_buttons;
    u16 cancel_buttons;
    union
    {
        u8 unk100;
        BattleFlagBits unk100_bits;
    };
    union
    {
        u8 unk101;
        BattleFlagBits unk101_bits;
    };
};

/**
 * @brief Work out how much HP and MP a party member gets back after a victory, from its stamina and maximum HP and MP.
 * The bonus gauge can double the stamina used.
 * @param self Rewards of the battle.
 * @param actor Party member.
 * @param hp_gain Receives the HP to give back, at most 2000.
 * @param mp_gain Receives the MP to give back, at most 500.
 * @return 1, or 0 for a member that is down or out of the battle.
 */
s32 compute_victory_recovery(Battle252280Object* self, BattleActor* actor, Battle252280Object4* hp_gain, Battle252280Object5* mp_gain);

/**
 * @brief Decide which items the defeated enemies leave behind and give them to the party, at most eight.
 * The party's average luck and the bonus gauge raise the chances.
 * @param self Rewards of the battle.
 * @param items Receives the item numbers in ascending order.
 * @return Number of items.
 */
s32 choose_dropped_items(Battle252870Object* self, s32* items);

/**
 * @brief Share the earned experience between the standing party members and add it to their records.
 * The bonus gauge can triple it.
 * @param self Rewards of the battle.
 * @return Experience of one member before its own bonus.
 */
s32 give_battle_experience(Battle252F50Object5* self);

/**
 * @brief Add the earned money to the party's money. The bonus gauge can double it.
 * @param self Rewards of the battle.
 * @return Money given.
 */
s32 give_battle_money(Battle2532D0Object4* self);

#endif
