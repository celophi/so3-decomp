#ifndef SO3_OVERLAYS_LIB_GRID_EMITTER_H
#define SO3_OVERLAYS_LIB_GRID_EMITTER_H

#include "types.h"
#include "overlays/lib/scene.h"
#include "overlays/lib/emission.h"

#ifdef __cplusplus
class LibClass173990;
class LibObject1751A0;
#else
typedef struct LibClass173990 LibClass173990;
typedef struct LibObject1751A0 LibObject1751A0;
#endif

#ifndef __cplusplus
typedef struct LibClass173990 LibClass173990;
/** Opaque owner of the runtime resource-entry table. */
typedef struct LibEntryManager LibEntryManager;
#endif

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Store unk428.
 * @param emitter Emitter to update.
 * @param value Word to store.
 */
void func_00435190(LibClass173990* emitter, u32 value);

/**
 * @brief Store unk49c bit 2 and the bytes unk492 and unk493.
 * @param emitter Emitter to update.
 * @param flag Low bit goes to unk49c bit 2.
 * @param first Stored in unk492.
 * @param second Stored in unk493.
 */
void func_004351A0(LibClass173990* emitter, u32 flag, u8 first, u8 second);

/**
 * @brief Store unk49c bit 1 and two angles, and cache the squared cosines of their halves.
 * @param emitter Emitter to update.
 * @param flag Low bit goes to unk49c bit 1.
 * @param first Angle stored in unk410.
 * @param second Angle stored in unk414.
 */
void func_004351D0(LibClass173990* emitter, u32 flag, float first, float second);

/**
 * @brief Store unk49b bit 7, unk49c bit 0, unk491 and unk40c.
 * @param emitter Emitter to update.
 * @param first_flag Low bit goes to unk49b bit 7.
 * @param second_flag Low bit goes to unk49c bit 0.
 * @param value Stored in unk491.
 * @param factor Stored in unk40c.
 */
void func_00435270(LibClass173990* emitter, bool first_flag, bool second_flag, u8 value, float factor);

/**
 * @brief Store unk49b bit 6 and the floats unk404 and unk408.
 * @param emitter Emitter to update.
 * @param flag Low bit goes to unk49b bit 6.
 * @param first Stored in unk404.
 * @param second Stored in unk408.
 */
void func_004352B0(LibClass173990* emitter, u32 flag, float first, float second);

/** Clear the byte at receiver offset 0x480. */
void func_0043AFC0(void* object);

/** Set a receiver flag and store two float values. */
void func_0043A930(void* object, float first, float second);

/** Set a receiver flag and store one float value. */
void func_0043A950(void* object, float value);

/** Set a receiver flag and store two float values. */
void func_0043A960(void* object, float first, float second);

/** Set a receiver flag and store one float value. */
void func_0043A980(void* object, float value);

/** Set a receiver flag and store two float values. */
void func_0043A990(void* object, float first, float second);

/** Set a receiver flag and store two float values. */
void func_0043AA60(void* object, float first, float second);

/** Set a receiver flag and store one float value. */
void func_0043AA80(void* object, float value);

/** Set a receiver flag and store two float values. */
void func_0043AA90(void* object, float first, float second);

/** Set a receiver flag and store one float value. */
void func_0043AAB0(void* object, float value);

/** Set a receiver flag and store two float values. */
void func_0043AB10(void* object, float first, float second);

/** Set a receiver flag and store two float values. */
void func_0043AB70(void* object, float first, float second);

/** Set a receiver flag and store two float values. */
void func_0043ABD0(void* object, float first, float second);

/** Set a receiver flag and store five float values. */
void func_0043AD00(void* object, float first, float second, float third, float fourth, float fifth);

/** Set a receiver flag and store two float values. */
void func_0043AD40(void* object, float first, float second);

/** Set a receiver flag and store two float values. */
void func_0043AD80(void* object, float first, float second);

/** Store a 128-bit value, a word, a flag and two float values. */
void func_0043AE20(void* object, const unsigned __int128* value, s32 word, s32 flag, float first, float second);

/** Store a 128-bit vector and an amount. */
void func_0043AE80(void* object, const unsigned __int128* vector, float amount);

/** Store a 128-bit vector and an amount. */
void func_0043AEA0(void* object, const unsigned __int128* vector, float amount);

/** Store a 128-bit vector and an amount. */
void func_0043AEC0(void* object, const unsigned __int128* vector, float amount);

/** Store a 128-bit vector and an amount. */
void func_0043AEE0(void* object, const unsigned __int128* vector, float amount);

