#include "overlays/lib/panel.h"
#include "overlays/lib/text_widget.h"
#include "overlays/lib/clip_region.h"
#include "include_asm.h"
#include "overlays/1067-00/field_class_154D40.h"
#include "overlays/1067-00/field_class_154EF0.h"
#include "overlays/1067-00/text_002BEB60.h"
#include "overlays/1067-00/text_002BE0A0.h"
#include "overlays/1067-00/text_002764D0.h"
#include "main/resident_data.h"
#include "main/heap.h"
#include "overlays/1067-00/field_class_154E20_inlines.h"
#include "overlays/lib/grid_frame_vu0.h"
#include "ee.h"
#include "vu0.h"

struct FieldTable14
{
    u8 pad[0x14];
    u8* entries;
};

struct FieldGrid20
{
    u8 pad[0x10];
    u32 rows;
    u8 pad14[0xC];
    u8* entries;
};

struct FieldWord1C
{
    u8 pad[0x1C];
    u32 value;
};

struct FieldWord0C
{
    u8 pad[0xC];
    u32 value;
};

struct FieldWord10
{
    u8 pad[0x10];
    u32 value;
};

struct FieldWord14
{
    u8 pad[0x14];
    u32 value;
};

struct FieldFlags1C
{
    u8 pad[0x1C];
    u32 flags;
};

struct FieldByteCB
{
    u8 pad[0xCB];
    u8 value;
};

struct FieldBytePtr10
{
    u8 pad[0x10];
    FieldByteCB* target;
};

struct FieldInputBlock
{
    u8 pad[0x2C];
    const u8* data;
    s32 count;
    u8 unk34;
};

struct FieldEntry90
{
    u8 data[0x90];
};

struct FieldCollection90
{
    u8 pad[0x14];
    FieldEntry90* entries;
};

struct FieldCell40
{
    u8 data[0x40];
};

struct FieldGrid40
{
    u8 pad[0x10];
    s32 width;
    u8 pad14[0xC];
    FieldCell40* cells;
};

struct FieldSignedWord1C
{
    u8 pad[0x1C];
    s32 value;
};

struct FieldSignedWord0C
{
    u8 pad[0xC];
    s32 value;
};

struct FieldSignedWord10
{
    u8 pad[0x10];
    s32 value;
};

struct FieldPointer14
{
    u8 pad[0x14];
    void* value;
};

struct FieldState100
{
    u8 pad[0x3B];
    u8 unk3b;
    u8 pad3c[0x34];
    s32 unk70;
    u8 pad74[0x44];
    s32 unkB8;
    u8 padBC[0x44];
    s32 unk100;
};

struct FieldFloat2C
{
    u8 pad[0x2C];
    float value;
};

struct FieldEntry50
{
    u8 data[0x50];
};

struct FieldCollection50
{
    u8 pad[0x14];
    FieldEntry50* entries;
};


extern "C" void func_4C74E0(FieldState100* state);

extern "C" void func_462320(FieldState100* state, s32, s32);

struct FieldWord28
{
    u8 pad[0x28];
    u32 value;
};

struct FieldInputState
{
    u8 pad[0x2C];
    u8* input;
    u32 unk30;
    u8 mode;
};

struct FieldCollection
{
    u8 pad00[0xC];
    s32 unk0C;
    s32 unk10;
    char* unk14;
    u8 pad18[4];
    s32 unk1C;
    char* unk20;
};

struct FieldThing
{
    u8 pad00[0x45];
    s8 unk45;
};

struct FieldPair
{
    u8 pad00[0x40];
    FieldThing* first;
    FieldThing* second;
    u8 pad48[5];
    u8 flag0 : 1;
    u8 flag1 : 1;
    u8 flag2 : 1;
    u8 flag3 : 1;
    u8 flag4 : 1;
    u8 flag5 : 1;
    u8 flag6 : 1;
    u8 flag7 : 1;
};

struct FieldMotion
{
    u8 pad00[0x28];
    s32 unk28;
    u8 pad2C[4];
    float unk30;
    u8 pad34[8];
    s16 unk3C;
    s16 unk3E;
    u8 unk40;
    u8 unk41;
    u8 pad42[4];
    u8 unk46;
    u8 flag0 : 1;
    u8 flag1 : 1;
    u8 flag2 : 1;
    u8 flag3 : 1;
    u8 flag4 : 1;
    u8 flag5 : 1;
    u8 flag6 : 1;
    u8 flag7 : 1;
};

