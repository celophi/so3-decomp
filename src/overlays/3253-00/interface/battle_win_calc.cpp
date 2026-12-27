#include "overlays/3253-00/interface/battle_win_calc.h"
#include "overlays/3253-00/outside_functions.h"

s32 func_00400620(void* object0, void* object1, void* object2);

s32 func_00400A60(void* object0, void* object1, void* object2);

s32 func_00400CD0(void* object0, void* object1, void* object2);

s32 func_00401E50(void* object0, void* object1, void* object2);

struct Battle252100Object
{
    u8 unk00[0x500];
    s32 unk500;
    s32 unk504;
};

struct Battle252100Object2
{
    s32 unk00;
};

struct Battle252100Object3
{
    s32 unk00;
};

struct Battle252100Object4
{
    s32 unk00;
};

struct Battle252100Object5
{
    s32 unk00;
};

struct Battle252100Object6
{
    s32 unk00;
};

/**
 * @brief Level a character up as far as its experience allows and list what it has learned.
 * @param unused Not used.
 * @param record Character record.
 * @param equipment Character's equipment record.
 * @param level_gain Receives the number of levels gained.
 * @param sp_gain Receives the SP gained.
 * @param cp_gain Receives the CP gained.
 * @param learned_abilities Receives the learned codes, up to 90; tactical skills are negative.
 * @param learned_count Receives the number of learned codes.
 * @return 1, or 0 if there was no memory.
 */
s32 level_up_character(s32 unused, void* record, void* equipment, Battle252100Object2* level_gain, Battle252100Object3* sp_gain, Battle252100Object4* cp_gain,
                       Battle252100Object5* learned_abilities, Battle252100Object6* learned_count)
{
    // TODO: My guess is something was done to the pointer here; without it the registers come out differently.
    learned_abilities = learned_abilities;
    Battle252100Object* report = (Battle252100Object*)operator new(0x508, 405, g_battle_win_calc_cpp_name);

    if (report != 0)
    {
        report = (Battle252100Object*)func_00403060(report);
    }

    if (report == 0)
    {
        level_gain->unk00 = 0;
        return 0;
    }

    level_gain->unk00 = func_00401E50(report, record, equipment);
    s32 count = 0;
    sp_gain->unk00 = report->unk500;
    cp_gain->unk00 = report->unk504;

    while (true)
    {
        s32 battle_skill = func_00400CD0(report, record, equipment);

        if (battle_skill == 0 || count >= 90)
        {
            break;
        }

        learned_abilities->unk00 = battle_skill;
        count++;
        learned_abilities++;
    }

    while (true)
    {
        s32 symbology = func_00400A60(report, record, equipment);

        if (symbology == 0 || count >= 90)
        {
            break;
        }

        learned_abilities->unk00 = symbology;
        count++;
        learned_abilities++;
    }

    while (true)
    {
        s32 tactical_skill = func_00400620(report, record, equipment);

        if (tactical_skill == 0 || count >= 90)
        {
            break;
        }

        count++;
        learned_abilities->unk00 = -tactical_skill;
        learned_abilities++;
    }

    learned_count->unk00 = count;
    operator delete(report);
    return 1;
}
