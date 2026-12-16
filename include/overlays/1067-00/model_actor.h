#ifndef SO3_OVERLAYS_1067_00_MODEL_ACTOR_H
#define SO3_OVERLAYS_1067_00_MODEL_ACTOR_H

#include "types.h"
#include "overlays/1067-00/actor_base.h"

#ifdef __cplusplus
class FieldClass1535B0;
struct FieldVec4A;
class LibClass173990;
class LibTransform;
#else
typedef struct FieldClass1535B0 FieldClass1535B0;
typedef struct FieldVec4A FieldVec4A;
typedef struct LibClass173990 LibClass173990;
typedef struct LibTransform LibTransform;
#endif

#ifdef __cplusplus

/**
 * @brief Pose a scene node and all its children at the actor's animation frame.
 * @param object Actor holding the animation at 0x318 and the frame at 0x31C.
 * @param node Node to pose.
 */
extern "C" void func_0024DA50(FieldClass1535B0* object, LibTransform* node);

/**
 * @brief Start or stop the animation on a node and its children.
 * @param object Actor that owns the node.
 * @param node Node to start from.
 * @param stop Nonzero to stop the animation.
 */
extern "C" void func_0024DC50(FieldClass1535B0* object, LibTransform* node, bool stop);

/** Partial base actor; the native constructor is 0x0024E420. */
class FieldClass1535B0 : public FieldClass152430
{
public:
    /**
     * @brief Allocate through the Lib heap.
     * @param size Allocation size.
     * @return Storage or null.
     */
    static void* operator new(u32 size);

    /**
     * @brief Release through the Lib heap.
     * @param object Storage to release.
     */
    static void operator delete(void* object);

    /** @brief Initialize the inherited actor and named-object state. */
    FieldClass1535B0();

    virtual ~FieldClass1535B0();

    /** @brief Hand the bound object's word at 0x208 to the target, destroy the bound object, then run the base. */
    virtual void func_001DD7B0();

    /** @brief Update as a plain object until a scene node is set, then as an actor, posing the node unless that is off. */
    virtual void update();

    /** @brief Do nothing. */
    virtual void func_00204210();

    /**
     * @brief Report whether the actor can be shown: the scene has a current object with a model and the actor has
     *        its entries and target.
     * @return True when all four are present.
     */
    virtual bool func_00204420();

    /** @brief Step the actor's motion toward its target and apply it. */
    virtual void func_001DE3D0();

    /**
     * @brief Run the base handler, then hand on and destroy the bound object and clear the target.
     * @param value Release mode; the release ring passes zero.
     */
    virtual void func_00204E40(s32 value);

    /**
     * @brief Override of virtual slot 0x30.
     * @return Handler result.
     */
    virtual s32 func_00205140();

    /**
     * @brief Run the base handler with an optional new value at offset 0x88, then refresh the bound target.
     * @param arg New value, or -1 to keep the current one.
     */
    virtual void func_00204EC0(void* arg);

    /**
     * @brief Save the hidden state if asked, then show or hide the bound target.
     * @param enable Nonzero shows the target.
     * @param update Nonzero stores the hidden state in bit 5 at offset 0x8C.
     */
    virtual void func_00204370(u8 enable, s32 update);

    /** @brief Base handler for virtual slot 0x3C. */
    virtual void func_001DE3B0();

    /**
     * @brief Switch to state 3 with a new value, keeping the old state.
     * @param setting New value.
     * @param value Unused.
     */
    virtual void func_002039B0(u8 setting, float value);

    /**
     * @brief Apply flags to the bound target's scene entry.
     * @param flags Flags passed to the shared handler.
     */
    virtual void func_00226C10(u32 flags);

    /**
     * @brief Bind a transform: follow it with a new transform of this actor's own, reset that one, and create the
     *        shape list if there is none.
     * @param target Transform to follow.
     */
    virtual void func_0024D730(LibTransform* target);

    /**
     * @brief Bind a named resident object and copy its transform.
     * @param name Object name.
     * @return One when found, zero otherwise.
     */
    s32 func_0024D1C0(const char* name);

    FieldVec4A unk2f0;
    FieldVec4A unk300;
    LibTransform* unk310;
    void* unk314;
    void* unk318;
    float unk31c;
    char unk320[0x11];
    u8 state;
    u8 previous_state;
    u8 state_value;
    u8 unk334_0 : 1;
    u8 unk334_1 : 1;
    u8 unk334_2 : 1;
    u8 unk334_3 : 1;
    u8 unk334_4_7 : 4;
};
#endif

#endif