struct FieldNode
{
    u8 pad00[8];
    FieldNode* next;
    u8 pad0C[0x10];
    u32 flags;
    u8 pad20[0x44];
    u8 unk64;
};

struct FieldList
{
    u8 pad00[0x20];
    FieldNode sentinel;
    u8 pad88[0x9E];
    u8 unk126;
};

struct FieldState28
{
    u8 pad00[0x28];
    s32 unk28;
};

struct FieldSelector
{
    u8 pad00[0x2C];
    const u8* unk2C;
    void* unk30;
    u8 unk34;
};
struct FieldProgressState
{
    u8 pad00[0xCE];
    u8 changed;
    u8 padCF[0x11];
    float progress;
    u8 padE4[0x174];
    u16 mode;
};

extern "C" FieldRuntime* g_field_runtime;
extern "C" s8 D_30EAFC[];

/** @brief Destroy the object. */
FieldClass159DD0::~FieldClass159DD0()
{
}

/** @brief Create the grid for this object. */
void FieldClass159DD0::func_slot30()
{
    FieldClass159B60* grid = new (0) FieldClass159B60;

    if (grid)
    {
        grid->resize(200, 1);
        unk1c = grid;
    }
}

FieldClass159E10::~FieldClass159E10()
{
}

/** @brief Clear the controller's state bit. */
void FieldClass159E10::func_00272290()
{
    unk1C_0 = 0;
}

/**
 * @brief Advance the active cells' frame vectors and playback state into an output batch.
 * @param capacity Output budget, counted in steps of the column count.
 * @param output FieldGridOutputRecord records, each cell written at the start of its row.
 * @param preserve_row_vector Nonzero to keep the first secondary element's vector.
 */
