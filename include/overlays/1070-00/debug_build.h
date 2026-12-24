#ifndef SO3_OVERLAYS_1070_00_DEBUG_BUILD_H
#define SO3_OVERLAYS_1070_00_DEBUG_BUILD_H

#include "types.h"
#include "overlays/1067-00/field_list.h"
#include "overlays/1067-00/object_lists.h"
#include "overlays/1067-00/transform_list.h"

class FieldDebugResourceTask;
class FieldDebugSetting;
class LibScreenText;

/**
 * @brief Allocate an object, recording where the allocation was made.
 * @param size Size in bytes.
 * @param line Source line of the allocation.
 * @param file Source file name.
 * @return The block, or null when the heap is full.
 */
void* operator new(u32 size, s32 line, const char* file);

/**
 * @brief Allocate an array, recording where the allocation was made.
 * @param size Size in bytes.
 * @param line Source line of the allocation.
 * @param file Source file name.
 * @return The block, or null when the heap is full.
 */
void* operator new[](u32 size, s32 line, const char* file);

/**
 * @brief Report an error with the source position it was found at.
 * @param line Source line of the report.
 * @param file Source file name.
 * @param code Error code.
 * @param value0 First extra value.
 * @param value1 Second extra value.
 * @param value2 Third extra value.
 * @param value3 Fourth extra value.
 */
void func_115C20(s32 line, const char* file, s32 code, s32 value0, s32 value1, s32 value2, s32 value3);

/**
 * @brief Unclear; the field loop calls it every frame with the display, and a few of the error reports with null.
 * @param display Display, or null.
 */
void func_001158F0(class LibDisplay* display);

enum
{
    FIELD_DEBUG_WATCH_COUNT = 8,
    FIELD_DEBUG_WATCH_NAME_SIZE = 16
};

/** One value the older Field build shows on its debug screen. */
struct FieldDebugWatch
{
    char name[FIELD_DEBUG_WATCH_NAME_SIZE];
    u32 value;
    s32 id;
};

/** Bits of FieldDebugState::options, in the order the information config screen lists them. */
enum
{
    FIELD_DEBUG_CAMERA = 1 << 0,
    FIELD_DEBUG_MEMORY = 1 << 1,
    FIELD_DEBUG_SPEED = 1 << 2,
    FIELD_DEBUG_ETC = 1 << 3,
    FIELD_DEBUG_NO_HERO = 1 << 12,
    FIELD_DEBUG_LANDSCAPE_NAME = 1 << 15,
    FIELD_DEBUG_SHADOW_VOLUME = 1 << 16,
    FIELD_DEBUG_STENCIL = 1 << 17,
    FIELD_DEBUG_CHECK_TOTAL = 1 << 18,
    FIELD_DEBUG_READ_CHECK = 1 << 19,
    FIELD_DEBUG_WARNING = 1 << 20,
    FIELD_DEBUG_WIDE_TV = 1 << 21,
    FIELD_DEBUG_READ_ERROR = 1 << 24,
    FIELD_DEBUG_SOUND_LIST = 1 << 25,
    FIELD_DEBUG_STORAGE = 1 << 26,
    FIELD_DEBUG_OPTION_COUNT = 28
};

/** Values of FieldDebugState::options_locked: the screen that is up. */
enum
{
    FIELD_DEBUG_SCREEN_NONE,
    FIELD_DEBUG_SCREEN_SETTING,
    FIELD_DEBUG_SCREEN_CONFIG,
    FIELD_DEBUG_SCREEN_RESOURCE,
    FIELD_DEBUG_SCREEN_RESET,
    FIELD_DEBUG_SCREEN_COUNT
};

/** Debug state of the older Field build, at ResidentContext::debug_state: draws the debug text and handles the debug keys. */
class FieldDebugState : public LibTransformOwner, public LibDmaCallbacks
{
public:
    FieldDebugState();

    virtual ~FieldDebugState();

    /**
     * @brief Report this object's default list kind.
     * @return The class's default list kind.
     */
    virtual s32 get_default_list_kind();

