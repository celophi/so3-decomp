#ifndef SO3_OVERLAYS_1067_00_ACTOR_BASE_H
#define SO3_OVERLAYS_1067_00_ACTOR_BASE_H

#include "types.h"
#include "overlays/1067-00/actor_commands.h"
#include "overlays/1067-00/map_object.h"
#include "overlays/1067-00/path_motion.h"

#ifdef __cplusplus
struct FieldClass1515D0;
class FieldClass151640;
class FieldClass152430;
struct FieldShapeOwner18;
struct FieldVec4A;
struct FieldVec4B;
class LibTransform;
#else
typedef struct FieldClass1515D0 FieldClass1515D0;
typedef struct FieldClass151640 FieldClass151640;
typedef struct FieldClass152430 FieldClass152430;
typedef struct FieldShapeOwner18 FieldShapeOwner18;
typedef struct FieldVec4A FieldVec4A;
typedef struct FieldVec4B FieldVec4B;
typedef struct LibTransform LibTransform;
#endif

/** Partial receiver containing word flags and an object pointer. */
typedef struct FieldFlaggedPointerA0
{
    u8 unk00[0x70];
    u32 unk70;
    u8 unk74[0xD];
    u8 unk81_0 : 1;
    u8 unk81_rest : 7;
    u8 unk82[0x1E];
    void* unka0;
    s32 unka4;
} FieldFlaggedPointerA0;

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Clear a matching object pointer when the word flag is set.
 * @param object Receiver containing the pointer and flags.
 * @param value Object pointer to compare.
 */
void func_001FF4A0(FieldFlaggedPointerA0* object, void* value);

/**
 * @brief Test transform attachments against another shape resource.
 * @param object Attachment list and resource owner.
 * @param other Resource supplying the other shape descriptor.
 * @param point Point transformed in place when an attachment passes the test.
 * @return One when a test passes, otherwise zero.
 */
u8 func_0020CE40(struct FieldClass151640* object, struct FieldClass1515D0* other, struct FieldVec4A* point);

/**
 * @brief Test the attached shape and its listed entries against another resource.
 * @param object Shape storage and list owner.
 * @param other Resource storage supplying the other shape descriptors.
 * @return One when a predicate succeeds, otherwise zero.
 */
s32 func_0020D330(struct FieldClass154D20* object, struct FieldClass1515D0* other);

/** Shape record currently selected by the attribute predicate. */
extern struct FieldShapeRecord20* D_001B656C;
#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Return the receiver's heading.
 * @param object Field receiver.
 * @return Heading in radians, from its rotation applied to the x axis.
 */
float func_002273B0(struct FieldClass152430* object);

/**
 * @brief Apply a vector with the supplied scale.
 * @param object Field receiver.
 * @param vector Vector to apply.
 * @param scale Application scale.
 */
void func_00227740(struct FieldClass152430* object, const struct FieldVec4B* vector, float scale);

/**
 * @brief Build a four-float value, pass it through the library helper, and copy it to output.
 * @param unused0 Unused first argument.
 * @param unused1 Unused second argument.
 * @param output Destination for the four floats.
 * @param unused2 Unused float argument.
 */
void func_002276F0(void* unused0, const void* unused1, float* output, float unused2);
#ifdef __cplusplus
}
#endif

#ifdef __cplusplus

/**
 * @brief Attach the actor to a parent object.
 * @param actor Actor to attach.
 * @param parent Parent object, or null to detach.
 * @param name Optional attachment point name.
 * @param force Nonzero to reattach to the current parent.
 * @param keep_offset Nonzero to keep the actor's current offset.
 */
extern "C" s32 func_00226CC0(FieldClass152430* actor, FieldFlaggedListObject* parent, const char* name, s32 force,
                             s32 keep_offset);
#endif

extern "C" FieldShapeRecord20* D_001B6438;
#ifdef __cplusplus

/**
 * Partial FieldClass151510 with 13 more virtual slots, with vtable D_152430 in
 * main data. Its constructor sets type bit 0x2 in unk78.
 * Overrides of earlier slots other than slots 9 and 15 are not declared yet.
 */
/**
 * Shape contact kept by an actor: a copy of the Lib shape test result's members, then a vector and a word of its
 * own.
 */
struct FieldShapeContact60
{
    u32 unk00;
    FieldShapeOwner18* owner;
    void* unk08;
    FieldShapeRecord20* record;
    void* unk10;
    struct LibTransformOwner* unk14;
    struct LibTransformOwner* unk18;
    const void* unk1c;
    const void* unk20;
    const void* unk24;
    const void* unk28;
    const void* unk2c;
    const void* unk30;
    FieldVec4B unk40;
    u32 unk50;
};

class FieldClass152430 : public FieldClass151510
{
public:
    /**
     * @brief Release through the Lib heap.
     * @param object Storage to release.
     */
    static void operator delete(void* object);

    /** @brief Initialize the actor fields and its embedded command list. */
    FieldClass152430();

    /** @brief Keep the current position as the previous one and clear the velocity. */
    void begin_motion_frame()
    {
        unk170 = unk20;
        unk190 = FieldVec4A(0.0f, 0.0f, 0.0f, 1.0f);
    }

    /** @brief Destroy the object. */
    virtual ~FieldClass152430();

    /** @brief Detach the actor and every actor attached to it, then run the base handler. */
    virtual void func_001DD7B0();

    /** @brief Update the base actor and its node list, then advance the turn toward the target rotation. */
    /** @brief Advance the actor. */
    virtual void update();

