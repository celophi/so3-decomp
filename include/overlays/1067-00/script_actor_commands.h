#ifndef SO3_OVERLAYS_1067_00_SCRIPT_ACTOR_COMMANDS_H
#define SO3_OVERLAYS_1067_00_SCRIPT_ACTOR_COMMANDS_H

#include "types.h"
#include "overlays/1067-00/object_lists.h"

#ifdef __cplusplus
struct FieldActorCommandState;
class FieldClass1507A0;
class FieldClass150F90;
class FieldClass152430;
class FieldClass152F00;
struct FieldLateFlag30;
struct FieldObject232090;
struct FieldRecords;
struct FieldResourceList14;
class FieldSceneResourceLoader;
class FieldSceneResourceRequest;
struct FieldScriptCursorF32;
struct FieldScriptCursorS32;
struct FieldScriptCursorS8;
struct FieldScriptCursorU32;
struct FieldScriptObject151D40;
struct FieldScriptVec;
struct FieldVec4A;
struct FieldWordAt210;
#else
typedef struct FieldActorCommandState FieldActorCommandState;
typedef struct FieldClass1507A0 FieldClass1507A0;
typedef struct FieldClass150F90 FieldClass150F90;
typedef struct FieldClass152430 FieldClass152430;
typedef struct FieldClass152F00 FieldClass152F00;
typedef struct FieldLateFlag30 FieldLateFlag30;
typedef struct FieldObject232090 FieldObject232090;
typedef struct FieldRecords FieldRecords;
typedef struct FieldResourceList14 FieldResourceList14;
typedef struct FieldSceneResourceLoader FieldSceneResourceLoader;
typedef struct FieldSceneResourceRequest FieldSceneResourceRequest;
typedef struct FieldScriptCursorF32 FieldScriptCursorF32;
typedef struct FieldScriptCursorS32 FieldScriptCursorS32;
typedef struct FieldScriptCursorS8 FieldScriptCursorS8;
typedef struct FieldScriptCursorU32 FieldScriptCursorU32;
typedef struct FieldScriptVec FieldScriptVec;
typedef struct FieldVec4A FieldVec4A;
#endif

#ifdef __cplusplus

/** Four aligned floating-point components; C++ copies them as one 128-bit word. */
typedef FieldVec4A FieldVector2624;
#endif

/** Header for the script data block whose word at +8 points to its records. */
typedef struct FieldScriptData217590
{
    u8 unk00[8];
    u32 unk08;
} FieldScriptData217590;

/** Script command state shared by field callback handlers. */
typedef struct FieldScriptObject151D40
{
    u8 unk00[0x14];
    float unk14;
    u8 unk18[0x40C];
    u32 unk424;
    u32 unk428[40];
    unsigned char unk4C8_0 : 1;
    unsigned char unk4C8_1 : 1;
    unsigned char unk4C8_2 : 6;
    u8 unk4C9[0x7B];
    FieldScriptData217590* unk544;
    const u32* unk548;
} FieldScriptObject151D40;
#ifndef __cplusplus
/** Four aligned floating-point components used by the field vector helpers. */
typedef struct FieldVector2624
{
    float x;
    float y;
    float z;
    float w;
} __attribute__((aligned(16))) FieldVector2624;
#endif

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Create and register the selected resource loader.
 * @param cursor Script key operand; not advanced.
 * @return Always one.
 */
s32 func_001F2B00(FieldScriptCursorU32* cursor);

/**
 * @brief Create a named actor once the resident focus is ready.
 * @param cursor Script cursor supplying the key, scalar settings, mask and name.
 * @return Zero while waiting for the focus, otherwise one.
 */
s32 func_001F8230(FieldScriptCursorU32* cursor);

/**
 * @brief Create a named actor when the resident timer allows it.
 * @param cursor Script cursor supplying the actor key, name and optional flags.
 * @param count Number of script operands.
 * @return One when the actor was queued, zero while waiting.
 */
s32 func_001F83A0(FieldScriptCursorU32* cursor, u32 count);

