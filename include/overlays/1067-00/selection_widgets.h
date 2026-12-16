#ifndef SO3_OVERLAYS_1067_00_SELECTION_WIDGETS_H
#define SO3_OVERLAYS_1067_00_SELECTION_WIDGETS_H

#include "types.h"
#include "overlays/lib/selection_cursor.h"
#include "overlays/1067-00/object_lists.h"
#include "overlays/1067-00/text_marker.h"

#ifdef __cplusplus
class FieldClass151620;
class FieldClass153170;
class FieldClass1531D0;
struct FieldMenuManager;
struct FieldNode23D310;
struct FieldObject23B1D0;
struct FieldObject23B280;
struct FieldObject23BAB0;
struct FieldObject23BE00;
struct FieldObject23CE80;
struct FieldObject23CEA0;
struct FieldObject23CEB0;
struct FieldObject23D020;
struct FieldObject23D310;
struct FieldState23B3A0;
class LibTransformOwner;
#else
typedef struct FieldClass151620 FieldClass151620;
typedef struct FieldClass153170 FieldClass153170;
typedef struct FieldClass1531D0 FieldClass1531D0;
typedef struct FieldMenuManager FieldMenuManager;
typedef struct FieldNode23D310 FieldNode23D310;
typedef struct FieldObject23B1D0 FieldObject23B1D0;
typedef struct FieldObject23B280 FieldObject23B280;
typedef struct FieldObject23BAB0 FieldObject23BAB0;
typedef struct FieldObject23BE00 FieldObject23BE00;
typedef struct FieldObject23CE80 FieldObject23CE80;
typedef struct FieldObject23CEA0 FieldObject23CEA0;
typedef struct FieldObject23CEB0 FieldObject23CEB0;
typedef struct FieldObject23D020 FieldObject23D020;
typedef struct FieldObject23D310 FieldObject23D310;
typedef struct FieldState23B3A0 FieldState23B3A0;
typedef struct LibTransformOwner LibTransformOwner;
#endif

typedef FieldObject23CEA0 FieldObject23CB30;

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Copy the shape entry name and look up its transform.
 * @param entry Entry to update.
 * @param name Seventeen name bytes.
 * @return Located transform, or null.
 */
struct LibTransformOwner* func_0020CA10(struct FieldClass151620* entry, const char* name);

/**
 * @brief Select a node and either copy or apply its coordinates.
 * @param object Receiver with the node list.
 * @param index Number of links to follow and value stored on success.
 * @param direct Copy coordinates directly when nonzero; otherwise apply them through the field helper.
 * @return One when a node is found, otherwise zero.
 */
s32 func_0023B1D0(FieldObject23B1D0* object, s32 index, s32 direct);

/**
 * @brief Set the unsigned count and update position from the receiver's grid values.
 * @param object Receiver to update.
 * @param count Count stored at offset 0x90.
 */
void func_0023B280(FieldObject23B280* object, u16 count);

/**
 * @brief Clear the unsigned count and update position from the receiver's grid values.
 * @param object Receiver to update.
 */
void func_0023B310(FieldObject23B280* object);

/**
 * @brief Refresh the display receiver's position from its target.
 * @param object Display receiver to update.
 */
void func_0023B780(FieldObject23B950* object);

/**
 * @brief Clear the receiver state, initialize its resident data, and attach it to the field runtime.
 * @param object Receiver to initialize.
 * @param first_float First value forwarded to the resident initializer.
 * @param second_float Second value forwarded to the resident initializer.
 */
void func_0023D020(FieldObject23D020* object, float first_float, float second_float);

/**
 * @brief Store three floats and update receiver state when a target exists and the third float is nonzero.
 * @param object Receiver to update.
 * @param x First float.
 * @param y Second float.
 * @param z Third float.
 * @return One when updated, otherwise zero.
 */
s32 func_0023BAB0(FieldObject23BAB0* object, float x, float y, float z);

/**
 * @brief Set the total from the current index, row count, and width.
 * @param object Receiver to update.
 */
void func_0023CB30(FieldObject23CB30* object);

/**
 * @brief Reset the grid selection and update its displayed position.
 * @param object Grid to reset.
 */
void func_0023C710(FieldObject23CEA0* object);

/**
 * @brief Refresh field grid coordinates from the current index.
 * @param object Grid receiver to update.
 */
void func_0023C7B0(FieldObject23CEA0* object);

/**
 * @brief Set the grid selection index and update its coordinates.
 * @param object Grid marker.
 * @param index Selection index.
 */
void func_0023C550(FieldObject23CEA0* object, u8 index);

