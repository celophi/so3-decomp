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

FieldClass155580::~FieldClass155580()
{
}

/**
 * @brief Give the target back its saved transform and destroy the attached one.
 * @param actor Actor holding the attached transform.
 */
static inline void field_release_attached_transform(FieldClass155580* actor)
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
void FieldClass155580::func_001DD7B0()
{
    FieldClass1535B0::func_001DD7B0();
    field_release_attached_transform(this);

    if (unk3a0)
    {
        unk3a0->destroy();
        unk3a0 = 0;
    }
}

/**
 * @brief Restore the actor's saved transform parts selected by the mask.
 * @param actor Actor to restore.
 * @param mask Bits selecting the parts to restore.
 */
void func_00278B70(FieldClass152430* actor, u8 mask)
{
    FieldClass155580* saved = static_cast<FieldClass155580*>(actor);

    if (mask & 1)
    {
        saved->unk20 = saved->unk360;
    }

    if (mask & 2)
    {
        saved->unk30 = saved->unk370;
    }

    if (mask & 4)
    {
        saved->unk340 = saved->unk34c = saved->unk390;
    }

    if (mask & 8)
    {
        saved->unk50 = reinterpret_cast<const FieldVec4A&>(saved->unk380);
        saved->func_00204EC0(0);
    }
}

/**
 * @brief Reattach the light when flagged, run the base handler, then refresh the attached transform.
 * @return Zero when the base handler fails, otherwise one.
 */
s32 FieldClass155580::func_00205140()
{
    LibTransform* light = unk3a0;

    if (light)
    {
        if (unk350_1)
        {
            g_light_list->append_node(light, -1);
            unk3a0 = light;
            func_0024D730(light);
            unk350_1 = 0;
        }

        if (!FieldClass152430::func_00205140())
        {
            return 0;
        }
    }
    else if (!FieldClass1535B0::func_00205140())
    {
        return 0;
    }

    if (unk3a4)
    {
        func_00278D90(this, reinterpret_cast<FieldFlaggedListObject*>(unk3a4), &unk3b0);
    }

    return 1;
}

/**
 * @brief Run the base handler, detach the light, release the attached transform and flag the light for reattaching.
 * @param value Release mode; the release ring passes zero.
 */
void FieldClass155580::func_00204E40(s32 value)
{
    FieldClass1535B0::func_00204E40(value);

    if (unk3a0)
    {
        lib_object_detach_owner(unk3a0);
        unk3a0->parent_transform = 0;
    }

    field_release_attached_transform(this);
    unk350_1 = 1;
}

static inline bool field_attach_transform(FieldClass155580* actor)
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

s32 func_00278D90(FieldClass155580* actor, FieldFlaggedListObject* node, const void* data)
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
        actor->unk3c4->set_translation_vector(reinterpret_cast<const LibVector4*>(&reinterpret_cast<FieldClass150F90*>(node)->unk20));
    }
    else
    {
        field_release_attached_transform(actor);
    }

    actor->unk3a4 = reinterpret_cast<FieldClass150F90*>(node);
    actor->unk3b0 = *static_cast<const FieldVec4A*>(data);
    return 1;
}

/**
 * @brief Copy the vector at 0x50 to the target object's vector at 0x220.
 * @param arg Unused.
 */
void FieldClass155580::func_00204EC0(void* arg)
{
    reinterpret_cast<FieldVectorTarget220*>(unk310)->unk220 = unk50;
}

void func_00278F00(FieldFloatState28F00* object, float target, float duration)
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
void FieldClass155580::update()
{
    FieldClass1535B0::update();

    if (!unk314)
    {
        reinterpret_cast<FieldClass1502A0*>(&unkc4)->update_nodes();
    }

    if (unk3c4)
    {
        unk3c4->set_translation_vector(reinterpret_cast<const LibVector4*>(&unk3a4->unk20));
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
void FieldClass155580::func_001DE3B0()
{
    if (unk310)
    {
        reinterpret_cast<FieldVectorTarget220*>(unk310)->unk220.w = unk340;
    }

    FieldClass1535B0::func_001DE3B0();
}

/**
 * @brief Bind a transform through the base, take its position and the target's vector once, then copy the target's
 *        vector into this actor.
 * @param target Transform to follow.
 */
void FieldClass155580::func_0024D730(LibTransform* target)
{
    FieldClass1535B0::func_0024D730(target);

    if (!unk350_0)
    {
        unk350_0 = 1;

        if (unk310)
        {
            unk2f0 = *reinterpret_cast<const FieldVec4A*>(&unk310->translation);
            func_00205710(&unk2f0);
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
        unk50.x = view->unk220.x;
        unk50.y = view->unk220.y;
        unk50.z = view->unk220.z;
    }
}
