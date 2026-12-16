#ifndef SO3_OVERLAYS_1067_00_MAP_SHAPES_H
#define SO3_OVERLAYS_1067_00_MAP_SHAPES_H

#include "types.h"
#include "overlays/1067-00/rigid_body.h"

#ifdef __cplusplus
class FieldClass151570;
class FieldClass1515B0;
struct FieldClass1515D0;
class FieldClass151620;
class FieldClass151640;
struct FieldShapeData10;
struct FieldShapeOwner18;
struct FieldVec4A;
struct FieldVec4B;
class LibListObject;
struct LibUpdateList;
#else
typedef struct FieldClass151570 FieldClass151570;
typedef struct FieldClass1515B0 FieldClass1515B0;
typedef struct FieldClass1515D0 FieldClass1515D0;
typedef struct FieldClass151620 FieldClass151620;
typedef struct FieldClass151640 FieldClass151640;
typedef struct FieldShapeData10 FieldShapeData10;
typedef struct FieldShapeOwner18 FieldShapeOwner18;
typedef struct FieldVec4A FieldVec4A;
typedef struct FieldVec4B FieldVec4B;
typedef struct LibListObject LibListObject;
typedef struct LibUpdateList LibUpdateList;
#endif

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Find a camera entry for a shape node passing the position query.
 * @param object Shape list and resource owner.
 * @param query Query position.
 * @return Camera entry handle, or null.
 */
void* func_0020CC50(struct FieldClass151640* object, struct FieldVec4A* query);

/**
 * @brief Create specialized nodes for descriptors and mark their associated records.
 * @param object Receiver supplying shape data and the destination list.
 * @param shape First descriptor in the terminated array.
 */
void func_0020D810(struct FieldClass151640* object, struct FieldShapeOwner18* shape);

/**
 * @brief Test the attached shape and its listed entries against two vectors.
 * @param object Shape storage and list owner.
 * @param query Two contiguous query vectors.
 * @return One when a predicate succeeds, otherwise zero.
 */
s32 func_0020D1A0(struct FieldClass154D20* object, struct FieldVec4B* query);

/**
 * @brief Test a specialized node against a shape descriptor.
 * @param node Node supplying the shape resource and record index.
 * @param other Other descriptor to test.
 * @return Predicate status.
 */
s32 func_0020C230(struct FieldClass1515B0* node, struct FieldShapeOwner18* other);

/**
 * @brief Create nodes for range-kind descriptors and mark their records.
 * @param object Shape data and node lists.
 * @param shape First descriptor in the terminated array.
 */
void func_0020DA30(struct FieldClass151640* object, struct FieldShapeOwner18* shape);

/**
 * @brief Create shape nodes for descriptors.
 * @param object Shape data and destination lists.
 * @param shape First descriptor in the terminated array.
 */
void func_0020DBD0(struct FieldClass151640* object, struct FieldShapeOwner18* shape);

/**
 * @brief Refresh the named transforms of the attached shape entries.
 * @param object Shape data and list owner.
 */
void func_0020DE80(struct FieldClass151640* object);

/**
 * @brief Move source nodes into the inherited shape list.
 * @param object Destination shape list owner.
 * @param source Source list.
 */
void func_0020DEF0(struct FieldClass151640* object, struct LibUpdateList* source);
#ifdef __cplusplus
}
#endif

typedef struct FieldCbEntry { FieldCbLink link; u8 padC[0x62]; u16 kind; } FieldCbEntry;
#ifdef __cplusplus

/** Shape node base identified by MAIN vtable D_1515B0. */
class FieldClass1515B0 : public FieldListObject
{
public:
    FieldClass1515B0()
    {
    }

    virtual ~FieldClass1515B0()
    {
    }

    /**
     * @brief Bind the descriptor, shape data and starting record index.
     * @param shape Descriptor associated with the node.
     * @param data Shape data supplying the records.
     * @param index Starting record index.
     */
    virtual void func_0020DBC0(FieldShapeOwner18* shape, FieldShapeData10* data, s32 index);

    FieldShapeData10* unk14;
    FieldShapeOwner18* unk18;
    s32 unk1c;
};

/** 0x24-byte specialized shape node, identified by MAIN vtable D_1515E0. */
class FieldClass1515E0 : public FieldClass1515B0
{
public:
    /** @brief Initialize the optional associated list node. */
    FieldClass1515E0()
    {
        unk20 = 0;
    }

    virtual ~FieldClass1515E0();

