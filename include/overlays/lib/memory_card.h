#ifndef SO3_OVERLAYS_LIB_MEMORY_CARD_H
#define SO3_OVERLAYS_LIB_MEMORY_CARD_H

#include "types.h"
#include "main/thread.h"
#include "overlays/lib/clip_region.h"
#include "sdk/main/libmc_0012BB10.h"

struct LibCardFileRequest;
class LibMemoryCard;

#define LIB_MEMORY_CARD_SLOT_COUNT 2
#define LIB_MEMORY_CARD_SLOT_OPEN 0x2
#define LIB_MEMORY_CARD_STATE_READY 2

#define LIB_MEMORY_CARD_STATUS_GROUP_MASK 0xF8
#define LIB_MEMORY_CARD_STATUS_DONE 0x10

/** Operation codes written to a slot's status (or busy byte when it's already running one). */
enum LibMemoryCardOperation
{
    LIB_MEMORY_CARD_OP_20 = 0x20,
    LIB_MEMORY_CARD_OP_TRANSFER = 0x30,
    LIB_MEMORY_CARD_OP_WRITE = 0x40,
    LIB_MEMORY_CARD_OP_PROBE_FILE = 0x60,
    LIB_MEMORY_CARD_OP_C0 = 0xC0
};

enum LibCardSlotMask
{
    LIB_CARD_SLOT_1 = 0x1,
    LIB_CARD_SLOT_2 = 0x2
};

/** Partial 0x100-byte record the memory card object keeps per slot. */
struct LibMemoryCardSlot
{
    u8 unk00[0x40];
    u16 config;
    u16 state_flags;
    u16 unk44;
    u8 status;
    u8 busy;
    s32 card_state;
    s32 free_space;
    s32 formatted;
    s32 result;
    s32 fd;
    struct LibCardFileRequest* request;
    u8 unk60[0x14];
    u8* buffer;
    s32 unk78;
    s32 unk7C;
    char name[0x40];
    u8 unkC0[0x40];
};

/** Partial 0x58-byte memory card object that runs the two transfer modes. */
class LibMemoryCard : public LibListObject
{
    public:
        /** @brief Initialize the memory card object. */
        LibMemoryCard();

        virtual ~LibMemoryCard();

        /** @brief Wait for the card command in progress, then detach and queue the object once the library is set up. */
        virtual void destroy();

        /** @brief Run the transfer state machine. */
        virtual void update();

        /**
         * @brief Virtual slot 0x1C, first after LibListObject's.
         * @return Always four.
         */
        virtual s32 func_slot1C();

        /**
         * @brief Read the result of a slot's last operation.
         * @param slot Slot index.
         * @param result Receives the result when one is ready; cleared first. May be null.
         * @return 1 with a result, 0 while the slot is busy or its status has no result, -1 when the card library isn't
         *         set up or the slot doesn't exist.
         */
        s32 get_result(s32 slot, s32* result);

        /**
         * @brief Start looking for a file on the card in a slot.
         * @param slot Slot index.
         * @param name File to look for.
         * @param unk7C Stored in the slot at 0x7C.
         * @param unk78 Stored in the slot at 0x78.
         * @param buffer Buffer the probe reads into; it is aligned to 64 bytes first.
         * @return 0 once started, -1 when the slot can't start an operation.
         */
        s32 probe_file(u32 slot, const char* name, s32 unk7C, s32 unk78, u8* buffer);

        /**
         * @brief Start a file transfer on the card in a slot.
         * @param slot Slot index.
         * @param request Files to transfer; the slot keeps the pointer until it finishes.
         * @return 0 once started, -1 when the slot can't start an operation.
         */
        s32 start_transfer(u32 slot, LibCardFileRequest* request);

        /**
         * @brief Open a slot that isn't running anything: clear its record and mark it open.
         * @param slot Slot index.
         * @param enabled Low bit goes to bit 4 of the slot's config.
         * @param flags Low two bits go to bits 0-1 of the slot's config.
         */
        void open_slot(s32 slot, u32 enabled, u32 flags);

