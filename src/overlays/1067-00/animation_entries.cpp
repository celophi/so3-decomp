#include "include_asm.h"
#include "main/resident_data.h"
#include "overlays/1067-00/animation_entries.h"
#include "overlays/1067-00/height_map_object.h"
#include "overlays/1067-00/field_loader.h"

/** @brief Destroy the animation. */
FieldKeyedAnimationEntry::~FieldKeyedAnimationEntry()
{
    if (animation)
    {
        animation->destroy();
        animation = 0;
    }
}

/** @brief Load the animation when it is due, then advance it until it ends. */
void FieldKeyedAnimationEntry::update()
{
    if (pending)
    {
        LibAnimation* loaded;
        void* aligned;
        FieldObject* current;

        current = g_field_context_ref->context->loader->current_object;

        if (current->activation_delay <= 0.0f)
        {
            animation = new (0) LibAnimation;
            aligned = (void*)RESIDENT_ALIGN_RESOURCE(data);
            loaded = animation;
            loaded->set_resource(aligned);
            lib_animation_bind_channels(animation, current->scene, 0);
            pending = false;
        }
        else
        {
            return;
        }
    }

    if (playing)
    {
        frame += g_frame_ticks;
        lib_animation_apply_frame(animation, frame, 1);

        if (!(frame < animation->length))
        {
            playing = false;
        }
    }
}

/**
 * @brief Play the animation again from frame zero.
 * @param value Integer the entry stores as a float.
 */
void FieldKeyedAnimationEntry::restart(s32 value)
{
    frame = 0;
    unk20 = 0;
    unk24 = (float)value;
    playing = 1;
}

/**
 * @brief Start with no animation, waiting to load the given resource.
 * @param data Animation resource, aligned to 128 bytes when loaded.
 * @param key Key the owner looks this entry up by.
 */
FieldKeyedAnimationEntry::FieldKeyedAnimationEntry(void* data, u32 key)
{
    frame = 0;
    unk20 = 0;
    unk24 = 1.0f;
    animation = 0;
    playing = false;
    pending = false;
    this->key = 0;
    this->data = 0;
    this->data = data;
    this->key = key;
    pending = true;
}

/** @brief Update the listed nodes, then advance the animation frame. */
void FieldMapAnimationList::update()
{
    LibUpdateList& list = *this;
    list.update_nodes();

    if (animation)
    {
        frame += g_frame_ticks;
    }
}

/**
 * @brief Load an animation from a resource, bind it to a scene and start playing it.
 * @param data Animation resource, aligned to 128 bytes before use.
 * @param scene Scene the animation channels bind to.
 */
void FieldMapAnimationList::load_and_play_animation(void* data, void* scene)
{
    animation = new (0) LibAnimation;
    animation->set_resource((void*)RESIDENT_ALIGN_RESOURCE(data));
    lib_animation_bind_channels(animation, scene, 0);
    animation->play(g_update_list, &frame);
}

FieldMapAnimationList::~FieldMapAnimationList()
{
    if (animation)
    {
        animation->stop();

        if (animation)
        {
            animation->destroy();
            animation = 0;
        }
    }

    release_nodes();
}

s32 FieldMapAnimationList::get_default_list_kind()
{
    return 4;
}