/**
 * @brief Store two floats at receiver offsets 0xFC and 0x100.
 * @param object Receiver to update.
 * @param first Value stored at 0xFC.
 * @param second Value stored at 0x100.
 */
void func_0023CE60(FieldObject23CE80* object, float first, float second);

/**
 * @brief Store two floats at receiver offsets 0xF4 and 0xF8.
 * @param object Receiver to update.
 * @param first Value stored at 0xF4.
 * @param second Value stored at 0xF8.
 */
void func_0023CE70(FieldObject23CEB0* object, float first, float second);

/**
 * @brief Update position from the signed count and width.
 * @param object Receiver to update.
 * @return Always 1.
 */
s32 func_0023CEE0(FieldObject23CEB0* object);

/**
 * @brief Apply position offsets, optionally update the count, then refresh position.
 * @param object Receiver to update.
 * @param value New signed count when positive.
 * @param first_delta First position offset.
 * @param second_delta Second position offset.
 * @return Always 1.
 */
s32 func_0023CF50(FieldObject23CEB0* object, s16 value, float first_delta, float second_delta);

/**
 * @brief Store the low byte at receiver offset 0xAD.
 * @param object Receiver to update.
 * @param value Incoming word whose low byte is stored.
 */
void func_0023CEA0(FieldObject23CEA0* object, u32 value);

/**
 * @brief Store two byte dimensions and their product minus one.
 * @param object Receiver to update.
 * @param width First byte value.
 * @param height Second byte value.
 */
void func_0023CE80(FieldObject23CE80* object, u8 width, u8 height);

/**
 * @brief Store two floats in both state pairs and set two state bytes.
 * @param object Receiver to update.
 * @param first Value stored at offsets 0xF4 and 0xC0.
 * @param second Value stored at offsets 0xF8 and 0xC4.
 * @return Always 1.
 */
s32 func_0023CEB0(FieldObject23CEB0* object, float first, float second);

/**
 * @brief Advance through a receiver's linked nodes.
 * @param object Receiver holding the first node.
 * @param count Additional next links to follow from the first node's next pointer.
 * @return The reached node, or null if the list ends early.
 */
FieldNode23D310* func_0023D310(FieldObject23D310* object, s32 count);

/**
 * @brief Read the unsigned halfword at offset 0x90.
 * @param object Receiver.
 * @return The current unsigned halfword.
 */
u16 func_0023B3A0(FieldState23B3A0* object);

/**
 * @brief Start one of the menu's eight sounds.
 * @param manager Menu manager.
 * @param sound Sound slot.
 * @return One when the sound was started; zero for a slot out of range.
 */
s32 field_play_menu_sound(FieldMenuManager* manager, s16 sound);
#ifdef __cplusplus
}
#endif

/** Coordinate selector node containing two scalar positions and its next link. */
struct FieldNode23D310
{
    float x;
    float y;
    FieldNode23D310* next;
};

/** Partial selector state containing its control byte and current index. */
struct FieldState23B3A0
{
    u8 unk00[0x75];
    u8 unk75;
    u8 unk76[0x1A];
    u16 unk90;
};

/** Partial field grid storage used by the position operations. */
struct FieldObject23CE80
{
    u8 unk00[0xAE];
    u8 unkAE;
    u8 unkAF[0x31];
    float unkE0;
    u8 unkE4[0xC];
    u8 width;
    u8 height;
    u8 unkF2[0xA];
    float unkFC;
    float unk100;
    u8 unk104[8];
    s16 count;
};
#ifdef __cplusplus
/** Field selection widget with primary vtable at 0x153130. */
class FieldClass153130 : public ItemCreationClass175030
{
public:
    /** @brief Initialize the Field selection widget. */
    FieldClass153130();

    virtual ~FieldClass153130();

    /**
     * @brief Set the selection index and refresh its displayed position.
     * @param count Unsigned selection index.
     */
    void func_0023B280(u16 count);

    /** @brief Reset the selection index and refresh its displayed position. */
    void func_0023B310();

    /**
     * @brief Read the current selection index.
     * @return Current zero-based index.
     */
    u16 func_0023B3A0();

    /**
     * @brief Move the selector in the requested direction.
     * @param direction Zero or three moves backward; one or two moves forward.
     * @return Zero after moving, one while movement is incomplete, two at the lower limit, or three at the upper limit.
     */
    u8 func_0023B3B0(u16 direction);

    /**
     * @brief Configure the selection widget and its drawing dimensions.
     * @param first First selection code.
     * @param second Second selection code.
     * @param third Third selection code.
     * @param value Selection value.
     * @param flag Selection flag.
     * @param x Horizontal position.
     * @param y Vertical position.
     * @param z Third drawing coordinate.
     * @param extent Drawing extent.
     * @return Configuration status.
     */
    s32 func_0023B530(u8 first, u8 second, u8 third, u16 value, u8 flag,
                     float x, float y, float z, float extent);

