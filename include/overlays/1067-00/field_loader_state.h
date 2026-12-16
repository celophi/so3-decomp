#ifndef SO3_OVERLAYS_1067_00_FIELD_LOADER_STATE_H
#define SO3_OVERLAYS_1067_00_FIELD_LOADER_STATE_H

#include "types.h"
#include "overlays/lib/battle_setup.h"
#include "sdk/main/libc_guess_0013A4C0.h"

#ifdef __cplusplus
/** Eight-byte retained resource-loader command. */
struct FieldLoaderCommand
{
    u32 buffer_address;
    u8 kind;
    u8 option;
    u8 unk06[2];
};

/** Retained field loader commands and their resource buffer. */
struct FieldLoaderState
{
    static void* operator new(u32 size);

    /**
     * @brief Release storage through the Lib heap.
     * @param object Storage to release.
     */
    static void operator delete(void* object);

    /** @brief Clear retained loader commands and reset their data buffer. */
    FieldLoaderState()
    {
        memset_guess(commands, 0, sizeof(commands));
        memset_guess(unk7e0, 0, sizeof(unk7e0));
        unk17e0 = 0;
        command_count = 0;
        unk17e4 = 0;
        buffer.func_003F5AC0();
        unk798 = 0;
        state = 0;
        unk17e4 = 0;
    }

    u32 unk00;
    LibClass3F5B80 buffer;
    u32 unk798;
    FieldLoaderCommand commands[8];
    u8 unk7dc[4];
    u8 unk7e0[0x1000];
    u16 unk17e0;
    u8 command_count;
    u8 state;
    u8 unk17e4;
    u8 unk17e5[0xB];
};
#endif

#endif