    /**
     * @brief Bind shape data and find the transform's associated kind-seven node.
     * @param shape Descriptor associated with the node.
     * @param data Shape data supplying the records.
     * @param index Starting record index.
     */
    virtual void func_0020DBC0(FieldShapeOwner18* shape, FieldShapeData10* data, s32 index);

    LibListObject* unk20;
};

/** Shape node used for descriptors whose kind lies in the range 0x40-0x7E. */
class FieldClass151590 : public FieldClass1515B0
{
public:
    FieldClass151590()
    {
    }

    virtual ~FieldClass151590();
};

/** Matrix and plane shape node identified by MAIN vtable D_151600. */
class FieldClass151600 : public FieldClass1515B0
{
public:
    FieldClass151600()
    {
    }

    virtual ~FieldClass151600();

    /**
     * @brief Bind the descriptor and compute its matrix and plane.
     * @param shape Associated shape descriptor.
     * @param data Shape data supplying the record.
     * @param index Record index.
     */
    virtual void func_0020DBC0(FieldShapeOwner18* shape, FieldShapeData10* data, s32 index);

    LibMatrix44Value unk20;
    FieldVec4A unk60;
};

/** Partial transform receiver with a parent transform link. */
struct FieldTransformParentLink20C
{
    u8 unk00[0x208];
    LibTransformOwner* unk208;
};

/** Transform attachment with two matrices and an optional owner. */
class FieldClass151570 : public FieldListObject
{
public:
    /** @brief Initialize an unattached object and its identity matrix. */
    FieldClass151570()
    {
        unk14 = 0;
        unk70.set_identity();
        unk20 = 0;
    }

    /** @brief Detach the optional owner, then destroy the inherited node. */
    virtual ~FieldClass151570();

    /** @brief Detach this node and enqueue it for deferred removal. */
    virtual void func_001DD7B0();

    /** @brief Update both matrices from the attached transform. */
    virtual void update();

    LibTransformOwner* unk14;
    LibTransformOwner* unk18;
    FieldShapeOwner18* unk1c;
    FieldClass151620* unk20;
    u8 unk24[0xC];
    LibMatrix44Value unk30;
    LibMatrix44Value unk70;
};

/** A0-byte shape entry identified by MAIN vtable151620 and caller1FCD60. */
class FieldClass151620 : public FieldListObject
{
public:
    /**
     * @brief Allocate through the Lib heap.
     * @param size Required storage.
     * @return Allocated storage or null.
     */
    static void* operator new(u32 size);

    /**
     * @brief Release through the Lib heap.
     * @param object Storage to release.
     */
    static void operator delete(void* object);

    /** @brief Start with a cleared shape, label and attachment. */
    FieldClass151620()
    {
        shape.unk08[0] = 3;
        shape.unk0b = 0;
        shape.unk0c = 0;
        shape.unk0e = -1;
        // TODO: Only FieldVec4B's by-value assignment gives the extra stack copy, so unk10 may really be one.
        reinterpret_cast<FieldVec4B&>(shape.unk10) = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
        memset_guess(&label, 0, 0x14);
        unk80 = 0;
    }

    /** @brief Detach the optional attachment and destroy the inherited list node. */
    virtual ~FieldClass151620();

    u8 unk14[0xC];
    FieldShapeOwner18 shape;
    FieldShapeLabel label;
    u8 unk58[8];
    FieldShapeRecord20 record;
    FieldClass151570* unk80;
    char unk84[17];
};

/** Attribute resource header followed by the shape data bound by the Lib loader. */
struct FieldShapeAttributeResource
{
    u32 tag;
    u8 unk04[0xC];
    FieldShapeData30 data;
};

/** Shape-resource and list owner identified by MAIN vtable D_151640. */
class FieldClass151640 : public FieldClass154D20, public FieldClass1502A0
{
public:
    /** @brief Destroy all shape lists and the inherited resource storage. */
    virtual ~FieldClass151640();

    /** @brief Update the list at offset 0x88. */
    virtual void func_0020BDA0();

    /**
     * @brief Return this shape resource.
     * @return The inherited resource receiver.
     */
    virtual FieldClass1515D0* func_001DDCD0();

    /** @brief Delete all nodes in the inherited list. */
    virtual void func_001DD730();

    FieldClass1502A0 unk88;
    FieldClass1502A0 unk100;
    FieldClass1502A0 unk178;
    FieldClass1502A0 unk1f0;
};
#endif

#endif