    /** @brief Handle the debug keys: pause, single step, fast forward and the debug screens. */
    virtual void update();

    /** @brief Submit the text and box packets. */
    virtual void render();

    /** @brief Detach the state and release the display and the settings screen. */
    virtual void destroy();

    /** @brief Draw last. */
    virtual void set_default_draw_bucket();

    /**
     * @brief Write the debug text for the options that are on.
     * @param matrix Unused.
     * @param context Unused.
     */
    virtual void build_packet(const void* matrix, void* context);

    virtual void on_packet_complete(u32 value);

    FieldTransformList* display;
    s32 unk98;
    s32 unk9c;
    s32 options_locked;
    LibScreenText* text;
    LibPacketBuffer* packet;
    u32 options;
    u8 unkb0[4];
    FieldUpdateList missing_records;
    float start_delay;
    s32 unk130;
    float peak_delay;
    u8 unk138[0x28];
    FieldDebugSetting* setting;
    FieldDebugResourceTask* resource_task;
    u8 unk168[0x40];
    s32 drawer_time;
    s32 renderer_time;
    s32 update_time;
    s32 total_time;
    s32 drawer_time_peak;
    s32 renderer_time_peak;
    s32 update_time_peak;
    s32 total_time_peak;
    s32 capture_frame;
    s32 main_memory_free;
    s32 particle_memory_free;
    s32 slow_frame_hold;
    FieldDebugWatch watches[FIELD_DEBUG_WATCH_COUNT];
    s16 setting_flag;
    s8 config_row;
    s8 memory_page;
    u8 paused : 1;
    u8 stepping : 1;
    u8 paused_before_capture : 1;
    u8 fast_forward : 1;
    u8 movie_recording : 1;
    u8 shadow_mode_changed : 1;
    u8 unk29c_6_7 : 2;

    /**
     * @brief Test whether the field is fast forwarding through a script.
     * @return True when fast forwarding is on and the script allows it.
     */
    u8 is_fast_forwarding() const;

    /**
     * @brief Store the timer counts of the frame that just ended and show them when their display is on.
     * @param drawer_time Time the frame drawer took.
     * @param renderer_time Time the renderer took.
     * @param update_time Time the updates took.
     * @param total_time Time of the whole frame without the wait.
     */
    void set_frame_times(s32 drawer_time, s32 renderer_time, s32 update_time, s32 total_time);

    /**
     * @brief Free the watch slot with an id.
     * @param id Slot id from add_watch.
     */
    void remove_watch(s32 id);

    /**
     * @brief Show a value on the debug screen, using the first free watch slot.
     * @param name Label, cut to 16 characters.
     * @param value Value to copy into the slot.
     * @param size Size of the value in bytes.
     * @return The slot's id, or -1 when every slot is taken.
     */
    s32 add_watch(const char* name, const void* value, s8 size);

    /**
     * @brief Get the debug option bits.
     * @return The options, or zero while they are locked.
     */
    u32 get_options() const
    {
        return options_locked ? 0 : options;
    }

    /** @brief Destroy the settings screen if it is open. */
    inline void close_setting();

    /**
     * @brief Print a vector's x, y and z.
     * @param name Label.
     * @param vector Vector to print.
     * @param exact Nonzero prints the floats, zero prints them as integers.
     */
    void print_vector(const char* name, const float* vector, s32 exact);

    /**
     * @brief Print a value in decimal.
     * @param name Label.
     * @param value Value to print.
     */
    void print_value(const char* name, s32 value);

    /**
     * @brief Print two values in decimal.
     * @param name Label.
     * @param first First value to print.
     * @param second Second value to print.
     */
    void print_pair(const char* name, s32 first, s32 second);

    /**
     * @brief Print an address in hexadecimal.
     * @param name Label.
     * @param address Address to print.
     */
    void print_address(const char* name, u32 address);

    /**
     * @brief Print a resource's four-character kind and its address.
     * @param name Label.
     * @param kind Kind to print.
     * @param address Address to print in hexadecimal.
     */
    void print_resource(const char* name, u32 kind, u32 address);
};

