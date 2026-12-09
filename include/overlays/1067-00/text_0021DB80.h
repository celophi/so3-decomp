#ifndef SO3_OVERLAYS_1067_00_TEXT_0021DB80_H
#define SO3_OVERLAYS_1067_00_TEXT_0021DB80_H

#include "types.h"

#ifdef __cplusplus
#include "overlays/1067-00/text_001ED7E0.h"
#include "overlays/lib/animation_channels.h"
#include "overlays/lib/battle_setup.h"
#include "overlays/lib/disc_effects.h"
#include "overlays/lib/emission_vu0.h"
#include "overlays/lib/field_runtime.h"
#include "overlays/lib/game_state.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/lib/panel.h"
#include "overlays/lib/item_allocation.h"
#include "overlays/lib/lib.h"
#include "overlays/lib/light_glare.h"
#include "overlays/lib/text_widget.h"
#include "overlays/lib/object_registry.h"
#include "overlays/lib/save_data.h"
#include "overlays/lib/tracks.h"

class FieldClass152270;

/** 0x94-byte field list with its secondary list base at offset 0x14. */
class FieldClass1522C0 : public FieldListObject, public FieldClass1502A0
{
public:
    /**
     * @brief Allocate through the Lib heap.
     * @param size Allocation size.
     * @return Allocated storage or null.
     */
    static void* operator new(u32 size);

    /**
     * @brief Release storage through the Lib heap.
     * @param object Storage to release.
     */
    static void operator delete(void* object)
    {
        func_004DB570(object);
    }

    /** @brief Initialize the inherited node and list. */
    FieldClass1522C0()
    {
        unk90 = 0;
    }

    virtual ~FieldClass1522C0();

    /**
     * @brief Report this object's default list kind.
     * @return The class's default list kind.
     */
    virtual s32 get_default_list_kind();

    /** @brief Detach this node and queue it for release. */
    virtual void func_001DD7B0();

    /** @brief Update the loaders, then run and drop the completion callback once every loader has finished. */
    virtual void update();

    /**
     * @brief Find the loader registered for a key.
     * @param key Loader key.
     * @return The loader, or null when none has the key.
     */
    FieldClass152270* find_loader(u32 key);

    u8 unk8c[4];
    FieldClass1DD400* unk90;
};

/** Scene-loader record whose native array stride is 32 bytes. */
class FieldSceneResourceRequest : public FieldResourceRequest
{
public:
    FieldSceneResourceRequest();

    u8 unk1c[4];
};

/** Resource loader whose 0x3C word is initialized by its native constructor. */
class FieldClass152270 : public FieldHeapSceneResourceLoader
{
public:
    /** @brief Initialize the scene-resource loader. */
    FieldClass152270();

    /** @brief Release the scene-resource loader. */
    virtual ~FieldClass152270();

    /**
     * @brief Report this object's default list kind.
     * @return The class's default list kind.
     */
    virtual s32 get_default_list_kind();

    /**
     * @brief Allocate the scene-resource buffer or advance an existing read.
     * @param cancel_request Nonzero prevents a new read and is forwarded for an active read.
     */
    virtual void update_requests(s32 cancel_request);

    /** @brief Submit the scene-resource request. */
    virtual void start_current_read();

    /** @brief Advance the scene-resource request. */
    virtual void advance_requests();

    /** @brief Release the counted records and their scene-resource registration. */
    virtual void release_requests();

    u8 unk34[4];
    s32 unk38;
    void* unk3c;
};

/**
 * @brief Find the loader registered for a key.
 * @param key Loader key.
 * @return The loader, or null when none has the key.
 */
inline FieldClass152270* FieldClass1522C0::find_loader(u32 key)
{
    FieldClass150060* node = reinterpret_cast<FieldClass150060*>(&sentinel);

    for (;;)
    {
        node = node->unk08;

        if (reinterpret_cast<FieldClass150060*>(&sentinel) == node)
        {
            break;
        }

        if (key == static_cast<FieldClass152270*>(node)->unk38)
        {
            return static_cast<FieldClass152270*>(node);
        }
    }

    return 0;
}

