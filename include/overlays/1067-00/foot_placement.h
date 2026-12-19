#ifndef SO3_OVERLAYS_1067_00_FOOT_PLACEMENT_H
#define SO3_OVERLAYS_1067_00_FOOT_PLACEMENT_H

#include "types.h"
#include "overlays/1067-00/character_actor.h"

struct FieldVec4B;
class LibClass173180;
class LibTransform;

/** Partial 0xB0-byte foot placement helper: an actor's foot, toe and step-marker transforms. */
class FieldFootPlacement
{
public:
    /**
     * @brief Find the actor's foot, toe and step-marker transforms and measure the foot's distance to the marker.
     * @param owner Actor whose transforms to find.
     * @param foot_name Foot transform's name.
     * @param toe_name Toe transform's name.
     * @param step_name Step marker's name.
     */
    FieldFootPlacement(FieldCharacterActor* owner, const char* foot_name, const char* toe_name, const char* step_name);

    /**
     * @brief Track whether the foot has lifted off or landed, then either probe the ground under it and keep the
     * planted point, or hold the foot and toe where they were while the step marker's channel says the foot is down.
     * @param probe_ground Nonzero to probe the ground under the foot; zero to follow the step marker.
     * @return One when the foot was pulled up onto a slope, otherwise zero.
     */
    s32 update(s32 probe_ground);

    /** @brief Move the planted point and the second target back to the origin and forget the planted point. */
    void reset_targets()
    {
        planted_point = FieldVec4B(0.0f, 0.0f, 0.0f, 1.0f);
        unk10 = FieldVec4B(0.0f, 0.0f, 0.0f, 1.0f);
        planted_point_valid = 0;
    }

    FieldVec4B planted_point;
    FieldVec4B unk10;
    FieldVec4B unk20;
    u8 planted_point_valid : 1;
    u8 unk30_1_7 : 7;
    u8 unk31[0xF];
    FieldCharacterActor* actor;
    LibTransform* foot;
    LibTransform* toe;
    LibTransform* step;
    LibClass173180* channel;
    s32 channel_key;
    u8 unk58[8];
    FieldVec4B foot_position;
    FieldVec4B foot_target;
    FieldVec4B toe_target;
    float unk90;
    float ground_height;
    float step_distance;
    float lift_hold;
    float land_hold;
    float height_offset;
    u32 unka8;
    u8 just_lifted : 1;
    u8 lifted : 1;
    u8 just_landed : 1;
    u8 landed : 1;
    u8 holding_step : 1;
    u8 unkac_5_7 : 3;
    u8 unkad[3];
};

/**
 * @brief Read a transform's position from its combined matrix.
 * @param transform Transform to read.
 * @param position Receives the position, with w set to one.
 */
static inline void field_transform_position(const LibTransform* transform, FieldVec4B* position)
{
    position->x = transform->base_transform.m[0][3];
    position->y = transform->base_transform.m[1][3];
    position->z = transform->base_transform.m[2][3];
    position->w = 1.0f;
}

#endif
