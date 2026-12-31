#ifndef SO3_OVERLAYS_LIB_LINK_SYSTEM_H
#define SO3_OVERLAYS_LIB_LINK_SYSTEM_H

#include "types.h"
#include "overlays/lib/transform.h"

class LibLinkNode;
struct LibNodeLink;
class LibClass1730D8;

#define LIB_LINK_NODE_GRAVITY 0x01
#define LIB_LINK_NODE_DAMPING 0x02
#define LIB_LINK_NODE_FORCE 0x40

/** Number of slots in use in the retained link shapes; trailing empty slots are trimmed. */
extern u8 D_001B650C;

/** Retained link shapes: objects, and the byte tag each was added with. */
extern LibListObject* g_retained_link_shapes[64];
extern u8 D_00507DD0[64];

/** Number of slots in use in the retained link colliders; trailing empty slots are trimmed. */
extern u8 D_001B6514;

/** Retained link colliders: objects, and the byte tag each was added with. */
extern LibListObject* g_retained_link_colliders[64];
extern u8 D_00507E10[64];

/**
 * @brief Take an object out of the retained link shapes, trimming the set when it was the last one.
 * @param object Object to remove.
 */
void forget_link_shape(LibListObject* object);

/**
 * @brief Take an object out of the retained link colliders, trimming the set when it was the last one.
 * @param object Object to remove.
 */
void forget_link_collider(LibListObject* object);

/** Point (0, 0, 0, 1): the transforms' local origin. */
extern LibVectorEntry D_00507F60;

/** Link solver constants: x and y unused here, z the share a fixed point's partner takes when its weight is tiny, w a scale for the correction. */
extern LibVectorEntry D_00507F50;

/** Direction (0, -1, 0, 1): the transforms' local down axis. */
extern LibVectorEntry D_00507F70;

/** Field mask new LibForceField fields start with. */
extern u32 g_default_field_mask;

/** Mask of the force fields that new LibLinkNodeArray objects ignore. */
extern u32 g_default_skip_mask;

/** Flag byte new LibLinkNodeArray objects start with at 0x1B. */
extern u8 g_link_arrays_use_retained;

extern LibClass1730D8 D_001B6500;

/** Who added a retained link shape or collider: a loaded scene or a field script. */
enum RetainedLinkTag
{
    RETAINED_LINK_SCENE,
    RETAINED_LINK_SCRIPT
};

/**
 * @brief Detach and destroy every retained link shape that was added with a tag.
 * @param tag RetainedLinkTag to release.
 */
void release_link_shapes(u8 tag);

/**
 * @brief Detach and destroy every retained link collider that was added with a tag.
 * @param tag RetainedLinkTag to release.
 */
void release_link_colliders(u8 tag);

/**
 * @brief Count the retained link colliders.
 * @return Number of occupied slots.
 */
s32 count_link_colliders(void);

/**
 * @brief Count the retained link shapes.
 * @return Number of occupied slots.
 */
s32 count_link_shapes(void);

/**
 * Shape that link nodes are pushed out of, with vtable D_172A20 in main data; kept in the retained link colliders.
 */
class LibLinkCollider : public LibTransform
{
public:
    LibLinkCollider()
    {
        unretained = 0;
        bounce = 0;
    }

    /** @brief Take the transform out of the retained link colliders unless it is unretained, then destroy it. */
    virtual ~LibLinkCollider()
    {
        if (!unretained)
        {
            forget_link_collider(this);
        }
    }

    /**
     * @brief Report the list kind used when registration requests the default.
     * @return Always 4.
     */
    virtual s32 get_default_list_kind()
    {
        return 4;
    }

    /**
     * @brief Keep a sphere on the outside of the shape.
     * @param position Sphere centre, in world space.
     * @param output Receives the corrected centre.
     * @param radius Sphere radius.
     * @return Whether the centre was moved.
     */
    virtual bool push_out_sphere(const LibVector4* position, LibVector4* output, float radius) = 0;

    u8 unretained;
    float bounce;
};

/** Shape that links collide with, with vtable D_172AB0 in main data; kept in the retained link shapes. */
class LibLinkShape : public LibTransform
{
public:
    LibLinkShape()
    {
        unretained = 0;
    }

    /** @brief Take the transform out of the retained link shapes unless it is unretained, then destroy it. */
    virtual ~LibLinkShape()
    {
        if (!unretained)
        {
            forget_link_shape(this);
        }
    }

    /**
     * @brief Report the list kind used when registration requests the default.
     * @return Always 4.
     */
    virtual s32 get_default_list_kind()
    {
        return 4;
    }

    /** @brief Update the world-space shape. */
    virtual void update();

    /** @brief Bring the world-space shape up to date; the base shape has none. */
    virtual void update_world_shape();

