#ifndef SO3_OVERLAYS_1067_00_FIELD_MESSAGE_WINDOWS_H
#define SO3_OVERLAYS_1067_00_FIELD_MESSAGE_WINDOWS_H

#include "types.h"
#include "overlays/lib/message_window.h"
#include "overlays/1067-00/text_001DD3C0.h"

#ifdef __cplusplus
/** Message window that tells a receiver when it closes, with vtables D_1537F0, D_15380C and D_153880 in main data. */
class FieldClass1537F0 : public LibMessageWindow
{
public:
    virtual ~FieldClass1537F0();

    /**
     * @brief Build the transform's packet.
     * @param matrix Packet matrix.
     * @param context Packet context.
     */
    virtual void build_packet(const void* matrix, void* context);

    /** @brief Cut the text short the first time the field asks for it, then run the window's states. */
    virtual void func_00412C40();

    /** @brief Destroy the window, then tell the receiver it closed. */
    virtual void func_004619B0();

    /** @brief Start with no receiver. */
    FieldClass1537F0()
    {
        receiver = 0;
        cut = false;
    }

    FieldClass1DD400* receiver;
    u8 cut : 1;
};

/**
 * Message window that rises into place, plays an opening sound and tells a receiver when it closes, with vtables
 * D_1538D0, D_1538EC and D_153960 in main data.
 */
class FieldClass1538D0 : public LibMessageWindow
{
public:
    virtual ~FieldClass1538D0();

    /**
     * @brief Build the transform's packet.
     * @param matrix Packet matrix.
     * @param context Packet context.
     */
    virtual void build_packet(const void* matrix, void* context);

    /** @brief Rise into place, cut the text short the first time the field asks for it, then run the window's states. */
    virtual void func_00412C40();

    /** @brief Destroy the window, tell the receiver how it closed and stop its sounds. */
    virtual void func_004619B0();

    /**
     * @brief Set the window up below its resting place, play its opening sound and load its text.
     * @param receiver Receiver told when the window closes.
     * @param source Resource source word.
     * @param key Text resource key.
     * @param play_sound Nonzero to play an opening sound.
     * @param sound_type Opening sound: 0 and 1 are plain chimes, 2 and 0x7F are kept until the window closes.
     * @param hold Nonzero to take the field's message hold flag while the window is open.
     */
    void init(FieldClass1DD400* receiver, u32 source, s32 key, u32 play_sound, s8 sound_type, u32 hold);

    /** @brief Start with no receiver and no sound. */
    FieldClass1538D0()
    {
        receiver = 0;
        cut_requested = false;
        cut = false;
        unk1085_3 = false;
        unk1084 = -1;
        sound = -1;
    }

    FieldClass1DD400* receiver;
    float y;
    float rise;
    s32 sound;
    u8 unk1080[4];
    s8 unk1084;
    u8 unk1085_0 : 1;
    u8 cut_requested : 1;
    u8 cut : 1;
    u8 unk1085_3 : 1;
};
#endif

#endif
