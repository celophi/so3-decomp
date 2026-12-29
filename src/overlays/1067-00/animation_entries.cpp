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

/** @brief Load the animation once the map is active, then play it to its end. */
void FieldKeyedAnimationEntry::update()
{
    if (pending)
    {
        LibAnimation* loaded;
        void* aligned;
        FieldObject* current = g_field_context_ref->context->loader->current_object;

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

        if (frame >= animation->length)
        {
            playing = false;
        }
    }
}

/**
 * @brief Play the animation from the start.
 * @param value Stored, but nothing reads it.
 */
void FieldKeyedAnimationEntry::restart(s32 value)
{
    frame = 0;
    unk20 = 0;
    unk24 = (float)value;
    playing = 1;
}

/**
 * @brief Wait to load an animation.
 * @param data Animation resource.
 * @param key Number that scripts start the animation by.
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

/** @brief Update the entries, then advance the map's own animation. */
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
 * @brief Load the map's own animation and start playing it.
 * @param data Animation resource.
 * @param scene Scene that the animation moves.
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
