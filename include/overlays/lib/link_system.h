#ifndef SO3_OVERLAYS_LIB_LINK_SYSTEM_H
#define SO3_OVERLAYS_LIB_LINK_SYSTEM_H

#include "types.h"
#include "overlays/lib/transform.h"

class LibClass173070;
struct LibClass173070Link;
class LibClass1730D8;

#define LIB_LINK_NODE_GRAVITY 0x01
#define LIB_LINK_NODE_DAMPING 0x02
#define LIB_LINK_NODE_FORCE 0x40

/** Number of slots in use in the first retained set; trailing empty slots are trimmed. */
extern u8 D_001B650C;

/** First retained set: objects, and the byte tag each was added with. */
extern LibListObject* D_00507CD0[64];
extern u8 D_00507DD0[64];

/** Number of slots in use in the second retained set; trailing empty slots are trimmed. */
extern u8 D_001B6514;

/** Second retained set: objects, and the byte tag each was added with. */
extern LibListObject* D_00507E50[64];
extern u8 D_00507E10[64];

/**
 * @brief Take an object out of the first retained set, trimming the set when it was the last one.
 * @param object Object to remove.
 */
void func_00428C80(LibListObject* object);

/**
 * @brief Take an object out of the second retained set, trimming the set when it was the last one.
 * @param object Object to remove.
 */
void func_004289B0(LibListObject* object);

/** Point (0, 0, 0, 1): the transforms' local origin. */
extern LibClass173490Entry D_00507F60;

/** Link solver constants: x and y unused here, z the share a fixed point's partner takes when its weight is tiny, w a scale for the correction. */
extern LibClass173490Entry D_00507F50;

/** Direction (0, -1, 0, 1): the transforms' local down axis. */
extern LibClass173490Entry D_00507F70;

/** Field mask new LibClass172BD0 fields start with. */
extern u32 D_001B6508;

/** Word new LibClass173050 objects start with at 0x1C. */
extern u32 D_001B6504;

/** Flag byte new LibClass173050 objects start with at 0x1B. */
extern u8 D_001B6510;

extern LibClass1730D8 D_001B6500;

/** Detach and release the retained objects with the supplied byte tag. */
void func_00428B90(u8 tag);

/** Detach and release the first retained set with the supplied byte tag. */
void func_004288C0(u8 tag);

/**
 * @brief Count the objects in the second retained set.
 * @return Number of occupied slots.
 */
s32 func_00428AF0(void);

/**
 * @brief Count the objects in the first retained set.
 * @return Number of occupied slots.
 */
s32 func_00428B40(void);

/** Partial Lib transform with vtable D_172A20 in main data, kept in the second retained set. */
class LibClass172A20 : public LibTransform
{
public:
    LibClass172A20()
    {
        unk210 = 0;
        unk214 = 0;
    }

