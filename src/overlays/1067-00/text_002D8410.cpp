#include "include_asm.h"
#include "overlays/1067-00/text_002D8410.h"
#include "main/resident_data.h"
#include "main/entry_table.h"
#include "main/sound.h"
#include "main/system.h"
#include "overlays/lib/character_record.h"
#include "overlays/lib/field_runtime.h"
#include "overlays/lib/game_state.h"
#include "overlays/lib/panel.h"
#include "overlays/lib/resource_widget_inlines.h"
#include "overlays/lib/color_fade.h"
#include "overlays/lib/render_channels.h"
#include "overlays/lib/renderer.h"
#include "overlays/lib/panel.h"
#include "overlays/1067-00/text_00200710.h"
#include "overlays/1067-00/text_0020E4B0.h"
#include "overlays/1067-00/text_00212560.h"
#include "overlays/1067-00/text_002180F0.h"
#include "overlays/1067-00/text_0021FB80.h"
#include "overlays/1067-00/text_0024DE80.h"
#include "overlays/1067-00/field_class_154C10.h"
#include "overlays/1067-00/text_0028E530.h"
#include "overlays/1067-00/text_002AE9E0.h"

extern "C" u8 D_30EC50[];

/**
 * @brief Report this object's default list kind.
 * @return Always 4.
 */
s32 FieldClass15B800::get_default_list_kind()
{
    return 4;
}

/**
 * @brief Point a resource widget at an image and frame and request a refresh.
 * @param widget Resource widget.
 * @param source Image source.
 * @param format Drawing format to copy.
 * @param frame Animation frame.
 */
static inline void set_widget_image(ItemCreationClass175110* widget, void* source, const FieldPackedValues2D79D0* format,
                                    u32 frame)
{
    widget->unkb4 = source;
    widget->unkb8.unk00 = format->unk00;
    widget->unkb8.unk02 = format->unk02;
    widget->unkb8.unk04 = format->unk04;
    widget->unkb8.unk05 = format->unk05;
    widget->unkb8.unk06 = format->unk06;
    widget->unkb8.unk07 = format->unk07;
    widget->unkc4 = frame;
    widget->unkc9 = 1;
    widget->needs_redraw = 1;
}

/**
 * @brief Point every widget that wants it at the table entry's image.
 * @param arg Packed image table; nothing changes while the object is inactive or the table has no data.
 */
void FieldClass15B800::func_001DDB30(void* arg)
{
    FieldPackedValues2D79D0 format;

    if (!active)
    {
        return;
    }

    if (!static_cast<FieldClass15B770*>(arg)->func_002D79D0(entry_index, &format))
    {
        return;
    }

    for (s32 i = 0; i < 4; i++)
    {
        if (widgets[i]->unk3d)
        {
            set_widget_image(widgets[i], D_30EC50, &format, i);
        }
    }
}

/**
 * @brief Release the texture of the entry's image and empty the entry.
 * @param index Entry index; negative values are ignored.
 */
inline void FieldClass15B770::release_entry(s32 index)
{
    if (index < 0)
    {
        return;
    }

    FieldPackedEntry2D79D0* table = entries;
    void*& buffer = table[index].image_buffer;

    if (buffer == 0)
    {
        return;
    }

    if (buffer != 0)
    {
        FieldImageFile15B770* file =
            reinterpret_cast<FieldImageFile15B770*>((reinterpret_cast<u32>(buffer) + 0x7F) & ~0x7F);
        const u32* key = reinterpret_cast<const u32*>(file->header.name);
        g_texture_cache->release_texture(key[0], key[1]);
    }

    buffer = 0;
    entries[index].unk14 = 0;
}

/** @brief Deactivate the object and release its batch entry. */
inline void FieldClass15B800::release_batch_entry()
{
    unk70_1 = 1;
    active = 0;

    FieldClass15B770* batch = unk1c;

    if (batch != 0 && entry_index != -1)
    {
        batch->release_entry(entry_index);
        entry_index = -1;
    }
}

/**
 * @brief Deactivate the object and release its batch entry.
 * @param object Object to deactivate.
 */
void func_002D84F0(FieldClass15B800* object)
{
    object->release_batch_entry();
}

