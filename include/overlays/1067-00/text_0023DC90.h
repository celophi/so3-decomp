#ifndef SO3_OVERLAYS_1067_00_TEXT_0023DC90_H
#define SO3_OVERLAYS_1067_00_TEXT_0023DC90_H

#include "types.h"
#include "main/resident_data.h"
#include "overlays/lib/vector.h"

#ifdef __cplusplus
extern "C" {
#endif

/** Partial object passed to func_00249880, with a target at offset 0x80 and state flags at offset 0x590. */
typedef struct FieldObject24B6B0
{
    u8 unk00[0x80];
    void* target;
    u32 unk84;
    s32 value;
    u8 unk8c[0x504];
    u8 unk590_0 : 1;
    u8 unk590_1 : 1;
    u8 unk590_2 : 1;
    u8 unk590_3 : 1;
    u8 unk590_4_7 : 4;
} FieldObject24B6B0;
typedef struct FieldObject24B4C0 FieldObject24B4C0;
typedef struct FieldObject24B490 FieldObject24B490;

/**
 * @brief Process the receiver when it has a target and an active resident entry.
 * @param object Receiver to process.
 * @param value Value passed to the field helper.
 */
void func_00249880(FieldObject24B6B0* object, const void* value);

/**
 * @brief Intersect a line with a plane.
 * @param plane 16-byte aligned plane: normal in x, y and z, distance in w.
 * @param origin 16-byte aligned point on the line.
 * @param direction 16-byte aligned line direction.
 * @param output 16-byte aligned destination; receives the intersection with w = 1.
 */
void func_0023E2A0(const void* plane, const void* origin, const void* direction, void* output);

/**
 * @brief Project a triangle onto an axis.
 * @param object Unused.
 * @param axis Axis to project onto.
 * @param vertices The triangle's three vertices.
 * @param min Receives the smallest projection.
 * @param max Receives the largest projection.
 */
void func_00243AB0(void* object, const FieldVec4A* axis, const FieldVec4A* const* vertices, float* min, float* max);

/**
 * @brief Build a vector from three 16-byte points; FieldClass150250 uses it for each face of its box.
 * @param points Array of three 16-byte aligned points.
 * @param result 16-byte aligned destination.
 */
void func_0023E2F0(const void* points, void* result);

/**
 * @brief Select the target word, retaining it for sentinel -2.
 * @param object Target receiver.
 * @param value Word to select.
 */
void func_00249AB0(void* object, s32 value);

/**
 * @brief Add one entry when the resident entry owner exists.
 * @param object Calling object; unused here.
 * @param value Value passed to the entry lookup.
 * @param strength Float setting for the new entry.
 */
void func_0024A030(void* object, void* value, float strength);

typedef struct FieldObject24C300 FieldObject24C300;

/** Partial target containing two signed bytes at offsets 8 and 9. */
typedef struct FieldPairAt08
{
    u8 unk00[8];
    s8 unk08;
    s8 unk09;
} FieldPairAt08;

/**
 * @brief Copy two signed bytes to a target when it exists.
 * @param owner Calling object; unused here.
 * @param target Target containing the byte pair.
 * @param first First byte.
 * @param second Second byte.
 */
void func_0024A8A0(void* owner, FieldPairAt08* target, s8 first, s8 second);

/**
 * @brief Return the current field context's attached object at offset 8.
 * @param ref Holder of the current field context.
 * @return The pointer held at context offset 8.
 */
ResidentContext08* func_0024B4B0(ResidentContextRef* ref);

/**
 * @brief Read the linked pointer at receiver offset 0x7C.
 * @param object Receiver containing the pointer.
 * @return The linked pointer.
 */
void* func_0024B490(const FieldObject24B490* object);

/**
 * @brief Read the pointer at offset 0xDC of a resident context.
 * @param context Context containing the pointer.
 * @return The context pointer at offset 0xDC.
 */
void* func_0024B4A0(const ResidentContext08* context);

/**
 * @brief Read the receiver's halfword at offset 0x6C.
 * @param object Receiver containing the halfword.
 * @return The unsigned halfword value.
 */
u16 func_0024B4C0(const FieldObject24B4C0* object);

/**
 * @brief Update the receiver value and notify its target when present.
 * @param object Receiver to update.
 * @param value New value, or -1 to keep the current value.
 */
void func_0024B6B0(FieldObject24B6B0* object, s32 value);

/**
 * @brief Handle the receiver's target.
 * @param object Receiver whose value is used by the handler.
 * @param target Target to handle.
 */
void func_0024B4D0(FieldObject24B6B0* object, void* target);

/**
 * @brief Run the first update when both receiver state bits are clear.
 * @param object Receiver to update.
 */
void func_0024C300(FieldObject24C300* object);

/**
 * @brief Run the second update when both receiver state bits are clear.
 * @param object Receiver to update.
 */
void func_0024C340(FieldObject24C300* object);

void func_00246960(FieldObject24C300* object);

/** Partial rigid body: linear velocity at 0x300, angular velocity at 0x320 and centre of rotation at 0x460. */
typedef struct FieldRigidBody246B50
{
    u8 unk00[0x300];
    LibVector4 linear_velocity;
    u8 unk310[0x10];
    LibVector4 angular_velocity;
    u8 unk330[0x130];
    LibVector4 centre;
} FieldRigidBody246B50;

/**
 * @brief Compute the velocity of a point on the body, with w set to one.
 * @param body Rigid body.
 * @param point Aligned point.
 * @param velocity Aligned vector receiving the velocity.
 */
void func_00246B50(const FieldRigidBody246B50* body, const LibVector4* point, LibVector4* velocity);

void func_002468A0(FieldObject24C300* object);

#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
#include "overlays/lib/animation_channels.h"
#include "overlays/lib/battle_setup.h"
#include "overlays/lib/camera_packet.h"
#include "overlays/lib/color_fade.h"
#include "overlays/lib/disc_effects.h"
#include "overlays/lib/emission_vu0.h"
#include "overlays/lib/field_runtime.h"
#include "overlays/lib/game_state.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/lib/indicators.h"
#include "overlays/lib/item_allocation.h"
#include "overlays/lib/lib.h"
#include "overlays/lib/light_glare.h"
#include "overlays/lib/string_label.h"
#include "overlays/lib/text_widget.h"
#include "overlays/lib/moving_widget.h"
#include "overlays/lib/object_registry.h"
#include "overlays/lib/save_data.h"
#include "overlays/lib/tracks.h"

class FieldClass153330;

/**
 * @brief Reset the actor's motion state.
 * @param actor Actor to reset.
 * @param flags Bit 0 selects the full reset.
 */
extern "C" void func_0024A750(FieldClass153330* actor, u32 flags);

/**
 * @brief Add a scaled direction to the vector at offset 0x2F0.
 * @param actor Actor to move.
 * @param direction Direction to add.
 * @param amount Scale, multiplied by the actor's rate at offset 0x4AC over 60.
 */
extern "C" void func_0023DE30(FieldClass153330* actor, const FieldVec4A* direction, float amount);

/** Transform list used by the field context. */
class FieldClass1534B0 : public LibClass178FC0
{
public:
    /** @brief Initialize the transform list and its packet buffer. */
    FieldClass1534B0()
    {
        type_id = 0x4100;

        func_004E13D0();

        func_004E10B0(0x1000);
    }

    /** @brief Remove every object from the list. */
    virtual ~FieldClass1534B0();

    /** @brief Centre the bounding sphere on the context object's position, then update the list. */
    virtual void update();

    /**
     * @brief Return the list's bounding sphere.
     * @return The sphere at offset 0x120.
     */
    virtual const LibVector4* get_bounding_sphere();

    LibVector4 unk120;
};
#endif

#endif