void FieldClass159D00::func_002729A0(s32 capacity, void* output, s32 preserve_row_vector)
{
    if (frame_header == 0)
    {
        return;
    }

    FieldGridOutputRecord* record = static_cast<FieldGridOutputRecord*>(output);
    s32 columns = unk10;
    s32 index = unk28;
    s32 cells = unk0C;
    u64* words = unk1C->unk08;
    u64 mask = (u64)1 << (index & 63);
    s32 word_index = index / 64;
    u64 active_word = words[word_index++];

    if (skip_frame_playback != 0)
    {
        s32 consumed = 0;
        vu0_set_grid_frame_delta(g_frame_seconds);

        if (columns == 1)
        {
            while (consumed < capacity && index < cells)
            {
                u64 active = active_word & mask;
                mask <<= 1;

                if (mask == 0)
                {
                    mask = 1;
                    active_word = words[word_index++];
                }

                if (active == 0)
                {
                    index++;
                    continue;
                }

                FieldGridFrameMotion* state = &reinterpret_cast<FieldClass159E40*>(unk14)[index];
                vu0_load_grid_frame_vectors(&state->value, &state->rate);
                index++;
                ee_prefetch(&reinterpret_cast<FieldClass159E40*>(unk14)[index]);
                vu0_advance_grid_frame_vector();
                consumed += columns;
                vu0_store_grid_frame_vector(&record->frame_vector);
                vu0_store_grid_frame_vector(&state->value);
                record += columns;
            }
        }
        else
        {
            while (consumed < capacity && index < cells)
            {
                u64 active = active_word & mask;
                mask <<= 1;

                if (mask == 0)
                {
                    mask = 1;
                    active_word = words[word_index++];
                }

                if (active == 0)
                {
                    index++;
                    continue;
                }

                FieldGridFrameMotion* state = &reinterpret_cast<FieldClass159E40*>(unk14)[index];

                if (unk20 != 0)
                {
                    FieldGridFrameVector* previous = &reinterpret_cast<FieldObject154E60*>(unk20)[index * (columns - 1)].unk30;

                    if (preserve_row_vector == 0)
                    {
                        previous->packed = state->value.packed;
                    }

                    previous->components.frame_index = 0;
                }

                vu0_load_grid_frame_vectors(&state->value, &state->rate);
                index++;
                ee_prefetch(&reinterpret_cast<FieldClass159E40*>(unk14)[index]);
                vu0_advance_grid_frame_vector();
                consumed += columns;
                vu0_store_grid_frame_vector(&record->frame_vector);
                vu0_store_grid_frame_vector(&state->value);
                record += columns;
            }
        }
    }
    else
    {
        s32 consumed = 0;
        s32 frame_count = frame_header->frame_count;
        s32 loop_mode = frame_header->loop_mode;
        float frame_seconds = 1.0f / 60.0f;
        vu0_set_grid_frame_delta(g_frame_seconds);

        if (columns == 1)
        {
            while (consumed < capacity && index < cells)
            {
                u64 active = active_word & mask;
                mask <<= 1;

                if (mask == 0)
                {
                    mask = 1;
                    active_word = words[word_index++];
                }

                if (active == 0)
                {
                    index++;
                    continue;
                }

                FieldGridFrameMotion* state = &reinterpret_cast<FieldClass159E40*>(unk14)[index];
                FieldGridFrameState* frame = &state->frame;
                frame->remaining_time -= g_frame_seconds;
                s32 frame_index = frame->frame_index;
                vu0_load_grid_frame_vectors(&state->value, &state->rate);

                while (frame->remaining_time <= 0.0f)
                {
                    frame_index += frame->reverse != 0 ? -1 : 1;

                    if (frame_index >= frame_count)
                    {
                        switch (loop_mode)
                        {
                        case FIELD_GRID_FRAME_WRAP:
                            frame_index = 0;
                            break;

                        case FIELD_GRID_FRAME_PING_PONG:
                            frame->reverse = 1;
                            frame_index--;
                            break;

                        case FIELD_GRID_FRAME_HOLD_LAST:
                            frame_index--;
                            break;
                        }

                        frame->boundary_count++;
                    }
                    else if (frame_index < 0)
                    {
                        frame->reverse = 0;
                        frame_index = 0;
                        frame->boundary_count++;
                    }

                    frame->frame_index = frame_index;
                    frame->remaining_time += frame_seconds * frame_records[frame_index].duration_frames;
                }

                index++;
                ee_prefetch(&reinterpret_cast<FieldClass159E40*>(unk14)[index]);
                vu0_advance_grid_frame_vector();
                consumed += columns;
                vu0_store_grid_frame_vector(&record->frame_vector);
                record->frame_vector.components.frame_index = frame_index;
                vu0_store_grid_frame_vector(&state->value);
                record += columns;
            }
        }
        else
        {
            while (consumed < capacity && index < cells)
            {
                u64 active = active_word & mask;
                mask <<= 1;

                if (mask == 0)
                {
                    mask = 1;
                    active_word = words[word_index++];
                }

                if (active == 0)
                {
                    index++;
                    continue;
                }

                FieldGridFrameMotion* state = &reinterpret_cast<FieldClass159E40*>(unk14)[index];
                FieldGridFrameState* frame = &state->frame;
                frame->remaining_time -= g_frame_seconds;
                s32 frame_index = frame->frame_index;

                if (unk20 != 0)
                {
                    FieldGridFrameVector* previous = &reinterpret_cast<FieldObject154E60*>(unk20)[index * (columns - 1)].unk30;

                    if (preserve_row_vector == 0)
                    {
                        previous->packed = state->value.packed;
                    }

                    previous->components.frame_index = frame_index;
                }

                vu0_load_grid_frame_vectors(&state->value, &state->rate);

                while (frame->remaining_time <= 0.0f)
                {
                    frame_index += frame->reverse != 0 ? -1 : 1;

                    if (frame_index >= frame_count)
                    {
                        switch (loop_mode)
                        {
                        case FIELD_GRID_FRAME_WRAP:
                            frame_index = 0;
                            break;

                        case FIELD_GRID_FRAME_PING_PONG:
                            frame->reverse = 1;
                            frame_index--;
                            break;

                        case FIELD_GRID_FRAME_HOLD_LAST:
                            frame_index--;
                            break;
                        }

                        frame->boundary_count++;
                    }
                    else if (frame_index < 0)
                    {
                        frame->reverse = 0;
                        frame_index = 0;
                        frame->boundary_count++;
                    }

                    frame->frame_index = frame_index;
                    frame->remaining_time += frame_seconds * frame_records[frame_index].duration_frames;
                }

                index++;
                ee_prefetch(&reinterpret_cast<FieldClass159E40*>(unk14)[index]);
                vu0_advance_grid_frame_vector();
                consumed += columns;
                vu0_store_grid_frame_vector(&record->frame_vector);
                record->frame_vector.components.frame_index = frame_index;
                vu0_store_grid_frame_vector(&state->value);
                record += columns;
            }
        }
    }
}

