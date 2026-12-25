#ifndef SO3_OVERLAYS_LIB_GRID_EMITTER_H
#define SO3_OVERLAYS_LIB_GRID_EMITTER_H

#include "types.h"
#include "overlays/lib/scene.h"
#include "overlays/lib/emission.h"

class LibGridBitset;
class LibParticleEmitter;
class LibImageModel;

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
void lib_image_model_release(LibImageModel* object);

/** Partial grid base with vtable D_173A40 in main data. */
class LibClass173A40 : public LibClass173A28
{
    public:
        /** @brief Clear unk08. */
        LibClass173A40()
        {
            user_count = 0;
        }

        virtual ~LibClass173A40()
        {
        }

        virtual void func_slot0C() = 0;

        /** @brief Do nothing (shared by every grid). */
        virtual void func_slot10();

        /** @brief Do nothing (shared by every grid). */
        virtual void func_slot14();

        virtual void fill_batch() = 0;

        virtual void func_slot1C() = 0;

        virtual void func_slot20() = 0;

        virtual void func_slot24() = 0;

        virtual void after_rebuild() = 0;

        virtual s32 rebuilds_every_frame() = 0;

        virtual LibGridBitset* get_live_cells() = 0;

        virtual s32 get_cell_count() = 0;

        virtual s32 get_columns() = 0;

        /**
         * @brief Report the cell features the emitters may fill in: every one.
         * @return The mask -1.
         */
        virtual u32 feature_mask();

        virtual void func_slot40() = 0;

        virtual void func_slot44() = 0;

        virtual float get_particle_size() = 0;

        virtual void set_particle_size(float value) = 0;

        virtual void bind_grid_frame_resource(void* header, void* records) = 0;

        virtual void clear_grid_frame_resource(s32 skip_playback) = 0;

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

        u8 track_bounds;
        u32 user_count;
        s32 cell_count;
        s32 columns;
};

#endif
