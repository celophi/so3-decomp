#ifndef SO3_OVERLAYS_3454_00_BATTLE_TAIL_LINE_H
#define SO3_OVERLAYS_3454_00_BATTLE_TAIL_LINE_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"

struct Battle3CD950Object2;
class BattleObject;

/** Base of the battle objects with vtable D_16BB00 in main data. */
class BattleTailLineSource
{
public:
    FieldVec4A start_color;
    FieldVec4A end_color;
    float start_width;
    float end_width;
    s32 point_count;
    u8 has_opacity;
    u8 scales_with_distance;
    u8 pause_mask;
    u8 unk2f[0x1];
    void* delayed_positions;
    s32 delay;
    u8 delay_index[0x4];
    float width_scale;
    float opacity;

    BattleTailLineSource()
    {
        has_opacity = 0;
        scales_with_distance = 0;
        pause_mask = 0;
        delay = 0;
        width_scale = 1.0f;
        opacity = 1.0f;
        delayed_positions = 0;
    }

    /** @brief Delete the array at unk30. */
    virtual ~BattleTailLineSource();

    virtual void* get_position() = 0;

    virtual float get_opacity() = 0;
};

/** Battle object with vtable D_16BAE0 in main data. */
class BattleObjectTailSource : public BattleTailLineSource
{
public:
    virtual ~BattleObjectTailSource();

    virtual void* get_position();

    virtual float get_opacity();

    BattleObject* followed_object;
    u8 unk54[0xC];
    FieldVec4A position;
};

/** Battle object with vtable D_16CB30 in main data. */
class BattleCellTailSource : public BattleTailLineSource
{
public:
    virtual ~BattleCellTailSource();

    virtual void* get_position();

    virtual float get_opacity();

    /**
     * @brief Work out where the particle is, for the front of its tail line.
     * @return Address of the position.
     */
    s32 get_cell_tail_position();

    void* cell;
    void* model;
    u8 unk58[0x8];
    u8 position[1];
    u8 unk61[0xF];
};

/** Battle object with vtable D_16D650 in main data. */
class BattleChargeTailSource : public BattleTailLineSource
{
public:
    virtual ~BattleChargeTailSource();

    virtual void* get_position();

    virtual float get_opacity();

    void* model;
    u8 unk54[0xC];
};

/** Battle object with vtable D_16D690 in main data. */
class BattleSparkTailSource : public BattleTailLineSource
{
public:
    virtual ~BattleSparkTailSource();

    virtual void* get_position();

    virtual float get_opacity();

    /** @brief Return how opaque the spark is, for its tail line. */
    void get_spark_tail_opacity();

    /**
     * @brief Work out where the spark is, for the front of its tail line.
     * @return Address of the position.
     */
    s32 get_spark_tail_position();

    Battle3CD950Object2* grid;
    void* model;
    s32 cell_index;
    u8 unk5c[0x4];
    u8 position[1];
    u8 unk61[0xF];
};

#endif