    /**
     * @brief Load the actor resource through the base, make sure the motion list exists and apply the actor's
     *        'ATRC' resource.
     * @param key Resource key, or -1.
     * @return One on success, zero otherwise.
     */
    virtual s32 func_00204A10(s32 key);

    /**
     * @brief Run the base handler.
     * @param other Other object.
     * @return Status result.
     */
    virtual s32 func_00204480(void* other);

    /**
     * @brief Restore the saved parent transform, run the base handler, save the motion tracks and free the owned buffer.
     * @param value Release mode; the release ring passes zero, and only then are the tracks saved.
     */
    virtual void func_00204E40(s32 value);

    /**
     * @brief Run the base handler, reattach the actor to its parent and rebuild the saved motion tracks.
     * @return One on success, zero when the base handler or the reattachment fails.
     */
    virtual s32 func_00205140();

    /**
     * @brief Test the inherited gate while flag bit 5 at offset 0x8C is clear.
     * @return True when both conditions pass.
     */
    virtual bool func_00204420();

    /**
     * @brief Optionally copy a vector to offset 0x20, then update the vectors at offsets 0x170-0x190.
     * @param value Vector to copy, or null to keep the current one.
     */
    virtual void func_00205710(const FieldVec4A* value);

    /** @brief Apply the motion step, settle on the ground or follow the carrier, then sync the transform. */
    virtual void func_001DE3B0();

    /**
     * @brief Return the default result for slot 19.
     * @return Always zero.
     */
    virtual s32 func_00203990();

    /**
     * @brief Query the scene's ground height under the actor, from 25 units higher while bit 0x100 is set.
     * @return Ground height.
     */
    virtual float func_00227840();

    /** @brief Copy the vector at offset 0x20 to offset 0x170 and set offset 0x190 to (0, 0, 0, 1). */
    virtual void func_001DE3D0();

    /**
     * @brief Default move query: report no free move and no actor touched.
     * @param channel Unused.
     * @param other Unused.
     * @param position Unused.
     * @param offset Unused.
     * @param out Unused.
     * @param target Receives null.
     * @return Always zero.
     */
    virtual s32 func_002039A0(FieldClass154D20* channel, FieldClass1515D0* other, const FieldVec4A* position,
                              const FieldVec4A* offset, FieldVec4A* out, FieldClass152430** target);

    /** @brief Virtual handler slot 23. */
    virtual void func_00227CC0();

    /** @brief Default handler that performs no work. */
    virtual void func_001DE3C0();

    /** @brief Clear bit 0x40 of the flags at 0x204. */
    virtual void func_001FED00();

    /**
     * @brief Default scalar-setting handler.
     * @param setting Setting to ignore.
     * @param value Scalar to ignore.
     */
    virtual void func_002039B0(u8 setting, float value);

    /**
     * @brief Copy the vector at 0x20 to 0x170, set the vectors at 0x180 and 0x190 to (0, 0, 0, 1), clear 0x1F0
     * and flag bit 0, then call slot 30.
     */
    virtual void func_00228DD0();

    /**
     * @brief Virtual handler slot 28.
     * @param flags Flag word; bit 0 and the remaining bits select different updates.
     */
    virtual void func_00226C10(u32 flags);

    /**
     * @brief Test whether the actor is moving.
     * @return True when the vector at offset 0x180 is nonzero.
     */
    virtual bool func_002039C0() const;

    /** @brief Virtual handler slot 30. */
    virtual void func_00203A30();

    /** @brief Jump the field script to the actor's script offset with its event packet, then set flag 0x40. */
    virtual void func_002270D0();

    /**
     * @brief Test whether an object is stored at offset 0x148.
     * @return True when the pointer at offset 0x148 is set.
     */
    bool test_unk148() const
    {
        if (unk148)
        {
            return true;
        }

        return false;
    }

    /**
     * @brief Test bits of the word at offset 0x204.
     * @param mask Bits to test.
     * @return True when any bit in mask is set.
     */
    bool test_unk204(u32 mask) const
    {
        if (unk204 & mask)
        {
            return true;
        }

        return false;
    }

    /**
     * @brief Check whether the actor is still turning.
     * @return Non-zero while the turn time is set.
     */
    u8 is_turning() const
    {
        return unk1f0 != 0.0f;
    }

    u8 unkc0[4];
    FieldClass152E50 unkc4;
    FieldClass15B950* unk144;
    void* unk148;
    LibTransform* unk14c;
    char unk150[0x20];
    FieldVec4A unk170;
    FieldVec4A unk180;
    FieldVec4A unk190;
    FieldVec4A unk1a0;
    FieldVec4A unk1b0;
    FieldVec4A unk1c0;
    FieldVec4A unk1d0;
    FieldVec4A unk1e0;
    float unk1f0;
    float unk1f4;
    float unk1f8;
    u32 unk1fc;
    u32 unk200;
    u32 unk204;
    u32 unk208;
    float unk20c;
    float unk210;
    float unk214;
    u8 unk218[8];
    FieldShapeContact60 unk220;
    u8 unk280[0x60];
    u8 unk2e0;
    s8 unk2e1;
    u8 unk2e2_0 : 1;
    u8 unk2e2_1_7 : 7;
};
#endif

/**
 * @brief Test the actor's motion flags.
 * @param actor Actor to test.
 * @param mask Flag bits.
 * @return One when any of the bits is set.
 */
static inline u8 field_motion_flag(const FieldClass152430* actor, u32 mask)
{
    return (actor->unk204 & mask) ? 1 : 0;
}

/**
 * @brief Read the frame's tick count.
 * @return Ticks elapsed this frame.
 */
static inline float field_ticks()
{
    return g_frame_ticks;
}

#endif
