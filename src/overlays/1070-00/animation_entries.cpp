#include "main/resident_data.h"
#include "overlays/1067-00/animation_entries.h"
#include "overlays/1067-00/height_map_object.h"
#include "overlays/1067-00/field_loader.h"
#include "overlays/1067-00/keyed_animation.h"
#include "overlays/1070-00/debug_build.h"

#define ERROR_NO_MAP_ANIMATION_MEMORY 0xA0CD

extern const char g_map_animation_manager_cpp_name[];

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
            animation = new (214, g_map_animation_manager_cpp_name) LibAnimation;

            if (!animation)
            {
                debug_warn(g_field_context_ref->context->debug_state, FIELD_WARNING_NO_MAP_ANIMATION_MEMORY, 0, 0);
                return;
            }

            if (!is_supported_animation_file((const void*)RESIDENT_ALIGN_RESOURCE(data)))
            {
                debug_warn(g_field_context_ref->context->debug_state, FIELD_WARNING_UNSUPPORTED_MAP_ANIMATION, 1, 0);
            }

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

/**
 * @brief Get the frame step of the map's own animation, which stands still while a debug screen is up.
 * @return Frame ticks, or zero.
 */
static inline float list_frame_step()
{
    float step = g_frame_ticks;

    if (field_debug_locked(g_field_context_ref->context->debug_state))
    {
        step = 0.0f;
    }

    return step;
}

/** @brief Update the entries, then advance the map's own animation. */
void FieldMapAnimationList::update()
{
    LibUpdateList& list = *this;
    list.update_nodes();

    if (animation)
    {
        frame += list_frame_step();
    }
}

/**
 * @brief Load the map's own animation and start playing it.
 * @param data Animation resource.
 * @param scene Scene that the animation moves.
 */
void FieldMapAnimationList::load_and_play_animation(void* data, void* scene)
{
    animation = new (27, g_map_animation_manager_cpp_name) LibAnimation;

    if (!animation)
    {
        debug_report_error(30, g_map_animation_manager_cpp_name, ERROR_NO_MAP_ANIMATION_MEMORY, 0, 0, 0, 0);
        return;
    }

    if (!is_supported_animation_file((const void*)RESIDENT_ALIGN_RESOURCE(data)))
    {
        debug_warn(g_field_context_ref->context->debug_state, FIELD_WARNING_UNSUPPORTED_MAP_ANIMATION, 0, 0);
    }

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
