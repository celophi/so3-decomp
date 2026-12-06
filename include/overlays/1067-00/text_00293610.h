#ifndef SO3_OVERLAYS_1067_00_TEXT_00293610_H
#define SO3_OVERLAYS_1067_00_TEXT_00293610_H

#include "types.h"
#include "overlays/1067-00/text_001ED7E0.h"

/** Optional vector inputs supplied to a linked emitter. */
enum FieldEmissionInputFlags
{
    FIELD_EMISSION_POSITION = 0x01,
    FIELD_EMISSION_FIRST_OFFSET = 0x02,
    FIELD_EMISSION_SECOND_OFFSET = 0x04,
    FIELD_EMISSION_COLOR_SCALE = 0x08
};


typedef struct FieldResourceHeader273720 FieldResourceHeader273720;
typedef struct FieldResourceRecord273720 FieldResourceRecord273720;

/** Partial scalar state of the distinct D_158240 hierarchy. */
typedef struct FieldObject158240
{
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
    FieldResourceRecord273720* unkA4;
} FieldObject158240;

/** Partial receiver for the distinct D_1584B0 hierarchy. */
typedef struct FieldObject1584B0
{
    u8 unk00[0xA0];
    u8* unkA0;
} FieldObject1584B0;

/** Partial scalar initializer receiver embedded at parent offset 0x50. */
typedef struct FieldScalarPair293610
{
    float delay;
    s32 owner_id;
} FieldScalarPair293610;

typedef struct FieldObject1583E0 FieldObject1583E0;
typedef struct FieldObject158650 FieldObject158650;
class FieldClass158D00;

typedef struct FieldObject175360 FieldObject175360;
typedef struct FieldObject175370 FieldObject175370;

/** Partial receiver containing two callback object links. */
typedef struct FieldObject1577B0Links
{
    u8 unk00[0xB0];
    FieldObject175360* unkB0;
    FieldObject175370* unkB4;
} FieldObject1577B0Links;

/** Partial receiver containing parallel byte and four-float buffers. */
typedef struct FieldVectorBuffer293610
{
    u8 unk00[0xB0];
    u8* unkB0;
    FieldVector4* unkB4;
    FieldObject175360* unkB8;
    FieldObject175370* unkBC;
    s32 unkC0;
    s32 unkC4;
} FieldVectorBuffer293610;

#ifdef __cplusplus
class LibClass173990;
#else
typedef struct LibClass173990 LibClass173990;
#endif

/** Partial scalar state shared by the D_158860 and D_158930 class hierarchy. */
typedef struct FieldObject158860
{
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
    FieldResourceHeader273720* frame_header;
    FieldResourceRecord273720* frame_records;
} FieldObject158860;

/** Partial scalar and vector state of the D_157AF0 class hierarchy. */
typedef struct FieldObject157AF0
{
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
    FieldResourceRecord273720* unkA4;
} FieldObject157AF0;

