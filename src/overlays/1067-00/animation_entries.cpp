#include "include_asm.h"
#include "main/resident_data.h"
#include "overlays/1067-00/animation_entries.h"
#include "overlays/1067-00/height_map_object.h"

struct FieldState2C { u8 pad[0x1C]; u32 unk1c; u32 unk20; float unk24; u8 pad28[4]; u8 unk2c_0 : 1; u8 unk2c_rest : 7; };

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
            aligned = (void*)(((u32)data + 0x7F) & ~0x7F);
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

        if (!(frame < animation->unk64))
        {
            playing = false;
        }
    }
}

void func_002077B0(FieldState2C* object, int value)
{
    object->unk1c = 0;
    object->unk20 = 0;
    object->unk24 = (float)value;
    object->unk2c_0 = 1;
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

void FieldClass151260::update()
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
void FieldClass151260::load_and_play_animation(void* data, void* scene)
{
    animation = new (0) LibAnimation;
    animation->set_resource((void*)(((u32)data + 0x7F) & ~0x7F));
    lib_animation_bind_channels(animation, scene, 0);
    animation->play(g_update_list, &frame);
}

FieldClass151260::~FieldClass151260()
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

s32 FieldClass151260::get_default_list_kind()
{
    return 4;
}