extern "C" void func_002BF3F0(FieldInputBlock* self, const u8* data, s32 count)
{
    self->data = data;
    self->count = count;

    if (*self->data == 1)
    {
        self->unk34 = 1;
    }
    else
    {
        self->unk34 = 0;
    }
}

extern "C" int func_002BF430(void* object)
{
    return 0;
}

extern "C" void func_002BF440(void* object)
{
}

extern "C" float func_002BF450(void* object)
{
    return 100.0f;
}

extern "C" void func_002BF460(void* object)
{
}

extern "C" void func_002BF470(void* object)
{
}

extern "C" void func_002BF480(void* object)
{
}

extern "C" void func_002BF490(void* object)
{
}

extern "C" void func_002BF4A0(void* object)
{
}

extern "C" void func_002BF4B0(void* object)
{
}

extern "C" int func_002BF4C0(void* object)
{
    return 0;
}

extern "C" void func_002BF4D0(void* object)
{
}

extern "C" void func_002BF4E0(void* object)
{
}

extern "C" void func_002BF4F0(void* object)
{
}

extern "C" int func_002BF500(void* object)
{
    return 0;
}

extern "C" void func_002BF510(void* object)
{
}

extern "C" void func_002BF520(void* object)
{
}

extern "C" void func_002BF530(void* object)
{
}

extern "C" void func_002BF540(void* object)
{
}

extern "C" void func_002BF550(void* object)
{
}

extern "C" int func_002BF560(void* object)
{
    return 0;
}

extern "C" void func_002BF570(void* object)
{
}

extern "C" int func_002BF580(void* object)
{
    return 0;
}

extern "C" void func_002BF590(void* object)
{
}

extern "C" float func_002BF5A0(void* object)
{
    return 0.0f;
}

extern "C" void func_002BF5B0(void* object)
{
}

extern "C" void func_002BF5C0(void* object)
{
}

extern "C" int func_002BF5D0(void* object)
{
    return 0;
}

extern "C" void func_002BF5E0(void* object)
{
}

extern "C" int func_002BF5F0(void* object)
{
    return 0;
}

extern "C" void func_002BF600(void* object)
{
}

extern "C" float func_002BF610(void* object)
{
    return 0.0f;
}

extern "C" void func_002BF620(void* object)
{
}

FieldClass159E50::FieldClass159E50()
{
    unk04 = 0;
    unk14 = 0;
    unk18 = 0;
    unk1C = 0;
    unk20 = 0;
    unk24 = 0;
}

extern "C" FieldEntry90* func_002BF690(FieldCollection90* self, s32 index)
{
    return &self->entries[index];
}

extern "C" FieldCell40* func_002BF6B0(FieldGrid40* self, s32 row, s32 column)
{
    return &self->cells[row * (self->width - 1) + column];
}

extern "C" s32 func_002BF6D0(const FieldSignedWord1C* self)
{
    return self->value;
}

extern "C" s32 func_002BF6E0(const FieldSignedWord0C* self)
{
    return self->value;
}

extern "C" s32 func_002BF6F0(const FieldSignedWord10* self)
{
    return self->value;
}

extern "C" s32 func_002BF700(void* self)
{
    return 0x20;
}

extern "C" bool func_002BF710(const FieldPointer14* self)
{
    return self->value != 0;
}

/**
 * @brief Copy another grid's size and reallocate this grid to match.
 * @param object Grid to resize.
 * @param other Grid whose size is copied.
 */
extern "C" void func_002BF720(FieldClass159E50* object, const FieldClass159E50* other)
{
    object->unk0C = other->unk0C;
    object->unk10 = other->unk10;
    object->resize(object->unk0C, object->unk10);
}

/**
 * @brief Reallocate the cells, the bit set and the secondary elements for a new size.
 * @param object Grid to resize.
 * @param rows Cell count.
 * @param columns Secondary elements per cell plus one.
 */
