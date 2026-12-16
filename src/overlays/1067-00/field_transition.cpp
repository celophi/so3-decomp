#include "include_asm.h"
#include "overlays/1067-00/field_transition.h"
#include "overlays/1067-00/field_camera.h"
#include "overlays/1067-00/player_actor.h"
#include "overlays/1067-00/script_object.h"
#include "main/resident_data.h"

/** @brief Detach the object and add it to the resident release queue. */
void FieldClass155540::func_001DD7B0()
{
    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

/**
 * @brief Report the list this object joins by default.
 * @return Always 4.
 */
s32 FieldClass155540::get_default_list_kind()
{
    return 4;
}

/** Partial camera at field context offset 0x14. */
struct FieldCamera155540
{
    u8 unk00[0x30];
    FieldMotionRotation210 rotation;
    u8 unk240[0x10];
    FieldFlaggedPointerA0 unk250;
    u8 unk2f8[0x76];
    s8 mode;
};

extern "C" const char D_31AD40[];

extern "C" void func_0020F050(FieldClass1516A0* display, float strength, float x, float y, float z);

extern "C" void func_00220DB0(FieldClass150EB0* actor, s32 flag);

extern "C" void func_00226110(FieldCamera155540* camera, s32 flag);

extern "C" void func_00209EB0(FieldMotionRotation210* rotation, FieldVec4A axis);

extern "C" void func_00209F50(FieldMotionRotation210* rotation);

extern "C" void func_001FF7F0(FieldFlaggedPointerA0* pointer, u32 flag);

/** @brief Count down the delay, fade out, then hand the field back to the party leader. */
void FieldClass155540::update()
{
    if (g_field_context_ref->context->unkdd.unk7)
    {
        return;
    }

    if (g_field_context_ref->context->unkde_1 || g_field_context_ref->context->unkdd.unk4)
    {
        lib_object_detach_owner(this);
        func_001DD7B0();
        return;
    }

    unk18 = unk18 - g_frame_ticks;

    if (unk18 < 50.0f && !unk1d_0)
    {
        unk1d_0 = 1;
        func_0020F230((FieldClass1516A0*)g_field_context_ref->context->unk38, 0, 0, 0x80000000, 0, 0, 0, 30.0f, 0.0f,
                      0.0f);
    }

    if (unk18 <= 0.0f)
    {
        func_0020F050((FieldClass1516A0*)g_field_context_ref->context->unk38, 0.0f, 0.0f, 0.0f, 0.0f);
        FieldClass1DD400* callback = static_cast<FieldClass1DD400*>(g_field_context_ref->context->unk5c);

        if (callback)
        {
            s32 done = 0;
            callback->func_001DDB30(&done);

            if (!done)
            {
                ResidentContext* context = g_field_context_ref->context;
                ::operator delete(context->unk5c);
                context->unk5c = 0;
            }
        }

        lib_object_detach_owner(this);
        func_001DD7B0();
        func_001DD860(static_cast<FieldClass150060*>(g_field_context_ref->context->unk04));
        func_0020F230((FieldClass1516A0*)g_field_context_ref->context->unk38, 0, 0x80000000, 0, 0, 0, 0, 20.0f, 0.0f,
                      0.0f);

        FieldClass150EB0* actor = static_cast<FieldClass150EB0*>(g_field_context_ref->context->unk18);

        if (actor->test_unk204(0x200))
        {
            func_00222EF0(actor);
        }

        func_00220DB0(actor, 1);
        FieldClass1516A0* display = (FieldClass1516A0*)g_field_context_ref->context->unk38;
        actor->func_00205710(&display->unk5e0);
        func_002274F0(actor, (const FieldVector2624*)&display->unk5f0, 0.0f);

        if (actor->unk384)
        {
            actor->unk384->func_001DD730();
        }

        actor->func_00202580();
        actor->unk3a0->func_001E8E00(actor->unk3ac, 4, 0.0f, 0.0f, 0.0f, 1.0f, -1.0f);
        actor->func_00200110(0);
        actor->unk20c = 0.0f;

        FieldCamera155540* camera = static_cast<FieldCamera155540*>(g_field_context_ref->context->unk14);
        func_00226110(camera, 1);
        FieldVec4A axis(0.0f, ((FieldClass1516A0*)g_field_context_ref->context->unk38)->unk600, 0.0f, 1.0f);
        func_00209EB0(&camera->rotation, axis);
        func_00225790(camera, D_31AD40, 3);
        func_001FF7F0(&camera->unk250, 1);
        func_00209F50(&camera->rotation);
        camera->mode = unk1c;
        static_cast<FieldClass154E90*>(g_field_context_ref->context->unk54)->clear_objects();
        static_cast<FieldClass1502A0&>(*(FieldClass1516A0*)g_field_context_ref->context->unk38).func_001DD730();
        g_field_context_ref->context->unk38->unk4c8_0 = 0;
        g_field_context_ref->context->unkde_2 = 0;
        func_001E95B0(1);
    }
}

FieldClass155540::~FieldClass155540()
{
}

s32 func_00278760(FieldClass155540* object, s32 effect, const FieldVec4A* position, const FieldVec4A* direction,
                  float delay)
{
    if (g_field_context_ref->context->unkde_2)
    {
        return 0;
    }

    if (effect)
    {
        object->unk14 = new (0) FieldClass156E60;
        object->unk14->unk30 = *direction;
        object->unk14->unk20 = *position;
        g_update_list->append_node(object->unk14, -1);
        func_0020F110(g_field_context_ref->context->unk38, 1, 0xC4, 30.0f, 0.0f);
    }

    object->unk18 = delay;
    g_field_context_ref->context->unk38->unk4c8_0 = 1;
    g_field_context_ref->context->unkde_2 = 1;
    object->unk1c = static_cast<FieldCamera155540*>(g_field_context_ref->context->unk14)->mode;
    static_cast<FieldCamera155540*>(g_field_context_ref->context->unk14)->mode = 1;
    static_cast<FieldClass150EB0*>(g_field_context_ref->context->unk18)->unk204 |= 8;
    return 1;
}
