#include "include_asm.h"
#include "overlays/1067-00/attached_actor.h"
#include "main/resident_data.h"
#include "overlays/lib/animation_channels.h"

typedef struct FieldFloatState28F00
{
    u8 unk00[0x340];
    float unk340;
    float unk344;
    float unk348;
    float unk34c;
} FieldFloatState28F00;

FieldAttachedActor::~FieldAttachedActor()
{
}

/**
 * @brief Give the target back its saved transform and destroy the attached one.
 * @param actor Actor holding the attached transform.
 */
static inline void field_release_attached_transform(FieldAttachedActor* actor)
{
    if (actor->unk3c4)
    {
        if (actor->unk310)
        {
            reinterpret_cast<FieldVectorTarget220*>(actor->unk310)->unk210 = actor->unk3c0;
        }

        if (actor->unk3c4)
        {
            actor->unk3c4->destroy();
            actor->unk3c4 = 0;
        }

        actor->unk3c0 = 0;
    }
}

/** @brief Release through the base, restore the target's saved word and release both attached objects. */
void FieldAttachedActor::release()
{
    FieldProxyActor::release();
    field_release_attached_transform(this);

    if (unk3a0)
    {
        unk3a0->destroy();
        unk3a0 = 0;
    }
}

/**
 * @brief Restore the actor's saved transform parts selected by the mask.
 * @param mask Bits selecting the parts to restore.
 */
void FieldActor::restore_saved_transform(u8 mask)
{
    FieldAttachedActor* saved = static_cast<FieldAttachedActor*>(this);

    if (mask & 1)
    {
        saved->position = saved->unk360;
    }

    if (mask & 2)
    {
        saved->rotation = saved->unk370;
    }

    if (mask & 4)
    {
        saved->unk340 = saved->unk34c = saved->unk390;
    }

    if (mask & 8)
    {
        saved->color = reinterpret_cast<const FieldVec4A&>(saved->unk380);
        saved->apply_blend_mode(0);
    }
}

/**
 * @brief Reattach the light when flagged, run the base handler, then refresh the attached transform.
 * @return Zero when the base handler fails, otherwise one.
 */
s32 FieldAttachedActor::reload()
{
    LibTransform* light = unk3a0;

    if (light)
    {
        if (unk350_1)
        {
            g_light_list->append_node(light, -1);
            unk3a0 = light;
            bind_transform(light);
            unk350_1 = 0;
        }

        if (!FieldActor::reload())
        {
            return 0;
        }
    }
    else if (!FieldProxyActor::reload())
    {
        return 0;
    }

    if (unk3a4)
    {
        follow_list_node_transform(this, reinterpret_cast<FieldObject*>(unk3a4), &unk3b0);
    }

    return 1;
}

/**
 * @brief Run the base handler, detach the light, release the attached transform and flag the light for reattaching.
 * @param value Release mode; the release ring passes zero.
 */
void FieldAttachedActor::unload(s32 value)
{
    FieldProxyActor::unload(value);

    if (unk3a0)
    {
        lib_object_detach_owner(unk3a0);
        unk3a0->parent_transform = 0;
    }

    field_release_attached_transform(this);
    unk350_1 = 1;
}

static inline bool field_attach_transform(FieldAttachedActor* actor)
{
    if (actor->unk3c4 == 0)
    {
        FieldVectorTarget220* target = reinterpret_cast<FieldVectorTarget220*>(actor->unk310);

        if (!target)
        {
            return false;
        }

        void* saved = target->unk210;
        actor->unk3c4 = new (0) LibTransform;
        actor->unk3c0 = saved;
        target->unk210 = actor->unk3c4;
    }

    return true;
}

s32 follow_list_node_transform(FieldAttachedActor* actor, FieldObject* node, const void* data)
{
    if (node)
    {
        if (!field_attach_transform(actor))
        {
            return 0;
        }

        LibTransform* transform = actor->unk3c4;
        reinterpret_cast<FieldVec4A&>(transform->offset_translation) = *static_cast<const FieldVec4A*>(data);
        lib_rebuild_offset_transform(transform);
        transform->transform_dirty = 1;
        actor->unk3c4->set_translation_vector(reinterpret_cast<const LibVector4*>(&reinterpret_cast<FieldObject*>(node)->position));
    }
    else
    {
        field_release_attached_transform(actor);
    }

    actor->unk3a4 = reinterpret_cast<FieldObject*>(node);
    actor->unk3b0 = *static_cast<const FieldVec4A*>(data);
    return 1;
}

/**
 * @brief Copy the vector at 0x50 to the target object's vector at 0x220.
 * @param arg Unused.
 */
void FieldAttachedActor::apply_blend_mode(void* arg)
{
    reinterpret_cast<FieldVectorTarget220*>(unk310)->unk220 = color;
}

void set_float_timed(FieldFloatState28F00* object, float target, float duration)
{
    if (duration == 0.0f)
    {
        object->unk340 = target;
    }
    else
    {
        object->unk34c = target;
        object->unk348 = duration;
        object->unk344 = (target - object->unk340) / duration;
    }
}

/** @brief Run the base update, keep the attached transform on the followed object and step the value at 0x340. */
void FieldAttachedActor::update()
{
    FieldProxyActor::update();

    if (!unk314)
    {
        reinterpret_cast<FieldUpdateList*>(&commands)->update_nodes();
    }

    if (unk3c4)
    {
        unk3c4->set_translation_vector(reinterpret_cast<const LibVector4*>(&unk3a4->position));
        unk3c4->update_transform_matrix();
    }

    if (unk348 > 0.0f)
    {
        unk348 -= g_frame_ticks;

        if (unk348 <= 0.0f)
        {
            unk348 = 0.0f;
            unk340 = unk34c;
        }
        else
        {
            unk340 += unk344 * g_frame_ticks;
        }
    }
}

/** @brief Copy the value at 0x340 into the target's vector at 0x220, then run the base handler. */
void FieldAttachedActor::apply_motion()
{
    if (unk310)
    {
        reinterpret_cast<FieldVectorTarget220*>(unk310)->unk220.w = unk340;
    }

    FieldProxyActor::apply_motion();
}

/**
 * @brief Bind a transform through the base, take its position and the target's vector once, then copy the target's
 *        vector into this actor.
 * @param target Transform to follow.
 */
void FieldAttachedActor::bind_transform(LibTransform* target)
{
    FieldProxyActor::bind_transform(target);

    if (!unk350_0)
    {
        unk350_0 = 1;

        if (unk310)
        {
            unk2f0 = *reinterpret_cast<const FieldVec4A*>(&unk310->translation);
            set_position(&unk2f0);
            LibTransform* bound = unk310;
            FieldVectorTarget220* view = reinterpret_cast<FieldVectorTarget220*>(bound);
            unk390 = view->unk220.w;
            unk380 = view->unk220.x;
            unk384 = view->unk220.y;
            unk388 = view->unk220.z;
            unk360 = *reinterpret_cast<const FieldVec4A*>(&bound->translation);
            unk370 = *reinterpret_cast<const FieldVec4A*>(&bound->orientation);
        }
    }

    FieldVectorTarget220* view = reinterpret_cast<FieldVectorTarget220*>(unk310);

    if (view)
    {
        unk340 = unk390;
        unk34c = unk390;
        color.x = view->unk220.x;
        color.y = view->unk220.y;
        color.z = view->unk220.z;
    }
}