/** Image rectangle of one of the notices, as listed at D_30EC64. */
struct FieldNoticeImage
{
    u16 unk00;
    u16 unk02;
    u16 unk04;
    u16 unk06;
    u16 width;
    u16 height;
    u8 unk0c[4];
};

extern "C" const FieldNoticeImage D_30EC64[4];
extern "C" const s16 D_30ECB0[28];
extern "C" LibGameState* D_001B64F8;

// TODO: game_state.h returns this as a byte, but here the result is never masked, so I declare it as a word.
extern "C" s32 func_40B840(LibGameState* state);

/**
 * @brief Test whether the actor's vector at offset 0x1C0 is nonzero.
 * @param actor Actor to test.
 * @return True when x, y or z is nonzero.
 */
static inline bool has_velocity(FieldClass152430* actor)
{
    return actor->unk1c0.x != 0.0f || actor->unk1c0.y != 0.0f || actor->unk1c0.z != 0.0f;
}

/**
 * @brief Take half a percent of a character's HP, at least one point, leaving at least one.
 * @param record Character record.
 */
static inline void wear_down_hp(LibCharacterRecord* record)
{
    s32 change = -0.5f * character_max_hp(record) / 100.0f;

    if (change == 0)
    {
        change = -1;
    }

    s32 hp = change + character_hp(record);

    if (hp <= 0)
    {
        hp = 1;
    }

    lower_hp(record, hp);
}

/**
 * @brief Test whether the game state's countdowns may run.
 * @return False while the field or its current object isn't ready.
 */
static inline bool game_state_running()
{
    bool running = true;

    if (g_frame_ticks > 0.0f)
    {
        ResidentContext08* loader = g_field_context_ref->context->unk08;

        if (!loader)
        {
            running = false;
        }
        else if (loader->unkb8)
        {
            if (!loader->current_object)
            {
                running = false;
            }
            else if (!(static_cast<FieldClass154C10*>(loader->current_object)->unk1e0 & 0x1000))
            {
                if (!loader->unke0)
                {
                    running = false;
                }
                else if (!func_0024E830(reinterpret_cast<FieldOwner24E860*>(loader->unke0)))
                {
                    running = false;
                }
            }
        }
    }

    return running;
}

/**
 * @brief Read the Fol amount from a checked record.
 * @param record Checked record.
 * @return The amount, or zero when the checksum is wrong.
 */
static inline u32 checked_fol(ResidentCheckedRecord* record)
{
    u16 checksum = record->checksum;

    if (checksum != lib_compute_checksum(record->checksum_seed, record->unk26, (u8*)&record->checksum - record->unk26))
    {
        return 0;
    }

    return record->encoded_fol ^ 0x7CE3C7F7;
}

/**
 * @brief Find an inventor's record.
 * @param state Game state.
 * @param inventor_id One-based inventor ID.
 * @return The record, or null for an invalid ID.
 */
static inline LibGameStateRecord0C* inventor_record(LibGameState* state, u8 inventor_id)
{
    bool valid = false;

    if (inventor_id > 0 && inventor_id < 39)
    {
        valid = true;
    }

    return valid ? &state->unk10d88[inventor_id - 1] : 0;
}

/**
 * @brief Set an inventor's state byte and re-rank the inventors.
 * @param state Game state.
 * @param inventor_id One-based inventor ID.
 * @param value New state byte.
 */
static inline void set_inventor_state(LibGameState* state, u8 inventor_id, u8 value)
{
    u8 valid = inventor_id >= 1 && inventor_id < 39;

    if (valid)
    {
        LibGameStateRecord0C* record = &state->unk10d88[inventor_id - 1];
        record->unk08 = value;
        func_0040C690(state);
    }
}

/**
 * @brief Decode a character's flags.
 * @param record Character record.
 * @return Flags, or five for an invalid checksum.
 */
static inline u32 character_flags(const LibCharacterRecord* record)
{
    if (record->flags_experience_checksum != (record->checksum_salt ^ (record->encoded_experience ^ (record->encoded_flags + record->checksum_salt))))
    {
        return 5;
    }

    return record->encoded_flags ^ 0x7DE3F7E3;
}

/**
 * @brief Move a widget horizontally and mark it for redraw.
 * @param widget Widget to move.
 * @param x New left edge.
 */
