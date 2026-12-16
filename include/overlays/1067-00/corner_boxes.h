#ifndef SO3_OVERLAYS_1067_00_CORNER_BOXES_H
#define SO3_OVERLAYS_1067_00_CORNER_BOXES_H

#include "types.h"
#include "overlays/1067-00/rigid_body.h"

#ifdef __cplusplus
struct FieldVec4A;
struct FieldVec4B;
#else
typedef struct FieldVec4A FieldVec4A;
typedef struct FieldVec4B FieldVec4B;
#endif

#ifdef __cplusplus

/**
 * Partial class derived from FieldListObject, with vtable D_150220 in main
 * data. Holds a source record pointer at offset 0x18 and a done flag at bit 0
 * of offset 0x20; slot 8 is pure virtual.
 */
class FieldClass150220 : public FieldListObject
{
public:
    /** @brief Start with the done flag clear. */
    FieldClass150220()
    {
        unk20_0 = 0;
    }

    virtual ~FieldClass150220()
    {
    }

    /**
     * @brief Store the source record pointer at offset 0x18.
     * @param source Record to store.
     */
    virtual void func_001E6CF0(FieldRecord150220* source);

    /**
     * @brief Set flag bit 0 at offset 0x20.
     * @param matrix 4x4 matrix used by the overrides; ignored here.
     */
    virtual void func_001E73D0(const FieldMatrix44* matrix);

    /** @brief Clear flag bit 0 at offset 0x20. */
    virtual void func_001E6D00();

    /**
     * @brief Build the object's state from a source record and an optional matrix.
     * @param source Source record, stored at offset 0x18.
     * @param matrix Optional 4x4 matrix.
     * @param scale Scale factor; ignored by FieldClass150250.
     */
    virtual void func_001E6D80(FieldRecord150220* source, const FieldMatrix44* matrix, float scale) = 0;

    u8 unk14[4];
    FieldRecord150220* unk18;
    float unk1c;
    u8 unk20_0 : 1;
    u8 unk20_1 : 1;
    u8 unk20_2_7 : 6;
};

/** Partial class derived from FieldClass150220, with vtable D_1501F0 in main data. */
class FieldClass1501F0 : public FieldClass150220
{
public:
    /** @brief Start as a sphere shape. */
    FieldClass1501F0()
    {
        unk14[0] = 1;
    }

    virtual ~FieldClass1501F0();

    /**
     * @brief Unless flag bit 0 at offset 0x20 is set, pass the matrix and transform the vector at offset 0x1C0 into 0x1D0 with func_00433730, then set the flag.
     * @param matrix 4x4 matrix.
     */
    virtual void func_001E73D0(const FieldMatrix44* matrix);

    /**
     * @brief Store the scaled source radius at offset 0x1E0 and, with a matrix, build a pole and three rings
     * of eight points at offset 0x30 on a dome of that radius; set the vector at offset 0x1C0 from the
     * matrix translation (or from the source centre without one) plus the source centre.
     * @param source Source record, stored at offset 0x18; its first float is the radius.
     * @param matrix Optional 4x4 matrix.
     * @param scale Scale applied to the radius stored at offset 0x1E0.
     */
    virtual void func_001E6D80(FieldRecord150220* source, const FieldMatrix44* matrix, float scale);

    u8 unk24[0xC];
    FieldVec4B unk30[25];
    FieldVec4B unk1c0;
    FieldVec4A unk1d0;
    float unk1e0;
};

/**
 * Partial class derived from FieldClass150220, with vtable D_150250 in main
 * data. Holds eight corner vectors at offset 0x30, their transformed copies at
 * 0xB0, six vectors at 0x130 built from them, and a centre vector at 0x190
 * with its transformed copy at 0x1A0.
 */
class FieldClass150250 : public FieldClass150220
{
public:
    /** @brief Start as a box shape with none of its face vectors built. */
    FieldClass150250()
    {
        unk14[0] = 0;

        for (s32 i = 0; i < 6; i++)
        {
            unk130[i].w = 0.0f;
        }
    }

    virtual ~FieldClass150250();

    /**
     * @brief Unless flag bit 0 at offset 0x20 is set, transform the eight vectors at offset 0x30 and the vector at offset 0x190 by the matrix, then set the flag.
     * @param matrix 4x4 matrix.
     */
    virtual void func_001E73D0(const FieldMatrix44* matrix);

    /** @brief Clear flag bit 0 at offset 0x20 and the w component of each vector at offset 0x130. */
    virtual void func_001E6D00();

    /**
     * @brief Return the vector of one face, building it from three transformed corners when its w is zero.
     * @param face Face index, 0 to 5.
     * @return The face's vector at offset 0x130.
     */
    FieldVec4A* func_001E6FC0(s32 face);

    /**
     * @brief Build the eight corner vectors at offset 0x30 from a source record, optionally transformed by a matrix.
     * @param source Source record, stored at offset 0x18.
     * @param matrix Optional 4x4 matrix.
     * @param scale Unused by this class.
     */
    virtual void func_001E6D80(FieldRecord150220* source, const FieldMatrix44* matrix, float scale);

    u8 unk24[0xC];
    FieldVec4A unk30[8];
    FieldVec4A unkb0[8];
    FieldVec4A unk130[6];
    FieldVec4A unk190;
    FieldVec4A unk1a0;
};
#endif

#endif
