#ifndef SO3_OVERLAYS_1067_00_SCRIPT_SOUND_COMMANDS_H
#define SO3_OVERLAYS_1067_00_SCRIPT_SOUND_COMMANDS_H

#include "types.h"
#include "overlays/1067-00/particle_effects.h"

class LibContainer;
struct LibPanel;
struct LibTextWidget;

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
#ifdef SO3_FIELD_1070

    // TODO: the older Field build (1070-00) allocates 4 more bytes; nothing seen uses them.
    u8 unk50[4];
#endif
};

/** Partial FieldAnimatedSparkParticleBatch with vtable D_156B70 in main data. */
class FieldSparkParticles : public FieldAnimatedSparkParticleBatch
{
public:
    virtual ~FieldSparkParticles();

    /**
     * @brief Copy the live cells into an output batch, grow the vf26/vf27 bounds, move them by their velocity under
     *        gravity and retire cells that fall below their floor.
     * @param capacity Output budget, counted in steps of the column count.
     * @param output FieldParticleOutput records, one per column.
     * @return Entries used.
     */
    virtual s32 fill_batch(s32 capacity, void* output);

    // TODO: Nothing in this class is named for these slots: its vtable points at bodies shared with other classes or
    // under other names, so they are declared without definitions.
    virtual void update(void* model);

    virtual s32 func_slot20(s32 index);

    virtual void after_rebuild();

    virtual bool rebuilds_every_frame();

    virtual void func_slot40();

    virtual void func_slot44();

    virtual float get_particle_size();

    virtual void bind_grid_frame_resource(FieldGridFrameHeader* header, FieldGridFrameRecord* records);

    virtual void clear_grid_frame_resource(s32 skip_playback);
};

/** Field context attachment that shows two panels with a text line each in a Lib container. */
class FieldDiscNotice : public FieldListObject
{
public:
    FieldDiscNotice();

    virtual ~FieldDiscNotice();

    /**
     * @brief Report this notice's default list kind.
     * @return Always 3.
     */
    virtual s32 get_default_list_kind();

    /** @brief Release the widgets and resource slot, then detach and queue the object for release. */
    virtual void release();

    /** @brief Destroy the container and its widgets, release the resource slot and reset the show delay to 15. */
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