extern "C" void func_002BF760(FieldClass159E50* object, s32 rows, s32 columns)
{
    object->unk14 = 0;
    object->unk20 = 0;
    delete[] object->unk18;
    object->unk18 = new (0) FieldClass159E40[rows + 2];

    if (object->unk18 == 0)
    {
        return;
    }

    delete object->unk1C;

    if (g_field_allocation_heap != 0)
    {
        void* heap = resident_exchange_allocation_heap(g_field_allocation_heap);
        object->unk1C = new (0) FieldBitset154E80(rows);

        if (object->unk1C == 0)
        {
            delete[] object->unk18;
            object->unk18 = 0;
            resident_exchange_allocation_heap(heap);
            return;
        }

        if (object->unk1C->unk08 == 0)
        {
            delete[] object->unk18;
            object->unk18 = 0;
            delete object->unk1C;
            object->unk1C = 0;
            resident_exchange_allocation_heap(heap);
            return;
        }

        resident_exchange_allocation_heap(heap);
    }
    else
    {
        object->unk1C = new (0) FieldBitset154E80(rows);

        if (object->unk1C == 0)
        {
            delete[] object->unk18;
            object->unk18 = 0;
            return;
        }

        if (object->unk1C->unk08 == 0)
        {
            delete[] object->unk18;
            object->unk18 = 0;
            delete object->unk1C;
            object->unk1C = 0;
            return;
        }
    }

    if (columns > 1)
    {
        delete[] object->unk24;
        object->unk24 = new (0) FieldClass154E60[rows * (columns - 1) + 2];

        if (object->unk24 == 0)
        {
            delete[] object->unk18;
            object->unk18 = 0;
            delete object->unk1C;
            object->unk1C = 0;
            return;
        }
    }
    else
    {
        delete[] object->unk24;
        object->unk24 = 0;
    }

    if (object->unk18 != 0)
    {
        object->unk14 = (u8*)(object->unk18 + 1);
    }

    if (object->unk24 != 0)
    {
        object->unk20 = (u8*)(object->unk24 + 1);
    }

    object->unk0C = rows;
    object->unk10 = columns;
    object->unk1C->clear();
}

FieldClass159E40::FieldClass159E40()
{
}

FieldClass159E40::~FieldClass159E40()
{
}

FieldClass159E50::~FieldClass159E50()
{
    delete[] unk18;
    delete unk1C;
    delete[] unk24;
}

extern "C" float func_002BFE60(void* object)
{
    return 1.0f;
}

/** Partial LibWidget panel with vtable D_159FE0 in main data. */
class FieldClass159FE0 : public LibWidget
{
public:
    /** @brief Release the widget storage and destroy its base. */
    virtual ~FieldClass159FE0()
    {
    }

    /** @brief Draw the panel rectangle with a two-pixel border, building the packet once. */
    virtual void draw();

    LibStorageBlock0C unk40;
};

/** Partial LibTextWidget text widget with vtable D_15A010 in main data. */
class FieldClass15A010 : public LibTextWidget
{
public:
    /** @brief Destroy the object. */
    virtual ~FieldClass15A010()
    {
    }
};

/** Fading container with an embedded panel and text widget, with vtable D_159F20 in main data. */
class SkillStatusAttachment : public LibContainer
{
public:
    /** @brief Release the embedded widgets and container. */
    virtual ~SkillStatusAttachment();

    /**
     * @brief Allocate drawing storage and attach the embedded widgets.
     * @return One on success, or zero on failure.
     */
    u8 initialize();

    u32 resource_source;
    FieldClass159FE0 panel;
    u8 unk140[4];
    FieldClass15A010 text;
    u16 fade_state;
};

/** @brief Release the embedded widgets and container. */
SkillStatusAttachment::~SkillStatusAttachment()
{
}

extern "C" void func_002BFF40(FieldProgressState* self)
{
    if (self->mode == 1)
    {
        self->progress += 128.0f * g_field_runtime->rate;

        if (self->progress >= 128.0f)
        {
            self->progress = 128.0f;
            self->mode = 0;
        }

        self->changed = 1;
    }
}

/**
 * @brief Allocate the panel's drawing storage and mark it ready.
 * @param panel Panel to set up.
 * @return Whether the storage was allocated.
 */
static inline bool skill_status_panel_init(FieldClass159FE0* panel)
{
    u8 allocated = lib_allocate_drawing_storage(&panel->unk40, 0x12);

    if (!allocated)
    {
        return false;
    }

    panel->unk39 = 1;
    return true;
}

/**
 * @brief Set the text widget up to lay its records out in the scratchpad.
 * @param text Text widget to set up.
 * @return Whether the storage was allocated.
 */
static inline bool skill_status_text_init(LibTextWidget* text)
{
    lib_text_init_rectangle(text, 0.0f, 0.0f, 0.0f, 0.0f);

    if (!text->allocate_storage(0, 0x80, 0, 0))
    {
        return false;
    }

    text->resource_slot = 0;
    text->unk100 = 0;
    text->unk70 = reinterpret_cast<u8*>(0x70000000);
    text->unk39 = 1;
    return true;
}