/** Store a 128-bit vector and an amount. */
void func_0043AF00(void* object, const unsigned __int128* vector, float amount);

/** Store a 128-bit vector and an amount. */
void func_0043AF20(void* object, const unsigned __int128* vector, float amount);

/** Store a 128-bit vector and an amount. */
void func_0043AF60(void* object, const unsigned __int128* vector, float amount);

/** Store a 128-bit vector and an amount. */
void func_0043AF80(void* object, const unsigned __int128* vector, float amount);

/** Store a 128-bit vector and an amount. */
void func_0043AFA0(void* object, const unsigned __int128* vector, float amount);

/** Set the ready flag and copy a 128-bit value into the receiver. */
void func_0043ABE0(void* object, const unsigned __int128* value);

/** Set the ready flag and copy a 128-bit value into the receiver. */
void func_0043ACB0(void* object, const unsigned __int128* value);

/** Set the ready flag and copy a 128-bit value into the receiver. */
void func_0043AD20(void* object, const unsigned __int128* value);

/** Set the ready flag and copy a 128-bit value into the receiver. */
void func_0043ADA0(void* object, const unsigned __int128* value);

/** Set the receiver flag and store four float values. */
void func_0043AAF0(void* object, float x, float y, float z, float w);

/** Set the receiver flag and store four float values. */
void func_0043AB50(void* object, float x, float y, float z, float w);

/** Set the receiver flag and store four float values. */
void func_0043ABB0(void* object, float x, float y, float z, float w);

/** Set a receiver flag and store three float values. */
void func_0043AD60(void* object, float x, float y, float z);

/** Set a receiver flag and store three float values. */
void func_0043AF40(void* object, float x, float y, float z);

/** Clear the receiver flag and copy one 128-bit value to offset 0x3A0. */
void func_0043AA00(void* object, const unsigned __int128* value);

/** Clear the receiver flag and copy one 128-bit value to offset 0x380. */
void func_0043AA50(void* object, const unsigned __int128* value);

/** Clear the receiver flag and copy one 128-bit value to offset 0x360. */
void func_0043AAE0(void* object, const unsigned __int128* value);

/** Clear the receiver flag and copy one 128-bit value to offset 0x320. */
void func_0043AB40(void* object, const unsigned __int128* value);

/** Clear the receiver flag and copy one 128-bit value to offset 0x2E0. */
void func_0043ABA0(void* object, const unsigned __int128* value);

/** Clear the receiver flag and copy one 128-bit value to offset 0x2B0. */
void func_0043AC00(void* object, const unsigned __int128* value);

/** Clear the receiver flag and copy one 128-bit value to offset 0x290. */
void func_0043AC50(void* object, const unsigned __int128* value);

/** Clear the receiver flag and copy one 128-bit value to offset 0x270. */
void func_0043ACA0(void* object, const unsigned __int128* value);

/** Clear the receiver flag and copy one 128-bit value to offset 0x250. */
void func_0043ACF0(void* object, const unsigned __int128* value);

/** Clear the receiver flag and copy one 128-bit value to offset 0x230. */
void func_0043ADE0(void* object, const unsigned __int128* value);

/** Set the receiver flag and copy two 128-bit values to offsets 0x3A0 and 0x3B0. */
void func_0043A9C0(void* object, const unsigned __int128* first, const unsigned __int128* second);

/**
 * @brief Set byte 0x490 and store a float at receiver offset 0x43C.
 * @param object Receiver to update.
 * @param value Float value to store.
 */
void func_0043A9B0(void* object, float value);

/** Set the receiver flag and copy two 128-bit values to offsets 0x3A0 and 0x3B0. */
void func_0043A9E0(void* object, const unsigned __int128* first, const unsigned __int128* second);

/** Set the receiver flag and copy two 128-bit values to offsets 0x380 and 0x390. */
void func_0043AA10(void* object, const unsigned __int128* first, const unsigned __int128* second);

/** Set the receiver flag and copy two 128-bit values to offsets 0x380 and 0x390. */
void func_0043AA30(void* object, const unsigned __int128* first, const unsigned __int128* second);

/** Set the receiver flag and copy two 128-bit values to offsets 0x360 and 0x370. */
void func_0043AAC0(void* object, const unsigned __int128* first, const unsigned __int128* second);

/** Set the receiver flag and copy two 128-bit values to offsets 0x320 and 0x330. */
void func_0043AB20(void* object, const unsigned __int128* first, const unsigned __int128* second);

/** Set the receiver flag and copy two 128-bit values to offsets 0x2E0 and 0x2F0. */
void func_0043AB80(void* object, const unsigned __int128* first, const unsigned __int128* second);

