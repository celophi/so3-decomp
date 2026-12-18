#ifndef SO3_OVERLAYS_1067_00_SCENE_PARTICLES_H
#define SO3_OVERLAYS_1067_00_SCENE_PARTICLES_H

#include "types.h"
#include "overlays/1067-00/field_object.h"
#include "overlays/1067-00/grid_effect.h"
#include "overlays/1067-00/grid_frame.h"
#include "overlays/1067-00/field_shapes.h"

class FieldClass157AF0;
class FieldClass157E30;
class FieldClass158170;
class FieldClass158720;
class FieldClass158860;
class FieldClass158930;
class FieldClass1589F8;
class FieldClass158A18;
class FieldClass158A38;
class FieldClass158A58;
class FieldClass158A78;
class FieldClass158A90;
class FieldClass158B60;
class FieldClass158C30;
class FieldClass158D00;
class FieldClass158DD0;
struct FieldLinkedObject157F00;
struct FieldObject154D50;
struct FieldObject1583E0;
struct FieldObject158650;
struct FieldObject175360;
struct FieldObject175370;
struct FieldVec4B;
class LibClass173990;
class LibScene;

/** Optional vector inputs supplied to a linked emitter. */
enum FieldEmissionInputFlags
{
    FIELD_EMISSION_POSITION = 0x01,
    FIELD_EMISSION_FIRST_OFFSET = 0x02,
    FIELD_EMISSION_SECOND_OFFSET = 0x04,
    FIELD_EMISSION_COLOR_SCALE = 0x08
};

/** Partial scalar state of the distinct D_158240 hierarchy. */
typedef struct FieldObject158240
{
    bool func_00295A90();

    /**
     * @brief Report the default enabled callback state.
     * @return Always true.
     */
    bool func_002A4EC0();

    /**
     * @brief Store the floating-point value at offset 0x28.
     * @param value Value to store.
     */
    void func_002A5410(float value);

    /**
     * @brief Store the floating-point value at offset 0x30.
     * @param value Value to store.
     */
    void func_002A5420(float value);

    /**
     * @brief Read the floating-point value at offset 0x30.
     * @return Stored value.
     */
    float func_002A5430();

    /**
     * @brief Store the byte state at offset 0x4D.
     * @param value Value to store.
     */
    void func_002A5440(u8 value);

    /**
     * @brief Read the byte state at offset 0x4D.
     * @return Stored value.
     */
    u8 func_002A5450();

    /**
     * @brief Store the floating-point value at offset 0x34.
     * @param value Value to store.
     */
    void func_002A5460(float value);

    /**
     * @brief Store the byte state at offset 0x56.
     * @param value Value to store.
     */
    void func_002A5470(u8 value);

    /**
     * @brief Read the byte state at offset 0x56.
     * @return Stored value.
     */
    u8 func_002A5480();

    /**
     * @brief Store the floating-point value at offset 0x44.
     * @param value Value to store.
     */
    void func_002A5490(float value);

    /**
     * @brief Read the floating-point value at offset 0x44.
     * @return Stored value.
     */
    float func_002A54A0();

    /**
     * @brief Read the floating-point value at offset 0x28.
     * @return Stored value.
     */
    float func_002A54B0();

    /**
     * @brief Store the byte state at offset 0x4F.
     * @param value Value to store.
     */
    void func_002A54E0(u8 value);

    /**
     * @brief Store the byte state at offset 0x4E.
     * @param value Value to store.
     */
    void func_002A54F0(u8 value);

    /**
     * @brief Store the byte state at offset 0x55.
     * @param value Value to store.
     */
    void func_002A5520(u8 value);

    /**
     * @brief Store the floating-point value at offset 0x3C.
     * @param value Value to store.
     */
    void func_002A5530(float value);

    /**
     * @brief Store the byte state at offset 0x54.
     * @param value Value to store.
     */
    void func_002A5540(u8 value);

    /**
     * @brief Store the floating-point value at offset 0x40.
     * @param value Value to store.
     */
    void func_002A5550(float value);

    /**
     * @brief Bind the resource bytes and records and set the mode from byte zero.
     * @param header Resource header bytes.
     * @param records Resource records to bind.
     */
    void bind_grid_frame_resource(u8* header, FieldGridFrameRecord* records);

    /**
     * @brief Store the floating-point value at offset 0x38.
     * @param value Value to store.
     */
    void func_002A55D0(float value);

    u8 unk00[0x28];
    float unk28;
    s32 unk2C;
    float unk30;
    float unk34;
    float unk38;
    float unk3C;
    float unk40;
    float unk44;
    u8 unk48[4];
    u8 unk4C;
    u8 unk4D;
    u8 unk4E;
    u8 unk4F;
    u8 unk50[4];
    u8 unk54;
    u8 unk55;
    u8 unk56;
    u8 unk57;
    u8 unk58[0x48];
    u8* unkA0;
    FieldGridFrameRecord* unkA4;
} FieldObject158240;

/** Partial receiver for the distinct D_1584B0 hierarchy. */
typedef struct FieldObject1584B0
{
    bool func_00295C10();

    u8 unk00[0xA0];
    u8* unkA0;
} FieldObject1584B0;

/** Partial scalar initializer receiver embedded at parent offset 0x50. */
typedef struct FieldScalarPair293610
{
    float delay;
    s32 owner_id;

    /** @brief Start with a five-tick delay and no owner. */
    FieldScalarPair293610();
} FieldScalarPair293610;

/** Partial receiver containing two callback object links. */
typedef struct FieldObject1577B0Links
{
    void func_00295DF0(FieldObject175360* value);

    FieldObject175360* func_00295E00();

    void func_00295E10(FieldObject175370* value);

    FieldObject175370* func_00295E20();

    u8 unk00[0xB0];
    FieldObject175360* unkB0;
    FieldObject175370* unkB4;
} FieldObject1577B0Links;

/** Partial receiver containing parallel byte and four-float buffers. */
typedef struct FieldVectorBuffer293610
{
    void func_00295D90();

    bool func_00295DA0();

    void func_00295DB0(FieldObject175360* value);

    FieldObject175360* func_00295DC0();

    void func_00295DD0(FieldObject175370* value);

    FieldObject175370* func_00295DE0();

    u8 unk00[0xB0];
    u8* unkB0;
    FieldVector4* unkB4;
    FieldObject175360* unkB8;
    FieldObject175370* unkBC;
    s32 unkC0;
    s32 unkC4;
} FieldVectorBuffer293610;

struct FieldVectorSource150;

/** Partial scalar state shared by the D_158860 and D_158930 class hierarchy. */
typedef struct FieldObject158860
{
    void func_002989F0(float value);

    void func_00298A00(float value);

    float func_00298A10();

    void func_00298A20(u8 value);

    u8 func_00298A30();

    void func_00298A40(float value);

    void func_00298A50(u8 value);

    u8 func_00298A60();

    void func_00298A70(float value);

    float func_00298A80();

    float func_00298A90();

    void func_00298B10(float value);

    /**
     * @brief Bind a frame resource, skipping playback when it contains one frame.
     * @param header Frame resource header.
     * @param records Frame records containing duration values.
     */
    void bind_grid_frame_resource(FieldGridFrameHeader* header, FieldGridFrameRecord* records);

    /**
     * @brief Clear the frame resource bindings and select whether playback is skipped.
     * @param skip_playback Nonzero to skip frame playback.
     */
    void clear_grid_frame_resource(s32 skip_playback);

    void func_00298BB0(float value);

    /**
     * @brief Clear the index and copy four aligned values from the source.
     * @param source Source of the four aligned values.
     */
    void func_002AD830(const FieldVectorSource150* source);

    /**
     * @brief Report the default enabled callback state.
     * @return Always true.
     */
    bool func_002AD9D0();

    u8 unk00[0x28];
    float unk28;
    s32 unk2C;
    float unk30;
    float unk34;
    float unk38;
    float unk3C;
    float secondary_emission_scale;
    float unk44;
    LibClass173990* primary_emitter;
    u8 unk4C;
    u8 unk4D;
    u8 primary_emission_flags;
    u8 primary_emission_count;
    LibClass173990* secondary_emitter;
    u8 secondary_emission_flags;
    u8 secondary_emission_count;
    u8 unk56;
    u8 skip_frame_playback;
    u8 unk58[8];
    FieldVector4 transform_rows[4];
    FieldGridFrameHeader* frame_header;
    FieldGridFrameRecord* frame_records;
} FieldObject158860;

struct FieldVectorSource150;