    /** @brief Take the transform out of the second retained set unless unk210 is set, then destroy it. */
    virtual ~LibClass172A20()
    {
        if (!unk210)
        {
            func_004289B0(this);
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
    virtual bool func_00425870(const LibVector4* position, LibVector4* output, float radius) = 0;

    u8 unk210;
    float unk214;
};

/** Partial Lib transform with vtable D_172AB0 in main data, kept in the first retained set. */
class LibClass172AB0 : public LibTransform
{
public:
    LibClass172AB0()
    {
        unk210 = 0;
    }

    /** @brief Take the transform out of the first retained set unless unk210 is set, then destroy it. */
    virtual ~LibClass172AB0()
    {
        if (!unk210)
        {
            func_00428C80(this);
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
    virtual void func_00425280();

    /**
     * @brief Test against another shape; the base shape never touches anything.
     * @param other Other shape.
     * @param direction Receives a unit direction between the shapes.
     * @param first Receives a distance.
     * @param second Receives a depth.
     * @return Nonzero when the shapes touch.
     */
    virtual s32 func_004284E0(LibClass172AB0* other, LibVector4* direction, float* first, float* second);

    /**
     * @brief Test against another shape with a scale; the base shape never touches anything.
     * @param other Other shape.
     * @param scale Scale vector.
     * @param direction Receives a unit direction between the shapes.
     * @param first Receives a distance.
     * @param second Receives a depth.
     * @return Nonzero when the shapes touch.
     */
    virtual s32 func_004284F0(LibClass172AB0* other, const LibVector4* scale, LibVector4* direction, float* first,
                              float* second);

    u8 unk210;
    float unk214;
};

/** Partial Lib transform with vtable D_172BD0 in main data. */
class LibClass172BD0 : public LibTransform
{
public:
    /** @brief Start with the default field mask. */
    LibClass172BD0()
    {
        field_mask = D_001B6508;
    }

    virtual ~LibClass172BD0()
    {
    }

    /**
     * @brief Work out the effect at a position; the base adds nothing.
     * @param position Position, in world space.
     * @param unk Unused by every implementation seen so far.
     * @param output Receives the effect.
     * @param source Object the effect applies to; its word at 0x1C is a mask.
     */
    virtual void func_00428500(const LibVector4* position, const void* unk, LibVector4* output, const void* source)
    {
    }

    u32 field_mask;
};

/** Partial LibClass172BD0 with vtable D_172B40 in main data. */
class LibClass172B40 : public LibClass172BD0
{
public:
    LibClass172B40()
    {
    }

    virtual ~LibClass172B40()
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
    virtual void func_00428500(const LibVector4* position, const void* unk, LibVector4* output, const void* source);

    /**
     * @brief Set the shape's three parameters.
     * @param first Value at 0x220.
     * @param second Value at 0x224.
     * @param third Value at 0x228.
     */
    void set_parameters(float first, float second, float third)
    {
        unk220 = first;
        unk224 = second;
        unk228 = third;
    }

    float unk220;
    float unk224;
    float unk228;
    u8 unk22c[4];
    LibVector4 position;
};

/** Partial LibClass172BD0 with vtable D_172C60 in main data. */
class LibClass172C60 : public LibClass172BD0
{
public:
    LibClass172C60()
    {
    }

    virtual ~LibClass172C60()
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
    virtual void func_00428500(const LibVector4* position, const void* unk, LibVector4* output, const void* source);

    /**
     * @brief Set the shape's four parameters.
     * @param first Value at 0x270.
     * @param second Value at 0x274.
     * @param third Value at 0x278.
     * @param fourth Value at 0x27C.
     */
    void set_parameters(float first, float second, float third, float fourth)
    {
        unk270 = first;
        unk274 = second;
        unk278 = third;
        unk27c = fourth;
    }

    LibMatrix44Value inverse;
    LibVector4 down;
    float unk270;
    float unk274;
    float unk278;
    float unk27c;
};

/** Partial LibClass172BD0 with vtable D_172CF0 in main data. */
class LibClass172CF0 : public LibClass172BD0
{
public:
    LibClass172CF0()
    {
    }

    virtual ~LibClass172CF0()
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
    virtual void func_00428500(const LibVector4* position, const void* unk, LibVector4* output, const void* source);

    /**
     * @brief Set the shape's two parameters.
     * @param first Value at 0x220.
     * @param second Value at 0x224.
     */
    void set_parameters(float first, float second)
    {
        unk220 = first;
        unk224 = second;
    }

    float unk220;
    float unk224;
    u8 unk228[8];
    LibVector4 down;
};

/** Partial LibClass172A20 with vtable D_172D80 in main data. */
class LibClass172D80 : public LibClass172A20
{
public:
    LibClass172D80()
    {
    }

    virtual ~LibClass172D80()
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
    virtual bool func_00425870(const LibVector4* position, LibVector4* output, float radius);

    LibVector4 down;
    LibVector4 position;
    float extent_x;
    float extent_z;
};

/** Partial LibClass172A20 with vtable D_172E10 in main data. */
class LibClass172E10 : public LibClass172A20
{
public:
    LibClass172E10()
    {
    }

    virtual ~LibClass172E10();

    /** @brief Update the matrices. */
    virtual void update();

    /**
     * @brief Keep a sphere on the outside of the shape.
     * @param position Sphere centre, in world space.
     * @param output Receives the corrected centre.
     * @param radius Sphere radius.
     * @return Whether the centre was moved.
     */
    virtual bool func_00425870(const LibVector4* position, LibVector4* output, float radius);

    LibVector4 extent;
};

/** Partial LibClass172A20 with vtable D_172EA0 in main data. */
class LibClass172EA0 : public LibClass172A20
{
public:
    LibClass172EA0()
    {
    }

    virtual ~LibClass172EA0()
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
    virtual bool func_00425870(const LibVector4* position, LibVector4* output, float radius);

    LibVector4 down;
    LibVector4 position;
};

/** Partial LibClass172AB0 with vtable D_172F30 in main data. */
class LibClass172F30 : public LibClass172AB0
{
public:
    LibClass172F30()
    {
    }

    virtual ~LibClass172F30();

    /** @brief Update the matrix and the world position. */
    virtual void func_00425280();

    /**
     * @brief Test against another shape.
     * @param other Other shape.
     * @param direction Receives a unit direction between the shapes.
     * @param first Receives a distance.
     * @param second Receives a depth.
     * @return Nonzero when the shapes touch.
     */
    virtual s32 func_004284E0(LibClass172AB0* other, LibVector4* direction, float* first, float* second);

    /**
     * @brief Test against another shape with a scale.
     * @param other Other shape.
     * @param scale Scale vector.
     * @param direction Receives a unit direction between the shapes.
     * @param first Receives a distance.
     * @param second Receives a depth.
     * @return Nonzero when the shapes touch.
     */
    virtual s32 func_004284F0(LibClass172AB0* other, const LibVector4* scale, LibVector4* direction, float* first,
                              float* second);

    float unk220;
    u8 unk224[0xC];
    LibVector4 position;
};

/** Partial LibClass172AB0 with vtable D_172FC0 in main data. */
class LibClass172FC0 : public LibClass172AB0
{
public:
    LibClass172FC0()
    {
    }

    virtual ~LibClass172FC0()
    {
    }

    /** @brief Update the matrix and move the local point and axis into world space. */
    virtual void func_00425280();

    /**
     * @brief Test against another shape.
     * @param other Other shape.
     * @param direction Receives a unit direction between the shapes.
     * @param first Receives a distance.
     * @param second Receives a depth.
     * @return Nonzero when the shapes touch.
     */
    virtual s32 func_004284E0(LibClass172AB0* other, LibVector4* direction, float* first, float* second);

    /**
     * @brief Test against another shape with a scale.
     * @param other Other shape.
     * @param scale Scale vector.
     * @param direction Receives a unit direction between the shapes.
     * @param first Receives a distance.
     * @param second Receives a depth.
     * @return Nonzero when the shapes touch.
     */
    virtual s32 func_004284F0(LibClass172AB0* other, const LibVector4* scale, LibVector4* direction, float* first,
                              float* second);

    float unk220;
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
class LibClass173070
{
public:
    u8 fixed;
    u8 flags;
    u8 group;
    u8 unk03;
    LibTransform* transform;
    LibClass172A20* unk08;
    LibClass173070Link* links;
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
    LibClass173070();

    /** @brief Release the buffer's allocation. */
    virtual ~LibClass173070();

    /**
     * @brief Pull a link's two nodes together along a direction, splitting the move by weight unless one end is fixed.
     * @param link Link from the first node to the second.
     * @param direction Aligned correction direction.
     * @param weight Share of the move the second node takes.
     * @param amount Length of the correction.
     */
    void func_00425B40(LibClass173070Link* link, const LibVector4* direction, float weight, float amount);

    /**
     * @brief Pull two linked nodes towards the link's rest length, a stiffness times the step of the way, sharing the
     *        move by the nodes' weights (all of it to the free one when the other is fixed).
     * @param link Link between them.
     * @param other Second node.
     * @param step Time step.
     */
    void func_004261E0(LibClass173070Link* link, LibClass173070* other, float step);

    /**
     * @brief Pull two linked nodes all the way to the link's rest length, sharing the move by the nodes' weights (all of
     *        it to the free one when the other is fixed).
     * @param link Link between them.
     * @param other Second node.
     * @param step Unused; the solver passes it to both link functions.
     */
    void func_00426370(LibClass173070Link* link, LibClass173070* other, float step);

    /**
     * @brief Step a node: a fixed node follows its transform, a free one moves by its velocity plus gravity and a force
     *        and minus damping, as its flags ask.
     * @param force Aligned force for LIB_LINK_NODE_FORCE.
     * @param step Time step.
     */
    void func_004264F0(const LibVector4* force, float step);

    u8 unk94[0xC];
};

/** List object with an array of LibClass173070 and two buffers, with vtable D_173050 in main data; only its destructor is known. */
class LibClass173050 : public LibListObject
{
public:
    /** @brief Start empty with the default flag byte and word, and mark the object. */
    LibClass173050();

    /** @brief Destroy the array and release both buffers. */
    virtual ~LibClass173050();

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
    bool func_00428570(LibClass173070* node, s32 group);

    /**
     * @brief Set the links up from the nodes' current transforms: each node starts at its transform's position at rest
     *        with its orientation copied, each link's rest length becomes the current distance, the nodes are grouped
     *        along their links, and the group buffer is reallocated for the group count.
     */
    void func_00428670();

    s16 node_count;
    s16 unk16;
    s16 group_count;
    u8 unk1a;
    u8 unk1b;
    u32 unk1c;
    float unk20;
    LibClass173070* unk24;
    LibClass172AB0** unk28;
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
