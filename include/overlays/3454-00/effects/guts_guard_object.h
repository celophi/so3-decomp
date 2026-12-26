#ifndef SO3_OVERLAYS_3454_00_EFFECTS_GUTS_GUARD_OBJECT_H
#define SO3_OVERLAYS_3454_00_EFFECTS_GUTS_GUARD_OBJECT_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"

class Battle3A6800Effect;
struct Battle3A6600Object4;

/** Model effect with its own scene, with vtable D_16ED20 in main data. */
class BattleGutsGuardModel : public BattleModelEffect
{
public:
    virtual ~BattleGutsGuardModel();

    virtual void update();

    virtual u8 load(void* value0, s32 value1, s32 value2);

    u8 unk220[0x4];
    void* palettes;
    void* unk228[3];
    void* unk234[3];
    u8 unk240[0x300];
    BattleGutsGuardScene unk540;
    Battle3A6800Effect* fragments;
    float unk5f4;
    s8 is_shown;
    u8 unk5f9[0x7];
};

void light_guts_guard_cell(Battle3A6600Object4* self, u8 row, u8 column, u8 is_breaking);

#endif
