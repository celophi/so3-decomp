#ifndef SO3_OVERLAYS_1067_00_SCRIPT_SOUND_COMMANDS_H
#define SO3_OVERLAYS_1067_00_SCRIPT_SOUND_COMMANDS_H

#include "types.h"
#include "overlays/1067-00/particle_effects.h"

#ifdef __cplusplus
class LibContainer;
struct LibPanel;
struct LibTextWidget;
#else
typedef struct LibContainer LibContainer;
typedef struct LibPanel LibPanel;
typedef struct LibTextWidget LibTextWidget;
#endif

/** Partial receiver containing its signed iteration count. */
typedef struct FieldObject156B70
{
    u8 unk00[0x28];
    s32 unk28;
} FieldObject156B70;

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Find the size selected by a resource entry's flag.
 * @param object Resource list to search.
 * @param kind Resource kind to match.
 * @param key Resource key to match.
 * @return The selected size, or zero when no matching entry exists.
 */
u32 func_00201E20(FieldResourceList14* object, u32 kind, u32 key);

/**
 * @brief Store the current script word in the field-context state.
 * @param object Script command receiver.
 * @param count Number of command operand words; unused.
 * @return One to advance to the following command.
 */
s32 func_00286530(FieldScriptObject151D40* object, u32 count);

/**
 * @brief Apply two script words to the field-context state.
 * @param object Script command receiver.
 * @return One to advance to the following command.
 */
s32 func_00286460(FieldScriptObject151D40* object);

/**
 * @brief Compare the resident resource count with the current script word.
 * @param object Script command receiver.
 * @return One when the count is unavailable or insufficient, otherwise zero.
 */
s32 func_002864A0(FieldScriptObject151D40* object);

/**
 * @brief Check the field-context attachment and set the receiver value on failure.
 * @param object Script command receiver.
 * @param count Number of command operand words; unused.
 * @return One when the attachment state matches, otherwise zero.
 */
s32 func_002865A0(FieldScriptObject151D40* object, u32 count);

/**
 * @brief Release the current field-context attachment.
 * @param object Script command receiver.
 * @param count Number of command operand words; unused.
 * @return One to advance to the following command.
 */
s32 func_00286570(FieldScriptObject151D40* object, u32 count);

/**
 * @brief Apply the current script index to the field-context object.
 * @param object Script command receiver.
 * @param count Number of command operand words; unused.
 * @return One to advance to the following command.
 */
s32 func_002865F0(FieldScriptObject151D40* object, u32 count);

/**
 * @brief Complete this script command without changing its receiver.
 * @param object Callback receiver.
 * @param count Number of command operand words.
 * @return One to advance to the following command.
 */
s32 func_00286620(FieldScriptObject151D40* object, u32 count);

/**
 * @brief Consume one script word and invoke the matching node's release handler.
 * @param object Script command receiver.
 * @param count Number of command operand words; unused.
 * @return One to advance to the following command.
 */
s32 func_00286630(FieldScriptObject151D40* object, u32 count);

/**
 * @brief Read a target level and a duration from the script and start moving the music level.
 * @param object Script command receiver.
 * @param count Number of command operand words; unused.
 * @return One to advance to the following command.
 */
s32 func_00286810(FieldScriptObject151D40* object, u32 count);

/**
 * @brief Queue the script's music track after the playing one, or start the default track when none plays.
 * @param object Script command receiver.
 * @param count Number of command operand words; unused.
 * @return One to advance to the following command.
 */
s32 func_00287340(FieldScriptObject151D40* object, u32 count);

/**
 * @brief Flush the sound queue when a track is selected, then remember the selected track.
 * @param object Script command receiver.
 * @param count Number of command operand words; unused.
 * @return One to advance to the following command.
 */
s32 func_002873C0(FieldScriptObject151D40* object, u32 count);

/**
 * @brief Read the script's music fade time and start the default track with it.
 * @param object Script command receiver.
 * @param count Number of command operand words; unused.
 * @return One to advance to the following command.
 */
s32 func_00287410(FieldScriptObject151D40* object, u32 count);

/**
 * @brief Read a music track and a fade time from the script and switch to the track.
 * @param object Script command receiver.
 * @param count Number of command operand words; unused.
 * @return One to advance to the following command.
 */
s32 func_00287490(FieldScriptObject151D40* object, u32 count);

/**
 * @brief Create a scene-resource loader for the script's key and register it with the field's loaders.
 * @param object Script command receiver.
 * @param count Number of command operand words; unused.
 * @return One to advance to the following command.
 */
s32 func_00286770(FieldScriptObject151D40* object, u32 count);

/**
 * @brief Create a sound object from six script words and add it to the field's sound list.
 * @param object Script command receiver.
 * @param count Number of command operand words; unused.
 * @return One to advance to the following command.
 */
s32 func_00286960(FieldScriptObject151D40* object, u32 count);

/**
 * @brief Create a named sound object from five script words and the name that follows them, and add it to the
 * field's sound list.
 * @param object Script command receiver.
 * @param count Number of command operand words; unused.
 * @return One to advance to the following command.
 */
