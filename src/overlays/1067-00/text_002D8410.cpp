#include "include_asm.h"
#include "overlays/1067-00/text_002D8410.h"
#include "main/resident_data.h"
#include "overlays/lib/field_runtime.h"
#include "overlays/lib/panel.h"
#include "overlays/lib/render_channels.h"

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

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002D8410", update__16FieldClass15B800Fv);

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

    self->unk40 = 0;
    self->unk44 = 0;
    self->unk34 = 0;
    self->unk38 = 0;
    self->unk3c = 0;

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

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002D8410", func_002D9990);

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
        unk4c[i] = 0;
        widgets[i] = 0;
    }

    unk1c = 0;
    unk20 = 0;
    unk5c = 0.0f;
    unk60 = 0;
    unk64 = 0;
    unk68 = 0;
    unk40 = 0;
    unk44 = 0;
    unk34 = 0;
    unk38 = 0;
    unk3c = 0;
    unk70_2 = 1;
}

