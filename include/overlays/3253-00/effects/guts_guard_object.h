#ifndef SO3_OVERLAYS_3253_00_EFFECTS_GUTS_GUARD_OBJECT_H
#define SO3_OVERLAYS_3253_00_EFFECTS_GUTS_GUARD_OBJECT_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"

class Battle3A6800Effect;
struct Battle3A6600Object4;

/** Model effect with its own scene, with vtable D_168AE0 in main data. */
class BattleGutsGuardModel : public BattleModelEffect
{
public:
    virtual ~BattleGutsGuardModel();

    virtual void update();

    virtual u8 load(void* value0, s32 value1, s32 value2);

    u8 unk220[0x4];
    void* palettes;
    u8 unk228[0x318];
    BattleGutsGuardScene unk540;
    Battle3A6800Effect* fragments;
    u8 unk5f4[0x4];
    s8 is_shown;
    u8 unk5f9[0x7];
};

void light_guts_guard_cell(Battle3A6600Object4* self, u8 row, u8 column, u8 is_breaking);

#endif
