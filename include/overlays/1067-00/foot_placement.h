#ifndef SO3_OVERLAYS_1067_00_FOOT_PLACEMENT_H
#define SO3_OVERLAYS_1067_00_FOOT_PLACEMENT_H

#include "types.h"
#include "overlays/1067-00/character_actor.h"

#ifdef __cplusplus
struct FieldVec4B;
class LibClass173180;
class LibTransform;
#else
typedef struct FieldVec4B FieldVec4B;
typedef struct LibClass173180 LibClass173180;
typedef struct LibTransform LibTransform;
#endif

#ifdef __cplusplus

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
    FieldFootPlacement(FieldClass152F00* owner, const char* foot_name, const char* toe_name, const char* step_name);

    /**
     * @brief Track the foot against the ground and, while planted, hold the foot and toe where the step marker's
     * channel says.
     * @param planted Nonzero to probe the ground under the foot; zero to follow the step marker.
     * @return One when the foot was pulled up onto a slope, otherwise zero.
     */
    s32 update(s32 planted);

    /** @brief Move both targets back to the origin and clear the first flag. */
    void reset_targets()
    {
        unk00 = FieldVec4B(0.0f, 0.0f, 0.0f, 1.0f);
        unk10 = FieldVec4B(0.0f, 0.0f, 0.0f, 1.0f);
        unk30_0 = 0;
    }

    FieldVec4B unk00;
    FieldVec4B unk10;
    FieldVec4B unk20;
    u8 unk30_0 : 1;
    u8 unk30_1_7 : 7;
    u8 unk31[0xF];
    FieldClass152F00* actor;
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
    float unk9c;
    float unka0;
    float unka4;
    u32 unka8;
    u8 unkac_0 : 1;
    u8 unkac_1 : 1;
    u8 unkac_2 : 1;
    u8 unkac_3 : 1;
    u8 unkac_4 : 1;
    u8 unkac_5_7 : 3;
    u8 unkad[3];
};
#endif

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