/**
 * Partial 0x258-byte Lib object that plays a movie for the movie manager and counts its frames; its data comes before the
 * vptr.
 */
class LibMovieCapture
{
public:
    /** @brief Start without a movie. */
    LibMovieCapture();

    /**
     * @brief Set the object up.
     * @param display Display.
     * @param displays Display manager.
     * @param lights Light list.
     * @param length Movie length in frames.
     */
    void func_0042D940(struct LibDisplay* display, class LibDisplayManager* displays, class LibLightList* lights, s32 length);

    /**
     * @brief Set the movie's path.
     * @param path Path of the movie.
     */
    void func_0042D910(const char* path);

    /** @brief Called once, after the manager's start delay. */
    void func_0042D8D0();

    /**
     * @brief Test whether the field has to hold still for the movie.
     * @return True while it has to.
     */
    bool func_0042BFA0();

    s32 unk00;
    u8 unk04[0x130];
    s32 frame;
    u8 is_playing;
    u8 unk139[0x11B];

    virtual ~LibMovieCapture();
};

/** Partial list the older Field build keeps while it records message and voice times for a movie, at ResidentContext::movie_manager. */
class FieldMovieManager : public FieldUpdateList
{
public:
    /** @brief Start without a movie. */
    FieldMovieManager()
    {
        movie = 0;
        started = 0;
        holding = 0;
        start_delay = 0;
        options = 0;
    }

    /** @brief Delete the movie and the records. */
    virtual ~FieldMovieManager();

    /**
     * @brief Create the movie and remember where to write the recorded times.
     * @param path Path of the movie, without an extension.
     * @param length Movie length in frames.
     * @param options Option bits; bit 0 records messages and voice lines.
     */
    void start(const char* path, float length, s32 options);

    /**
     * @brief Follow the movie's playback, writing the recorded times once it ends.
     * @return True while the field has to hold still for the movie.
     */
    bool update_playback();

    /**
     * @brief Record that a message came up at the movie's current frame, while messages are recorded.
     * @param message The message's packed key and placement word.
     */
    void record_message(s32 message);

    /**
     * @brief Record that a voice line started at the movie's current frame, while messages are recorded.
     * @param music Music number whose bank holds the voice.
     * @param voice Voice in the bank.
     */
    void record_voice(s32 music, s32 voice);

    LibMovieCapture* movie;
    s32 hold_delay;
    s32 start_delay;
    s32 options;
    char path[0x100];
    u8 started : 1;
    u8 holding : 1;
    u8 unk188_2_7 : 6;
};

/**
 * @brief Get the debug option bits.
 * @param state Debug state, or null.
 * @return The options, or zero without a debug state or while they are locked.
 */
static inline u32 field_debug_options(const FieldDebugState* state)
{
    return state ? state->get_options() : 0;
}

/**
 * @brief Report whether the debug options are locked.
 * @param state Debug state, or null.
 * @return True while they are locked, false without a debug state.
 */
static inline bool field_debug_locked(const FieldDebugState* state)
{
    return state ? state->options_locked > 0 : false;
}

/**
 * @brief Record that something was looked up by name and not found, once per kind and name.
 * @param state Debug state.
 * @param kind What was looked up.
 * @param name Name that was not found.
 */
void func_002BB0E0(FieldDebugState* state, u32 kind, const char* name);

/**
 * @brief Record that something was looked up by number and not found, once per kind and numbers.
 * @param state Debug state.
 * @param first What was looked up.
 * @param second First number.
 * @param object Second number.
 */
void func_002BB300(FieldDebugState* state, u32 first, u32 second, void* object);

/**
 * @brief Find the size of the largest free block of the library heap.
 * @return Size in bytes.
 */
s32 func_00460080(void);

/**
 * @brief Remove a watch from the context's debug state.
 * @param index Watch to remove.
 */
void func_00115490(s32 index);

/**
 * @brief Watch a value on the context's debug screen.
 * @param name Name shown for the value.
 * @param value Value to watch.
 * @param size Size of the value in bytes.
 * @return Watch index.
 */
s32 func_001154E0(const char* name, const void* value, s8 size);

#endif
