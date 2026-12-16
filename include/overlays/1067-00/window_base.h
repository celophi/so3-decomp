#ifndef SO3_OVERLAYS_1067_00_WINDOW_BASE_H
#define SO3_OVERLAYS_1067_00_WINDOW_BASE_H

#include "types.h"
#include "overlays/1067-00/menu_manager.h"

#ifdef __cplusplus
struct FieldBytePtr10;
class FieldClass15AE70;
struct FieldObjectCE8D0;
class LibContainer;
#else
typedef struct FieldBytePtr10 FieldBytePtr10;
typedef struct FieldClass15AE70 FieldClass15AE70;
typedef struct FieldObjectCE8D0 FieldObjectCE8D0;
typedef struct LibContainer LibContainer;
#endif

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Store a byte in the selected object when present.
 * @param object Receiver containing the selected object.
 * @param value Value whose low byte is stored.
 */
void func_002CE510(FieldBytePtr10* object, u32 value);

/**
 * @brief Create and configure the window's nested display container.
 * @param object Field window receiver.
 * @param associated Full resource source word.
 * @param first First container configuration value.
 * @param second Second container configuration value.
 * @param third Third container configuration value.
 * @param x Horizontal coordinate.
 * @param y Vertical coordinate.
 * @param z Third coordinate.
 * @return One when the container is present and the source word is nonzero, otherwise zero.
 */
s32 func_002CE760(FieldClass15AE70* object, u32 associated, s32 first, s32 second, s32 third, float x, float y, float z);

/**
 * @brief Create a nested display and initialize it with the resource source word and coordinates.
 * @param object Receiver that owns the nested display.
 * @param associated Full resource source word.
 * @param x Horizontal coordinate.
 * @param y Vertical coordinate.
 * @param code Value forwarded to the nested display initializer.
 * @return One when the nested display is present and the source word is nonzero, or zero otherwise.
 */
s32 func_002CE8D0(FieldObjectCE8D0* object, u32 associated, float x, float y, s32 code);
#ifdef __cplusplus
}
#endif

#ifdef __cplusplus

/** Partial interface of Field's window base, primary vtable 0x15AE70 (destructor in Field). */
class FieldClass15AE70 : public FieldClass150050
{
public:
    /** Construct the window base and its members (out of line in Field). */
    FieldClass15AE70();

    virtual ~FieldClass15AE70();

    // Placeholder virtuals in their vtable order (byte offset in the name); only
    // their positions are known.
    /** @brief Release the grid displays and container, then queue the window for removal. */
    virtual void func_slot0c();

    /**
     * @brief Create the nested display at the supplied coordinates.
     * @param associated Full resource source word.
     * @param x Horizontal coordinate.
     * @param y Vertical coordinate.
     * @param code Nested display initializer code.
     * @return One when the nested display is present and the source word is nonzero, or zero otherwise.
     */
    virtual s32 func_slot10(u32 associated, float x, float y, s32 code);

    /**
     * @brief Create the nested container with the supplied modes and coordinates.
     * @param associated Full resource source word.
     * @param first First container mode.
     * @param second Second container mode.
     * @param third Third container mode.
     * @param x Horizontal coordinate.
     * @param y Vertical coordinate.
     * @param z Third transform coordinate.
     * @return One when the container is present and the source word is nonzero, or zero otherwise.
     */
    virtual s32 func_slot14(u32 associated, s32 first, s32 second, s32 third, float x, float y, float z);

    /**
     * @brief Set display flags on the selected window lists.
     * @param flag Flag word forwarded to grids; its low byte updates other displays.
     * @param list_mask List groups selected by bits 0 through 6.
     */
    virtual void func_slot18(u32 flag, u32 list_mask);

    /**
     * @brief Store the byte state and halfword flags.
     * @param code Byte state code.
     * @param flags Halfword state flags.
     */
    virtual void set_state(u8 code, u16 flags);

    /**
     * @brief Set the nested display byte flag.
     * @param flag Flag value.
     */
    virtual void func_slot20(u32 flag);