static inline void set_widget_x(ItemCreationClass175110* widget, float x)
{
    widget->unk18.unk00 = x;
    widget->needs_redraw = 1;
}

/**
 * @brief Move a widget vertically and mark it for redraw.
 * @param widget Widget to move.
 * @param y New top edge.
 */
static inline void set_widget_y(ItemCreationClass175110* widget, float y)
{
    widget->unk18.unk04 = y;
    widget->needs_redraw = 1;
}

/**
 * @brief Show a number in a widget.
 * @param widget Number widget.
 * @param value Number to show.
 */
static inline void show_number(LibObject174F20* widget, u32 value)
{
    widget->numeric_value = value;
    widget->needs_redraw = 1;
}

/**
 * @brief Reach a container's transform base.
 * @param container Container.
 * @return The container's transform base.
 */
static inline LibCallbackTransform& container_transform(LibContainer* container)
{
    return *container;
}

/**
 * @brief Advance the game state by one frame when it may run.
 * @param running Whether it may run.
 * @return Whether an update or a finished timer changed the state.
 */
static inline bool advance_game_state(bool running)
{
    bool changed = false;

    if (running)
    {
        changed = func_40B840(D_001B64F8) != 0;
    }

    return changed;
}

// TODO: Only matches at optimization level 4; I don't know what the rest of the file does differently.
#pragma push
#pragma optimization_level 4
/** @brief Run the timed party effects, then show, sort and slide the notices. */
void FieldClass15B800::update()
{
    if (g_field_context_ref->context->unk38->unk4c8_0 || g_field_context_ref->context->unkdd.unk6 || g_field_context_ref->context->unkdd.unk4 ||
        func_00291080(g_field_context_ref) || func_002B0BC0(reinterpret_cast<FieldFlagOwner2B0BC0*>(g_field_context_ref->context)) ||
        g_field_context_ref->context->unkdd.unk5 || g_field_context_ref->context->unkde_1)
    {
        func_002D9730(this);
        unk70_2 = true;

        if (g_field_context_ref->context->unk38->unk4c8_0)
        {
            unk5c = 60.0f;
        }

        return;
    }

    FieldNameSection* section = reinterpret_cast<FieldNameSection*>(resident_find_entry(resident_get_entry_table(resident_get_system()), 4));

    if (g_frame_ticks > 0.0f)
    {
        if (section->variables[11] > 0)
        {
            section->variables[11]--;
        }

        if (section->variables[12] > 0)
        {
            section->variables[12]--;
        }

        if (section->variables[13] > 0)
        {
            section->variables[13]--;
        }

        if (section->variables[14] > 0)
        {
            section->variables[14]--;
        }

        LibCharacterRecord* records = reinterpret_cast<LibCharacterRecord*>(resident_find_entry(resident_get_entry_table(resident_get_system()), 2));
        FieldClass152430* player = static_cast<FieldClass152430*>(g_field_context_ref->context->unk18);
        bool hurt = false;

        if (has_velocity(player))
        {
            unk60 -= g_frame_ticks;

            if (unk60 <= 0.0f)
            {
                unk60 = 120.0f;

                for (s32 i = 0; i < 8; i++)
                {
                    if (!records[i].stat_limit_type && records[i].character_id && (character_flags(&records[i]) & 8) && !(character_flags(&records[i]) & 7))
                    {
                        hurt = true;
                        LibCharacterRecord* record = &records[i];
                        wear_down_hp(record);
                    }
                }

                if (hurt)
                {
                    func_0020F230(reinterpret_cast<FieldClass1516A0*>(g_field_context_ref->context->unk38), 7, 0x2000FF00, 0, 0, 0, 0, 5.0f, 0.0f, 0.0f);
                }
            }
        }

        LibFactorCounts* factors =
            &reinterpret_cast<LibSystemSettings*>(resident_find_entry(resident_get_entry_table(resident_get_system()), 1))->factor_counts;

        if (lib_factor_counted(factors, 0x133) && has_velocity(player))
        {
            unk64 -= g_frame_ticks;

            if (unk64 <= 0.0f)
            {
                unk64 = 120.0f;
                func_00218D80(reinterpret_cast<FieldScriptObject151D40*>(g_field_context_ref->context->unk38), 0x400, -1.0f);
            }
        }

        if (lib_factor_counted(factors, 0x142) && has_velocity(player))
        {
            unk68 -= g_frame_ticks;

            if (unk68 <= 0.0f)
            {
                unk68 = 600.0f;
                func_00217320(reinterpret_cast<FieldScriptObject151D40*>(g_field_context_ref->context->unk38), 0x1E2, 1);
            }
        }
    }

    if (unk70_2)
    {
        func_002D9990(this);
        return;
    }

    if (!unk1c || !unk20)
    {
        return;
    }

    if (unk5c > 0.0f)
    {
        unk5c -= g_frame_ticks;
        return;
    }

    if (unk20 && !container_transform(unk20).unkab && g_field_runtime)
    {
        container_transform(unk20).unkab = 1;
        lib_queue_display_object(g_field_runtime, unk20);
    }

    ResidentContextObject38* script = g_field_context_ref->context->unk38;

    if (!func_00217600(script, 0x66A))
    {
        return;
    }

    bool running = game_state_running();
    bool sound = false;
    bool changed = advance_game_state(running);

    if (!func_00217600(script, 0x3C) && changed && D_001B64F8->unk1172a && !widgets[0]->unk3d)
    {
        set_widget_x(widgets[0], 200.0f);
        widgets[0]->unk3d = 1;
        sound = true;
        unk4c[0] = 480.0f;
    }

    if (!func_00217600(script, 0x3D) && changed && D_001B64F8->unk1172e && !widgets[1]->unk3d)
    {
        set_widget_x(widgets[1], 200.0f);
        widgets[1]->unk3d = 1;
        sound = true;
        unk4c[1] = 480.0f;
    }

    if (!func_00217600(script, 0x3E) && changed && D_001B64F8->unk11726 && !widgets[2]->unk3d)
    {
        set_widget_x(widgets[2], 200.0f);
        widgets[2]->unk3d = 1;
        texts[0]->unk3d = 1;
        texts[1]->unk3d = 1;
        number->unk3d = 1;
        show_number(number, checked_fol(g_field_context_ref->unk04));
        sound = true;
        unk4c[2] = 480.0f;
    }

    bool unlocked = false;

    for (s32 i = 0; i < 28; i++)
    {
        if (!((1 << i) & section->variables[124]) && func_00217600(script, D_30ECB0[i]))
        {
            unlocked = true;
            section->variables[124] |= 1 << i;
            LibGameState* state = D_001B64F8;

            if (!inventor_record(state, i + 1)->unk08)
            {
                set_inventor_state(state, i + 1, 1);
            }
        }
    }

    if (!func_00217600(script, 0x3F) && unlocked && !widgets[3]->unk3d)
    {
        set_widget_x(widgets[3], 200.0f);
        widgets[3]->unk3d = 1;
        sound = true;
        unk4c[3] = 480.0f;
    }

    if (sound)
    {
        resident_sound_play(g_sound, 8, 0, 0, 0x7F, 0x40, 0);
    }

    bool shown = false;

    for (s32 i = 0; i < 4; i++)
    {
        if (widgets[i]->unk3d)
        {
            shown = true;
        }
    }

    if (!shown)
    {
        if (active)
        {
            release_batch_entry();
        }

        return;
    }

    if (unk70_1 && unk1c && shown)
    {
        void* data = func_00201EA0(g_field_context_ref->context->unk2c, 0x50534946, 13, 0);

        if (data)
        {
            entry_index = unk1c->func_002D7A50(data, static_cast<FieldClass1DD400*>(this));
            unk70_1 = false;
            active = true;
        }

        return;
    }

    s8 order[4];
    s8 used = 0;

    for (s32 i = 0; i < 4; i++)
    {
        float longest = -1.0f;
        s8 best = -1;

        for (s32 j = 0; j < 4; j++)
        {
            if (unk4c[j] > longest && !(used & (1 << j)) && widgets[j]->unk3d)
            {
                longest = unk4c[j];
                best = j;
            }
        }

        if (best != -1)
        {
            order[i] = best;
            used |= 1 << best;
        }
        else
        {
            order[i] = -1;
        }
    }

    const FieldNoticeImage* images = D_30EC64;
    float y = 0.0f;

    for (s32 i = 0; i < 4; i++)
    {
        s32 index = order[i];

        if (index != -1)
        {
            ItemCreationClass175110* widget = widgets[index];

            if (widget->unk3d)
            {
                set_widget_y(widget, y);
                const LibUiRect16* rect = &widget->unk18;
                unk4c[index] -= g_frame_ticks;

                if (unk4c[index] <= 0.0f)
                {
                    unk4c[index] = 0.0f;
                    set_widget_x(widget, rect->unk00 + 12.0f * g_frame_ticks);

                    if (rect->unk00 >= 200.0f)
                    {
                        widget->unk3d = 0;
                    }
                }
                else if (rect->unk00 > 200.0f - images[index].width)
                {
                    set_widget_x(widget, rect->unk00 - 12.0f * g_frame_ticks);

                    float edge = 200.0f - images[index].width;

                    if (rect->unk00 < edge)
                    {
                        set_widget_x(widget, edge);
                    }
                }

                if (index == 2)
                {
                    y += 57.0f;
                }
                else
                {
                    y += 37.0f;
                }
            }
        }
    }

    if (widgets[2]->unk3d)
    {
        const LibUiRect16* rect = &widgets[2]->unk18;
        LibTextExtent* first = lib_text_measure_bounds(texts[0]);
        LibTextExtent* second = lib_text_measure_bounds(texts[1]);
        LibTextExtent* amount = func_00464C20(number);
        float x = rect->unk00;
        float width = 4.0f + first->width + amount->width + second->width;
        float limit = images[2].width - 16.0f;

        if (width > limit)
        {
            x -= width - limit;
        }

        float text_y = rect->unk04 + 28.0f;
        texts[0]->set_position(x, text_y);
        x += 4.0f + first->width;
        number->set_position(x, text_y - 1.0f);
        texts[1]->set_position(x + amount->width, text_y);
    }
    else
    {
        LibObject174F20* widget = number;

        if (widget->unk3d)
        {
            widget->unk3d = 0;
        }

        for (s32 i = 0; i < 2; i++)
        {
            if (texts[i]->unk3d)
            {
                texts[i]->unk3d = 0;
            }
        }
    }
}
#pragma pop