/** Partial scalar and vector state of the D_157BC0 class hierarchy. */
typedef struct FieldObject157BC0
{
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
    FieldResourceRecord273720* unkA4;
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

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Initialize the embedded scalar pair to 5.0 and -1.
 * @param object Scalar pair to initialize.
 * @return The initialized receiver.
 */
FieldScalarPair293610* func_00294FD0(FieldScalarPair293610* object);

/**
 * @brief Test whether the linked byte state differs from one.
 * @param object Object to inspect.
 * @return Whether the linked state is not one.
 */
bool func_00295A90(FieldObject158240* object);

/**
 * @brief Test whether the linked byte state differs from one.
 * @param object Object to inspect.
 * @return Whether the linked state is not one.
 */
bool func_00295C10(FieldObject1584B0* object);

/**
 * @brief Store the linked object at B8.
 * @param object Receiver to update.
 * @param value Linked object to store.
 */
void func_00295DB0(FieldVectorBuffer293610* object, FieldObject175360* value);

/**
 * @brief Read the linked object at B8.
 * @param object Receiver to inspect.
 * @return Stored linked object.
 */
FieldObject175360* func_00295DC0(FieldVectorBuffer293610* object);

/**
 * @brief Store the linked object at BC.
 * @param object Receiver to update.
 * @param value Linked object to store.
 */
void func_00295DD0(FieldVectorBuffer293610* object, FieldObject175370* value);

/**
 * @brief Read the linked object at BC.
 * @param object Receiver to inspect.
 * @return Stored linked object.
 */
FieldObject175370* func_00295DE0(FieldVectorBuffer293610* object);

/**
 * @brief Store the linked object at B0.
 * @param object Receiver to update.
 * @param value Linked object to store.
 */
void func_00295DF0(FieldObject1577B0Links* object, FieldObject175360* value);

/**
 * @brief Read the linked object at B0.
 * @param object Receiver to inspect.
 * @return Stored linked object.
 */
FieldObject175360* func_00295E00(FieldObject1577B0Links* object);

/**
 * @brief Store the linked object at B4.
 * @param object Receiver to update.
 * @param value Linked object to store.
 */
void func_00295E10(FieldObject1577B0Links* object, FieldObject175370* value);

/**
 * @brief Read the linked object at B4.
 * @param object Receiver to inspect.
 * @return Stored linked object.
 */
FieldObject175370* func_00295E20(FieldObject1577B0Links* object);

/**
 * @brief Report the default callback state.
 * @param object Callback receiver.
 * @return Always true.
 */
bool func_00295DA0(FieldVectorBuffer293610* object);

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
 * @brief Append a byte and an optional four-float value while capacity remains.
 * @param object Receiver containing parallel buffers and their count.
 * @param value Byte stored at the current count.
 * @param vector Optional aligned value copied into the corresponding slot.
 */
void func_00295D30(FieldVectorBuffer293610* object, u8 value, const FieldVector4* vector);

/**
 * @brief Store the floating-point value at offset 0x28.
 * @param object Object to update.
 * @param value Value to store.
 */
void func_002989F0(FieldObject158860* object, float value);

/**
 * @brief Store the floating-point value at offset 0x30.
 * @param object Object to update.
 * @param value Value to store.
 */
void func_00298A00(FieldObject158860* object, float value);

/**
 * @brief Read the floating-point value at offset 0x30.
 * @param object Object to inspect.
 * @return Stored floating-point value.
 */
float func_00298A10(FieldObject158860* object);

/**
 * @brief Store the byte state at offset 0x4D.
 * @param object Object to update.
 * @param value Value to store.
 */
void func_00298A20(FieldObject158860* object, u8 value);

/**
 * @brief Read the byte state at offset 0x4D.
 * @param object Object to inspect.
 * @return Stored byte state.
 */
u8 func_00298A30(FieldObject158860* object);

/**
 * @brief Store the floating-point value at offset 0x34.
 * @param object Object to update.
 * @param value Value to store.
 */
void func_00298A40(FieldObject158860* object, float value);

/**
 * @brief Store the byte state at offset 0x56.
 * @param object Object to update.
 * @param value Value to store.
 */
void func_00298A50(FieldObject158860* object, u8 value);

/**
 * @brief Read the byte state at offset 0x56.
 * @param object Object to inspect.
 * @return Stored byte state.
 */
u8 func_00298A60(FieldObject158860* object);

/**
 * @brief Store the floating-point value at offset 0x44.
 * @param object Object to update.
 * @param value Value to store.
 */
void func_00298A70(FieldObject158860* object, float value);

/**
 * @brief Read the floating-point value at offset 0x44.
 * @param object Object to inspect.
 * @return Stored floating-point value.
 */
float func_00298A80(FieldObject158860* object);

/**
 * @brief Read the floating-point value at offset 0x28.
 * @param object Object to inspect.
 * @return Stored floating-point value.
 */
float func_00298A90(FieldObject158860* object);

/**
 * @brief Store the floating-point value at offset 0x3C.
 * @param object Object to update.
 * @param value Value to store.
 */
void func_00298B10(FieldObject158860* object, float value);

/**
 * @brief Store the floating-point value at offset 0x38.
 * @param object Object to update.
 * @param value Value to store.
 */
void func_00298BB0(FieldObject158860* object, float value);

/**
 * @brief Reset the word at offset 0x2C and copy four aligned values.
 * @param object Object receiving the values.
 * @param source Source containing the four values at offset 0x150.
 */
void func_00298BC0(FieldObject157AF0* object, const FieldVectorSource150* source);

/**
 * @brief Reset the word at offset 0x2C and copy four aligned values.
 * @param object Object receiving the values.
 * @param source Source containing the four values at offset 0x150.
 */
void func_0029BE30(FieldObject157BC0* object, const FieldVectorSource150* source);

/**
 * @brief Store the value in unk28.
 * @param object Receiver to update.
 * @param value Value to store.
 */
void func_0029BC20(FieldObject157AF0* object, float value);

/**
 * @brief Store the value in unk30.
 * @param object Receiver to update.
 * @param value Value to store.
 */
void func_0029BC30(FieldObject157AF0* object, float value);

/**
 * @brief Read the value in unk30.
 * @param object Receiver to inspect.
 * @return Stored value.
 */
float func_0029BC40(const FieldObject157AF0* object);

/**
 * @brief Store the value in unk4D.
 * @param object Receiver to update.
 * @param value Value to store.
 */
void func_0029BC50(FieldObject157AF0* object, u8 value);

/**
 * @brief Read the value in unk4D.
 * @param object Receiver to inspect.
 * @return Stored value.
 */
u8 func_0029BC60(const FieldObject157AF0* object);

/**
 * @brief Store the value in unk34.
 * @param object Receiver to update.
 * @param value Value to store.
 */
void func_0029BC70(FieldObject157AF0* object, float value);

/**
 * @brief Store the value in unk56.
 * @param object Receiver to update.
 * @param value Value to store.
 */
void func_0029BC80(FieldObject157AF0* object, u8 value);

/**
 * @brief Read the value in unk56.
 * @param object Receiver to inspect.
 * @return Stored value.
 */
u8 func_0029BC90(const FieldObject157AF0* object);

/**
 * @brief Store the value in unk44.
 * @param object Receiver to update.
 * @param value Value to store.
 */
void func_0029BCA0(FieldObject157AF0* object, float value);

/**
 * @brief Read the value in unk44.
 * @param object Receiver to inspect.
 * @return Stored value.
 */
float func_0029BCB0(const FieldObject157AF0* object);

/**
 * @brief Read the value in unk28.
 * @param object Receiver to inspect.
 * @return Stored value.
 */
float func_0029BCC0(const FieldObject157AF0* object);

/**
 * @brief Store the value in unk3C.
 * @param object Receiver to update.
 * @param value Value to store.
 */
void func_0029BD40(FieldObject157AF0* object, float value);

/**
 * @brief Store the value in unk38.
 * @param object Receiver to update.
 * @param value Value to store.
 */
void func_0029BDE0(FieldObject157AF0* object, float value);

/**
 * @brief Report the default enabled callback state.
 * @param object Callback receiver.
 * @return Always true.
 */
bool func_0029B6D0(FieldObject157AF0* object);

/**
 * @brief Get a pointer within an indexed 0x120-byte array element, preserving a null element address.
 * @param object Object owning the array.
 * @param index Signed element index.
 * @return Address at offset 0xF0 within the indexed element, or null when the element address is null.
 */
void* func_0029B6E0(FieldClass158D00* object, s32 index);

/**
 * @brief Perform no work.
 * @param object Callback receiver.
 */
void func_00295D90(FieldVectorBuffer293610* object);

/**
 * @brief Bind a frame resource, skipping playback when it contains one frame.
 * @param object Grid to update.
 * @param header Frame resource header.
 * @param records Frame records containing duration values.
 */
void field_bind_grid_frame_resource(FieldObject158860* object, FieldResourceHeader273720* header, FieldResourceRecord273720* records);

/**
 * @brief Clear the frame resource bindings and select whether playback is skipped.
 * @param object Grid to update.
 * @param skip_playback Nonzero to skip frame playback.
 */
void field_clear_grid_frame_resource(FieldObject158860* object, s32 skip_playback);

/**
 * @brief Perform no work.
 * @param object Callback receiver.
 */
void func_00298BF0(FieldObject157AF0* object);

/**
 * @brief Bind the resource bytes and records and set the mode from byte zero.
 * @param object Callback receiver.
 * @param header Resource header bytes.
 * @param records Resource records to bind.
 */
void func_0029BD70(FieldObject157AF0* object, u8* header, FieldResourceRecord273720* records);

/**
 * @brief Clear the resource bindings and set the mode from a flag.
 * @param object Callback receiver.
 * @param enabled Nonzero to set the mode.
 */
void func_0029BDB0(FieldObject157AF0* object, s32 enabled);

/**
 * @brief Ignore the supplied linked object.
 * @param object Callback receiver.
 * @param value Unused linked object.
 */
void func_0029BDF0(FieldObject157AF0* object, FieldObject175360* value);

/**
 * @brief Report that no linked object is available.
 * @param object Callback receiver.
 * @return Null.
 */
FieldObject175360* func_0029BE00(FieldObject157AF0* object);

/**
 * @brief Ignore the supplied linked object.
 * @param object Callback receiver.
 * @param value Unused linked object.
 */
void func_0029BE10(FieldObject157AF0* object, FieldObject175370* value);

/**
 * @brief Report that no linked object is available.
 * @param object Callback receiver.
 * @return Null.
 */
FieldObject175370* func_0029BE20(FieldObject157AF0* object);

/**
 * @brief Perform no work.
 * @param object Callback receiver.
 */
void func_0029BE60(void* object);

#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
#include "overlays/lib/scene.h"
#include "overlays/1067-00/field_shapes.h"

/** Link system list with a start delay, with vtable D_157400 in main data. */
class FieldClass157400 : public LibClass173050, public FieldScalarPair293610
{
public:
    virtual ~FieldClass157400();

    /**
     * @brief Report the list kind.
     * @return Five.
     */
    virtual s32 get_default_list_kind();

    /** @brief Count the start delay down, then update the links. */
    virtual void update();
};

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
#endif

#endif