    /**
     * @brief Store the window control byte.
     * @param value Control value.
     */
    virtual void func_slot24(u8 value);

    /**
     * @brief Read the window control byte.
     * @return Control value.
     */
    virtual u8 func_slot28();

    /**
     * @brief Store the byte state code.
     * @param value State code.
     */
    virtual void func_slot2c(u8 value);

    /**
     * @brief Read the byte state code.
     * @return State code.
     */
    virtual u8 func_slot30();

    /**
     * @brief Store the halfword state flags.
     * @param value State flags.
     */
    virtual void func_slot34(u16 value);

    /**
     * @brief Read the halfword state flags.
     * @return State flags.
     */
    virtual u16 func_slot38();

    /**
     * @brief Return the final window in the associated-window chain.
     * @return Last window, including this window when it has no association.
     */
    virtual void* func_slot3c();

    /**
     * @brief Store the associated window pointer.
     * @param associated Pointer to store.
     */
    virtual void func_slot40(void* associated)
    {
        unk98 = associated;
    }

    /**
     * @brief Return the associated window pointer.
     * @return Stored pointer.
     */
    virtual void* func_slot44()
    {
        return unk98;
    }

    /**
     * @brief Store the alternate window pointer.
     * @param associated Pointer to store.
     */
    virtual void func_slot48(void* associated);

    /**
     * @brief Return the alternate associated window.
     * @return Stored pointer.
     */
    virtual void* func_slot4c();

    /**
     * @brief Store the opaque source word.
     * @param value Word to store.
     */
    virtual void func_slot50(u32 value);

    /**
     * @brief Return the stored resource source word.
     * @return Stored word.
     */
    virtual u32 func_slot54();

    /**
     * @brief Return the nested display container.
     * @return Stored container.
     */
    virtual LibContainer* func_slot58();

    virtual void func_slot5c();

    /**
     * @brief Set the window message by signed text key.
     * @param text_key Message key or relative index.
     */
    virtual void func_slot60(s32 text_key);

    virtual void func_slot64();

    virtual void func_slot68();

    virtual void func_slot6c();

    virtual void func_slot70();

    virtual void func_slot74();

    virtual void func_slot78();

    virtual void func_slot7c();

    virtual void func_slot80();

    virtual void func_slot84();

    virtual void func_slot88();

    virtual void func_slot8c();

    virtual void func_slot90();

    virtual void func_slot94();

    virtual void func_slot98();

    virtual void func_slot9c();

    virtual void func_slota0();

    virtual void func_slota4();

    virtual void func_slota8();

    virtual void func_slotac();

    virtual u8 func_slotb0();

    virtual u8 func_slotb4();

    virtual u8 func_slotb8();

    virtual u8 func_slotbc();

    virtual s32 func_slotc0();

    virtual s32 func_slotc4();

    virtual s32 func_slotc8();

    virtual s32 func_slotcc();

    virtual s32 func_slotd0();

    virtual s32 func_slotd4();

    virtual s32 func_slotd8();

    virtual s32 func_slotdc();

    virtual void func_slote0();

    virtual void func_slote4();

    virtual u8 func_slote8();

    virtual void func_slotec(u8 value);

    virtual void func_slotf0();

    u32 unk04;
    u8 unk08;
    u8 unk09;
    u16 unk0a;
    u8 unk0c;
    u8 unk0d;
    u8 unk0e[2];
    LibContainer* unk10;
    FieldClass15AF68 unk14;
    FieldClass15AF78 unk20;
    FieldClass15AF88 unk2c;
    FieldClass15AF98 unk38;
    FieldClass15AFA8 unk44;
    FieldClass15AFB8 unk50;
    FieldClass15AFC8 unk5c;
    FieldClass15AFD8 unk68;
    FieldClass15AFE8 unk74;
    FieldClass15AFF8 unk80;
    FieldClass15B008 unk8c;
    void* unk98;
    void* unk9c;
    float unka0;
    float unka4;
};
#endif

#endif
