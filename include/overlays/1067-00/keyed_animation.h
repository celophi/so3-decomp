#ifndef SO3_OVERLAYS_1067_00_KEYED_ANIMATION_H
#define SO3_OVERLAYS_1067_00_KEYED_ANIMATION_H

#include "types.h"
#include "overlays/1067-00/field_list.h"
#include "overlays/1067-00/selection_widgets.h"
#include "overlays/1067-00/animation_channels.h"

class FieldMotionList;
class FieldAnimatedActor;
struct FieldVec4A;
struct FieldVec4B;
struct LibAnimation;
class LibTrackRoot;

/** Per-variant animation key family mappings. */
extern const s16* const g_motion_variant_families[];

/** Name of the skeleton's root bone, "Bip01". */
extern const char g_root_bone_name[];

/** Request flags of a FieldMotionList. */
enum FieldMotionRequestFlags
{
    MOTION_JUMP_TO_END = 0x1,
    MOTION_REVERSE = 0x2,
    MOTION_REPEAT = 0x4,
    MOTION_FLAG_8 = 0x8,
    MOTION_ROOT_MOTION = 0x100,
    MOTION_ANIMATE_HIDDEN = 0x200,
    MOTION_SKIP_LISTED = 0x400
};

/** Flag byte of a FieldMotionNode motion node. */
struct FieldMotionNodeFlags
{
    u8 repeat : 1;
    u8 owns_animation : 1;
    u8 reverse : 1;
    u8 channels_bound : 1;
    u8 bit4 : 1;
    u8 completed : 1;
    u8 frame_applied : 1;
    u8 bit7 : 1;
};

/**
 * Partial 0x70-byte animation node with vtable D_150280 in main data: one 'ANIM' resource played on an actor's
 * skeleton, with its frame range, speed, loop count and completion callback. FieldMotionList keeps a list of them.
 */
class FieldMotionNode : public FieldListObject
{
public:
    /**
     * @brief Evaluate the attached animation channel at the stored frame.
     * @return Evaluated value, or zero when no channel is attached.
     */
    float evaluate_channel();

    /** @brief Forget the animation and its target without releasing them, and leave the list. */
    void clear_animation();

    /** @brief Move the animation to its last frame and clear the target's pose deltas. */
    void jump_to_last_frame();

    /**
     * @brief Bind the animation's channels if needed and restart it over a frame range.
     * @param start First frame.
     * @param end Last frame, or -1 to play to the end of the animation.
     */
    void init_animation(float start, float end);

    /** @brief Construct a node with no key (-1) and mode 2. */
    FieldMotionNode();

    /** @brief Release the Lib objects of a loaded node, then destroy it. */
    virtual ~FieldMotionNode();

    // TODO: The implicit operator inlines FieldVec4B's assignment even at an inline depth of one, but the game calls
    // it out of line, so I wrote this one out.
    /**
     * @brief Copy every field after the list header, with the list header copied by the base.
     * @param other Node to copy.
     * @return This node.
     */
    FieldMotionNode& operator=(const FieldMotionNode& other)
    {
        FieldListObject::operator=(other);
        animation = other.animation;
        animation_target = other.animation_target;
        actor = other.actor;
        root_bone = other.root_bone;
        largest_mesh = other.largest_mesh;
        channel = other.channel;
        frame = other.frame;
        start_frame = other.start_frame;
        end_frame = other.end_frame;
        root_motion = other.root_motion;
        callback = other.callback;
        key = other.key;
        play_state = other.play_state;
        loop_count = other.loop_count;
        speed = other.speed;
        unk64 = other.unk64;
        unk66 = other.unk66;
        return *this;
    }

#ifdef SO3_FIELD_1070
    /**
     * @brief Give the node an animation of its own, loaded from a resource and bound to an actor's scene.
     * @param data Animation resource.
     * @param owner Actor to animate.
     * @param key Animation key.
     * @return Whether the animation could be bound.
     */
    bool load_animation(void* data, FieldAnimatedActor* owner, u32 key);

#endif
    /**
     * @brief Advance the animation by a time step, handle its completion and pose the root bone.
     * @param arg Passed through by the list; not used here.
     * @param moves_actor Whether the root bone's movement moves the actor.
     * @param animate_hidden Whether to pose the skeleton while the actor isn't drawn.
     * @param step Time step.
     * @return The root motion to apply this step, or zero.
     */
    FieldVec4A advance(void* arg, bool moves_actor, bool animate_hidden, float step);