/** Decoder state initialized by resident 0x105770 and consumed by 0x105680. */
struct ResidentDecodeState1C
{
    u32 unk00;
    s32 unk04;
    s32 remaining;
    u8* destination;
    u8* source;
    u8* end;
    u8 kind;
    u8 state;
};

/** 0x64-byte loader created by the script command at 0x1F2B00. */
class FieldClass152220 : public FieldClass152270
{
public:
    /** @brief Initialize the byte-buffer loader. */
    FieldClass152220()
    {
        load_kind = 0;
    }

    /** @brief Release the byte-buffer loader. */
    virtual ~FieldClass152220();

    /**
     * @brief Advance resource-block decoding or handle a cancellation request.
     * @param cancel_request One requests cancellation; zero advances loading.
     */
    virtual void update_requests(s32 cancel_request);

    u8* unk40;
    s32 unk44;
    ResidentDecodeState1C unk48;
};

/** Scene-resource loader with vtable D_1521C0 in main data, created in text_0027E520. */
class FieldClass1521C0 : public FieldClass152270
{
public:
    /** @brief Initialize the loader. */
    FieldClass1521C0()
    {
        load_kind = 3;
    }

    /** @brief Release the loader. */
    virtual ~FieldClass1521C0();

    /**
     * @brief Advance the loader or handle a cancellation request.
     * @param cancel_request One requests cancellation; zero advances loading.
     */
    virtual void update_requests(s32 cancel_request);
};


