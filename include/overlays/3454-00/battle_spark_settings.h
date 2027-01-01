#ifndef SO3_OVERLAYS_3454_00_BATTLE_SPARK_SETTINGS_H
#define SO3_OVERLAYS_3454_00_BATTLE_SPARK_SETTINGS_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"

/** Look of the tail lines that follow the sparks of an emitter. */
struct BattleSparkTailSettings
{
    FieldVec4A start_color;
    FieldVec4A end_color;
    float start_width;
    float end_width;
    s32 point_count;
    u8 has_opacity;
    u8 scales_with_distance;
    u8 pause_mask;
    u8 unk2f[0x1];
};

/** Bits of BattleSparkSettings::emission_flags: the rate counts per frame, not per tick, and another rate is used off the screen. */
enum
{
    SPARK_RATE_PER_FRAME = 1,
    SPARK_RATE_OFF_SCREEN = 2
};

/** Unit of BattleSparkSettings::trail_step, the space between two points of a trail. */
enum BattleSparkTrailKind
{
    SPARK_TRAIL_DISTANCE = 1,
    SPARK_TRAIL_SECONDS = 2,
    SPARK_TRAIL_FRAMES = 3
};

/** Settings that a spark emitter creates its model and its particle grid from. */
struct BattleSparkSettings
{
    FieldVec4A position;
    FieldVec4A position_range;
    FieldVec4A color;
    FieldVec4A velocity;
    FieldVec4A acceleration;
    FieldVec4A spin_speed;
    FieldVec4A spin_acceleration;
    FieldVec4A spin_spread;
    s32 image_file;
    s32 spread_axes;
    s32 emission_flags;
    float emission_rate;
    float offscreen_emission_rate;
    s32 primitive;
    s32 blend_mode;
    float start_radius;
    s32 image_index;
    float start_delay;
    float velocity_spread;
    s32 end_mode;
    float end_limit;
    float alpha_speed;
    float alpha_acceleration;
    float width;
    float height;
    float size_spread;
    float sprite_spin_speed;
    float point_size;
    s32 trail_kind;
    float trail_step;
    float max_distance;
    s32 spark_count;
    s32 trail_length;
    float gravity;
    u8 unke8[0x8];
    BattleSparkTailSettings tail_line;
    u8 has_tail_lines;
    u8 trail_shrinks;
    u8 trail_fades;
    u8 starts_with_full_trail;
    u8 animates_tiles;
    u8 scales_with_camera_distance;
    u8 flies_to_target;
    u8 effect_pause_mask;
    u8 unk128[0x8];
};

#endif