    u8 unk7c;
    u8 unk7d;
    float unk80;
    float unk84;
    float unk88;
    float unk8c;
    u16 unk90;
    u8 unk92;
    u8 unk93;
    u16 unk94;
};

/** Partial field grid interface using MAIN table 0x153290. */
struct FieldObject23CEA0 : public LibSelectionCursor
{
    /** @brief Initialize the grid and its field transform bases. */
    FieldObject23CEA0();

    virtual ~FieldObject23CEA0();

    /**
     * @brief Store the grid dimensions.
     * @param width Column count.
     * @param height Row count.
     */
    void func_0023CE80(u8 width, u8 height);

    /**
     * @brief Store the grid spacing.
     * @param x Horizontal spacing.
     * @param y Vertical spacing.
     */
    void func_0023CE60(float x, float y);

    /**
     * @brief Position a grid entry.
     * @param value Entry index.
     * @param x Horizontal displacement.
     * @param y Vertical displacement.
     * @return Always one.
     */
    s32 func_0023CF50(s16 value, float x, float y);

    /**
     * @brief Dispatch a direction to the grid selection handler.
     * @param direction Signed direction code.
     * @return Selection handler result.
     */
    virtual s16 process_direction(s16 direction);

    u8 width;
    u8 unkF1;
    u8 unkF2;
    u8 unkF3;
    float unkF4;
    float unkF8;
    float unkFC;
    float unk100;
    float unk104;
    float unk108;
    u8 unk10c[4];
    s16 row_count;
    s16 index;
    s16 unk114;
    s16 unk116;
    u8 unk118;
    u8 unk119;
    u8 unk11a;
    u8 unk11b[9];
    s16 unk124;
    s16 unk126;
    float unk128;
    float unk12c;
};

/** Field grid that also steps a signed value up and down within a limit; vtable 0x1531D0. */
class FieldClass1531D0 : public FieldObject23CEA0
{
public:
    /** @brief Initialize the grid and clear the stepped value. */
    FieldClass1531D0();

    virtual ~FieldClass1531D0();

    /** @brief Detach the grid and queue it for release. */
    virtual void destroy();

    /**
     * @brief Move the grid selection, then step the value when the move is blocked or sideways.
     * @param direction Signed direction code.
     * @return Selection handler result, or one when the value is already at its limit.
     */
    virtual s16 process_direction(s16 direction);

    s8 value;
    s8 limit;
    s8 step;
};
#endif
#ifndef __cplusplus
/** Partial field grid flag and selection storage. */
struct FieldObject23CEA0
{
    u8 unk00[0xAD];
    u8 unkAD;
    u8 unkAE;
    u8 unkAF[0x11];
    float unkC0;
    float unkC4;
    u8 unkC8[0x18];
    float unkE0;
    u8 unkE4;
    u8 unkE5;
    u8 unkE6[0xA];
    u8 width;
    u8 unkF1;
    u8 unkF2;
    u8 unkF3[0x1D];
    s16 row_count;
    s16 index;
    s16 unk114;
};
#endif

/** Linked nodes used by the field coordinate selector. */
struct FieldObject23D310
{
    FieldNode23D310* first;
};

/** Coordinate selection state and its currently selected node index. */
struct FieldObject23B1D0
{
    u8 unk00[0x3C];
    u8 flag3C;
    u8 unk3D[3];
    u8 point40[0x10];
    float x;
    float y;
    u8 unk58[0x1D];
    u8 flag75;
    u8 unk76[6];
    FieldObject23D310 nodes;
    u8 unk80[8];
    s32 selected;
};
#ifdef __cplusplus

/** Partial FieldListObject subclass with vtable D_153270 in main data; its byte at 0x18 is a step code. */
class FieldClass153270 : public FieldListObject
{
public:
    /** @brief Start without a cursor. */
    FieldClass153270();

    virtual ~FieldClass153270();

    /**
     * @brief Report this object's default list kind.
     * @return Always 4.
     */
    virtual s32 get_default_list_kind();

    /** @brief Destroy the cursor, then detach this object and queue it for release. */
    virtual void func_001DD7B0();

    /** @brief Park the cursor off screen once it has arrived. */
    virtual void update();

    /**
     * @brief Create the selection cursor off screen and queue it for display.
     * @return One on success, or zero when the cursor can't be allocated.
     */
    s32 func_0023C360();

    LibSelectionCursor* cursor;
    u8 state;
};
#endif

#endif