/** Set the receiver flag and copy two 128-bit values to offsets 0x290 and 0x2A0. */
void func_0043AC10(void* object, const unsigned __int128* first, const unsigned __int128* second);

/** Set the receiver flag and copy two 128-bit values to offsets 0x290 and 0x2A0. */
void func_0043AC30(void* object, const unsigned __int128* first, const unsigned __int128* second);

/** Set the receiver flag and copy two 128-bit values to offsets 0x270 and 0x280. */
void func_0043AC60(void* object, const unsigned __int128* first, const unsigned __int128* second);

/** Set the receiver flag and copy two 128-bit values to offsets 0x270 and 0x280. */
void func_0043AC80(void* object, const unsigned __int128* first, const unsigned __int128* second);

/** Set the receiver flag and copy two 128-bit values to offsets 0x250 and 0x260. */
void func_0043ACD0(void* object, const unsigned __int128* first, const unsigned __int128* second);

/** Set the receiver flag and copy two 128-bit values to offsets 0x230 and 0x240. */
void func_0043ADC0(void* object, const unsigned __int128* first, const unsigned __int128* second);

/**
 * @brief Release the grid reference held by the linked Lib object.
 * @param object Linked object holding the grid.
 */
void func_0046B3F0(LibObject1751A0* object);

/**
 * @brief Detach a handle from its kind-10 entry and pass it to each enabled slot object.
 * @param manager Runtime entry table and slot objects.
 * @param handle Handle of the entry to detach.
 */
void func_0046C090(LibEntryManager* manager, void* handle);
#ifdef __cplusplus
}
#endif

#ifdef __cplusplus

/** Partial grid base with vtable D_173A40 in main data. */
class LibClass173A40 : public LibClass173A28
{
    public:
        /** @brief Clear unk08. */
        LibClass173A40()
        {
            unk08 = 0;
        }

        virtual ~LibClass173A40()
        {
        }

        virtual void func_slot0C() = 0;

        /** @brief Do nothing (shared by every grid). */
        virtual void func_slot10();

        /** @brief Do nothing (shared by every grid). */
        virtual void func_slot14();

        virtual void func_slot18() = 0;

        virtual void func_slot1C() = 0;

        virtual void func_slot20() = 0;

        virtual void func_slot24() = 0;

        virtual void func_slot28() = 0;

        virtual void func_slot2C() = 0;

        virtual void func_slot30() = 0;

        virtual void func_slot34() = 0;

        virtual void func_slot38() = 0;

        /**
         * @brief Report no selected cell.
         * @return -1.
         */
        virtual s32 func_slot3C();

        virtual void func_slot40() = 0;

        virtual void func_slot44() = 0;

        virtual void func_slot48() = 0;

        virtual void func_slot4C(float value) = 0;

        virtual void func_slot50() = 0;

        virtual void func_slot54() = 0;

        /**
         * @brief Reallocate the grid's storage for a new size.
         * @param rows Cell count.
         * @param columns Secondary elements per cell plus one.
         */
        virtual void resize(s32 rows, s32 columns) = 0;

        virtual void func_slot5C(u8 mode) = 0;

        virtual void func_slot60() = 0;

        virtual void func_slot64(float value) = 0;

        virtual void func_slot68(u8 value) = 0;

        virtual void func_slot6C() = 0;

        virtual void func_slot70(float value) = 0;

        virtual void func_slot74() = 0;

        virtual void func_slot78(float value) = 0;

        virtual void func_slot7C(u32 value) = 0;

        virtual void func_slot80() = 0;

        virtual void func_slot84(u8 value) = 0;

        virtual void func_slot88(u8 flags) = 0;

        virtual void func_slot8C(u32 value) = 0;

        virtual void func_slot90() = 0;

        virtual void func_slot94(u8 value) = 0;

        virtual void func_slot98(float value) = 0;

        virtual void func_slot9C(float value) = 0;

        virtual void func_slotA0(u8 flags) = 0;

        virtual void func_slotA4() = 0;

        virtual void func_slotA8() = 0;

        virtual void func_slotAC() = 0;

        virtual void func_slotB0() = 0;

        /**
         * @brief Copy another grid's settings, resizing this grid to match.
         * @param source Grid to copy.
         */
        virtual void copy_settings(const LibClass173A40* source) = 0;

        virtual void func_slotB8() = 0;

        virtual void func_slotBC() = 0;

        virtual void func_slotC0() = 0;

        u8 unk04;
        u32 unk08;
        s32 unk0c;
        s32 unk10;
};
#endif

#endif