/**
 * @brief Initialize an actor from script operands and queue it after loading its resources.
 * @param cursor Script cursor supplying actor keys, coordinates, heading and flags.
 * @param actor Actor to initialize.
 * @param count Number of supplied operands.
 * @param previous Previously selected actor; unused.
 * @return One when queued, zero when actor resource loading fails.
 */
s32 func_001F84D0(FieldScriptCursorU32* cursor, FieldClass152F00* actor, u32 count, FieldClass150F90* previous);

/**
 * @brief Create an actor once a previously selected actor is ready.
 * @param cursor Script cursor supplying the actor setup operands.
 * @param count Number of operands supplied.
 * @return Zero while the previous actor is waiting, otherwise one.
 */
s32 func_001F8AE0(FieldScriptCursorU32* cursor, u32 count);

/**
 * @brief Queue an actor command with optional byte and scalar settings.
 * @param cursor Script operands.
 * @param count Operand count.
 * @return Always one.
 */
s32 func_001F75C0(FieldScriptCursorU32* cursor, u32 count);

/**
 * @brief Reset the actor command queue and attached scalar track.
 * @param cursor Script receiver selecting the actor.
 * @return Always one.
 */
s32 func_001F7690(FieldScriptCursorU32* cursor);

/**
 * @brief Queue a callback while resident actors have pending commands.
 * @param cursor Script cursor supplying the callback scalar and receiving the wait value.
 * @return Always one.
 */
s32 func_001F7850(FieldScriptCursorU32* cursor);

/**
 * @brief Clear the actor command queue and mark its state flag when required.
 * @param actor Actor command state.
 */
void func_001F76F0(FieldActorCommandState* actor);

/**
 * @brief Apply a script flag to the selected resident entries.
 * @param cursor Script flag operand.
 * @return One.
 */
s32 func_001F20B0(FieldScriptCursorU32* cursor);

/**
 * @brief Queue the selected channel with a script value and flags.
 * @param cursor Script operands and channel selection.
 * @return One.
 */
s32 func_001F2140(FieldScriptCursorU32* cursor);

/**
 * @brief Apply a script flag to each selected resident entry.
 * @param cursor Script flag operand.
 * @return One.
 */
s32 func_001F2230(FieldScriptCursorU32* cursor);

/**
 * @brief Queue the resource-key setting on the selected object.
 * @param cursor Script operands and selection.
 * @return One.
 */
s32 func_001F22C0(FieldScriptCursorU32* cursor);

/**
 * @brief Wait while the selected actor has command-list activity.
 * @param cursor Actor selection and wait state.
 * @return Zero while waiting, otherwise one.
 */
s32 func_001F7A90(FieldScriptCursorU32* cursor);

/**
 * @brief Queue a wait command on the selected actor.
 * @param cursor Actor selection.
 * @return One.
 */
s32 func_001F7B80(FieldScriptCursorU32* cursor);

/**
 * @brief Queue scalar interpolation on the selected actor.
 * @param cursor Script operands and actor selection.
 * @return One.
 */
s32 func_001F7C30(FieldScriptCursorU32* cursor);

/**
 * @brief Queue a script word on the selected object.
 * @param cursor Script operand and object selection.
 * @return One.
 */
s32 func_001F2470(FieldScriptCursorU32* cursor);

/**
 * @brief Queue an actor removal request and set its state bit.
 * @param cursor Actor selection.
 * @return One.
 */
s32 func_001F7D10(FieldScriptCursorU32* cursor);

/**
 * @brief Queue an unsigned script timer on the selected actor.
 * @param cursor Actor selection and timer operand.
 * @return One.
 */
s32 func_001F7DE0(FieldScriptCursorU32* cursor);

/**
 * @brief Create an actor at script coordinates or a matching resident position.
 * @param cursor Script operands.
 * @return One.
 */
s32 func_001F7EE0(FieldScriptCursorU32* cursor);

/**
 * @brief Create a named actor when the resident timer allows it.
 * @param cursor Script key and name.
 * @return One when created, otherwise zero.
 */
s32 func_001F80E0(FieldScriptCursorU32* cursor);