    /**
     * @brief Test against another shape; the base shape never touches anything.
     * @param other Other shape.
     * @param direction Receives a unit direction between the shapes.
     * @param first Receives a distance.
     * @param second Receives a depth.
     * @return Nonzero when the shapes touch.
     */
    virtual s32 test_contact(LibLinkShape* other, LibVector4* direction, float* first, float* second);

    /**
     * @brief Test against another shape with a scale; the base shape never touches anything.
     * @param other Other shape.
     * @param scale Scale vector.
     * @param direction Receives a unit direction between the shapes.
     * @param first Receives a distance.
     * @param second Receives a depth.
     * @return Nonzero when the shapes touch.
     */
    virtual s32 test_scaled_contact(LibLinkShape* other, const LibVector4* scale, LibVector4* direction, float* first,
                                    float* second);

    u8 unretained;
    float bounce;
};

/** Partial Lib transform with vtable D_172BD0 in main data. */
class LibForceField : public LibTransform
{
public:
    /** @brief Start with the default field mask. */
    LibForceField()
    {
        field_mask = g_default_field_mask;
    }

    virtual ~LibForceField()
    {
    }

    /**
     * @brief Work out the effect at a position; the base adds nothing.
     * @param position Position, in world space.
     * @param unk Unused by every implementation seen so far.
     * @param output Receives the effect.
     * @param source Object the effect applies to; its word at 0x1C is a mask.
     */
    virtual void compute_push(const LibVector4* position, const void* unk, LibVector4* output, const void* source)
    {
    }

    u32 field_mask;
};

/** Partial LibForceField with vtable D_172B40 in main data. */
class LibRadialField : public LibForceField
{
public:
    LibRadialField()
    {
    }

    virtual ~LibRadialField()
    {
    }

    /**
     * @brief Report the list kind used when registration requests the default.
     * @return Always 4.
     */
    virtual s32 get_default_list_kind()
    {
        return 4;
    }

    /** @brief Update the matrix and the world position. */
    virtual void update();

    /**
     * @brief Work out the effect at a position.
     * @param position Position, in world space.
     * @param unk Unused.
     * @param output Receives the effect.
     * @param source Object the effect applies to; its word at 0x1C is a mask.
     */
    virtual void compute_push(const LibVector4* position, const void* unk, LibVector4* output, const void* source);

    /**
     * @brief Set the field's push and falloff.
     * @param minimum Smallest push.
     * @param range Random extra push.
     * @param distance Falloff distance; negative to swirl the push round in x/z.
     */
    void set_parameters(float minimum, float range, float distance)
    {
        min_push = minimum;
        push_range = range;
        falloff = distance;
    }

    float min_push;
    float push_range;
    float falloff;
    u8 unk22c[4];
    LibVector4 position;
};

/** Partial LibForceField with vtable D_172C60 in main data. */
class LibCylinderField : public LibForceField
{
public:
    LibCylinderField()
    {
    }

    virtual ~LibCylinderField()
    {
    }

    /** @brief Update the matrices, the inverse copy and the world down axis. */
    virtual void update();

    /**
     * @brief Work out the effect at a position.
     * @param position Position, in world space.
     * @param unk Unused.
     * @param output Receives the effect.
     * @param source Object the effect applies to; its word at 0x1C is a mask.
     */
    virtual void compute_push(const LibVector4* position, const void* unk, LibVector4* output, const void* source);

    /**
     * @brief Set the field's push, radius and spread.
     * @param minimum Smallest push.
     * @param range Random extra push.
     * @param field_radius Distance from the axis the field reaches.
     * @param field_spread Distance at which the push halves.
     */
    void set_parameters(float minimum, float range, float field_radius, float field_spread)
    {
        min_push = minimum;
        push_range = range;
        radius = field_radius;
        spread = field_spread;
    }

    LibMatrix44Value inverse;
    LibVector4 down;
    float min_push;
    float push_range;
    float radius;
    float spread;
};

/** Partial LibForceField with vtable D_172CF0 in main data. */
class LibDirectionalField : public LibForceField
{
public:
    LibDirectionalField()
    {
    }

    virtual ~LibDirectionalField()
    {
    }

    /** @brief Update the matrix and the world down axis. */
    virtual void update();

    /**
     * @brief Work out the effect at a position.
     * @param position Position, in world space.
     * @param unk Unused.
     * @param output Receives the effect.
     * @param source Object the effect applies to; its word at 0x1C is a mask.
     */
    virtual void compute_push(const LibVector4* position, const void* unk, LibVector4* output, const void* source);

    /**
     * @brief Set the field's push.
     * @param minimum Smallest push.
     * @param range Random extra push.
     */
    void set_parameters(float minimum, float range)
    {
        min_push = minimum;
        push_range = range;
    }

