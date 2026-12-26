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

    /** @brief Show the effect that gives the caster what was drained. It follows the caster and ends by itself. */
    void create_blood_scylla_cure();

    /** @brief Make the sparks that fly from the targets to a point 200 units above the effect. */
    void create_blood_scylla_sparks();

    /**
     * @brief Load the effect and list the actors of one side as its victims.
     * @param model_data Model file.
     * @param animation_data Animation file.
     * @param shape_data Hit shape file, or zero.
     * @param owns_shape_data Whether the effect frees the hit shape.
     * @return One if the effect was loaded, zero otherwise.
     */
    s32 load_blood_scylla(void* model_data, s32 animation_data, s32 shape_data, s32 owns_shape_data);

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

#endif
