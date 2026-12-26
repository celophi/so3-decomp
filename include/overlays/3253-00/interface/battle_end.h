#ifndef SO3_OVERLAYS_3253_00_INTERFACE_BATTLE_END_H
#define SO3_OVERLAYS_3253_00_INTERFACE_BATTLE_END_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"

class Battle252280Object3;
class BattleEndVoiceQueue;
struct Battle252280Object4;
struct Battle252280Object5;
struct Battle252280Object;
struct Battle252870Object;
struct Battle252F50Object5;
struct Battle2532D0Object4;

/** Single bits of the flag bytes of BattleEnd. */
struct BattleEndBits
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 1;
    u8 bit3 : 1;
    u8 bit4 : 1;
    u8 bit5 : 1;
    u8 bit6 : 1;
    u8 bit7 : 1;
};

/** Runs the end of a battle: victory pose, experience and items, with vtable D_159FF0 in main data. */
class BattleEnd : public LibListObject
{
public:
    BattleEnd();

    virtual ~BattleEnd();

    /** @brief Advance the object. */
    virtual void update();

    s32 unk14;
    s32 unk18;
    s32 unk1c;
    s32 unk20;
    s32 unk24;
    s32 unk28;
    u8 unk2c[0x8];
    s32 unk34;
    s32 unk38;
    s32 unk3c;
    s32 unk40;
    s32 unk44;
    s32 unk48;
    s32 unk4c;
    s32 unk50;
    u8 unk54[0x4];
    float unk58;
    float unk5c;
    float unk60;
    float unk64;
    u8 unk68[0x14];
    s32 unk7c;
    s32 unk80;
    s32 unk84;
    u8 unk88[0x8];
    s32 unk90;
    s32 unk94;
    u8 unk98[0x4];
    s32 unk9c;
    s32 unka0;
    s32 unka4;
    s32 unka8;
    class BattleEndVoiceQueue* unkac;
    LibListObject* unkb0;
    struct Battle256CC0Object7* unkb4[3];
    s32 unkc0[3];
    struct Battle256CC0Object7* unkcc[3];
    s32 unkd8[3];
    u8 unke4[0x10];
    struct Battle252F50Object5* unkf4;
    u16 unkf8;
    u16 unkfa;

    union
    {
        u8 unkfc;
        BattleEndBits unkfc_bits;
    };

    union
    {
        u8 unkfd;
        BattleEndBits unkfd_bits;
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
s32 compute_victory_recovery(Battle252280Object* self, Battle252280Object3* actor, Battle252280Object4* hp_gain, Battle252280Object5* mp_gain);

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