/**
 * @brief Queue a script float on the selected object.
 * @param cursor Script operand and object selection.
 * @return One.
 */
s32 func_001F2560(FieldScriptCursorU32* cursor);

/**
 * @brief Fill the selected actor resource slots.
 * @param cursor Script keys.
 * @param count Operand count.
 * @return One.
 */
s32 func_001F2650(FieldScriptCursorU32* cursor, u32 count);

/**
 * @brief Wait for pending releases, then remove requested resource entries.
 * @param cursor Script keys.
 * @param count Operand count.
 * @return Zero while waiting, otherwise one.
 */
s32 func_001F2840(FieldScriptCursorU32* cursor, u32 count);

/**
 * @brief Copy script words into a command and append it to the selected receiver.
 * @param cursor Script operands and selection.
 * @param word_count Number of words to copy.
 * @return One.
 */
s32 func_001F7470(FieldScriptCursorU32* cursor, s32 word_count);

/**
 * @brief Copy the current float operand to two receiver objects.
 * @param cursor Operand cursor.
 * @return One.
 */
s32 func_001F2070(FieldScriptCursorF32* cursor);

/**
 * @brief Add the current cursor object to the resident list.
 * @param cursor Cursor used to fetch the object.
 * @return One.
 */
s32 func_001F7B40(void* cursor);

/**
 * @brief Store the current float operand in the receiver.
 * @param cursor Operand cursor.
 * @return One.
 */
s32 func_001F23E0(FieldScriptCursorF32* cursor);

/**
 * @brief Pass the current bit to the resident field target when present.
 * @param cursor Cursor holding the current word.
 * @return One.
 */
s32 func_001F2420(FieldScriptCursorU32* cursor);

/**
 * @brief Reset request slots, counts, and the completion callback.
 * Existing buffer addresses are cleared without freeing their storage.
 * @param state Loader view containing the allocated slots and their capacity.
 */
void field_reset_scene_resource_requests(FieldRecords* state);

/**
 * @brief Return the fixed value one.
 * @param object Receiver of the call.
 * @return One.
 */
s32 func_001F2EE0(void* object);

/**
 * @brief Copy the current script operand to the shared word and field context.
 * @param cursor Current script operand cursor.
 * @param count Operand count supplied by the script dispatcher; unused.
 * @return Always 1.
 */
s32 func_001F2EB0(FieldScriptCursorU32* cursor, u32 count);

/**
 * @brief Pass the signed byte operand to the receiver.
 * @param cursor Operand cursor.
 * @return One.
 */
s32 func_001F2EF0(FieldScriptCursorS8* cursor);

/**
 * @brief Process a sentinel or a sequence of integer operands.
 * @param cursor Operand cursor.
 * @param count Maximum number of operands to process.
 * @return One.
 */
s32 func_001F3120(FieldScriptCursorS32* cursor, u32 count);

/**
 * @brief Store the low byte of the current operand.
 * @param cursor Operand cursor.
 * @return One.
 */
s32 func_001F4840(FieldScriptCursorS32* cursor);

/**
 * @brief Set or clear receiver flags from two operands.
 * @param cursor Operand cursor.
 * @return One.
 */
s32 func_001F49C0(FieldScriptCursorU32* cursor);

/**
 * @brief Copy three components and flags from the receiver to the cursor.
 * @param cursor Destination cursor.
 * @return One.
 */
s32 func_001F4CA0(FieldScriptVec* cursor);

/**
 * @brief Copy a receiver word and run the copy helper.
 * @param destination Destination receiver.
 * @param source Source receiver.
 */
void func_001F8C40(FieldWordAt210* destination, const FieldWordAt210* source);

/**
 * @brief Find the subobject at offset 0x1D0.
 * @param object Containing object.
 * @return Subobject address.
 */
void* func_001F8C60(void* object);

/**
 * @brief Find the subobject at offset 0x1E0.
 * @param object Containing object.
 * @return Subobject address.
 */
void* func_001F8C70(void* object);

/**
 * @brief Find the subobject at offset 0x1F0.
 * @param object Containing object.
 * @return Subobject address.
 */