        /**
         * @brief Set up the card library and the slot records, then add the card to an update list.
         * @param list List to add the card to, or null.
         * @return 1 once set up, 0 when it already was or the card library failed to start.
         */
        s32 init(LibUpdateList* list);

        /** @brief Set unk54 and every unk2c entry to -1. */
        void func_00431730();

        /**
         * @brief Read an unk2c entry.
         * @param index Entry index; the check lets 10 through, which reads unk54.
         * @return The entry, or -1 when the index is out of range.
         */
        s32 func_00431770(s32 index);

        /**
         * @brief Store a value from 0 to 10 in unk54.
         * @param value Value to store.
         * @return 1 once stored, 0 when the value is out of range.
         */
        s32 func_004317B0(s32 value);

        /**
         * @brief Advance a slot's card check: start reading the card info, wait for it, or wait for the running command.
         * @param record Slot record to advance.
         */
        void func_00432090(LibMemoryCardSlot* record);

        /**
         * @brief Start operation 0xC0 on the card in a slot for a named file.
         * @param slot Slot index.
         * @param name File name, copied into the slot.
         * @param unk78 Stored in the slot at 0x78.
         * @param buffer Stored as the slot's buffer, without aligning it.
         * @return 0 once started, -1 when the slot can't start an operation.
         */
        s32 func_004323E0(u32 slot, const char* name, s32 unk78, u8* buffer);

        /**
         * @brief Start writing a file request's files to the card in a slot, making the directory when it's missing.
         * @param slot Slot index.
         * @param request Files to write; the slot keeps the pointer until it finishes.
         * @return 0 once started, -1 when the slot can't start an operation.
         */
        s32 start_write(u32 slot, LibCardFileRequest* request);

        /**
         * @brief Start operation 0x20 on the card in a slot.
         * @param slot Slot index.
         * @return 0 once started, -1 when the slot can't start an operation.
         */
        s32 func_004325A0(u32 slot);

        /**
         * @brief Set the mode writes open their files with.
         * @param mode sceMcOpen mode flags.
         */
        void set_open_mode(u32 mode);

    /**
     * @brief Advance a slot's file read.
     * @param record Slot record to advance.
     */
    void func_004317F0(LibMemoryCardSlot* record);

    /**
     * @brief Advance a slot's file write: enter (or make) the request's directory, then open, seek, write, close each
     *        file; a file without data only has its size reserved by seeking.
     * @param record Slot record to advance.
     */
    void func_00431AB0(LibMemoryCardSlot* record);

        LibMemoryCardSlot* slots;
        u8* slot_storage;
        u8 initialized : 1;
        u8 unk1c_bits : 7;

        u8 unk1d;
        u16 unk1e;
        u8 ready;
        u8 unk21[3];
        u32 open_mode;
        u8 unk28;
        u8 unk29[3];
        s32 unk2c[10];
        s32 unk54;
};

/** One entry of a memory card directory listing (Sony's sceMcTblGetDir). */
struct LibCardDirectoryEntry
{
    u8 created[8];
    u8 modified[8];
    u32 size;
    u16 attributes;
    u16 unk16;
    u32 unk18;
    u32 application_number;
    char name[32];
};

/** Contents of a save's icon.sys file (Sony's sceMcIconSys). */
struct LibIconSys
{
    char magic[4];
    u16 unk04;
    u16 title_line_offset;
    u32 unk08;
    u32 background_alpha;
    s32 background_colors[4][4];
    float light_directions[3][4];
    float light_colors[3][4];
    float ambient_color[4];
    char title[0x44];
    char list_icon[0x40];
    char copy_icon[0x40];
    char delete_icon[0x40];
    u8 unk1c4[0x200];
};

/** One file of a memory card request: Lib opens `<directory>/<name>` and transfers size bytes at data. */

struct LibCardFileBuffer
{
    char* name;
    void* data;
    u32 size;
    s32 offset;
};

/** Memory card request for files in one directory; Lib keeps a pointer to it in the slot until it finishes. */
struct LibCardFileRequest
{
    char* directory;
    s32 file_count;
    u32 unk08;
    LibCardFileBuffer* files;
};

#endif
