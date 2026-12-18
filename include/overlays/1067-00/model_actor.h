#ifndef SO3_OVERLAYS_1067_00_MODEL_ACTOR_H
#define SO3_OVERLAYS_1067_00_MODEL_ACTOR_H

#include "types.h"
#include "overlays/1067-00/actor_base.h"

class FieldProxyActor;
struct FieldVec4A;
class LibClass173990;
class LibTransform;

/** Partial base actor; the native constructor is 0x0024E420. */
class FieldProxyActor : public FieldActor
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
    FieldProxyActor();

    virtual ~FieldProxyActor();

    /** @brief Hand the bound object's word at 0x208 to the target, destroy the bound object, then run the base. */
    virtual void release();

    /** @brief Update as a plain object until a scene node is set, then as an actor, posing the node unless that is off. */
    virtual void update();

    /** @brief Do nothing. */
    virtual void restore_visibility();

    /**
     * @brief Report whether the actor can be shown: the scene has a current object with a model and the actor has
     *        its entries and target.
     * @return True when all four are present.
     */
    virtual bool is_active();

    /** @brief Step the actor's motion toward its target and apply it. */
    virtual void step_motion();

    /**
     * @brief Run the base handler, then hand on and destroy the bound object and clear the target.
     * @param value Release mode; the release ring passes zero.
     */
    virtual void unload(s32 value);

    /**
     * @brief Override of virtual slot 0x30.
     * @return Handler result.
     */
    virtual s32 reload();

    /**
     * @brief Run the base handler with an optional new value at offset 0x88, then refresh the bound target.
     * @param arg New value, or -1 to keep the current one.
     */
    virtual void apply_blend_mode(void* arg);

    /**
     * @brief Save the hidden state if asked, then show or hide the bound target.
     * @param enable Nonzero shows the target.
     * @param update Nonzero stores the hidden state in bit 5 at offset 0x8C.
     */
    virtual void set_visible(u8 enable, s32 update);

    /** @brief Base handler for virtual slot 0x3C. */
    virtual void apply_motion();

    /**
     * @brief Switch to state 3 with a new value, keeping the old state.
     * @param setting New value.
     * @param value Unused.
     */
    virtual void set_motion_state(u8 setting, float value);

    /**
     * @brief Apply flags to the bound target's scene entry.
     * @param flags Flags passed to the shared handler.
     */
    virtual void set_draw_layers(u32 flags);

    /**
     * @brief Bind a transform: follow it with a new transform of this actor's own, reset that one, and create the
     *        shape list if there is none.
     * @param target Transform to follow.
     */
    virtual void bind_transform(LibTransform* target);

    /**
     * @brief Bind a named resident object and copy its transform.
     * @param name Object name.
     * @return One when found, zero otherwise.
     */
    s32 func_0024D1C0(const char* name);

    /**
     * @brief Show or hide a scene node and all its children, skipping nodes whose entry is flagged.
     * @param node Node to update.
     * @param enable Nonzero clears the hidden draw flag, zero sets it.
     */
    void func_0024D2A0(LibTransform* node, u8 enable);

    /**
     * @brief Apply the actor's blend mode and color to a scene node and all its children, skipping nodes whose entry is
     *        flagged.
     * @param node Node to update.
     */
    void func_0024D8B0(LibTransform* node);

    /**
     * @brief Pose a scene node and all its children at the actor's animation frame.
     * @param node Node to pose.
     */
    void func_0024DA50(LibTransform* node);

    /**
     * @brief Start or stop the animation on a node and its children.
     * @param node Node to start from.
     * @param stop Nonzero to stop the animation.
     */
    void func_0024DC50(LibTransform* node, bool stop);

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
