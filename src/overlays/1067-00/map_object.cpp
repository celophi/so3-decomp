#include "include_asm.h"
#include "overlays/1067-00/shape_channel.h"
#include "overlays/1067-00/map_object.h"

extern "C" void func_45B0E0(void*, void*, bool);

/** @brief Delete the optional channel and destroy the inherited field object. */
FieldClass151510::~FieldClass151510()
{
    if (unkA8)
    {
        delete unkA8;
        unkA8 = 0;
    }
}

/**
 * @brief Copy the inherited resource and optional channel, then bind its context.
 * @param other Source actor using the same channel protocol.
 * @return One on success; zero if either initialization fails.
 */
s32 FieldClass151510::func_00204480(void* other)
{
    if (!FieldClass150F90::func_00204480(other))
    {
        return 0;
    }

    FieldClass154D20* channel = ((FieldClass151510*)other)->unkA8;

    if (channel)
    {
        if (!func_0020BF00())
        {
            return 0;
        }

        unkA8->func_0020BD00(channel);
        unkA8->func_0020BCF0(unk80);
    }

    return 1;
}

/**
 * @brief Default context handler.
 * @param context Unused context pointer.
 */
void FieldClass154D20::func_0020BCF0(void* context)
{
}

/**
 * @brief Default copy handler.
 * @param other Unused source channel.
 */
void FieldClass154D20::func_0020BD00(FieldClass154D20* other)
{
}

/** @brief Re-apply the inherited enable state, then load the channel if the resource is set but has none yet. */
void FieldClass151510::func_00204210()
{
    FieldClass150F90::func_00204210();

    if (unkB0 && !unkA8)
    {
        func_0020BE50();
    }
}

/** @brief Update the inherited object and optional channel. */
void FieldClass151510::update()
{
    FieldClass150F90::update();

    if (unkA8)
    {
        unkA8->func_0020BDA0();
    }
}

void FieldClass154D20::func_0020BDA0()
{
}

/**
 * @brief Load the selected actor resource.
 * @param key Resource key, or -1.
 * @return One on success, zero otherwise.
 */
s32 FieldClass151510::func_00204A10(s32 key)
{
    return FieldClass150F90::func_00204A10(key) != 0;
}

extern "C" void func_0020BDD0(FieldCallbackState* object, void* context, u32 enabled)
{
    if (object->active)
    {
        func_45B0E0(object->target, context, enabled != 0);
    }
}

/**
 * @brief Clear the inherited resource, aligned payload pointer, and optional channel.
 * @param value Release mode; the release ring passes zero.
 */
void FieldClass151510::func_00204E40(s32 value)
{
    FieldClass150F90::func_00204E40(value);
    unkB0 = 0;
    delete unkA8;
    unkA8 = 0;
}

/** @brief Create the channel and bind it to the actor's context, resource and scene, then take its sizes. */
void FieldClass151510::func_0020BE50()
{
    if (func_0020BF00())
    {
        FieldClass153570* channel = static_cast<FieldClass153570*>(unkA8);
        channel->func_0020BCF0(unk80);
        func_0045B210(channel, unkB0);
        func_0045B110(channel, static_cast<LibScene*>(unk7c));
        func_0024C6E0(channel);
        unkA4 = 2.0f * channel->volume.bounds.half_size.y;
        unkA0 = channel->volume.spheres[0].w;
    }
}

/**
 * @brief Store the channel context.
 * @param context Context pointer.
 */
void FieldClass153570::func_0020BCF0(void* context)
{
    unkC4 = context;
}

/**
 * @brief Allocate the optional channel.
 * @return Always one.
 */
s32 FieldClass151510::func_0020BF00()
{
    unkA8 = new (0) FieldClass153570;
    return 1;
}

/**
 * @brief Store the resource pointer and its aligned payload address.
 * @param resource Resource address.
 */
void FieldClass151510::func_0020BF50(void* resource)
{
    unkAC = resource;
    unkB0 = (void*)(((u32)resource + 0x7F) & ~0x7F);
}

/** @brief Clear the optional channel, set defaults 50 and 180, and set type bit one. */
FieldClass151510::FieldClass151510()
{
    unkAC = 0;
    unkB0 = 0;
    unkA8 = 0;
    unkA0 = 50.0f;
    unkA4 = 180.0f;
    unk78 |= 0x1;
}