extern "C" {
#else
typedef struct FieldClass152270 FieldClass152270;
typedef struct FieldClass1522C0 FieldClass1522C0;
#endif

/**
 * @brief Release the requests of every loader in the manager's list.
 * @param manager Loader manager.
 */
void func_0021F760(FieldClass1522C0* manager);

/**
 * @brief Release every loader's requests and move the loaders to the field's loader list.
 * @param manager Loader manager.
 */
void func_0021F860(FieldClass1522C0* manager);


/**
 * @brief Point a scene-resource loader at one file range of the current field's resource.
 * @param loader Loader to set up.
 * @param key Range index, also kept as the loader's key.
 * @return Always 1.
 */
s32 func_0021F530(FieldClass152270* loader, s32 key);

typedef struct FieldScriptObject151D40 FieldScriptObject151D40;

/**
 * @brief Push the current script word, then the next one tagged with bit 30, onto the script stack.
 * @param object Script callback receiver.
 * @param count Operand count supplied by the dispatcher; unused.
 * @return Always 1.
 */
s32 func_0021DB80(FieldScriptObject151D40* object, u32 count);

/**
 * @brief Push the current script word and the next one onto the script stack.
 * @param object Script callback receiver.
 * @param count Operand count supplied by the dispatcher; unused.
 * @return Always 1.
 */
s32 func_0021DBF0(FieldScriptObject151D40* object, u32 count);

/**
 * @brief Jump to one of two script targets, chosen by the guard at 0x424, skipping the command's operands.
 * @param object Script callback receiver.
 * @param count Operand count supplied by the dispatcher.
 * @return Always 0.
 */
s32 func_0021DD20(FieldScriptObject151D40* object, u32 count);

/**
 * @brief Jump to a script target, skipping the command's operands.
 * @param object Script callback receiver.
 * @param count Operand count supplied by the dispatcher.
 * @return Always 0.
 */
s32 func_0021DDD0(FieldScriptObject151D40* object, u32 count);

/**
 * @brief Copy the current script word to the receiver at offset 0x18.
 * @param object Script callback receiver.
 * @param count Operand count supplied by the dispatcher; unused.
 * @return Always 0.
 */
s32 func_0021DE20(FieldScriptObject151D40* object, u32 count);

/**
 * @brief Copy the current script word only while the guard at 0x424 is set.
 * @param object Script callback receiver.
 * @param count Operand count supplied by the dispatcher; unused.
 * @return 0 when the word was copied, otherwise 1.
 */
s32 func_0021DE40(FieldScriptObject151D40* object, u32 count);

/**
 * @brief Pop a float and two words from the receiver's script stack.
 * @param object Script callback receiver.
 * @param count Operand count supplied by the dispatcher; unused.
 * @return Always 0.
 */
s32 func_0021DE70(FieldScriptObject151D40* object, u32 count);

/**
 * @brief Convert the current unsigned script word to the receiver float at 0x14.
 * @param object Script callback receiver.
 * @param count Operand count supplied by the dispatcher; unused.
 * @return Always 1.
 */
s32 func_0021DEF0(FieldScriptObject151D40* object, u32 count);


/**
 * @brief Copy the current script word to the resident halfword at 0xB0.
 * @param object Script callback receiver.
 * @param count Operand count supplied by the dispatcher; unused.
 * @return Always 1.
 */
s32 func_0021E1C0(FieldScriptObject151D40* object, u32 count);

/**
 * @brief Copy the current script word to the resident halfword at 0xA8.
 * @param object Script callback receiver.
 * @param count Operand count supplied by the dispatcher; unused.
 * @return Always 1.
 */
s32 func_0021E1E0(FieldScriptObject151D40* object, u32 count);

/**
 * @brief Copy the current script word to the resident halfword at 0xAA.
 * @param object Script callback receiver.
 * @param count Operand count supplied by the dispatcher; unused.
 * @return Always 1.
 */
s32 func_0021E310(FieldScriptObject151D40* object, u32 count);

/**
 * @brief Set or clear resident context bits using two script words.
 * @param object Script callback receiver.
 * @param count Operand count supplied by the dispatcher; unused.
 * @return Always 1.
 */
s32 func_0021E160(FieldScriptObject151D40* object, u32 count);

/**
 * @brief Set the receiver flag at 0x59D and its float at 0x14.
 * @param object Script callback receiver.
 * @param count Operand count supplied by the dispatcher; unused.
 * @return Always 0.
 */
s32 func_0021DF30(FieldScriptObject151D40* object, u32 count);

/**
 * @brief Clear the runtime section's first four packed-flag bytes.
 * @param object Script callback receiver; unused.
 * @param count Operand count supplied by the dispatcher; unused.
 * @return Always 1.
 */
s32 func_0021DF60(FieldScriptObject151D40* object, u32 count);

/**
 * @brief Write the second script word to the indexed runtime flag selected by the first.
 * @param object Script callback receiver.
 * @param count Operand count supplied by the dispatcher; unused.
 * @return Always 1.
 */
s32 func_0021DFB0(FieldScriptObject151D40* object, u32 count);

/**
 * @brief Read an indexed runtime flag and apply it to the receiver word at 0x424.
 * @param object Script callback receiver.
 * @param count Operand count supplied by the dispatcher; unused.
 * @return Always 1.
 */
s32 func_0021DFF0(FieldScriptObject151D40* object, u32 count);

/**
 * @brief Read the camera setup operands: a mode, a three-component vector and one or two angles.
 * @param object Script object holding the operand cursor.
 * @param count Number of operand words; with fewer than six the second angle copies the first.
 * @return Always one.
 */
s32 func_0021E0B0(FieldScriptObject151D40* object, u32 count);

/**
 * @brief Find a node by key and invoke its release handler.
 * @param manager Node-list manager.
 * @param key Key to search.
 * @param unused Unused third argument.
 */
void func_0021F900(void* manager, u32 key, u32 unused);

/**
 * @brief Report the state byte of the callback registered for a key.
 * @param manager Callback manager.
 * @param key Callback key.
 * @param unused Unused.
 * @return The callback's state byte at offset 0x15, or 0xFE when no callback has the key.
 */
u8 func_0021F960(void* manager, u32 key, u32 unused);

#ifdef __cplusplus
}
#endif

#endif
