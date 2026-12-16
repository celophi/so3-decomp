#ifndef SO3_OVERLAYS_1067_00_MENU_RUNTIME_H
#define SO3_OVERLAYS_1067_00_MENU_RUNTIME_H

#include "types.h"
#include "overlays/1067-00/buffer_slots.h"
#include "overlays/1067-00/menu_screen.h"
#include "overlays/1067-00/screen_drawer.h"

#ifdef __cplusplus
class FieldClass153E00;
struct FieldMenuManager;
struct FieldObject153E00;
struct FieldObject261810;
struct FieldObject261FC0;
struct FieldObject2625C0;
class LibLookAtTransform;
#else
typedef struct FieldClass153E00 FieldClass153E00;
typedef struct FieldMenuManager FieldMenuManager;
typedef struct FieldObject153E00 FieldObject153E00;
typedef struct FieldObject261810 FieldObject261810;
typedef struct FieldObject261FC0 FieldObject261FC0;
typedef struct FieldObject2625C0 FieldObject2625C0;
typedef struct LibLookAtTransform LibLookAtTransform;
#endif

#ifdef __cplusplus

/**
 * @brief Select the resources for a menu.
 * @param owner Menu owner; receives the menu's base resource key.
 * @param menu Menu to open.
 * @param argument Menu argument.
 * @return The menu's keyed resource, or -1 when it has none.
 */
extern "C" s32 func_00261160(FieldClass153E00* owner, s32 menu, s32 argument);
#endif

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Set the active menu window's state to 0xFF with flags 0x40.
 * @param object Unused.
 * @return Zero when there is no menu runtime, one otherwise.
 */
s32 func_002610E0(void* object);

/**
 * @brief Make the scene's display current again and destroy the owner's display.
 * @param owner Owner of the temporary display.
 */
void func_00261FC0(FieldObject261FC0* owner);

/**
 * @brief Report the fixed type value for this receiver.
 * @param object Receiver to inspect.
 * @return Always 3.
 */
s32 func_00263680(FieldObject153E00* object);

/**
 * @brief Give the renderer back the light list the owner replaced, and release the owner's scene light.
 * @param owner Light owner.
 */
void func_002625C0(FieldObject2625C0* owner);

/**
 * @brief Store two pointers at receiver offsets 0x24 and 0x28.
 * @param object Receiver to update.
 * @param first Pointer stored at 0x24.
 * @param second Pointer stored at 0x28.
 */
void func_00261810(FieldObject261810* object, void* first, void* second);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_00261D20(void* object);

/**
 * @brief Store a byte and flags on an object, then update its 0x88 byte from flag bit 3.
 * @param object Object to update.
 * @param value Value stored as a byte at offset 0x18.
 * @param flags Flags to store at offset 0x1A.
 * @return Always 1.
 */
s32 func_002D1440(FieldMenuManager* object, s32 value, u32 flags);
#ifdef __cplusplus
}
#endif

extern "C" s32 func_00279440(FieldResourcePreloader* loader);
#ifdef __cplusplus

/** Target rectangle of a screen transition in screen pixels: x, y, width, height. */
struct FieldTransitionRect
{
    s32 bounds[4];
};

/** Partial screen transition effect with its target rectangle. */
struct FieldScreenTransition
{
    u8 unk00[0xB0];
    FieldTransitionRect rect;
    s32 depth;
    u8 unkc4[0x2C];
    u8 unkf0;
};

/** Partial Field object with vtable D_153E00 in main data; it adds vtable slot 0x1C. */
class FieldClass153E00 : public FieldListObject
{
public:
    /**
     * @brief Initialize the menu owner.
     * @param mode Menu mode; one sets the byte at 0x2D.
     * @param flags Menu flags.
     */
    FieldClass153E00(s32 mode, u32 flags);

    virtual ~FieldClass153E00();

    /** @brief Delete the attached object at offset 0x4C. */
    virtual void func_slot1c();

    /**
     * @brief Create the display owner unless one exists.
     * @return True when it was created.
     */
    u8 create_display_owner();

    /**
     * @brief Create the request handler, the menu manager, the buffer slots and the menu runtime.
     * @return True when all four were created.
     */
    u8 create_systems();

    /** @brief Release the request handler, the menu manager, the buffer slots and the menu runtime. */
    void release_systems();

    /**
     * @brief Create the resource request handler and add it to the update list.
     * @return True when it was created.
     */
    u8 create_request_handler();

    /**
     * @brief Create the menu manager for the requested menu and add it to the update list.
     * @return True when it was created.
     */
    u8 create_menu_manager();

    /**
     * @brief Create the buffer slots and add them to the update list.
     * @return True when they were created.
     */
    u8 create_buffer_slots();

    /**
     * @brief Create the menu runtime shared through D_001B643C.
     * @return True when it was created.
     */
    u8 create_runtime();

    FieldResourceRequestHandler* request_handler;
    struct FieldMenuManager* menu_manager;
    s32 menu;
    u32 menu_argument;
    u32 unk24;
    u32 unk28;
    u8 unk2c;
    u8 unk2d;
    u8 unk2e;
    u8 unk2f;
    s32 unk30;
    u32 menu_resource_key;
    u16 unk38;
    u8 unk3a[2];
    FieldClass159AA0* unk3c;
    u8 unk40;
    u8 unk41[3];
    FieldClass159A80* unk44;
    float unk48;
    FieldListObject* unk4c;
    u32 unk50;
    u32 unk54;
    u32 unk58;
    u32 unk5c;
    u8 unk60;
    u8 unk61[3];
    u32 unk64;
    u32 unk68;
    u8 unk6c;
    u8 unk6d;
    u8 unk6e;
    u8 unk6f;
    FieldBufferSlots* buffers;
    u8 unk74;
    u8 unk75[3];
    s32 unk78;
    u8 unk7c;
    u8 unk7d[3];
    u32 unk80;
    u8 unk84;
    u8 unk85[3];
    u32 unk88;
    u8 unk8c;
    u8 unk8d[3];
    u16 unk90;
    u16 unk92;
    u32 unk94;
    u8 unk98[2];
    u8 unk9a;
    u8 unk9b;
    u8 unk9c;
    u8 unk9d;
    u8 unk9e;
    u8 unk9f;
    s32 unka0;
    s16 unka4;
    u8 unka6;
    u8 unka7;
    float unka8;
};
#endif

#endif