/** Partial scalar and vector state of the D_157AF0 class hierarchy. */
typedef struct FieldObject157AF0
{
    void func_00298BC0(const FieldVectorSource150* source);

    void func_00298BF0();

    bool func_0029B6D0();

    void func_0029BC20(float value);

    void func_0029BC30(float value);

    float func_0029BC40() const;

    void func_0029BC50(u8 value);

    u8 func_0029BC60() const;

    void func_0029BC70(float value);

    void func_0029BC80(u8 value);

    u8 func_0029BC90() const;

    void func_0029BCA0(float value);

    float func_0029BCB0() const;

    float func_0029BCC0() const;

    void func_0029BD40(float value);

    void bind_grid_frame_resource(u8* header, FieldGridFrameRecord* records);

    void clear_grid_frame_resource(s32 enabled);

    void func_0029BDE0(float value);

    void func_0029BDF0(FieldObject175360* value);

    FieldObject175360* func_0029BE00();

    void func_0029BE10(FieldObject175370* value);

    FieldObject175370* func_0029BE20();

    u8 unk00[0x28];
    float unk28;
    s32 unk2C;
    float unk30;
    float unk34;
    float unk38;
    float unk3C;
    float secondary_emission_scale;
    float unk44;
    LibClass173990* primary_emitter;
    u8 unk4C;
    u8 unk4D;
    u8 primary_emission_flags;
    u8 primary_emission_count;
    LibClass173990* secondary_emitter;
    u8 secondary_emission_flags;
    u8 secondary_emission_count;
    u8 unk56;
    u8 unk57;
    u8 unk58[8];
    FieldVector4 transform_rows[4];
    u8* unkA0;
    FieldGridFrameRecord* unkA4;
} FieldObject157AF0;

struct FieldVectorSource150;

/** Partial scalar and vector state of the D_157BC0 class hierarchy. */
typedef struct FieldObject157BC0
{
    void func_0029BE30(const FieldVectorSource150* source);

    bool func_0029E9E0();

    void func_0029EF30(float value);

    void func_0029EF40(float value);

    float func_0029EF50();

    void func_0029EF60(u8 value);

    u8 func_0029EF70();

    void func_0029EF80(float value);

    void func_0029EF90(u8 value);

    u8 func_0029EFA0();

    void func_0029EFB0(float value);

    float func_0029EFC0();

    float func_0029EFD0();

    void func_0029F050(float value);

    /**
     * @brief Bind the resource bytes and records and set the mode from byte zero.
     * @param header Resource header bytes.
     * @param records Resource records to bind.
     */
    void bind_grid_frame_resource(u8* header, FieldGridFrameRecord* records);

    void func_0029F0F0(float value);

    /**
     * @brief Clear the index and copy four aligned values from the source.
     * @param source Source of the four aligned values.
     */
    void func_0029F140(const FieldVectorSource150* source);

    u8 unk00[0x28];
    float unk28;
    s32 unk2C;
    float unk30;
    float unk34;
    float unk38;
    float unk3C;
    float secondary_emission_scale;
    float unk44;
    LibClass173990* primary_emitter;
    u8 unk4C;
    u8 unk4D;
    u8 primary_emission_flags;
    u8 primary_emission_count;
    LibClass173990* secondary_emitter;
    u8 secondary_emission_flags;
    u8 secondary_emission_count;
    u8 unk56;
    u8 unk57;
    u8 unk58[8];
    FieldVector4 transform_rows[4];
    u8* unkA0;
    FieldGridFrameRecord* unkA4;
} FieldObject157BC0;

/** Partial source containing four aligned values starting at offset 0x150. */
typedef struct FieldVectorSource150
{
    u8 unk00[0x150];
    FieldVector4 unk150;
    FieldVector4 unk160;
    FieldVector4 unk170;
    FieldVector4 unk180;
} FieldVectorSource150;

/** Partial scalar state of the distinct D_157F00 class hierarchy. */
typedef struct FieldObject157F00
{
    bool func_002A1C50();

    void func_002A21A0(float value);

    void func_002A21B0(float value);

    float func_002A21C0();

    void func_002A21D0(u8 value);

    u8 func_002A21E0();

    void func_002A21F0(float value);

    void func_002A2200(u8 value);

    u8 func_002A2210();

    void func_002A2220(float value);

    float func_002A2230();

    float func_002A2240();

    void func_002A22C0(float value);

    /**
     * @brief Bind the resource bytes and records and set the mode from byte zero.
     * @param header Resource header bytes.
     * @param records Resource records to bind.
     */
    void bind_grid_frame_resource(u8* header, FieldGridFrameRecord* records);

    /**
     * @brief Store the floating-point value at offset 0x38.
     * @param value Value to store.
     */
    void func_002A2360(float value);

    /**
     * @brief Clear the index and copy four aligned values from the source.
     * @param source Source of the four aligned values.
     */
    void func_002A23B0(const FieldVectorSource150* source);

    u8 unk00[0x28];
    float unk28;
    s32 unk2C;
    float unk30;
    float unk34;
    float unk38;
    float unk3C;
    float secondary_emission_scale;
    float unk44;
    LibClass173990* primary_emitter;
    u8 unk4C;
    u8 unk4D;
    u8 primary_emission_flags;
    u8 primary_emission_count;
    LibClass173990* secondary_emitter;
    u8 secondary_emission_flags;
    u8 secondary_emission_count;
    u8 unk56;
    u8 unk57;
    u8 unk58[8];
    FieldVector4 transform_rows[4];
    u8* unkA0;
    FieldGridFrameRecord* unkA4;
} FieldObject157F00;

/**
 * @brief Report the default callback state.
 * @param object Callback receiver.
 * @return Always false.
 */
bool func_00295E30(FieldObject1583E0* object);

/**
 * @brief Report the default callback state.
 * @param object Callback receiver.
 * @return Always false.
 */
bool func_00295E40(FieldObject158650* object);

/**
 * @brief Perform no work.
 * @param object Callback receiver.
 */