s32 func_00286B70(FieldScriptObject151D40* object, u32 count);

/**
 * @brief Create a sound object with two vectors from eleven script words and add it to the field's sound list.
 * @param object Script command receiver.
 * @param count Number of command operand words; unused.
 * @return One to advance to the following command.
 */
s32 func_00286DB0(FieldScriptObject151D40* object, u32 count);

/**
 * @brief Create a positioned sound object from eight script words and add it to the field's sound list.
 * @param object Script command receiver.
 * @param count Number of command operand words; unused.
 * @return One to advance to the following command.
 */
s32 func_002870C0(FieldScriptObject151D40* object, u32 count);

/**
 * @brief Read two script words and apply them to the field context.
 * @param object Script command receiver.
 * @return One to advance to the following command.
 */
s32 func_00286920(FieldScriptObject151D40* object);

/**
 * @brief Read five script words and update the selected field-context entry.
 * @param object Script command receiver.
 * @return One to advance to the following command.
 */
s32 func_002868B0(FieldScriptObject151D40* object);

/**
 * @brief Complete this script command without changing its receiver.
 * @param object Callback receiver.
 * @param count Number of command operand words.
 * @return One to advance to the following command.
 */
s32 func_00286880(FieldScriptObject151D40* object, u32 count);

/**
 * @brief Complete this script command without changing its receiver.
 * @param object Callback receiver.
 * @param count Number of command operand words.
 * @return One to advance to the following command.
 */
s32 func_00286890(FieldScriptObject151D40* object, u32 count);

/**
 * @brief Complete this script command without changing its receiver.
 * @param object Callback receiver.
 * @param count Number of command operand words.
 * @return One to advance to the following command.
 */
s32 func_002868A0(FieldScriptObject151D40* object, u32 count);

/**
 * @brief Report the supported operation flags.
 * @param object Callback receiver.
 * @return Always 3.
 */
u32 func_00288220(FieldObject156B70* object);

/**
 * @brief Reset the signed iteration count.
 * @param object Callback receiver.
 * @param actor Actor supplied by the dispatcher.
 */
void func_00288230(FieldObject156B70* object, FieldFloatSourceAF0* actor);

/**
 * @brief Return the floating-point limit.
 * @param object Callback receiver.
 * @return Always 2500.0f.
 */
float func_00288240(FieldObject156B70* object);

/**
 * @brief Return the fixed value 3.
 * @param object Receiver or first argument; unused.
 * @return Always 3.
 */
s32 func_00287600(void* object);

/**
 * @brief Return the fixed value 1.
 * @param object Receiver or first argument; unused.
 * @return Always 1.
 */
s32 func_00288260(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00288450(void* object);
#ifdef __cplusplus
}
#endif

#ifdef __cplusplus

/** FieldClass155780 variant with vtable D_156B20 in main data, created by a script command. */
class FieldClass156B20 : public FieldClass155780
{
public:
    /**
     * @brief Allocate through the Lib heap.
     * @param size Allocation size.
     * @return Storage or null.
     */
    static void* operator new(u32 size);

    /**
     * @brief Release through the Lib heap.
     * @param object Storage to release.
     */
    static void operator delete(void* object);

    /** @brief Set state bit 5. */
    FieldClass156B20()
    {
        unk4c_5 = 1;
    }

    virtual ~FieldClass156B20();
};

/** Partial FieldClass155FB0 with vtable D_156B70 in main data. */
class FieldClass156B70 : public FieldClass155FB0
{
public:
    virtual ~FieldClass156B70();

    // FieldClass154D50 slot overrides; their bodies are still free functions at the slot addresses.
    virtual void func_slot0c();

    virtual s32 func_slot18(s32 capacity, void* output);

    virtual void* row_at(s32 index);

    virtual void func_slot20();

    virtual void* cell_at(s32 row, s32 column);

    virtual void func_slot28();

    virtual void func_slot2c();

    virtual FieldBitset154E80* func_slot30();

    virtual void func_slot34();

    virtual void func_slot38();

    virtual void func_slot40();

    virtual void func_slot44();

    virtual void func_slot48();

    virtual void func_slot4c();

    virtual void func_slot50();

    virtual void func_slot54();

    virtual void resize(s32 rows, s32 columns);
};

/** Field context attachment that shows two panels with a text line each in a Lib container. */
class FieldClass156B50 : public FieldListObject
{
public:
    FieldClass156B50();

    virtual ~FieldClass156B50();

    /** @brief Release the widgets and resource slot, then detach and queue the object for release. */
    virtual void func_001DD7B0();

    /** @brief Destroy the container and its widgets, release the resource slot and set offset 0x30 to 15. */
    void release_widgets();

    LibContainer* container;
    LibPanel* panels[2];
    LibTextWidget* lines[2];
    s32 resource_slot;
    float saved_time_scale;
    float unk30;
    u8 unk34_0 : 1;
    u8 unk34_1 : 1;
    u8 unk34_2 : 1;
    u8 unk34_3 : 1;
    u8 unk34_4 : 1;
    u8 unk34_5 : 1;
    u8 unk34_6_7 : 2;
    u8 unk35[3];
};
#endif

#endif