    LibAnimation* animation;
    LibAnimationTarget* animation_target;
    FieldAnimatedActor* actor;
    LibOrientedTransform* root_bone;
    LibTransformOwner* largest_mesh;
    LibTrackRoot* channel;
    float frame;
    float start_frame;
    float end_frame;
    FieldVec4B root_motion;
    FieldCallback* callback;
    s32 key;
    s32 play_state;
    s32 loop_count;
    float speed;
    s16 unk64;

    union
    {
        u8 unk66;
        FieldMotionNodeFlags flags;
    };
};

/**
 * Partial animation list of an actor, with vtable D_1502E0 in main data. It keeps the loaded animation nodes, two
 * cached nodes for animations loaded on request, the blend from the previous animation and the pending request.
 */
class FieldMotionList : public FieldUpdateList
{
public:
    /** @brief Construct the list with no current animation and no pending request. */
    FieldMotionList();

    /** @brief Delete the owned objects and every listed object, then destroy the list. */
    virtual ~FieldMotionList();

    /**
     * @brief Request an animation; select_animation starts it, giving up after 300 ticks if it can't be found.
     * @param key Animation key.
     * @param flags Low request flags (FieldMotionRequestFlags below 0x100); the high ones are kept.
     * @param start_frame First frame.
     * @param frame Frame to start at.
     * @param blend_time Time to blend from the previous animation, or zero for none.
     * @param speed Playback speed.
     * @param end_frame Last frame, or -1 to play to the end.
     */
    void set_parameters(u32 key, u16 flags, float start_frame, float frame, float blend_time, float speed,
                        float end_frame);

    /**
     * @brief Load the 'ANIM' resource for a key into a new list node, unless a node with that key exists.
     * @param key Animation key.
     * @return 1 when a node was added, otherwise 0.
     */
    s32 load_animation(s32 key);

    /**
     * @brief Start the requested animation: find it among the listed nodes or load it into a cached node, then set
     * it up and blend from the previous animation when requested.
     */
    void select_animation();

    /**
     * @brief Advance the current animation and return its root motion, or (0, 0, 0, 1) when none is playing.
     * @param arg Passed through to FieldMotionNode::advance.
     * @param step Time step.
     * @return The selected node's vector.
     */
    FieldVec4B advance_selected(void* arg, float step);

    /**
     * @brief Find the listed motion with a key; the out-of-line copy of find.
     * @param key Key to find.
     * @return The first matching motion, or null if none matches.
     */
    FieldMotionNode* find_by_key(u32 key);

    /**
     * @brief Find the listed node with a key.
     * @param key Animation key.
     * @return The first matching node, or null when none matches.
     */
    FieldMotionNode* find(s32 key)
    {
        FieldListLinks* list = reinterpret_cast<FieldListLinks*>(&sentinel);
        FieldListLinks* node = list;

        for (;;)
        {
            node = node->next;

            if (list == node)
            {
                break;
            }

            if (key == static_cast<FieldMotionNode*>(node)->key)
            {
                return static_cast<FieldMotionNode*>(node);
            }
        }

        return 0;
    }

    /**
     * @brief Give the current animation, if any, a loop count of one and a callback to notify when it completes.
     * @param callback Callback to notify, or null.
     */
    void restart_current(FieldCallback* callback)
    {
        FieldMotionNode* node = current;

        if (node)
        {
            node->loop_count = 1;
            node->callback = callback;
        }
    }

    FieldAnimatedActor* actor;
    FieldMotionNode* current;
    FieldMotionNode* cache[2];
    FieldCallback* callback;
    u32 channel_key;
    FieldMotionBlend* blend;
    s32 loop_count;
    u32 key;
    float start_frame;
    float frame;
    float end_frame;
    float blend_time;
    float request_timeout;
    float speed;
    u16 flags;
    u8 cache_slot;
    u8 unkb7;
    s32 play_state;
    // The older Field build (1070-00) always blends when asked to.
#ifndef SO3_FIELD_1070
    u8 no_blend : 1;
    u8 unkbc_1_7 : 7;
#endif
};

#endif
