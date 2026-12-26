#ifndef SO3_OVERLAYS_3253_00_MAGIC_BLOOD_SCYLLA_OBJECT_H
#define SO3_OVERLAYS_3253_00_MAGIC_BLOOD_SCYLLA_OBJECT_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"

class Battle392CD0Object;
class BattleBloodScyllaEffect;
/** Battle object with vtable D_166640 in main data. */
class BattleBloodScyllaEffect : public BattleEffect
{
public:
    BattleBloodScyllaEffect()
    {
        state = 0;
        sparks = 0;
        drained_mp = 0;
        drained_hp = 0;
    }

    virtual ~BattleBloodScyllaEffect();

    virtual void update();

    virtual u8 load(void* value0, s32 value1, s32 value2, s32 value3);

    FieldVec4A drain_position;
    Battle392CD0Object* sparks;
    void* victims;
    float unk478;
    u8 unk47c[0x38];
    s32 victim_count;
    s32 cure_model_data;
    s32 cure_animation_data;
    s32 drained_hp;
    s32 drained_mp;
    u8 unk4c8[0x8];
};

/**
 * @brief Make the sparks that fly from the targets to a point 200 units above the effect.
 * @param self Effect to work on.
 */
void create_blood_scylla_sparks(BattleBloodScyllaEffect* self);

#endif
