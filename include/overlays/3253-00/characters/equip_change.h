#ifndef SO3_OVERLAYS_3253_00_CHARACTERS_EQUIP_CHANGE_H
#define SO3_OVERLAYS_3253_00_CHARACTERS_EQUIP_CHANGE_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"

class Battle263530Object7;
struct Battle263ED0Object14;
class Battle263ED0Object15;
struct Battle264560Object;
struct ResidentResourceHeader;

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

void* construct_equipment_change(Battle264560Object* self);

#endif