    float min_push;
    float push_range;
    u8 unk228[8];
    LibVector4 down;
};

/** Partial LibLinkCollider with vtable D_172D80 in main data. */
class LibRectCollider : public LibLinkCollider
{
public:
    LibRectCollider()
    {
    }

    virtual ~LibRectCollider()
    {
    }

    /** @brief Update the matrices, the world position and the world down axis. */
    virtual void update();

    /**
     * @brief Keep a sphere on the outside of the shape.
     * @param position Sphere centre, in world space.
     * @param output Receives the corrected centre.
     * @param radius Sphere radius.
     * @return Whether the centre was moved.
     */
    virtual bool push_out_sphere(const LibVector4* position, LibVector4* output, float radius);

    LibVector4 down;
    LibVector4 position;
    float extent_x;
    float extent_z;
};

/** Partial LibLinkCollider with vtable D_172E10 in main data. */
class LibBoxCollider : public LibLinkCollider
{
public:
    LibBoxCollider()
    {
    }

    virtual ~LibBoxCollider();

    /** @brief Update the matrices. */
    virtual void update();

    /**
     * @brief Keep a sphere on the outside of the shape.
     * @param position Sphere centre, in world space.
     * @param output Receives the corrected centre.
     * @param radius Sphere radius.
     * @return Whether the centre was moved.
     */
    virtual bool push_out_sphere(const LibVector4* position, LibVector4* output, float radius);

    LibVector4 extent;
};

/** Partial LibLinkCollider with vtable D_172EA0 in main data. */
class LibPlaneCollider : public LibLinkCollider
{
public:
    LibPlaneCollider()
    {
    }

    virtual ~LibPlaneCollider()
    {
    }

    /** @brief Update the matrix, the world position and the world down axis. */
    virtual void update();

    /**
     * @brief Keep a sphere on the outside of the shape.
     * @param position Sphere centre, in world space.
     * @param output Receives the corrected centre.
     * @param radius Sphere radius.
     * @return Whether the centre was moved.
     */
    virtual bool push_out_sphere(const LibVector4* position, LibVector4* output, float radius);

    LibVector4 down;
    LibVector4 position;
};

/** Partial LibLinkShape with vtable D_172F30 in main data. */
class LibSphereShape : public LibLinkShape
{
public:
    LibSphereShape()
    {
    }

    virtual ~LibSphereShape();

    /** @brief Update the matrix and the world position. */
    virtual void update_world_shape();

    /**
     * @brief Test against another shape.
     * @param other Other shape.
     * @param direction Receives a unit direction between the shapes.
     * @param first Receives a distance.
     * @param second Receives a depth.
     * @return Nonzero when the shapes touch.
     */
    virtual s32 test_contact(LibLinkShape* other, LibVector4* direction, float* first, float* second);

    /**
     * @brief Test against another shape with a scale.
     * @param other Other shape.
     * @param scale Scale vector.
     * @param direction Receives a unit direction between the shapes.
     * @param first Receives a distance.
     * @param second Receives a depth.
     * @return Nonzero when the shapes touch.
     */
    virtual s32 test_scaled_contact(LibLinkShape* other, const LibVector4* scale, LibVector4* direction, float* first,
                                    float* second);

    float radius;
    u8 unk224[0xC];
    LibVector4 position;
};

/** Partial LibLinkShape with vtable D_172FC0 in main data. */
class LibCapsuleShape : public LibLinkShape
{
public:
    LibCapsuleShape()
    {
    }

    virtual ~LibCapsuleShape()
    {
    }

    /** @brief Update the matrix and move the local point and axis into world space. */
    virtual void update_world_shape();

    /**
     * @brief Test against another shape.
     * @param other Other shape.
     * @param direction Receives a unit direction between the shapes.
     * @param first Receives a distance.
     * @param second Receives a depth.
     * @return Nonzero when the shapes touch.
     */
    virtual s32 test_contact(LibLinkShape* other, LibVector4* direction, float* first, float* second);

    /**
     * @brief Test against another shape with a scale.
     * @param other Other shape.
     * @param scale Scale vector.
     * @param direction Receives a unit direction between the shapes.
     * @param first Receives a distance.
     * @param second Receives a depth.
     * @return Nonzero when the shapes touch.
     */
    virtual s32 test_scaled_contact(LibLinkShape* other, const LibVector4* scale, LibVector4* direction, float* first,
                                    float* second);

    float radius;
    u8 unk224[0xC];
    LibVector4 local_point;
    LibVector4 local_axis;
    LibVector4 point;
    LibVector4 axis;
};

/** Update list that is also a list object, with vtables D_173080 (primary) and D_1730B8 (list object) in main data. */
class LibClass173080 : public LibUpdateList, public LibListObject
{
public:
    virtual ~LibClass173080();

