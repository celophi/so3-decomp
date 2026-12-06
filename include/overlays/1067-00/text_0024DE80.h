#ifndef SO3_OVERLAYS_1067_00_TEXT_0024DE80_H
#define SO3_OVERLAYS_1067_00_TEXT_0024DE80_H

#include "types.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct FieldOwner24DE80 FieldOwner24DE80;

/**
 * @brief Update the actor's motion flags and timing from the enable flag and scalar.
 * @param owner Actor receiver.
 * @param enabled Enable flag.
 * @param value Scalar stored at offset 0x31C.
 */
void func_0024DE80(FieldOwner24DE80* owner, u8 enabled, float value);

typedef struct FieldOwner24E860 FieldOwner24E860;

/**
 * @brief Test the first flag of the target's state object.
 * @param owner Target receiver.
 * @return One when the state object exists and its first flag is set.
 */
s32 func_0024E830(FieldOwner24E860* owner);

/**
 * @brief Delete the target's owned child, then store a word at offset 0x1210.
 * @param owner Target receiver.
 * @param value Word to store.
 */
void func_0024E860(FieldOwner24E860* owner, u32 value);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_0024E610(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_0024E620(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_0024E630(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_0024E640(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_0024E650(void* object);

#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
#include "overlays/1067-00/text_001DD3C0.h"
#include "overlays/1067-00/field_packet.h"
#include "overlays/lib/model_base.h"

/** Image file the overlay draws from: the texture key sits 0x24 bytes in. */
typedef struct FieldValues24
{
    u8 pad[0x24];
    u32 first;
    u32 second;
} FieldValues24;

/** Packet batch drawn from one image file, with its completion callback at 0x90 (0x13E0 bytes). */
class FieldClass153730 : public LibClass172000, public FieldClass1DD400
{
public:
    FieldClass153730();

    /** @brief Free the buffer and the packet buffer. */
    virtual ~FieldClass153730();

    /**
     * @brief Report this object's default list kind.
     * @return Always 3.
     */
    virtual s32 get_default_list_kind();

    virtual void destroy();

    virtual void update();

    virtual void render();

    /** @brief Draw in bucket 9. */
    virtual void set_default_draw_bucket();

    virtual void build_packet(const void* matrix, void* context);

    /**
     * @brief Release the image's texture and finish the packet.
     * @param argument Unused.
     */
    virtual void func_001DDB30(void* argument);

    /**
     * @brief Set the packet size and allocate the packet buffer.
     * @param quadwords Packet size in quadwords.
     */
    void func_00253580(s32 quadwords);

    void func_00253600(void* buffer, u32 unused);

    u8 unk94[0x84];
    u8* unk118;
    FieldValues24* values;
    FieldClass1525F0* packet;
    u8 unk124[0x14];
    s32 unk138;
    u8 unk13c[0x12A4];
};
#endif

#endif
