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
#define LIB_MEMORY_CARD_SLOT_SAME_CARD 0x4
#define LIB_MEMORY_CARD_TYPE_PS2 2
#define LIB_MEMORY_CARD_READ_SIZE_COUNT 10

#define LIB_CARD_ATTRIBUTE_COPY_PROTECTED 0x8
#define LIB_CARD_FILE_INFO_ATTRIBUTES 0x4

#define LIB_MEMORY_CARD_STATUS_GROUP_MASK 0xF8
#define LIB_MEMORY_CARD_STATUS_DONE 0x10
#define LIB_MEMORY_CARD_STATUS_FINISHING 0x18

/** Operation codes written to a slot's status (or busy byte when it's already running one). */
enum LibMemoryCardOperation
{
    LIB_MEMORY_CARD_OP_FORMAT = 0x20,
    LIB_MEMORY_CARD_OP_READ = 0x30,
    LIB_MEMORY_CARD_OP_WRITE = 0x40,
    LIB_MEMORY_CARD_OP_GET_DIR = 0x60,
    LIB_MEMORY_CARD_OP_SET_FILE_INFO = 0xC0
};

enum LibCardSlotMask
{
    LIB_CARD_SLOT_1 = 0x1,
    LIB_CARD_SLOT_2 = 0x2
};

/**
 * Partial 0x100-byte record the memory card object keeps per slot. Its config holds the card port in bits 4 and up
 * and the card slot in the low bits; its status is an operation code plus a step.
 */
struct LibMemoryCardSlot
{
    u8 unk00[0x40];
    u16 config;
    u16 state_flags;
    u16 file_index;
    u8 status;
    u8 busy;
    s32 card_type;
    s32 free_space;
    s32 formatted;
    s32 result;
    s32 fd;
    struct LibCardFileRequest* request;
    u8 unk60[0x14];
    u8* entries;
    s32 count_or_flags;
    s32 directory_mode;
    char name[0x40];
    u8 unkC0[0x40];
};

/**
 * Partial 0x58-byte memory card object: it polls both slots' cards and runs one operation per slot (read or write a file
 * request, list a directory, set file information, format), one card command per update.
 */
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
         * @brief Start listing the card directory entries that match a name (sceMcGetDir) in a slot; the result is the
         *        number of entries read.
         * @param slot Slot index.
         * @param pattern Directory or file name pattern.
         * @param mode Zero to start a listing, nonzero to continue it.
         * @param max_entries Most entries to read.
         * @param entries Entry table the listing goes to; it is aligned to 64 bytes first.
         * @return 0 once started, -1 when the slot can't start an operation.
         */
        s32 start_list_directory(u32 slot, const char* pattern, s32 mode, s32 max_entries, u8* entries);

        /**
         * @brief Start reading a file request's files from the card in a slot.
         * @param slot Slot index.
         * @param request Files to read; the slot keeps the pointer until it finishes.
         * @return 0 once started, -1 when the slot can't start an operation.
         */
        s32 start_read(u32 slot, LibCardFileRequest* request);

        /**
         * @brief Open a slot that isn't running anything: clear its record and mark it open.
         * @param slot Slot index.
         * @param port Card port; its low bit goes to bit 4 of the slot's config.
         * @param card_slot Card slot on that port; its low two bits go to bits 0-1 of the slot's config.
         */
        void open_slot(s32 slot, u32 port, u32 card_slot);

        /**
         * @brief Set up the card library and the slot records, then add the card to an update list.
         * @param list List to add the card to, or null.
         * @return 1 once set up, 0 when it already was or the card library failed to start.
         */
        s32 init(LibUpdateList* list);

        /** @brief Forget every recorded read size and stop recording. */
        void reset_read_sizes();

        /**
         * @brief Get a recorded read size.
         * @param index Index the size was recorded under; the check lets 10 through, which reads the record index.
         * @return Byte count of that read, or -1 when the index is out of range or nothing was recorded.
         */
        s32 get_read_size(s32 index);

        /**
         * @brief Record the byte count of the next file read under an index.
         * @param index Index from 0 to 10; zero records nothing.
         * @return 1 once set, 0 when the index is out of range.
         */
        s32 record_next_read_size(s32 index);

        /**
         * @brief Advance a slot's card check: start reading the card info, wait for it, or wait for the running command.
         * @param record Slot record to advance.
         */
        void update_card_check(LibMemoryCardSlot* record);

        /**
         * @brief Start changing a file's information (sceMcSetFileInfo) on the card in a slot.
         * @param slot Slot index.
         * @param name File name, copied into the slot.
         * @param flags Which parts of the information to change.
         * @param info New information, a directory entry; not aligned.
         * @return 0 once started, -1 when the slot can't start an operation.
         */
        s32 start_set_file_info(u32 slot, const char* name, s32 flags, u8* info);

        /**
         * @brief Start writing a file request's files to the card in a slot, making the directory when it's missing.
         * @param slot Slot index.
         * @param request Files to write; the slot keeps the pointer until it finishes.
         * @return 0 once started, -1 when the slot can't start an operation.
         */
        s32 start_write(u32 slot, LibCardFileRequest* request);

        /**
         * @brief Start formatting the card in a slot.
         * @param slot Slot index.
         * @return 0 once started, -1 when the slot can't start an operation.
         */
        s32 start_format(u32 slot);

        /**
         * @brief Set the mode writes open their files with.
         * @param mode sceMcOpen mode flags.
         */
        void set_open_mode(u32 mode);

    /**
     * @brief Advance a slot's file read: open, seek, read, close each file of the request.
     * @param record Slot record to advance.
     */
    void update_read(LibMemoryCardSlot* record);

    /**
     * @brief Advance a slot's file write: enter (or make) the request's directory, then open, seek, write, close each
     *        file; a file without data only has its size reserved by seeking.
     * @param record Slot record to advance.
     */
    void update_write(LibMemoryCardSlot* record);

        LibMemoryCardSlot* slots;
        u8* slot_storage;
        u8 initialized : 1;
        u8 unk1c_bits : 7;

        u8 unk1d;
        u16 polled_slot;
        u8 ready;
        u8 unk21[3];
        u32 open_mode;
        u8 write_finished;
        u8 unk29[3];
        // The older Field build's library (1070-00) keeps no read sizes.
#ifndef SO3_FIELD_1070
        s32 read_sizes[LIB_MEMORY_CARD_READ_SIZE_COUNT];
        s32 read_size_index;
#endif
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
