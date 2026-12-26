#ifndef SO3_OVERLAYS_3253_00_ENEMIES_WILL_O_WISP_H
#define SO3_OVERLAYS_3253_00_ENEMIES_WILL_O_WISP_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "vu0.h"

class BattleGeneralAttack;
class BattleModelEffect;
class LibPooledVectorTrack;

/** Node of a scene whose color an enemy changes. */
struct BattleColorNode
{
    /**
     * @brief Read the color.
     * @return Color before it is mixed with the base color.
     */
    const FieldVec4A& get_color() const
    {
        return color;
    }

    /**
     * @brief Change the color and mix it with the base color.
     * @param value New color.
     */
    void set_color(const FieldVec4A& value)
    {
        color = value;
        vu0_multiply_xyzw(&mixed_color, &base_color, &color);
    }

    u8 unk00[0x560];
    FieldVec4A base_color;
    FieldVec4A color;
    FieldVec4A mixed_color;
};

/** Entry of a scene that holds a color node. */
struct BattleColorNodeEntry
{
    u8 unk00[0x3E4];
    BattleColorNode* node;
};

/** Battle object with vtable D_15EB80 in main data. */
class BattleWillOWispActor : public BattleEnemyActor
{
public:
    BattleWillOWispActor();

    virtual ~BattleWillOWispActor();

    virtual void update();

    virtual void on_model_created();

    virtual void update_appearance();

    virtual void on_state_change(u8 value0, u8 value1);

    virtual void update_attack();

    virtual void update_skill_1();

    virtual void update_skill_2();

    s32 variant;
    BattleObjectRef<BattleModelEffect> body_effect;
    BattleObjectRef<BattleModelEffect> burst_effect;
    BattleObjectRef<BattleGeneralAttack> attack;
    LibPooledVectorTrack* color_tracks[4];
    BattleColorNode* color_nodes[4];
    float color_time;
    float texture_offset;
    s32 sound_handles[2];
    u8 unk2ff4[0xC];
};

#endif