void* func_001F8C80(void* object);

/**
 * @brief Flush the cache once and mark the request callback ready.
 * @param object Loader view containing the callback-ready flag.
 */
void field_mark_scene_resource_ready(FieldLateFlag30* object);
#ifdef __cplusplus
/**
 * @brief Allocate a 128-byte-aligned buffer, retrying after other loaders release storage.
 * @param loader Loader attached to the resource list.
 * @param size Requested buffer size in bytes.
 * @param mode Nonzero for the library allocator, zero for the resident allocator.
 * @return Allocated buffer, or null when allocation or recovery fails after at most eight attempts.
 */
void* field_allocate_scene_buffer(class FieldListObject* loader, u32 size, s32 mode);
#endif

/**
 * @brief Load the selected character and animation resources.
 * @param object Resource list to process.
 * @param character_key Key of character resources to process.
 * @param animation_key Key of animation resources to process.
 * @param mode Select synchronous loading when nonzero.
 * @return One when loading succeeds and the resident state permits it, otherwise zero.
 */
u8 func_002019C0(FieldResourceList14* object, s32 character_key, s32 animation_key, u8 mode);

/**
 * @brief Destroy every listed object whose two words and key all match.
 * @param object Resource list to walk.
 * @param first Word to match at 0x1C.
 * @param second Word to match at 0x20.
 * @param key Key to match.
 */
void func_00201D70(FieldResourceList14* object, u32 first, u32 second, u32 key);
#ifdef __cplusplus
}
#endif

#ifndef __cplusplus
/**
 * @brief Reset the receiver's attached field state.
 * @param object Receiver to reset.
 */
void func_00202580(void* object);
#endif
#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Set the actor's rotation, aim its facing along the rotated z axis, and optionally interpolate the turn.
 * @param object Actor to update.
 * @param vector New rotation.
 * @param duration Interpolation duration; zero updates immediately.
 */
void func_002274F0(void* object, const FieldVector2624* vector, float duration);

/**
 * @brief Update the actor heading, optionally interpolating it.
 * @param actor Actor whose orientation to update.
 * @param heading Heading in radians.
 * @param duration Interpolation duration; zero updates immediately.
 */
void func_00227610(struct FieldClass152430* actor, float heading, float duration);
#ifdef __cplusplus
}
#endif

#ifdef __cplusplus

/**
 * @brief Release the actor's attached resources.
 * @param actor Actor to update.
 */
extern "C" void func_00232450(FieldClass152F00* actor);

/**
 * @brief Load one of the actor's alternative models from its 'CHAR' resource and add its node to the actor's list.
 * @param actor Actor to update.
 * @param key Resource key.
 */
extern "C" void func_00232520(FieldClass152F00* actor, u32 key);
#endif
#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Clamp a signed byte to 4, store it, and set the adjacent active bit.
 * @param object Receiver holding the byte and flag.
 * @param value Signed byte to store.
 */
void func_00232090(FieldObject232090* object, s8 value);

/**
 * @brief Create and register the field's singleton effect objects that don't exist yet.
 * @return Always one.
 */
s32 func_002CAE30(void);
#ifdef __cplusplus
}
#endif

#ifdef __cplusplus

/** Common scene-resource loader with request slots and a completion callback. */
class FieldSceneResourceLoader : public FieldResourceLoadTask, public FieldClass1DD400
{
public:
    /** @brief Initialize the common resource-loader state. */
    FieldSceneResourceLoader()
    {
        unk2c = 0x80;
        request_capacity = 0;
        unk28 = 0x34BC0;
        requests = 0;
        callback_ready = 0;
        unk30_0 = 0;
        reset_requests();
    }

    /**
     * @brief Test whether the request callback is ready.
     * @return True when ready.
     */
    bool request_ready() const
    {
        return callback_ready;
    }

    /** @brief Destroy the common resource-loader state. */
    virtual ~FieldSceneResourceLoader();

    /**
     * @brief Advance reads or handle cancellation.
     * @param cancel_request One requests cancellation; zero advances reads.
     */
    virtual void update_requests(s32 cancel_request);

