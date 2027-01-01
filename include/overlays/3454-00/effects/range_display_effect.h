#ifndef SO3_OVERLAYS_3454_00_EFFECTS_RANGE_DISPLAY_EFFECT_H
#define SO3_OVERLAYS_3454_00_EFFECTS_RANGE_DISPLAY_EFFECT_H

#include "types.h"
#include "overlays/3454-00/battle_emitters.h"

class BattleRangeDisplay;
class BattleMultiWaveModel;
struct Battle39F2E0Object6;

/** Ring that shows how far an attack reaches, with vtable D_16E890 in main data. */
class BattleRangeDisplay : public BattlePooledEffect
{
public:
    BattleRangeDisplay();

    virtual ~BattleRangeDisplay();

    /** Start a new wave each time the pulse of the range display comes round. */
    virtual void update();

    /** Create the ground circle and the rising waves of the range display. */
    virtual s32 create();

    u8 unk28[0x8];
    FieldVec4A unk30;
    Battle39F2E0Object6* unk40;
    BattleMultiWaveModel* unk44;
    float unk48;
    float radius;
    float unk50;
    s32 color;
    float wave_width;
    float unk5c;
    u8 side_count;
    u8 ring_count;
    s8 unk62;
    s8 unk63;
    s8 unk64;
    u8 unk65[0xB];
};

#endif
