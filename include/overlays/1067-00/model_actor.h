#ifndef SO3_OVERLAYS_1067_00_MODEL_ACTOR_H
#define SO3_OVERLAYS_1067_00_MODEL_ACTOR_H

#include "types.h"
#include "overlays/1067-00/actor_base.h"

class FieldProxyActor;
struct FieldVec4A;
class LibAnimation;
class LibScene;
class LibTransform;

/** Actor that drives a named node of the current map's scene: it moves, shows, colours and animates the node. */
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

    /** @brief Start flying, with no node bound and the motion and animation stopped. */
    FieldProxyActor();

    virtual ~FieldProxyActor();

    /** @brief Give the node back its parent transform, destroy the actor's transform, then run the base. */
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
     * @brief Bind the named node of the current object's scene again and re-apply the stored colour and visibility.
     * @return One when bound, zero when the current object has no scene.
     */
    virtual s32 reload();

    /**
     * @brief Store a new blend mode unless it is BLEND_MODE_KEEP, then apply the blend mode and colour to the node.
     * @param mode New blend mode, or BLEND_MODE_KEEP to keep the current one.
     */
    virtual void apply_blend_mode(s32 mode);

    /**
     * @brief Save the hidden state if asked, then show or hide the node.
     * @param enable Nonzero shows the node.
     * @param update Nonzero stores the hidden state.
     */
    virtual void set_visible(u8 enable, s32 update);

    /** @brief Apply the motion step, then move the node to the actor's position, rotation and scale. */
    virtual void apply_motion();

    /**
     * @brief Start following the motion track, keeping the old state to return to.
     * @param flags TRACK_UPDATE_ bits; only TRACK_UPDATE_FACE_MOVE matters, turning the actor along the track.
     * @param lean_scale Unused.
     */
    virtual void start_track_mode(u8 flags, float lean_scale);

    /**
     * @brief Put the node and its descendants in a draw layer.
     * @param flags Bit 0 clears the layer; otherwise the lowest set bit above it selects layer 1 to 32.
     */
    virtual void set_draw_layers(u32 flags);

    /**
     * @brief Bind a node: parent it to a new transform of this actor's own, reset that one, and create the motion
     *        track if there is none.
     * @param target Node to bind.
     */
    virtual void bind_transform(LibTransform* target);

    /**
     * @brief Bind the named node of the current object's scene and take its position, rotation and scale.
     * @param name Node name.
     * @return One when found, zero otherwise.
     */
    s32 bind_named_node(const char* name);

    /**
     * @brief Show or hide a scene node and all its children, skipping nodes whose entry is flagged.
     * @param node Node to update.
     * @param enable Nonzero clears the hidden draw flag, zero sets it.
     */
    void set_node_tree_visible(LibTransform* node, u8 enable);

    /**
     * @brief Apply the actor's blend mode and color to a scene node and all its children, skipping nodes whose entry is
     *        flagged.
     * @param node Node to update.
     */
    void apply_node_tree_color(LibTransform* node);

    /**
     * @brief Pose a scene node and all its children at the actor's animation frame.
     * @param node Node to pose.
     */
    void pose_node_tree(LibTransform* node);

    /**
     * @brief Skip a scene node and all its children in the actor's animation, or stop skipping them.
     * @param node Node to change.
     * @param stop Nonzero to skip the nodes.
     */
    void set_node_tree_skipped(LibTransform* node, bool stop);

    FieldVec4A node_origin;
    // The older Field build (1070-00) has no map box.
#ifndef SO3_FIELD_1070
    FieldVec4A map_box;
#endif
    LibTransform* bound_node;
    LibScene* node_scene;
    LibAnimation* node_animation;
    float animation_time;
    char node_name[0x11];
    u8 state;
    u8 previous_state;
    u8 track_options;
    u8 track_finished : 1;
    u8 animation_running : 1;
    u8 shown_on_map : 1;
    // The older Field build (1070-00) never freezes the pose.
#ifndef SO3_FIELD_1070
    u8 pose_frozen : 1;
#endif
    u8 unk334_4_7 : 4;
};

#endif