/**
 * @brief Clear this object's active state and attached resources.
 * @param object Receiver to clear.
 */
void func_002D9730(FieldListObject* object)
{
    FieldClass15B800* self = static_cast<FieldClass15B800*>(object);

    self->release_batch_entry();

    if (self->unk1c != 0)
    {
        self->unk1c->destroy();
        self->unk1c = 0;
    }

    if (self->unk20 != 0)
    {
        self->unk20->destroy();
        self->unk20 = 0;
    }

    for (s32 i = 0; i < 4; i++)
    {
        self->widgets[i] = 0;
    }

    self->clips[0] = 0;
    self->clips[1] = 0;
    self->texts[0] = 0;
    self->texts[1] = 0;
    self->number = 0;

    if (self->unk48 != 0)
    {
        lib_release_resource_slot(g_field_runtime, self->unk48);
        self->unk48 = 0;
    }
}

/** @brief Clear the attached resources, detach the object and delete it. */
void FieldClass15B800::func_001DD7B0()
{
    func_002D9730(this);
    lib_object_detach_owner(this);
    delete this;
}

/** @brief Destroy the object. */
FieldClass15B800::~FieldClass15B800()
{
}

/** @brief Start with an empty table at the screen depth, stamping the textures it loads. */
inline FieldClass15B770::FieldClass15B770()
{
    type_id = 0x4027;
    LibVector4 origin;
    origin.x = 0.0f;
    origin.y = 0.0f;
    origin.z = 0.0f;
    origin.w = D_001B6694;
    set_translation_vector(&origin);
    unk65 = 1;
    draw_flags = 0x400;
    packet_count = 0;
    packet_cursor = 0;
    drawn = false;
    unk14ac_1 = 1;
    unk14ac_2 = false;
}

