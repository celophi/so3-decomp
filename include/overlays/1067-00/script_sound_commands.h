#ifndef SO3_OVERLAYS_1067_00_SCRIPT_SOUND_COMMANDS_H
#define SO3_OVERLAYS_1067_00_SCRIPT_SOUND_COMMANDS_H

#include "types.h"
#include "overlays/1067-00/particle_effects.h"

class LibContainer;
struct LibPanel;
struct LibTextWidget;

/** Partial receiver containing its signed iteration count. */
typedef struct FieldObject156B70
{
    u32 feature_mask();

    void reset_cursor(FieldScaledImageModelView* actor);

    float bounds_padding();

    u8 unk00[0x28];
    s32 unk28;
} FieldObject156B70;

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
s32 spark_cells_changed(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void spark_skip_second_stream(void* object);

/** FieldSound variant with vtable D_156B20 in main data, created by a script command. */
class FieldScriptSound : public FieldSound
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
    FieldScriptSound()
    {
        keep_on_stop = 1;
    }

    virtual ~FieldScriptSound();
};

/** Partial FieldAnimatedSparkParticleBatch with vtable D_156B70 in main data. */
class FieldSparkParticles : public FieldAnimatedSparkParticleBatch
{
public:
    virtual ~FieldSparkParticles();

    // FieldGrid slot overrides; their bodies are still free functions at the slot addresses.
    virtual void func_slot0c();

    virtual s32 func_slot18(s32 capacity, void* output);

    virtual void* row_at(s32 index);

    virtual void func_slot20();

    virtual void* cell_at(s32 row, s32 column);

    virtual void func_slot28();

    virtual void func_slot2c();

    virtual FieldGridBitset* func_slot30();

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
class FieldDiscNotice : public FieldListObject
{
public:
    FieldDiscNotice();

    virtual ~FieldDiscNotice();

    /** @brief Release the widgets and resource slot, then detach and queue the object for release. */
    virtual void release();

    /** @brief Destroy the container and its widgets, release the resource slot and set offset 0x30 to 15. */
    void release_widgets();

    /**
     * @brief Build an attachment's container (once), panel and a fresh text line.
     * @param index Panel and line index, 0 or 1.
     * @return Nonzero when the line was created.
     */
    s32 build_notice(s32 index);

    /**
     * @brief Show or hide the attachment's notices: one while the archive read result is below 0x1E0, and one while the
     * archive's flag is set, pausing the field's time scale while either is up.
     */
    void update_notices();

    LibContainer* container;
    LibPanel* panels[2];
    LibTextWidget* lines[2];
    s32 resource_slot;
    float saved_time_scale;
    float show_delay;
    u8 read_notice_shown : 1;
    u8 flag_notice_shown : 1;
    u8 unk34_2 : 1;
    u8 unk34_3 : 1;
    u8 hidden : 1;
    u8 suppressed : 1;
    u8 unk34_6_7 : 2;
    u8 unk35[3];
};

#endif