void func_0029BE60(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_0029F100(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_0029F110(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_0029F120(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_0029F130(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_0029F170(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_002A2370(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_002A2380(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_002A2390(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_002A23A0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_002A23E0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_002A55E0(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_002A55F0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_002A5600(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_002A5610(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_002AD9C0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_002AE9A0(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_002AE9B0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_002AE9C0(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_002AE9D0(void* object);

/**
 * @brief Return the default callback value.
 * @param object Callback receiver.
 * @return One.
 */
float func_002AF510(FieldObject154D50* object);

/**
 * @brief Return the default callback value.
 * @param object Callback receiver.
 * @return One.
 */
float func_002AF520(FieldObject154D50* object);

/**
 * @brief Return the default callback value.
 * @param object Callback receiver.
 * @return One.
 */
float func_002AF530(FieldObject154D50* object);

/**
 * @brief Return the default callback value.
 * @param object Callback receiver.
 * @return One.
 */
float func_002AF540(FieldObject154D50* object);

/**
 * @brief Return the default callback value.
 * @param object Callback receiver.
 * @return One.
 */
float func_002AF590(FieldObject154D50* object);

/** Field LibClass172E10 shape that starts updating after a delay, with vtable D_157420 in main data. */
class FieldClass157420 : public LibClass172E10, public FieldShapeDelay
{
public:
    virtual ~FieldClass157420();

    /** @brief Update the shape once the start delay has run out. */
    virtual void update();
};

/** Field LibClass172F30 shape that starts updating after a delay, with vtable D_1574B0 in main data. */
class FieldClass1574B0 : public LibClass172F30, public FieldShapeDelay
{
public:
    virtual ~FieldClass1574B0();

    /** @brief Update the shape once the start delay has run out. */
    virtual void update();
};

/** Partial LibScene with vtable D_158820 in main data. */
class FieldClass158820 : public LibScene
{
public:
    virtual ~FieldClass158820();

    /**
     * @brief Create an object of the given kind.
     * @param kind Object kind.
     * @return The new object, or null.
     */
    virtual void* func_00471480(u8 kind);

    /**
     * @brief Create an object from a record.
     * @param record Source record.
     * @return The new object, or null.
     */
    virtual void* func_0046C540(void* record);

    /**
     * @brief Create a kind 0x11 object; the shape and data are unused.
     * @param shape Unused shape.
     * @param data Unused shape data.
     * @return The new object, or null.
     */
    virtual void* func_0046BA00(u8 shape, void* data);
};

/** Scale track of the scaled emitters; it starts with its key data. */
struct FieldEmitterScaleTrack
{
    /**
     * @brief Scale the size of every particle in the used groups by the track's largest scale axis.
     * @param output First particle.
     * @param capacity Number of particles to visit.
     * @param first First group index.
     * @param count Particles per group.
     * @param end Group index to stop at.
     * @param used Group bitset.
     */
    void scale_particle_sizes(void* output, s32 capacity, s32 first, s32 count, s32 end, u64* used);

    /** @brief Follow the current actor. */
    FieldEmitterScaleTrack()
    {
        data = D_001B6434;
    }

    void* data;
};

/** Partial FieldGridElement with vtable D_158A68 in main data: the common grid element base. */
class FieldClass158A68 : public FieldGridElement
{
public:
    FieldClass158A68()
    {
    }

    virtual ~FieldClass158A68()
    {
    }

    /**
     * @brief Get the cell position.
     * @return The position vector.
     */
    const FieldVector4& position() const
    {
        return unk10;
    }

    u8 unk04[0xC];
    FieldVector4 unk10;
    FieldVector4 unk20;
    u8 unk30[0xC];
    float unk3C;
};

/** Partial FieldClass158A68 with vtable D_158A48 in main data; it adds no fields. */
class FieldClass158A48 : public FieldClass158A68
{
public:
    FieldClass158A48()
    {
    }

    virtual ~FieldClass158A48()
    {
    }
};

/** Partial FieldClass158A48 with vtable D_158A28 in main data; it adds no fields. */
class FieldClass158A28 : public FieldClass158A48
{
public:
    FieldClass158A28()
    {
    }

    virtual ~FieldClass158A28()
    {
    }
};

/** Complete 0x140-byte grid element base with vtable D_158A08 in main data. */
class FieldClass158A08 : public FieldClass158A28
{
public:
    FieldClass158A08()
    {
    }

    virtual ~FieldClass158A08()
    {
    }

    u8 unk40[0xF0];
    u8 unk130;
    u8 unk131;
    u8 unk132;
    u8 unk133;
    u8 unk134[0xC];
};

/** Complete 0x90-byte grid element with vtable D_158A58 in main data. */
class FieldClass158A58 : public FieldClass158A68
{
public:
    FieldClass158A58();

    virtual ~FieldClass158A58();

    FieldVector4 unk40;
    FieldVector4 unk50;
    u8 unk60[0x30];
};

/** Complete 0xB0-byte grid element with vtable D_158A38 in main data. */
class FieldClass158A38 : public FieldClass158A48
{
public:
    FieldClass158A38();

    virtual ~FieldClass158A38();

    u8 unk40[0x70];
};

/** Complete 0x120-byte grid element with vtable D_158A18 in main data. */
class FieldClass158A18 : public FieldClass158A28
{
public:
    FieldClass158A18();

    virtual ~FieldClass158A18();

    u8 unk40[0xB0];
    u8 unkF0[0x30];
};

/** Complete 0x170-byte grid element with vtable D_1589F8 in main data. */
class FieldClass1589F8 : public FieldClass158A08, public FieldGridFrameMotion
{
public:
    FieldClass1589F8();

    virtual ~FieldClass1589F8();
};

/** Complete 0x60-byte grid element with vtable D_158A78 in main data. */
class FieldClass158A78 : public FieldGridElement
{
public:
    FieldClass158A78();

    virtual ~FieldClass158A78();

    /**
     * @brief Get the cell position.
     * @return The position vector.
     */
    const FieldVector4& position() const
    {
        return unk10;
    }

    u8 unk04[0xC];
    FieldVector4 unk10;
    FieldVector4 unk20;
    u8 unk30[0xC];
    float unk3C;
    u8 unk40[0x20];
};

/** Partial grid of FieldClass1589F8 cells with vtable D_158DD0 in main data. */
class FieldClass158DD0 : public FieldGrid
{
public:
    /** @brief Start with no storage. */
    FieldClass158DD0();

    /** @brief Release the cells, the bit set and the secondary elements. */
    virtual ~FieldClass158DD0();

    // Grid slot overrides; their bodies are still free functions at the slot addresses.
    virtual void* row_at(s32 index);

    virtual void* cell_at(s32 row, s32 column);

    virtual FieldGridBitset* func_slot30();

    virtual void func_slot34();

    virtual void func_slot38();

    virtual s32 selected_cell();

    virtual void func_slot48();

    virtual void resize(s32 rows, s32 columns);

    /**
     * @brief Get an indexed primary array element.
     * @param index Signed element index.
     * @return Address of the indexed element.
     */
    FieldClass1589F8* func_002A5620(s32 index);

    /**
     * @brief Get an element from a secondary array row.
     * @param row Signed primary element index.
     * @param column Signed index within its secondary row.
     * @return Address of the indexed secondary element.
     */
    FieldObject154E60* func_002A5640(s32 row, s32 column);

    /**
     * @brief Get the associated bitset object.
     * @return Stored value.
     */
    FieldGridBitset* func_002A5660();

    /**
     * @brief Get the first signed dimension.
     * @return Stored value.
     */
    s32 func_002A5670();

    /**
     * @brief Get the second signed dimension.
     * @return Stored value.
     */
    s32 func_002A5680();

    /**
     * @brief Report supported operation flags.
     * @return Supported flags.
     */
    u32 func_002A5690();

    /**
     * @brief Test whether the primary array is present.
     * @return Whether the array is present.
     */
    bool func_002A56A0();

    /**
     * @brief Reallocate the cells, the bit set and the secondary elements for a new size.
     * @param rows Cell count.
     * @param columns Secondary elements per cell plus one.
     */
    void func_002A78C0(s32 rows, s32 columns);

    /**
     * @brief Copy another grid's size and reallocate this grid to match.
     * @param other Grid whose size is copied.
     */
    void copy_settings(const FieldClass158DD0* other);

    FieldClass1589F8* unk14;
    FieldClass1589F8* unk18;
    FieldGridBitset* unk1C;
    FieldObject154E60* unk20;
    FieldGridSubElement* unk24;
};

class FieldGridSubElement;

/** Partial FieldClass158DD0 with vtable D_158860 in main data. */
class FieldClass158860 : public FieldClass158DD0
{
public:
    /** @brief Start with default emission settings. */
    FieldClass158860()
    {
        unk38 = 1.0f;
        unk44 = 0;
        primary_emitter = 0;
        unk4C = 0;
        unk4D = 0;
        primary_emission_count = 1;
        secondary_emitter = 0;
        secondary_emission_count = 1;
        unk56 = 0;
        skip_frame_playback = 0;
        unk04 = 1;
    }

    virtual ~FieldClass158860()
    {
    }

    // Grid slot overrides; their bodies are still free functions at the slot addresses.
    virtual void func_slot0c();

    virtual void advance_into_batch(s32 capacity, void* output, s32 preserve_row_vector);

    virtual void func_002729B0();

    virtual void func_slot20();

    virtual void func_slot28();

    virtual void func_slot2c();

    virtual void func_slot40();

    virtual void func_slot44();

    virtual void func_slot48();

    virtual void func_slot4c();

    virtual void func_slot50();

    virtual void func_slot54();

    /**
     * @brief Set the grid's primary linked emitter.
     * @param value Emitter to store.
     */
    void set_primary_emitter(LibClass173990* value);

    /**
     * @brief Return the grid's primary linked emitter.
     * @return Stored emitter.
     */
    LibClass173990* get_primary_emitter() const;

    /**
     * @brief Set the entry count for primary emission.
     * @param value Entry count.
     */
    void set_primary_emission_count(u8 value);

    /**
     * @brief Select the vectors supplied to primary emission.
     * @param value Bits selecting position, first offset, second offset and color.
     */
    void set_primary_emission_flags(u8 value);

    /**
     * @brief Set the grid's secondary linked emitter.
     * @param value Emitter to store.
     */
    void set_secondary_emitter(LibClass173990* value);

    /**
     * @brief Return the grid's secondary linked emitter.
     * @return Stored emitter.
     */
    LibClass173990* get_secondary_emitter() const;

    /**
     * @brief Set the entry count for secondary emission.
     * @param value Entry count.
     */
    void set_secondary_emission_count(u8 value);

    /**
     * @brief Select the vectors supplied to secondary emission.
     * @param value Bits selecting position, first offset, second offset and color.
     */
    void set_secondary_emission_flags(u8 value);

    /**
     * @brief Set the scale applied to the first secondary-emission offset.
     * @param value Offset scale.
     */
    void set_secondary_emission_scale(float value);

    /**
     * @brief Position a secondary row using optional linear and angular steps.
     * @param cell Cell supplying the initial position and secondary vector.
     * @param row First secondary element of the row.
     * @param index Nonzero to initialize each stepped element's first auxiliary value.
     * @param position_step Displacement subtracted per element, or null to copy the cell position.
     * @param angle_pair Initial two angles in radians, or null for linear stepping only.
     * @param axis_radii Initial per-axis radii used with the two angles.
     * @param angle_step Change subtracted from the two angles per element.
     * @param radius_step Change subtracted from the three radii per element.
     */
    void position_secondary_row(FieldClass1589F8* cell, FieldGridSubElement* row, s32 index,
                                const FieldVector4* position_step, const FieldVector4* angle_pair, const FieldVector4* axis_radii,
                                const FieldVector4* angle_step, const FieldVector4* radius_step);

    /**
     * @brief Emit entries through the primary linked emitter.
     * @param position Position transformed when the position flag is set.
     * @param first_offset First offset, transformed when its flag is set.
     * @param second_offset Second offset, transformed when its flag is set.
     * @param color_scale Color multiplier used when its flag is set.
     */
    void emit_primary_entries(const LibVector4* position, const LibVector4* first_offset, const LibVector4* second_offset,
                              const LibVector4* color_scale);

    /**
     * @brief Emit entries through the secondary linked emitter.
     * @param position Position transformed when the position flag is set.
     * @param first_offset First offset, transformed when its flag is set. Its fourth component receives the grid value after emission.
     * @param second_offset Second offset, transformed when its flag is set.
     * @param color_scale Color multiplier used when its flag is set.
     */
    void emit_secondary_entries(const LibVector4* position, LibVector4* first_offset, const LibVector4* second_offset,
                                const LibVector4* color_scale);

    /**
     * @brief Copy another grid's size and settings, reallocating this grid to match.
     * @param other Grid to copy.
     */
    void copy_settings(const FieldClass158860* other);

    /**
     * @brief Clear four trailing cell bytes and prepare the associated row.
     * @param cell Cell whose trailing bytes are cleared.
     * @param row First secondary element of the row.
     * @param index Value passed through to the row handler.
     * @param position_step Displacement subtracted per row element.
     * @param angle_pair Optional angle pair used by the row handler.
     * @param axis_radii Initial per-axis radii used with the angle pair.
     * @param angle_step Per-row change to the angle pair.
     * @param radius_step Change subtracted from the radii per row element.
     */
    void field_prepare_cell_row(FieldClass1589F8* cell, FieldGridSubElement* row, s32 index, const FieldVector4* position_step, const FieldVector4* angle_pair,
                                const FieldVector4* axis_radii, const FieldVector4* angle_step, const FieldVector4* radius_step);

    /**
     * @brief Clear four trailing cell bytes and prepare the row using a vector.
     * @param cell Cell whose trailing bytes are cleared.
     * @param row First secondary element of the row.
     * @param index Value passed through to the row handler.
     * @param source Vector supplied to the row handler.
     */
    void field_prepare_cell_row_from_vector(FieldClass1589F8* cell, FieldGridSubElement* row, s32 index, const FieldVector4* source);

    /**
     * @brief Advance active cells' frame vectors and playback state into an output batch.
     * @param capacity Output-entry budget, counted in steps of the grid column count.
     * @param output Output records, with each cell written at the start of its row.
     * @param preserve_row_vector Nonzero to retain the saved xyz components in the first secondary element.
     */
    void field_update_grid_frame_vectors(s32 capacity, FieldGridOutputRecord* output, s32 preserve_row_vector);

    /**
     * @brief Fill a row of secondary elements from a cell (or an explicit vector).
     * @param cell Cell whose vectors are copied.
     * @param row First secondary element of the row.
     * @param index Unused.
     * @param source Vector copied to each element, or null to use the cell's.
     */
    void fill_secondary_row(FieldClass1589F8* cell, FieldGridSubElement* row, s32 index, const FieldVector4* source);

    float unk28;
    s32 unk2C;
    float unk30;
    float unk34;
    float unk38;
    float unk3C;
    float secondary_emission_scale;
    float unk44;
    LibClass173990* primary_emitter;
    u8 unk4C;
    u8 unk4D;
    u8 primary_emission_flags;
    u8 primary_emission_count;
    LibClass173990* secondary_emitter;
    u8 secondary_emission_flags;
    u8 secondary_emission_count;
    u8 unk56;
    u8 skip_frame_playback;
    u8 unk58[8];
    FieldVector4 transform_rows[4];
    FieldGridFrameHeader* frame_header;
    FieldGridFrameRecord* frame_records;
};

/** Partial FieldClass158860 with vtable D_158930 in main data; it owns two arrays unless they are borrowed. */
class FieldClass158930 : public FieldClass158860
{
public:
    /** @brief Start with no storage. */
    FieldClass158930();

    /** @brief Release the arrays unless they are borrowed. */
    virtual ~FieldClass158930();

    // Grid slot overrides; their bodies are still free functions at the slot addresses.
    virtual void func_slot0c();

    virtual s32 func_slot18(s32 capacity, void* output);

    virtual void func_slot28();

    virtual void func_slot2c();

    virtual void func_slot40();

    virtual void func_slot44();

    /**
     * @brief Append a byte and an optional vector while capacity remains.
     * @param value Byte stored at the current count.
     * @param vector Optional vector copied into the matching slot.
     */
    void append_entry(u8 value, const FieldVec4B* vector);

    /**
     * @brief Copy another grid's size, emission settings and storage settings: FieldClass158930's settings copy (vtable
     *        slot 0xB4).
     * @param other Grid to copy.
     */
    void copy_settings(const FieldClass158930* other);

    u8* unkB0;
    FieldVec4B* unkB4;
    void* unkB8;
    void* unkBC;
    s32 unkC0;
    s32 unkC4;
    u8 unkC8;
    bool unkC9;
};

/** Partial grid of FieldClass158A18 cells with vtable D_158D00 in main data. */
class FieldClass158D00 : public FieldGrid
{
public:
    /** @brief Start with no storage. */
    FieldClass158D00();

    /** @brief Release the cells, the bit set and the secondary elements. */
    virtual ~FieldClass158D00();

    // Grid slot overrides; their bodies are still free functions at the slot addresses.
    virtual void* row_at(s32 index);

    virtual void* cell_at(s32 row, s32 column);

    virtual FieldGridBitset* func_slot30();

    virtual void func_slot34();

    virtual void func_slot38();

    virtual s32 selected_cell();

    virtual void func_slot48();

    virtual void resize(s32 rows, s32 columns);

    void* func_0029B6E0(s32 index);

    /**
     * @brief Get an indexed primary array element.
     * @param index Signed element index.
     * @return Address of the indexed element.
     */
    FieldClass158A18* func_002A5710(s32 index);

    /**
     * @brief Get an element from a secondary array row.
     * @param row Signed primary element index.
     * @param column Signed index within its secondary row.
     * @return Address of the indexed secondary element.
     */
    FieldObject154E60* func_002A5730(s32 row, s32 column);

    /**
     * @brief Get the associated bitset object.
     * @return Stored value.
     */
    FieldGridBitset* func_002A5750();

    /**
     * @brief Get the first signed dimension.
     * @return Stored value.
     */
    s32 func_002A5760();

    /**
     * @brief Get the second signed dimension.
     * @return Stored value.
     */
    s32 func_002A5770();

    /**
     * @brief Report supported operation flags.
     * @return Supported flags.
     */
    u32 func_002A5780();

    /**
     * @brief Test whether the primary array is present.
     * @return Whether the array is present.
     */
    bool func_002A5790();

    /**
     * @brief Copy another grid's size and reallocate this grid to match.
     * @param other Grid whose size is copied.
     */
    void copy_settings(const FieldClass158D00* other);

    /**
     * @brief Reallocate the cells, the bit set and the secondary elements for a new size.
     * @param rows Cell count.
     * @param columns Secondary elements per cell plus one.
     */
    void func_002A70D0(s32 rows, s32 columns);

    FieldClass158A18* unk14;
    FieldClass158A18* unk18;
    FieldGridBitset* unk1C;
    FieldObject154E60* unk20;
    FieldGridSubElement* unk24;
};

/** Partial grid of FieldClass158A38 cells with vtable D_158C30 in main data. */
class FieldClass158C30 : public FieldGrid
{
public:
    /** @brief Start with no storage. */
    FieldClass158C30();

    /** @brief Release the cells, the bit set and the secondary elements. */
    virtual ~FieldClass158C30();

    // Grid slot overrides; their bodies are still free functions at the slot addresses.
    virtual void* row_at(s32 index);

    virtual void* cell_at(s32 row, s32 column);

    virtual FieldGridBitset* func_slot30();

    virtual void func_slot34();

    virtual void func_slot38();

    virtual s32 selected_cell();

    virtual void func_slot48();

    virtual void resize(s32 rows, s32 columns);

    /**
     * @brief Get an indexed primary array element.
     * @param index Signed element index.
     * @return Address of the indexed element.
     */
    FieldClass158A38* func_002A5800(s32 index);

    /**
     * @brief Get an element from a secondary array row.
     * @param row Signed primary element index.
     * @param column Signed index within its secondary row.
     * @return Address of the indexed secondary element.
     */
    FieldObject154E60* func_002A5820(s32 row, s32 column);

    /**
     * @brief Get the associated bitset object.
     * @return Stored value.
     */
    FieldGridBitset* func_002A5840();

    /**
     * @brief Get the first signed dimension.
     * @return Stored value.
     */
    s32 func_002A5850();

    /**
     * @brief Get the second signed dimension.
     * @return Stored value.
     */
    s32 func_002A5860();

    /**
     * @brief Report supported operation flags.
     * @return Supported flags.
     */
    u32 func_002A5870();

    /**
     * @brief Test whether the primary array is present.
     * @return Whether the array is present.
     */
    bool func_002A5880();

    /**
     * @brief Copy another grid's size and reallocate this grid to match.
     * @param other Grid whose size is copied.
     */
    void copy_settings(const FieldClass158C30* other);

    /**
     * @brief Reallocate the cells, the bit set and the secondary elements for a new size.
     * @param rows Cell count.
     * @param columns Secondary elements per cell plus one.
     */
    void func_002A6910(s32 rows, s32 columns);

    FieldClass158A38* unk14;
    FieldClass158A38* unk18;
    FieldGridBitset* unk1C;
    FieldObject154E60* unk20;
    FieldGridSubElement* unk24;
};

/** Partial grid of FieldClass158A58 cells with vtable D_158B60 in main data. */
class FieldClass158B60 : public FieldGrid
{
public:
    /** @brief Start with no storage. */
    FieldClass158B60();

    /** @brief Release the cells, the bit set and the secondary elements. */
    virtual ~FieldClass158B60();

    // Grid slot overrides; their bodies are still free functions at the slot addresses.
    virtual void* row_at(s32 index);

    virtual void* cell_at(s32 row, s32 column);

    virtual FieldGridBitset* func_slot30();

    virtual void func_slot34();

    virtual void func_slot38();

    virtual s32 selected_cell();

    virtual void func_slot48();

    virtual void resize(s32 rows, s32 columns);

    /**
     * @brief Get an indexed primary array element.
     * @param index Signed element index.
     * @return Address of the indexed element.
     */
    FieldClass158A58* func_002A58F0(s32 index);

    /**
     * @brief Get an element from a secondary array row.
     * @param row Signed primary element index.
     * @param column Signed index within its secondary row.
     * @return Address of the indexed secondary element.
     */
    FieldObject154E60* func_002A5910(s32 row, s32 column);

    /**
     * @brief Get the associated bitset object.
     * @return Stored bitset object pointer.
     */
    FieldGridBitset* func_002A5930();

    /**
     * @brief Get the first signed dimension.
     * @return Stored value.
     */
    s32 func_002A5940();

    /**
     * @brief Get the second signed dimension.
     * @return Stored value.
     */
    s32 func_002A5950();

    /**
     * @brief Report supported operation flags.
     * @return Supported flags.
     */
    u32 func_002A5960();

    /**
     * @brief Test whether the primary array is present.
     * @return Whether the array is present.
     */
    bool func_002A5970();

    /**
     * @brief Copy another grid's size and reallocate this grid to match.
     * @param other Grid whose size is copied.
     */
    void copy_settings(const FieldClass158B60* other);

    /**
     * @brief Reallocate the cells, the bit set and the secondary elements for a new size.
     * @param rows Cell count.
     * @param columns Secondary elements per cell plus one.
     */
    void func_002A6170(s32 rows, s32 columns);

    FieldClass158A58* unk14;
    FieldClass158A58* unk18;
    FieldGridBitset* unk1C;
    FieldObject154E60* unk20;
    FieldGridSubElement* unk24;
};

/** Partial grid of FieldClass158A78 cells with vtable D_158A90 in main data. */
class FieldClass158A90 : public FieldGrid
{
public:
    /** @brief Start with no storage. */
    FieldClass158A90();

    /** @brief Release the cells, the bit set and the secondary elements. */
    virtual ~FieldClass158A90();

    // Grid slot overrides; their bodies are still free functions at the slot addresses.
    virtual void* row_at(s32 index);

    virtual void* cell_at(s32 row, s32 column);

    virtual FieldGridBitset* func_slot30();

    virtual void func_slot34();

    virtual void func_slot38();

    virtual s32 selected_cell();

    virtual void func_slot48();

    virtual void resize(s32 rows, s32 columns);

    /**
     * @brief Get an indexed primary array element.
     * @param index Signed element index.
     * @return Address of the indexed element.
     */
    FieldClass158A78* func_002A59E0(s32 index);

    /**
     * @brief Get an element from a secondary array row.
     * @param row Signed primary element index.
     * @param column Signed index within its secondary row.
     * @return Address of the indexed secondary element.
     */
    FieldObject154E60* func_002A5A00(s32 row, s32 column);

    /**
     * @brief Get the associated bitset object.
     * @return Stored bitset object pointer.
     */
    FieldGridBitset* func_002A5A20();

    /**
     * @brief Get the first signed dimension.
     * @return Stored value.
     */
    s32 func_002A5A30();

    /**
     * @brief Get the second signed dimension.
     * @return Stored value.
     */
    s32 func_002A5A40();

    /**
     * @brief Report supported operation flags.
     * @return Supported flags.
     */
    u32 func_002A5A50();

    /**
     * @brief Test whether the primary array is present.
     * @return Whether the array is present.
     */
    bool func_002A5A60();

    /**
     * @brief Copy another grid's size and reallocate this grid to match.
     * @param other Grid whose size is copied.
     */
    void copy_settings(const FieldClass158A90* other);

    /**
     * @brief Reallocate the cells, the bit set and the secondary elements for a new size.
     * @param rows Cell count.
     * @param columns Secondary elements per cell plus one.
     */
    void func_002A5A70(s32 rows, s32 columns);

    FieldClass158A78* unk14;
    FieldClass158A78* unk18;
    FieldGridBitset* unk1C;
    FieldObject154E60* unk20;
    FieldGridSubElement* unk24;
};

class FieldGridSubElement;

/** Partial FieldClass158D00 with vtable D_157AF0 in main data. */
class FieldClass157AF0 : public FieldClass158D00
{
public:
    /** @brief Start with default emission settings. */
    FieldClass157AF0()
    {
        unk38 = 1.0f;
        unk44 = 0;
        primary_emitter = 0;
        unk4C = 0;
        unk4D = 0;
        primary_emission_count = 1;
        secondary_emitter = 0;
        secondary_emission_count = 1;
        unk56 = 0;
        unk57 = 0;
        unk04 = 1;
    }

    virtual ~FieldClass157AF0()
    {
    }

    // Grid slot overrides; their bodies are still free functions at the slot addresses.
    virtual void func_slot0c();

    virtual void advance_into_batch(s32 capacity, void* output, s32 preserve_row_vector);

    virtual void func_002729B0();

    virtual void func_slot20();

    virtual void func_slot28();

    virtual void func_slot2c();

    virtual void func_slot40();

    virtual void func_slot44();

    virtual void func_slot48();

    virtual void func_slot4c();

    virtual void func_slot50();

    virtual void func_slot54();

    /**
     * @brief Set the grid's primary linked emitter.
     * @param value Emitter to store.
     */
    void set_primary_emitter(LibClass173990* value);

    /**
     * @brief Return the grid's primary linked emitter.
     * @return Stored emitter.
     */
    LibClass173990* get_primary_emitter() const;

    /**
     * @brief Set the number of entries generated by primary emission.
     * @param value Entry count.
     */
    void set_primary_emission_count(u8 value);

    /**
     * @brief Set the optional inputs supplied to primary emission.
     * @param value Input flags.
     */
    void set_primary_emission_flags(u8 value);

    /**
     * @brief Set the grid's secondary linked emitter.
     * @param value Emitter to store.
     */
    void set_secondary_emitter(LibClass173990* value);

    /**
     * @brief Return the grid's secondary linked emitter.
     * @return Stored emitter.
     */
    LibClass173990* get_secondary_emitter() const;

    /**
     * @brief Set the number of entries generated by secondary emission.
     * @param value Entry count.
     */
    void set_secondary_emission_count(u8 value);

    /**
     * @brief Set the optional inputs supplied to secondary emission.
     * @param value Input flags.
     */
    void set_secondary_emission_flags(u8 value);

    /**
     * @brief Set the scale applied to the first secondary-emission offset.
     * @param value Offset scale.
     */
    void set_secondary_emission_scale(float value);

    /**
     * @brief Emit entries through the primary linked emitter.
     * @param position Position transformed when the position flag is set.
     * @param first_offset First offset, transformed when its flag is set.
     * @param second_offset Second offset, transformed when its flag is set.
     * @param color_scale Color multiplier used when its flag is set.
     */
    void emit_primary_entries(const LibVector4* position, const LibVector4* first_offset, const LibVector4* second_offset,
                              const LibVector4* color_scale);

    /**
     * @brief Emit entries through the secondary linked emitter.
     * @param position Position transformed when the position flag is set.
     * @param first_offset First offset, transformed when its flag is set. Its fourth component receives the grid value after emission.
     * @param second_offset Second offset, transformed when its flag is set.
     * @param color_scale Color multiplier used when its flag is set.
     */
    void emit_secondary_entries(const LibVector4* position, LibVector4* first_offset, const LibVector4* second_offset,
                                const LibVector4* color_scale);

    /**
     * @brief Copy another grid's size and settings, reallocating this grid to match.
     * @param other Grid to copy.
     */
    void copy_settings(const FieldClass157AF0* other);

    /**
     * @brief Fill a row of secondary elements from a cell (or an explicit vector).
     * @param cell Cell whose vectors are copied.
     * @param row First secondary element of the row.
     * @param index Unused.
     * @param source Vector copied to each element, or null to use the cell's.
     */
    void fill_secondary_row(FieldClass158A18* cell, FieldGridSubElement* row, s32 index, const FieldVector4* source);

    float unk28;
    s32 unk2C;
    float unk30;
    float unk34;
    float unk38;
    float unk3C;
    float secondary_emission_scale;
    float unk44;
    LibClass173990* primary_emitter;
    u8 unk4C;
    u8 unk4D;
    u8 primary_emission_flags;
    u8 primary_emission_count;
    LibClass173990* secondary_emitter;
    u8 secondary_emission_flags;
    u8 secondary_emission_count;
    u8 unk56;
    u8 unk57;
    u8 unk58[8];
    FieldVector4 transform_rows[4];
    u8* unkA0;
    FieldGridFrameRecord* unkA4;
};

/** Partial FieldClass158C30 with vtable D_157E30 in main data. */
class FieldClass157E30 : public FieldClass158C30
{
public:
    /** @brief Start with default emission settings. */
    FieldClass157E30()
    {
        unk38 = 1.0f;
        unk44 = 0;
        primary_emitter = 0;
        unk4C = 0;
        unk4D = 0;
        primary_emission_count = 1;
        secondary_emitter = 0;
        secondary_emission_count = 1;
        unk56 = 0;
        unk57 = 0;
        unk04 = 1;
    }

    virtual ~FieldClass157E30()
    {
    }

    // Grid slot overrides; their bodies are still free functions at the slot addresses.
    virtual void func_slot0c();

    virtual void advance_into_batch(s32 capacity, void* output, s32 preserve_row_vector);

    virtual void func_002729B0();

    virtual void func_slot20();

    virtual void func_slot28();

    virtual void func_slot2c();

    virtual void func_slot40();

    virtual void func_slot44();

    virtual void func_slot48();

    virtual void func_slot4c();

    virtual void func_slot50();

    virtual void func_slot54();

    /**
     * @brief Set the grid's primary linked emitter.
     * @param value Emitter to store.
     */
    void set_primary_emitter(LibClass173990* value);

    /**
     * @brief Return the grid's primary linked emitter.
     * @return Stored emitter.
     */
    LibClass173990* get_primary_emitter() const;

    /**
     * @brief Set the number of entries generated by primary emission.
     * @param value Entry count.
     */
    void set_primary_emission_count(u8 value);

    /**
     * @brief Set the optional inputs supplied to primary emission.
     * @param value Input flags.
     */
    void set_primary_emission_flags(u8 value);

    /**
     * @brief Set the grid's secondary linked emitter.
     * @param value Emitter to store.
     */
    void set_secondary_emitter(LibClass173990* value);

    /**
     * @brief Return the grid's secondary linked emitter.
     * @return Stored emitter.
     */
    LibClass173990* get_secondary_emitter() const;

    /**
     * @brief Set the number of entries generated by secondary emission.
     * @param value Entry count.
     */
    void set_secondary_emission_count(u8 value);

    /**
     * @brief Set the optional inputs supplied to secondary emission.
     * @param value Input flags.
     */
    void set_secondary_emission_flags(u8 value);

    /**
     * @brief Set the scale applied to the first secondary-emission offset.
     * @param value Offset scale.
     */
    void set_secondary_emission_scale(float value);

    /**
     * @brief Position a secondary row using optional linear and angular steps.
     * @param cell Cell supplying the initial position and secondary vector.
     * @param row First secondary element of the row.
     * @param index Nonzero to initialize each stepped element's first auxiliary value.
     * @param position_step Displacement subtracted per element, or null to copy the cell position.
     * @param angle_pair Initial two angles in radians, or null for linear stepping only.
     * @param axis_radii Initial per-axis radii used with the two angles.
     * @param angle_step Change subtracted from the two angles per element.
     * @param radius_step Change subtracted from the three radii per element.
     */
    void position_secondary_row(FieldClass158A38* cell, FieldGridSubElement* row, s32 index,
                                const FieldVector4* position_step, const FieldVector4* angle_pair, const FieldVector4* axis_radii,
                                const FieldVector4* angle_step, const FieldVector4* radius_step);

    /**
     * @brief Emit entries through the primary linked emitter.
     * @param position Position transformed when the position flag is set.
     * @param first_offset First offset, transformed when its flag is set.
     * @param second_offset Second offset, transformed when its flag is set.
     * @param color_scale Color multiplier used when its flag is set.
     */
    void emit_primary_entries(const LibVector4* position, const LibVector4* first_offset, const LibVector4* second_offset,
                              const LibVector4* color_scale);

    /**
     * @brief Emit entries through the secondary linked emitter.
     * @param position Position transformed when the position flag is set.
     * @param first_offset First offset, transformed when its flag is set. Its fourth component receives the grid value after emission.
     * @param second_offset Second offset, transformed when its flag is set.
     * @param color_scale Color multiplier used when its flag is set.
     */
    void emit_secondary_entries(const LibVector4* position, LibVector4* first_offset, const LibVector4* second_offset,
                                const LibVector4* color_scale);

    /**
     * @brief Fill a row of secondary elements from a cell (or an explicit vector).
     * @param cell Cell whose vectors are copied.
     * @param row First secondary element of the row.
     * @param index Unused.
     * @param source Vector copied to each element, or null to use the cell's.
     */
    void fill_secondary_row(FieldClass158A38* cell, FieldGridSubElement* row, s32 index, const FieldVector4* source);

    /**
     * @brief Copy another grid's size and settings, reallocating this grid to match.
     * @param other Grid to copy.
     */
    void copy_settings(const FieldClass157E30* other);

    float unk28;
    s32 unk2C;
    float unk30;
    float unk34;
    float unk38;
    float unk3C;
    float secondary_emission_scale;
    float unk44;
    LibClass173990* primary_emitter;
    u8 unk4C;
    u8 unk4D;
    u8 primary_emission_flags;
    u8 primary_emission_count;
    LibClass173990* secondary_emitter;
    u8 secondary_emission_flags;
    u8 secondary_emission_count;
    u8 unk56;
    u8 unk57;
    u8 unk58[8];
    FieldVector4 transform_rows[4];
    u8* unkA0;
    FieldGridFrameRecord* unkA4;
};

/** Partial FieldClass158B60 with vtable D_158170 in main data. */
class FieldClass158170 : public FieldClass158B60
{
public:
    /** @brief Start with default emission settings. */
    FieldClass158170()
    {
        unk38 = 1.0f;
        unk44 = 0;
        primary_emitter = 0;
        unk4C = 0;
        unk4D = 0;
        primary_emission_count = 1;
        secondary_emitter = 0;
        secondary_emission_count = 1;
        unk56 = 0;
        unk57 = 0;
        unk04 = 1;
    }

    virtual ~FieldClass158170()
    {
    }

    // Grid slot overrides; their bodies are still free functions at the slot addresses.
    virtual void func_slot0c();

    virtual void advance_into_batch(s32 capacity, void* output, s32 preserve_row_vector);

    virtual void func_002729B0();

    virtual void func_slot20();

    virtual void func_slot28();

    virtual void func_slot2c();

    virtual void func_slot40();

    virtual void func_slot44();

    virtual void func_slot48();

    virtual void func_slot4c();

    virtual void func_slot50();

    virtual void func_slot54();

    /**
     * @brief Set the grid's primary linked emitter.
     * @param value Emitter to store.
     */
    void set_primary_emitter(LibClass173990* value);

    /**
     * @brief Return the grid's primary linked emitter.
     * @return Stored emitter.
     */
    LibClass173990* get_primary_emitter() const;

    /**
     * @brief Set the number of entries generated by primary emission.
     * @param value Entry count.
     */
    void set_primary_emission_count(u8 value);

    /**
     * @brief Set the optional inputs supplied to primary emission.
     * @param value Input flags.
     */
    void set_primary_emission_flags(u8 value);

    /**
     * @brief Set the grid's secondary linked emitter.
     * @param value Emitter to store.
     */
    void set_secondary_emitter(LibClass173990* value);

    /**
     * @brief Return the grid's secondary linked emitter.
     * @return Stored emitter.
     */
    LibClass173990* get_secondary_emitter() const;

    /**
     * @brief Set the number of entries generated by secondary emission.
     * @param value Entry count.
     */
    void set_secondary_emission_count(u8 value);

    /**
     * @brief Set the optional inputs supplied to secondary emission.
     * @param value Input flags.
     */
    void set_secondary_emission_flags(u8 value);

    /**
     * @brief Set the scale applied to the first secondary-emission offset.
     * @param value Offset scale.
     */
    void set_secondary_emission_scale(float value);

    /**
     * @brief Position a secondary row using optional linear and angular steps.
     * @param cell Cell supplying the initial position and secondary vector.
     * @param row First secondary element of the row.
     * @param index Nonzero to initialize each stepped element's first auxiliary value.
     * @param position_step Displacement subtracted per element, or null to copy the cell position.
     * @param angle_pair Initial two angles in radians, or null for linear stepping only.
     * @param axis_radii Initial per-axis radii used with the two angles.
     * @param angle_step Change subtracted from the two angles per element.
     * @param radius_step Change subtracted from the three radii per element.
     */
    void position_secondary_row(FieldClass158A58* cell, FieldGridSubElement* row, s32 index,
                                const FieldVector4* position_step, const FieldVector4* angle_pair, const FieldVector4* axis_radii,
                                const FieldVector4* angle_step, const FieldVector4* radius_step);

    /**
     * @brief Emit entries through the primary linked emitter.
     * @param position Position transformed when the position flag is set.
     * @param first_offset First offset, transformed when its flag is set.
     * @param second_offset Second offset, transformed when its flag is set.
     * @param color_scale Color multiplier used when its flag is set.
     */
    void emit_primary_entries(const LibVector4* position, const LibVector4* first_offset, const LibVector4* second_offset,
                              const LibVector4* color_scale);

    /**
     * @brief Emit entries through the secondary linked emitter.
     * @param position Position transformed when the position flag is set.
     * @param first_offset First offset, transformed when its flag is set. Its fourth component receives the grid value after emission.
     * @param second_offset Second offset, transformed when its flag is set.
     * @param color_scale Color multiplier used when its flag is set.
     */
    void emit_secondary_entries(const LibVector4* position, LibVector4* first_offset, const LibVector4* second_offset,
                                const LibVector4* color_scale);

    /**
     * @brief Fill a row of secondary elements from a cell (or an explicit vector).
     * @param cell Cell whose vectors are copied.
     * @param row First secondary element of the row.
     * @param index Unused.
     * @param source Vector copied to each element, or null to use the cell's.
     */
    void fill_secondary_row(FieldClass158A58* cell, FieldGridSubElement* row, s32 index, const FieldVector4* source);

    /**
     * @brief Copy another grid's size and settings, reallocating this grid to match.
     * @param other Grid to copy.
     */
    void copy_settings(const FieldClass158170* other);

    float unk28;
    s32 unk2C;
    float unk30;
    float unk34;
    float unk38;
    float unk3C;
    float secondary_emission_scale;
    float unk44;
    LibClass173990* primary_emitter;
    u8 unk4C;
    u8 unk4D;
    u8 primary_emission_flags;
    u8 primary_emission_count;
    LibClass173990* secondary_emitter;
    u8 secondary_emission_flags;
    u8 secondary_emission_count;
    u8 unk56;
    u8 unk57;
    u8 unk58[8];
    FieldVector4 transform_rows[4];
    u8* unkA0;
    FieldGridFrameRecord* unkA4;
};

/** Partial FieldClass158A90 with vtable D_158720 in main data. */
class FieldClass158720 : public FieldClass158A90
{
public:
    /** @brief Start with default emission settings. */
    FieldClass158720()
    {
        unk38 = 1.0f;
        unk44 = 0;
        unk48 = 0;
        unk4C = 0;
        unk4D = 0;
        unk4F = 1;
        unk50 = 0;
        unk55 = 1;
        unk56 = 0;
        unk57 = 0;
        unk04 = 1;
    }

    virtual ~FieldClass158720()
    {
    }

    // Grid slot overrides; their bodies are still free functions at the slot addresses.
    virtual void func_slot0c();

    virtual void advance_into_batch(s32 capacity, void* output, s32 preserve_row_vector);

    virtual void func_002729B0();

    virtual void func_slot20();

    virtual void func_slot28();

    virtual void func_slot2c();

    virtual void func_slot40();

    virtual void func_slot44();

    virtual void func_slot48();

    virtual void func_slot4c();

    virtual void func_slot50();

    virtual void func_slot54();

    /**
     * @brief Position a secondary row using optional linear and angular steps.
     * @param cell Cell supplying the initial position and secondary vector.
     * @param row First secondary element of the row.
     * @param index Nonzero to initialize each stepped element's first auxiliary value.
     * @param position_step Displacement subtracted per element, or null to copy the cell position.
     * @param angle_pair Initial two angles in radians, or null for linear stepping only.
     * @param axis_radii Initial per-axis radii used with the two angles.
     * @param angle_step Change subtracted from the two angles per element.
     * @param radius_step Change subtracted from the three radii per element.
     */
    void position_secondary_row(FieldClass158A78* cell, FieldGridSubElement* row, s32 index,
                                const FieldVector4* position_step, const FieldVector4* angle_pair, const FieldVector4* axis_radii,
                                const FieldVector4* angle_step, const FieldVector4* radius_step);

    /**
     * @brief Fill a row of secondary elements from a cell (or an explicit vector).
     * @param cell Cell whose vectors are copied.
     * @param row First secondary element of the row.
     * @param index Unused.
     * @param source Vector copied to each element, or null to use the cell's.
     */
    void fill_secondary_row(FieldClass158A78* cell, FieldGridSubElement* row, s32 index, const FieldVector4* source);

    /**
     * @brief Copy another grid's size and settings, reallocating this grid to match.
     * @param other Grid to copy.
     */
    void copy_settings(const FieldClass158720* other);

    float unk28;
    s32 unk2C;
    float unk30;
    float unk34;
    float unk38;
    float unk3C;
    float unk40;
    float unk44;
    FieldLinkedObject157F00* unk48;
    u8 unk4C;
    u8 unk4D;
    u8 unk4E;
    u8 unk4F;
    FieldLinkedObject157F00* unk50;
    u8 unk54;
    u8 unk55;
    u8 unk56;
    u8 unk57;
    u8 unk58[8];
    FieldVector4 unk60;
    FieldVector4 unk70;
    FieldVector4 unk80;
    FieldVector4 unk90;
    u8* unkA0;
    FieldGridFrameRecord* unkA4;
};

/** Partial FieldClass157E30 with vtable D_1577B0 in main data. */
class FieldClass1577B0 : public FieldClass157E30
{
public:
    /** @brief Clear the two words. */
    FieldClass1577B0()
    {
        unkB0 = 0;
        unkB4 = 0;
    }

    virtual ~FieldClass1577B0()
    {
    }

    // Grid slot overrides; their bodies are still free functions at the slot addresses.
    virtual void func_slot0c();

    virtual s32 func_slot18(s32 capacity, void* output);

    u32 unkB0;
    u32 unkB4;
};

/** Partial FieldClass157AF0 with vtable D_157A20 in main data. */
class FieldClass157A20 : public FieldClass157AF0
{
public:
    FieldClass157A20()
    {
    }

    virtual ~FieldClass157A20()
    {
    }

    // Grid slot overrides; their bodies are still free functions at the slot addresses.
    virtual s32 func_slot18(s32 capacity, void* output);
};

/** Partial FieldClass157E30 with vtable D_157D60 in main data. */
class FieldClass157D60 : public FieldClass157E30
{
public:
    FieldClass157D60()
    {
    }

    virtual ~FieldClass157D60()
    {
    }

    // Grid slot overrides; their bodies are still free functions at the slot addresses.
    virtual s32 func_slot18(s32 capacity, void* output);
};

/** Partial FieldClass158170 with vtable D_1580A0 in main data. */
class FieldClass1580A0 : public FieldClass158170
{
public:
    FieldClass1580A0()
    {
    }

    virtual ~FieldClass1580A0()
    {
    }

    // Grid slot overrides; their bodies are still free functions at the slot addresses.
    virtual s32 func_slot18(s32 capacity, void* output);
};

/** Partial FieldClass158720 with vtable D_1583E0 in main data. */
class FieldClass1583E0 : public FieldClass158720
{
public:
    FieldClass1583E0()
    {
    }

    virtual ~FieldClass1583E0()
    {
    }

    // Grid slot overrides; their bodies are still free functions at the slot addresses.
    virtual s32 func_slot18(s32 capacity, void* output);

    virtual void func_slot2c();
};

/** Partial FieldClass158720 with vtable D_158650 in main data. */
class FieldClass158650 : public FieldClass158720
{
public:
    FieldClass158650()
    {
    }

    virtual ~FieldClass158650()
    {
    }

    // Grid slot overrides; their bodies are still free functions at the slot addresses.
    virtual s32 func_slot18(s32 capacity, void* output);

    virtual void func_slot2c();
};

/** Partial FieldClass1577B0 with vtable D_1576E0 in main data. */
class FieldClass1576E0 : public FieldClass1577B0
{
public:
    FieldClass1576E0()
    {
    }

    virtual ~FieldClass1576E0()
    {
    }

    FieldEmitterScaleTrack scale;
};

/** Partial FieldClass157A20 with vtable D_157950 in main data. */
class FieldClass157950 : public FieldClass157A20
{
public:
    FieldClass157950()
    {
    }

    virtual ~FieldClass157950()
    {
    }

    FieldEmitterScaleTrack scale;
};

/** Partial FieldClass157D60 with vtable D_157C90 in main data. */
class FieldClass157C90 : public FieldClass157D60
{
public:
    FieldClass157C90()
    {
    }

    virtual ~FieldClass157C90()
    {
    }

    FieldEmitterScaleTrack scale;
};

/** Partial FieldClass1580A0 with vtable D_157FD0 in main data. */
class FieldClass157FD0 : public FieldClass1580A0
{
public:
    FieldClass157FD0()
    {
    }

    virtual ~FieldClass157FD0()
    {
    }

    FieldEmitterScaleTrack scale;
};

/** Partial FieldClass1583E0 with vtable D_158310 in main data. */
class FieldClass158310 : public FieldClass1583E0
{
public:
    FieldClass158310()
    {
    }

    virtual ~FieldClass158310()
    {
    }

    // Grid slot overrides; their bodies are still free functions at the slot addresses.
    virtual void func_slot2c();

    FieldEmitterScaleTrack scale;
};

/** Partial FieldClass158650 with vtable D_158580 in main data. */
class FieldClass158580 : public FieldClass158650
{
public:
    FieldClass158580()
    {
    }

    virtual ~FieldClass158580()
    {
    }

    // Grid slot overrides; their bodies are still free functions at the slot addresses.
    virtual void func_slot2c();

    FieldEmitterScaleTrack scale;
};

/** Partial FieldClass1576E0 with vtable D_157610 in main data. */
class FieldClass157610 : public FieldClass1576E0
{
public:
    FieldClass157610()
    {
    }

    virtual ~FieldClass157610();

    // Grid slot overrides; their bodies are still free functions at the slot addresses.
    virtual void advance_into_batch(s32 capacity, void* output, s32 preserve_row_vector);

    virtual void resize(s32 rows, s32 columns);

    /**
     * @brief Resize the grid with the default heap selected.
     * @param rows Cell count.
     * @param columns Secondary elements per cell plus one.
     */
    void func_002954A0(s32 rows, s32 columns);
};

/** Partial FieldClass157950 with vtable D_157880 in main data. */
class FieldClass157880 : public FieldClass157950
{
public:
    FieldClass157880()
    {
    }

    virtual ~FieldClass157880();

    // Grid slot overrides; their bodies are still free functions at the slot addresses.
    virtual void advance_into_batch(s32 capacity, void* output, s32 preserve_row_vector);

    virtual void resize(s32 rows, s32 columns);

    /**
     * @brief Resize the grid with the default heap selected.
     * @param rows Cell count.
     * @param columns Secondary elements per cell plus one.
     */
    void func_00295600(s32 rows, s32 columns);
};

/**
 * Partial FieldClass158930 with vtable D_173F80 in main data (a Lib-region vtable; its destructor
 * slot points to the Lib copy at 0x441600).
 */
class FieldClass173F80 : public FieldClass158930
{
public:
    FieldClass173F80()
    {
    }

    virtual ~FieldClass173F80()
    {
    }

    // Lib slot overrides kept out of line in Lib.
    virtual void func_slot40();

    virtual void func_slot44();

    FieldEmitterScaleTrack scale;
};

/** Partial FieldClass173F80 with vtable D_157540 in main data. */
class FieldClass157540 : public FieldClass173F80
{
public:
    FieldClass157540()
    {
    }

    virtual ~FieldClass157540();

    // Grid slot overrides; their bodies are still free functions at the slot addresses.
    virtual void advance_into_batch(s32 capacity, void* output, s32 preserve_row_vector);

    virtual void resize(s32 rows, s32 columns);

    /**
     * @brief Resize the grid with the default heap selected.
     * @param rows Cell count.
     * @param columns Secondary elements per cell plus one.
     */
    void func_00295340(s32 rows, s32 columns);
};

/** Partial FieldClass157C90 with vtable D_157BC0 in main data. */
class FieldClass157BC0 : public FieldClass157C90
{
public:
    FieldClass157BC0()
    {
    }

    virtual ~FieldClass157BC0();

    // Grid slot overrides; their bodies are still free functions at the slot addresses.
    virtual void advance_into_batch(s32 capacity, void* output, s32 preserve_row_vector);

    virtual void resize(s32 rows, s32 columns);

    /**
     * @brief Resize the grid with the default heap selected.
     * @param rows Cell count.
     * @param columns Secondary elements per cell plus one.
     */
    void func_00295760(s32 rows, s32 columns);
};

/** Partial FieldClass157FD0 with vtable D_157F00 in main data. */
class FieldClass157F00 : public FieldClass157FD0
{
public:
    FieldClass157F00()
    {
    }

    virtual ~FieldClass157F00();

    // Grid slot overrides; their bodies are still free functions at the slot addresses.
    virtual void advance_into_batch(s32 capacity, void* output, s32 preserve_row_vector);

    virtual void resize(s32 rows, s32 columns);

    /**
     * @brief Resize the grid with the default heap selected.
     * @param rows Cell count.
     * @param columns Secondary elements per cell plus one.
     */
    void func_002958C0(s32 rows, s32 columns);
};

/** Partial FieldClass158310 with vtable D_158240 in main data. */
class FieldClass158240 : public FieldClass158310
{
public:
    FieldClass158240()
    {
    }

    virtual ~FieldClass158240();

    // Grid slot overrides; their bodies are still free functions at the slot addresses.
    virtual void advance_into_batch(s32 capacity, void* output, s32 preserve_row_vector);

    virtual void resize(s32 rows, s32 columns);

    /**
     * @brief Resize the grid with the default heap selected.
     * @param rows Cell count.
     * @param columns Secondary elements per cell plus one.
     */
    void func_00295A20(s32 rows, s32 columns);
};

/** Partial FieldClass158580 with vtable D_1584B0 in main data. */
class FieldClass1584B0 : public FieldClass158580
{
public:
    FieldClass1584B0()
    {
    }

    virtual ~FieldClass1584B0();

    // Grid slot overrides; their bodies are still free functions at the slot addresses.
    virtual void advance_into_batch(s32 capacity, void* output, s32 preserve_row_vector);

    virtual void resize(s32 rows, s32 columns);

    /**
     * @brief Resize the grid with the default heap selected.
     * @param rows Cell count.
     * @param columns Secondary elements per cell plus one.
     */
    void func_00295BA0(s32 rows, s32 columns);
};

#endif