extern "C" s32 func_00467800(ItemCreationClass175110* object, s32 resource, void* source, const LibImageFormat* format,
                             u32 first, u8 second, float x, float y);

/**
 * @brief Load the system resource, then create whichever of the batch, container and widgets don't exist yet.
 * @param object Object to set up.
 */
void func_002D9990(FieldClass15B800* object)
{
    if (!object->unk48)
    {
        u32 resource = func_00201E20(g_field_context_ref->context->unk2c, 0x535953, 0);

        if (!resource)
        {
            return;
        }

        object->unk48 = lib_load_resource_slot(g_field_runtime, reinterpret_cast<void*>((resource + 0x7F) & ~0x7F));

        if (!object->unk48)
        {
            return;
        }
    }

    if (!object->unk1c)
    {
        object->unk1c = new (0) FieldClass15B770;

        if (object->unk1c)
        {
            object->unk1c->unk14ac_1 = false;
            static_cast<LibRenderer*>(g_renderer)->append_node(object->unk1c, -1);
        }
    }

    if (!object->unk20)
    {
        object->unk20 = new (0) LibContainer;

        if (!object->unk20)
        {
            return;
        }

        lib_container_init(object->unk20, 200, 440.0f, 32.0f, 0x100, object->unk48, 20);
        object->unk20->set_codes_and_z(0, 9, D_001B6694, D_001B6694, 0);
        object->unk20->unkab = 0;
    }

    for (s32 i = 0; i < 2; i++)
    {
        if (!object->clips[i])
        {
            object->clips[i] = new (0) ItemCreationClass1746A0;
        }
    }

    if (object->clips[0])
    {
        lib_scissor_init_rectangle(object->clips[0], 0.0f, 0.0f, 200.0f, 256.0f);
        lib_container_attach_widget(object->unk20, object->clips[0]);
    }

    for (s32 i = 0; i < 2; i++)
    {
        if (!object->texts[i])
        {
            object->texts[i] = new (0) LibTextWidget;
            object->texts[i]->init_resource_rectangle(0.0f, 0.0f, 0.0f, 0.0f, object->unk48, i + 0x1E, 1);
            object->texts[i]->set_scale(0.7f);
            object->texts[i]->set_scale_y(0.9f);
            object->texts[i]->unk3d = 0;
            lib_container_attach_widget(object->unk20, object->texts[i]);
        }
    }

    if (!object->number)
    {
        object->number = new (0) LibObject174F20;
        lib_numeric_widget_init_rectangle(object->number, 0, object->unk48, 1, 0.0f, 0.0f, 200.0f, 128.0f);
        object->number->set_scale(0.9f);
        object->number->set_scale_y(1.0f);
        object->number->horizontal_align = 0;
        object->number->set_tint(0x208080);
        object->number->unk3d = 0;
        lib_container_attach_widget(object->unk20, object->number);
    }

    for (s32 i = 0; i < 4; i++)
    {
        if (!object->widgets[i])
        {
            object->widgets[i] = new (0) ItemCreationClass175110;
            func_00467800(object->widgets[i], -1, 0, 0, 0, 0, 0.0f, 0.0f);
            object->widgets[i]->unk3d = 0;
            object->widgets[i]->unk34 = 3;
            lib_container_attach_widget(object->unk20, object->widgets[i]);
        }
    }

    if (object->clips[1])
    {
        lib_scissor_init_reset(object->clips[1], 1);
        lib_container_attach_widget(object->unk20, object->clips[1]);
    }

    object->active = false;
    object->unk70_1 = 1;
    object->entry_index = -1;

    for (s32 i = 0; i < 4; i++)
    {
        object->unk4c[i] = 0.0f;
    }

    object->unk70_2 = false;
}

/**
 * @brief Set state flag 2 on the object.
 * @param object Receiver whose flags are updated.
 */
void func_002D9F80(FieldState2D9F80* object)
{
    object->unk70_2 = 1;
}

/** @brief Start inactive with no batch entry, container or widgets. */
FieldClass15B800::FieldClass15B800()
{
    active = 0;
    unk70_1 = 0;
    unk70_2 = 0;
    entry_index = -1;
    unk48 = 0;

    for (s32 i = 0; i < 4; i++)
    {
        unk4c[i] = 0.0f;
        widgets[i] = 0;
    }

    unk1c = 0;
    unk20 = 0;
    unk5c = 0.0f;
    unk60 = 0.0f;
    unk64 = 0.0f;
    unk68 = 0.0f;
    clips[0] = 0;
    clips[1] = 0;
    texts[0] = 0;
    texts[1] = 0;
    number = 0;
    unk70_2 = 1;
}

