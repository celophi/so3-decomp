#ifndef SO3_OVERLAYS_3253_00_CHARACTERS_EQUIP_CHANGE_H
#define SO3_OVERLAYS_3253_00_CHARACTERS_EQUIP_CHANGE_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"

class Battle263530Object7;
struct Battle263ED0Object14;
class Battle263ED0Object15;
class Battle2639A0Object;
class BattleWeaponChanger;

struct ResidentResourceHeader;

/** Swaps the equipment of an actor during battle, with vtable D_15A5E0 in main data. */
class BattleEquipmentChange : public LibListObject
{
public:
    BattleEquipmentChange();

    virtual ~BattleEquipmentChange();

    /** Run an equipment change: fade the actor out, read the new model file, swap the model and fade the actor in. */
    virtual void update();

    Battle2639A0Object* unk14;
    void* file_reader;
    BattleWeaponChanger* unk1c;
    s32 unk20;
    s32 unk24;
    s8 unk28;
    s8 unk29;
    s8 unk2a;
    u8 unk2b;
    u16 unk2c;
    u8 unk2e[0x2];
};

/** Swaps an actor's weapon model once its resource is read, with vtable D_15A5C0 in main data. */
class BattleWeaponChanger : public LibListObject
{
public:
    BattleWeaponChanger()
    {
        unk14 = 0;
        unk18 = 0;
    }

    virtual ~BattleWeaponChanger()
    {
    }

    virtual s32 get_default_list_kind()
    {
        return 14;
    }

    /** @brief Advance the object. */
    virtual void update();

    s32 unk14;
    s32 unk18;
    Battle263530Object7* unk1c;
    ResidentResourceHeader* unk20;
    s32 unk24;
    u8 unk28;
};

/**
 * @brief Refresh an actor's equipment and prepare the change of its model.
 *
 * Nothing more happens when the new weapon has the same model, or in the states of the first two characters that
 * have a model of their own.
 *
 * @param self Equipment change to prepare.
 * @param actor Actor whose equipment changed.
 * @return 1 if a model change was started, otherwise 0.
 */
s32 start_equipment_change(Battle263ED0Object14* self, Battle263ED0Object15* actor);

#endif