    /**
     * @brief Poll cancellation and release request buffers once reads finish.
     * @return One if a buffer was present before cleanup, two if a buffer remains pending, otherwise zero.
     */
    virtual s32 poll_request_release();

    /**
     * @brief Cancel pending reads or queue the loader for removal, according to its state.
     * @return One after queuing the loader for removal, otherwise zero.
     */
    virtual s32 request_removal();

    /** @brief Start a read for the current request when it has a buffer. */
    virtual void start_current_read();

    /** @brief Consume completion, skip available requests, and select the next request. */
    virtual void advance_requests();

    /**
     * @brief Reset request slots, counts, and the completion callback.
     * Existing buffer addresses are cleared without freeing their storage.
     */
    virtual void reset_requests();

    /** @brief Release resources in every allocated request slot. */
    virtual void release_requests();

    /**
     * @brief Mark the pending request ready.
     * @param arg Unused callback argument.
     */
    virtual void func_001DDB30(void* arg);

    FieldSceneResourceRequest* requests;
    FieldClass1DD400* completion_callback;
    s32 request_capacity;
    s32 unk28;
    u8 unk2c;
    u8 request_count;
    u8 current_request;
    u8 unk2f;
    u8 unk30_0 : 1;
    u8 callback_ready : 1;
    u8 unk30_2_7 : 6;
};

/** Partial queue object with the native 1507A0 virtual interface. */
class FieldClass1507A0 : public FieldListObject
{
public:
    /** @brief Clear the queue state word. */
    FieldClass1507A0()
    {
        unk18 = 0;
    }

    /**
     * @brief Allocate through the Lib heap.
     * @param size Required storage.
     * @return Allocated storage or null.
     */
    static void* operator new(u32 size);

    /**
     * @brief Release through the Lib heap.
     * @param object Storage to release.
     */
    static void operator delete(void* object);

    virtual ~FieldClass1507A0()
    {
    }

    /** @brief Add this object to the resident queue. */
    virtual void func_001DD7B0();

    u8 unk14[4];
    u32 unk18;
};

/** Partial queue object whose callback examines resident entries. */
class FieldClass150650 : public FieldClass1507A0
{
public:
    virtual ~FieldClass150650();

    /** @brief Unlink and add this object to the resident queue. */
    virtual void func_001DD7B0();

    /** @brief Process the resident entries. */
    virtual void update();

    float unk1c;
};

/** Small callback object storing three byte flags and a word. */
class FieldClass150630 : public FieldListObject
{
public:
    /**
     * @brief Allocate from the Lib heap.
     * @param size Allocation size.
     * @return Allocated storage or null.
     */
    static void* operator new(u32 size);

    /**
     * @brief Release through the Lib heap.
     * @param object Storage to release.
     */
    static void operator delete(void* object);

    virtual ~FieldClass150630();

    /**
     * @brief Report this object's default list kind.
     * @return The class's default list kind.
     */
    virtual s32 get_default_list_kind();

    /** @brief Unlink and release the object. */
    virtual void func_001DD7B0();

    /** @brief Invoke the packed-field callback and release this object. */
    virtual void update();

    u8 unk14[4];
    u8 unk18;
    u8 unk19;
    u8 unk1a;
    s32 unk1c;
};
#endif

/** Partial objects used by field helpers. */
typedef struct FieldWordAt210 { u8 pad[0x210]; u32 value; } FieldWordAt210;

/** Loader view with the request-callback ready flag at bit 1 of offset 0x30. */
struct FieldLateFlag30
{
    char unused[0x30];
    unsigned char unk30_0 : 1;
    unsigned char unk30_1 : 1;
};

/**
 * @brief Wrap a value into one period, keeping its sign.
 * @param value Value to wrap.
 * @param period Period length.
 * @return The value less its whole periods.
 */
static inline float field_wrap(float value, float period)
{
    s32 turns = value / period;
    return value - turns * period;
}

struct FieldScriptCursorF32 { u8 pad[0x548]; float* current; };
struct FieldScriptCursorS32 { u8 pad[0x548]; s32* current; };

#endif