    /** @brief Update every node in the list, in order. */
    virtual void update();
};

struct LibVector4;

/** Node with a table of links to other nodes, built in arrays by the scene loader; 0xA0 bytes, vtable D_173070. */
class LibLinkNode
{
public:
    u8 fixed;
    u8 flags;
    u8 group;
    u8 unk03;
    LibTransform* transform;
    LibLinkCollider* unk08;
    LibNodeLink* links;
    float unk10;
    s32 link_count;
    float unk18;
    float unk1c;
    float unk20;
    float weight;
    float damping;
    u8 unk2c[4];
    LibVector4 position;
    LibVector4 previous_position;
    LibVector4 velocity;
    LibVector4 orientation;
    u8 unk70[0x20];

    /** @brief Clear the link table and its counts. */
    LibLinkNode();

    /** @brief Release the buffer's allocation. */
    virtual ~LibLinkNode();

    /**
     * @brief Pull a link's two nodes together along a direction, splitting the move by weight unless one end is fixed.
     * @param link Link from the first node to the second.
     * @param direction Aligned correction direction.
     * @param weight Share of the move the second node takes.
     * @param amount Length of the correction.
     */
    void func_00425B40(LibNodeLink* link, const LibVector4* direction, float weight, float amount);

    /**
     * @brief Pull two linked nodes towards the link's rest length, a stiffness times the step of the way, sharing the
     *        move by the nodes' weights (all of it to the free one when the other is fixed).
     * @param link Link between them.
     * @param other Second node.
     * @param step Time step.
     */
    void func_004261E0(LibNodeLink* link, LibLinkNode* other, float step);

    /**
     * @brief Pull two linked nodes all the way to the link's rest length, sharing the move by the nodes' weights (all of
     *        it to the free one when the other is fixed).
     * @param link Link between them.
     * @param other Second node.
     * @param step Unused; the solver passes it to both link functions.
     */
    void func_00426370(LibNodeLink* link, LibLinkNode* other, float step);

    /**
     * @brief Step a node: a fixed node follows its transform, a free one moves by its velocity plus gravity and a force
     *        and minus damping, as its flags ask.
     * @param force Aligned force for LIB_LINK_NODE_FORCE.
     * @param step Time step.
     */
    void func_004264F0(const LibVector4* force, float step);

    u8 unk94[0xC];
};

/** List object with an array of LibLinkNode and two buffers, with vtable D_173050 in main data; only its destructor is known. */
class LibLinkNodeArray : public LibListObject
{
public:
    /** @brief Start empty with the default flag byte and word, and mark the object. */
    LibLinkNodeArray();

    /** @brief Destroy the array and release both buffers. */
    virtual ~LibLinkNodeArray();

    /**
     * @brief Return the list kind.
     * @return Five.
     */
    virtual s32 get_default_list_kind();

    virtual void update();

    /**
     * @brief Turn each linked parent so its child's position points at the linked node, ease the nodes' orientations
     *        toward their stored targets, move every free node's transform to its simulated position, then read the
     *        positions back from the updated transforms.
     * @param rate Rate the orientation easing is scaled by.
     */
    void func_00426650(float rate);

    /**
     * @brief Give a group number to every node reachable over unblocked links whose target's transform hangs off the
     * node's own transform, stopping at a link between two nodes that are both grouped already.
     * @param node Node to spread from.
     * @param group Group number.
     * @return Whether any node was grouped.
     */
    bool func_00428570(LibLinkNode* node, s32 group);

    /**
     * @brief Set the links up from the nodes' current transforms: each node starts at its transform's position at rest
     *        with its orientation copied, each link's rest length becomes the current distance, the nodes are grouped
     *        along their links, and the group buffer is reallocated for the group count.
     */
    void reset_links_from_transforms();

    s16 node_count;
    s16 unk16;
    s16 group_count;
    u8 unk1a;
    u8 unk1b;
    u32 skip_mask;
    float unk20;
    LibLinkNode* unk24;
    LibLinkShape** unk28;
    u8* unk2c;
    void* unk30;
    u8 unk34[0xC];
    u32 unk40;
    u32 unk44;
    u32 unk48;
    u32 unk4c;
};

/** Contact test with vtable D_1730D8 in main data; its one global (D_001B6500) is made by the static initialiser. */
class LibClass1730D8
{
public:
    /**
     * @brief Set the output values when the input float is positive.
     * @param value Input record; its float at 0x4 is tested.
     * @param zero_output Receives zero.
     * @param small_output Receives 0.05.
     * @return 1 when the outputs were set, otherwise 0.
     */
    virtual s32 func_004284A0(const void* value, float* zero_output, float* small_output);
};

#endif