/**
 * @brief Allocate drawing storage and attach the embedded widgets.
 * @return One on success, or zero on failure.
 */
u8 SkillStatusAttachment::initialize()
{
    lib_container_init(this, 5, 0.0f, 0.0f, 0, 0.0f, 0);
    type_id = 0x6005;

    if (!skill_status_panel_init(&panel))
    {
        return 0;
    }

    lib_container_attach_widget(this, &panel);

    if (!skill_status_text_init(&text))
    {
        return 0;
    }

    text.set_position(6.0f, 6.0f);
    text.set_tint(0);
    text.set_scale(0.9f, 0.9f);
    text.set_glyph_spacing(-1.0f);
    lib_container_attach_widget(this, &text);
    fade_state = 0;
    unkab = 0;
    return 1;
}

// TODO: Like lib's tooltip frame, this panel draw only matches at level 4; it probably came from a level 4 file.
#pragma push
#pragma optimization_level 4
/** @brief Build the packet once: a background inset by two pixels, then a two-pixel border on each side. */
void FieldClass159FE0::draw()
{
    if (!unk3b)
    {
        LibContainer* owner = container;
        LibCallbackTransform& transform = *owner;
        float alpha = (draw_alpha * lib_container_alpha(owner)) / 128.0f;
        float left = transform.translation.x + unk18.unk00;
        float top = transform.translation.y + unk18.unk04;
        s32 depth = transform.unka4;
        FieldRuntime* runtime = g_field_runtime;
        float scale_x = runtime->screen_scale_x;
        float offset_x = runtime->screen_offset_x;
        float scale_y = runtime->screen_scale_y;
        float offset_y = runtime->screen_offset_y;
        float right = left + unk18.unk08;
        float bottom = top + unk18.unk0c;
        u64 color = (u32)alpha << 24;
        u64* cursor = reinterpret_cast<u64*>(unk40.dma_address);
        packet = packet_tag = cursor;
        cursor[0] = 0x70000008;
        cursor[2] = GIF_TAG_NREG(14) | GIF_TAG_FLG_REGLIST | GIF_TAG_EOP | 1;
        cursor[3] = 0x00F5555555515510;
        cursor[4] = 0x246;
        cursor[5] = color | 0xA0D0D0;
        s32 inner_top = (s32)(offset_y + (2.0f + top) * scale_y);
        s32 outer_top = (s32)(offset_y + top * scale_y);
        s32 inner_left = (s32)(offset_x + (2.0f + left) * scale_x);
        s32 outer_left = (s32)(offset_x + left * scale_x);
        s32 inner_bottom = (s32)(offset_y + scale_y * (bottom - 2.0f));
        s32 outer_bottom = (s32)(offset_y + scale_y * bottom);
        s32 inner_right = (s32)(offset_x + scale_x * (right - 2.0f));
        s32 outer_right = (s32)(offset_x + scale_x * right);
        cursor[6] = lib_frame_xyz(inner_left, inner_top, depth);
        cursor[7] = lib_frame_xyz(inner_right, inner_bottom, depth);
        cursor[8] = color | 0x80808;
        cursor[9] = lib_frame_xyz(outer_left, outer_top, depth);
        cursor[10] = lib_frame_xyz(outer_right, inner_top, depth);
        cursor[11] = lib_frame_xyz(outer_left, inner_top, depth);
        cursor[12] = lib_frame_xyz(inner_left, inner_bottom, depth);
        cursor[13] = lib_frame_xyz(inner_right, inner_top, depth);
        cursor[14] = lib_frame_xyz(outer_right, inner_bottom, depth);
        cursor[15] = lib_frame_xyz(outer_left, inner_bottom, depth);
        cursor[16] = lib_frame_xyz(outer_right, outer_bottom, depth);
        cursor[17] = 0;
        unk3b = 1;
    }
}
#pragma pop

extern "C" void func_002C0390(FieldState100* state)
{
    if (state->unk100 == 0)
    {
        state->unk3b = 0;
        return;
    }

    if (state->unk3b == 0)
    {
        resident_heap_do_nothing();
        func_4C74E0(state);
        func_462320(state, state->unk70, state->unkB8);
        state->unk3b = 1;
    }
}
