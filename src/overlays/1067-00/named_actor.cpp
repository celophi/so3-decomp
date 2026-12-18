#include "include_asm.h"
#include "overlays/1067-00/field_transition.h"
#include "overlays/1067-00/item_panel.h"
#include "overlays/lib/model.h"
#include "overlays/lib/scene.h"
#include "sdk/main/libc_0013CA60.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/lib/light_random.h"
#include "main/entry_table.h"
#include "sdk/main/libc_guess_0013CD50.h"
#include "vu0.h"
#include "overlays/lib/shape.h"
#include "overlays/lib/animation.h"
#include "overlays/1067-00/field_runtime.h"
#include "overlays/1067-00/field_sounds_inlines.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/1067-00/named_actor.h"
#include "overlays/1067-00/script_field_commands.h"
#include "overlays/1067-00/particle_effects.h"

typedef struct FieldContextDC49880
{
    u8 unk00[0x7C];
    void* active;
} FieldContextDC49880;

/** "SBLOCK", a scene entry name prefix. */
extern const char D_31AA60[];

/** "SHADOW", a scene entry name prefix. */
extern const char D_31AA68[];

/** "PBDEL", the name prefix of entries whose draw flag follows the actor. */
extern const char D_31AA70[];

struct FieldObject24B490
{
    u8 unk00[0x7C];
    void* target;
};

struct FieldObject24B4C0
{
    u8 unk00[0x6C];
    u16 value;
};

/** Scene entry found by name, with its position, rotation and scale vectors. */
struct FieldNamedTransform24BE00
{
    u8 unk00[0x20];
    FieldVec4A unk20;
    FieldVec4A unk30;
    FieldVec4A unk40;
};

/**
 * @brief Return the field context's current object.
 * @return The current object.
 */
static inline FieldActor* current_field_object()
{
    return static_cast<FieldActor*>(g_field_context_ref->context->loader->current_object);
}

void func_0023D830(void* object);

/** Partial object at FieldRigidBody's offset 0x448. */
struct FieldObject24A950
{
    u8 unk00[0x10];
    FieldVec4B sphere;
};

FieldLightingTask::~FieldLightingTask()
{
}

s32 FieldLightingTask::get_default_list_kind()
{
    return 2;
}

void FieldLightingTask::func_00249290(void* target)
{
    char name[32];
    LibScene* scene = static_cast<LibScene*>(g_field_context_ref->context->loader->current_object->scene);
    s32 index = lib_find_entry_index(scene, target);

    if (index == -1)
    {
        return;
    }

    if (scene->entries[index].unk00 == 0)
    {
        LibModelBase* model = static_cast<LibModelBase*>(target);

        lib_copy_entry_name(scene, index, name);

        if (model->type_id == 0x100 && strncmp(name, D_31AA60, 6) != 0 && strncmp(name, D_31AA68, 6) != 0 &&
            strncmp(name, D_31AA70, 5) != 0)
        {
            if (unk24_0)
            {
                func_004A29D0(model);
                model->light_mask |= 0x80000000;

                if (!unk24_1)
                {
                    unk24_1 = 1;
                    LibMeshHeader* mesh = reinterpret_cast<LibMeshHeader*>(lib_resource_active_payload(model->resource));

                    if (mesh->unk54 & 1)
                    {
                        *unk20 = 1;
                        mesh->unk54 &= ~1;
                    }
                    else
                    {
                        *unk20 = 0;
                    }
                }
            }
            else
            {
                func_004A2370(model);
                model->light_mask &= 0x7FFFFFFF;

                if (!unk24_1)
                {
                    unk24_1 = 1;

                    if (*unk20)
                    {
                        reinterpret_cast<LibMeshHeader*>(lib_resource_active_payload(model->resource))->unk54 |= 1;
                        model->resource->unk01 |= 1;
                    }
                }
            }
        }
    }

    s32 count = lib_get_entry_child_count(scene, index);

    for (s32 i = 0; i < count; i++)
    {
        func_00249290(lib_get_entry_child(scene, index, i));
    }
}

void FieldLightingTask::update()
{
    if (!g_field_context_ref->context->is_suspended && !unk24_2)
    {
        func_00249290(unk18);
    }

    unk1c->unk588 = 0;
    lib_object_detach_owner(this);
    release();
}

void FieldNamedActor::set_model_draw_flag(void* target)
{
    char name[32];
    LibScene* scene = static_cast<LibScene*>(g_field_context_ref->context->loader->current_object->scene);
    s32 index = lib_find_entry_index(scene, target);

    if (index == -1)
    {
        return;
    }

    if (scene->entries[index].unk00 == 0)
    {
        LibTransformOwner* object = static_cast<LibTransformOwner*>(target);

        lib_copy_entry_name(scene, index, name);

        if ((object->type_id == 0x100 || ((u32)object->type_id >> 8) == 1) && strncmp(name, D_31AA70, 5) == 0)
        {
            if (unk591_0)
            {
                object->draw_flags |= 1;
            }
            else
            {
                object->draw_flags &= ~1;
            }
        }
    }

    s32 count = lib_get_entry_child_count(scene, index);

    for (s32 i = 0; i < count; i++)
    {
        set_model_draw_flag(lib_get_entry_child(scene, index, i));
    }
}

void FieldObject24B6B0::func_00249760(void* target, const void* value)
{
    LibScene* scene = static_cast<LibScene*>(g_field_context_ref->context->loader->current_object->scene);
    s32 index = lib_find_entry_index(scene, target);

    if (index == -1)
    {
        return;
    }

    if (scene->entries[index].unk00 == 0)
    {
        LibColorModel* model = static_cast<LibColorModel*>(target);

        if (model->type_id == 0x100 || ((u32)model->type_id >> 8) == 1)
        {
            copy_vector(&model->base_color_factor, static_cast<const LibVector4*>(value));
            model->update_combined_color_factor();
        }
    }

    s32 count = lib_get_entry_child_count(scene, index);

    for (s32 i = 0; i < count; i++)
    {
        func_00249760(lib_get_entry_child(scene, index, i), value);
    }
}

/**
 * @brief Set the colour factor on the object's target entry tree while the current field object is active.
 * @param object Receiver to process.
 * @param value Colour factor to set.
 */
static inline void apply_color_factor(FieldObject24B6B0* object, const void* value)
{
    FieldContextDC49880* context = (FieldContextDC49880*)g_field_context_ref->context->loader->current_object;

    if (object->target != 0 && context != 0 && context->active != 0)
    {
        object->func_00249760(object->target, value);
    }
}

void FieldObject24B6B0::func_00249880(const void* value)
{
    apply_color_factor(this, value);
}

void FieldNamedActor::func_00247940()
{
    if (unk4b5_2)
    {
        bool found = false;

        for (s32 i = 0; i < 0x18; i++)
        {
            if (unk500[i] != 0)
            {
                found = true;
                func_0023D830(unk500[i]);
            }
        }

        if (!found)
        {
            FieldRigidBody::func_00247940();
        }
    }
}

void FieldNamedActor::func_00249960()
{
    if (!(unk4c0 & 0x400))
    {
        FieldClass155B40* effect = new (0) FieldClass155B40;

        effect->unk30 = *get_position();
        effect->unk40 = 0.25f * static_cast<FieldObject24A950*>(unk448)->sphere.w;
        static_cast<FieldEffectList*>(g_field_context_ref->context->effects)->append_node(effect, -1);
    }

    ResidentContextScript* items = g_field_context_ref->context->script;

    if ((unk4c0 & 0x200) && func_00217600(items, 0x4E9))
    {
        ResidentHudSection1B4* section =
            (ResidentHudSection1B4*)resident_find_entry(resident_get_entry_table(resident_get_system()), 4);

        if ((s32)section->unk1b0 > 0 &&
            reinterpret_cast<FieldItemPanel*>(g_field_context_ref->context->item_panel)->spawn_item_drop(get_position()))
        {
            section->unk1b0--;

            if (D_001B6428 != 0)
            {
                reinterpret_cast<FieldCountOwner34*>(D_001B6428)->func_001EB690(section->unk1b0);
            }
        }
    }
}

void func_00249AB0(void* object, s32 value)
{
    FieldNamedActor* actor = static_cast<FieldNamedActor*>(object);

    if (value != -2)
    {
        actor->unk584 = value;
    }

    if (actor->unk584 != -1)
    {
        if (func_00217600(g_field_context_ref->context->script, actor->unk584))
        {
            reset_motion_state(actor, 1);
        }
        else
        {
            actor->unk58d = 0;
            actor->unk570 = 0.0f;
            actor->restart_motion(0.0f, FieldVec4A(1.0f, 1.0f, 1.0f, 1.0f), 0);
        }

        actor->unk4c0 |= 0x80;
    }
    else
    {
        actor->unk4c0 &= ~0x80;
    }
}

void FieldNamedActor::set_model_hidden(void* target, s32 restore, bool saved)
{
    LibScene* scene = static_cast<LibScene*>(g_field_context_ref->context->loader->current_object->scene);
    s32 index = lib_find_entry_index(scene, target);

    if (index == -1)
    {
        return;
    }

    if (scene->entries[index].unk00 == 0)
    {
        LibTransformOwner* object = static_cast<LibTransformOwner*>(target);

        if (object->type_id == 0x100)
        {
            if (restore != 0)
            {
                if (unk590_5)
                {
                    object->draw_flags |= 2;
                }
            }
            else
            {
                if (!saved)
                {
                    if (object->draw_flags & 2)
                    {
                        unk590_5 = 1;
                    }
                    else
                    {
                        unk590_5 = 0;
                    }

                    saved = true;
                }

                object->draw_flags &= ~2;
            }
        }
    }

    s32 count = lib_get_entry_child_count(scene, index);

    for (s32 i = 0; i < count; i++)
    {
        set_model_hidden(lib_get_entry_child(scene, index, i), restore, saved);
    }
}

void FieldNamedActor::clear_update_helper()
{
    if (unk588 != 0)
    {
        unk588->unk24_2 = 1;
    }

    unk588 = new FieldLightingTask;
    unk588->attach(this, 0, transform, &unk592);
    g_update_list->append_node(unk588, -1);
    unk590_4 = 0;

    if (D_001B645C != 0)
    {
        D_001B645C->release_reference();
    }
}

void FieldNamedActor::replace_update_helper()
{
    if (unk4c0 & 0x400)
    {
        return;
    }

    if (unk588 != 0)
    {
        unk588->unk24_2 = 1;
    }

    unk588 = new FieldLightingTask;
    unk588->attach(this, 1, transform, &unk592);
    g_update_list->append_node(unk588, -1);
    unk590_4 = 1;

    if (D_001B645C != 0)
    {
        D_001B645C->acquire_image_reference();
    }
}

/**
 * @brief Send the actor's packet word at offset 0x580, when it has one, to the context object at offset 0x38.
 * @param object Actor to read.
 */
void func_00249FE0(void* object)
{
    FieldNamedActor* actor = static_cast<FieldNamedActor*>(object);

    if (actor->unk580 != 0)
    {
        reinterpret_cast<FieldScript*>(g_field_context_ref->context->script)
            ->select_packet(actor->unk580, (actor->object_id << 16) | 0x203);
    }
}

void func_0024A030(void* object, void* value, float strength)
{
    if (g_field_class_155f30 != 0)
    {
        static_cast<FieldParticleEffect*>(g_field_class_155f30)->claim_grey_cells(static_cast<const LibVector4*>(value), 1, strength);
    }
}

void FieldNamedActor::func_0023D3A0(const FieldVec4A* position, const FieldVec4A* vector, u32 id)
{
    if (g_spark_effect != 0)
    {
        g_spark_effect->burst(position, vector);
    }

    if (find_node_by_key(reinterpret_cast<FieldLookupList2BF70*>(g_field_context_ref->context->sounds), id) != 0)
    {
        return;
    }

    FieldClass152740* sound = new (0) FieldClass152740;

    if (sound != 0)
    {
        FieldVec4A length;
        u32 pitch;
        s32 volume;

        vu0_length_xyz(&length, vector);
        s32 level = (s32)length.x * 4;

        if (level < 10)
        {
            pitch = 0xF8;
            volume = level * 6;
        }
        else
        {
            level -= 10;
            volume = level * 12;
            pitch = 0xE2;

            if (volume > 0x7F)
            {
                volume = 0x7F;
            }
        }

        sound->place_sound(id, position, pitch, volume, 0, 0);
        reinterpret_cast<FieldSoundList*>(g_field_context_ref->context->sounds)->append_node(sound, -1);
    }
}

void FieldNamedActor::func_0023D390(const FieldVec4A* position, const FieldVec4A* vector)
{
    if (!unk4b5_4)
    {
        FieldVec4A length;

        vu0_length_xyz(&length, vector);

        if (!(length.x < 300000.0f))
        {
            float strength = 3.3333333e-6f * length.x;

            if (!(strength <= 5.0f))
            {
                strength = 5.0f;
            }

            start_camera_shake(g_field_context_ref->context->script, strength, 12.0f, 5.0f, 1.5f);
        }

        FieldNamedActorBase::func_0023D390(position, vector);
    }
}

// TODO: Nothing calls this and its body is restart_motion's, so it may really be an out-of-line copy of that inline.
void FieldNamedActor::func_0024A3C0(float duration, const FieldVec4A& scale, s32 target)
{
    restart_motion(duration, scale, target);
}

/**
 * @brief Run the base reset, then clear the motion flag and state and detach the update-list helper.
 * @param value Release mode; the release ring passes zero.
 */
void FieldNamedActor::unload(s32 value)
{
    FieldRigidBody::unload(value);
    unk590_0 = 0;
    unk58c = 0;

    if (unk588 != 0)
    {
        lib_object_detach_owner(unk588);
    }
}

void FieldNamedActor::func_0024A470(float duration)
{
    if (!(unk4c0 & 0x400))
    {
        apply_blend_mode((void*)1);
        restart_motion(duration, FieldVec4A(4.0f, 4.0f, 4.0f, 4.0f), -1);

        FieldClass152740* sound = new (0) FieldClass152740;

        if (sound != 0)
        {
            sound->place_sound(-1, get_position(), 0x25A, 0x7F, ((g_random_seed = 1664525L * g_random_seed + 1013904223L) & 0x7FF) - 0x400, 0);
            reinterpret_cast<FieldSoundList*>(g_field_context_ref->context->sounds)->append_node(sound, -1);
        }
    }
    else
    {
        apply_blend_mode((void*)2);
        restart_motion(duration, FieldVec4A(1.0f, 1.0f, 1.0f, 0.0f), -1);
    }
}

void reset_motion_state(FieldRigidBody* object, u32 flags)
{
    FieldNamedActor* actor = static_cast<FieldNamedActor*>(object);

    if (flags & 1)
    {
        actor->unk58d = 6;
        actor->unk570 = 0.0f;
        actor->unk574 = 0.0f;
        actor->restart_motion(0.0f, FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f), -1);
        actor->position.y += 100000.0f;
    }
    else
    {
        if (actor->unk590_0 || actor->unk590_1)
        {
            return;
        }

        actor->unk58d = 7;
        actor->unk570 = 40.0f;
        actor->func_0024A470(40.0f);
        actor->replace_update_helper();
    }

    actor->unk574 = 0.0f;
    actor->unk590_0 = 1;
    actor->unk590_1 = 1;
    actor->apply_blend_mode((void*)1);

    FieldPairAt08* pair = static_cast<FieldPairAt08*>(actor->unk448);

    if (pair != 0)
    {
        pair->unk08 = 0;
        pair->unk09 = 0;
    }
}

/**
 * @brief Copy two signed bytes to a target when it exists.
 * @param target Target containing the byte pair.
 * @param first First byte.
 * @param second Second byte.
 */
static inline void set_pair_bytes(FieldPairAt08* target, s8 first, s8 second)
{
    if (target != 0)
    {
        target->unk08 = first;
        target->unk09 = second;
    }
}

void func_0024A8A0(void* owner, FieldPairAt08* target, s8 first, s8 second)
{
    set_pair_bytes(target, first, second);
}

/**
 * @brief Set state bits 0 and 1, enter mode 4 and start the 70-frame motion.
 */
void FieldNamedActor::start_motion_mode4()
{
    unk590_0 = 1;
    unk590_1 = 1;
    unk58d = 4;
    unk570 = 40.0f;

    FieldPairAt08* pair = static_cast<FieldPairAt08*>(unk448);

    if (pair != 0)
    {
        pair->unk08 = 0;
        pair->unk09 = 0;
    }

    replace_update_helper();
    func_0024A470(70.0f);
}

void FieldNamedActor::step_motion()
{
    if (is_active())
    {
        u8 flags = unk590_0 | unk590_1;

        if (flags == 0)
        {
            FieldRigidBody::step_motion();
        }
        else
        {
            reinterpret_cast<FieldVec4B&>(correction) =
                FieldVec4B(0.0f, 0.0f, 0.0f, 0.0f) - reinterpret_cast<const FieldVec4B&>(displacement);
        }
    }
}

/**
 * @brief Set or clear one packed runtime flag.
 * @param values Runtime values holding the flags.
 * @param index Flag index.
 * @param value New flag state; any nonzero value sets it.
 */
static inline void set_packed_flag(FieldRuntimeValues* values, s32 index, u32 value)
{
    values->unk04[index / 8] = (values->unk04[index / 8] & ~(1 << (index % 8))) | ((value != 0) << (index % 8));
}

/**
 * @brief Set the actor's runtime flag, if it has one, and send its packet word at offset 0x57C.
 * @param actor Actor to update.
 */
static inline void set_flag_and_notify(FieldNamedActor* actor)
{
    if (actor->unk584 != -1)
    {
        FieldRuntimeValues* values =
            (FieldRuntimeValues*)resident_find_entry(resident_get_entry_table(resident_get_system()), 4);
        set_packed_flag(values, actor->unk584, 1);
    }

    if (actor->unk57c != 0)
    {
        reinterpret_cast<FieldScript*>(g_field_context_ref->context->script)
            ->select_packet(actor->unk57c, (actor->object_id << 16) | 0x203);
    }
}

/**
 * @brief Count down the timer at offset 0x570 and, once it runs out, enter mode 6 and drop the actor out of view.
 * @param actor Actor to update.
 */
static inline void count_down_drop(FieldNamedActor* actor)
{
    if ((actor->unk570 -= g_frame_ticks) <= 0.0f)
    {
        actor->unk58d = 6;
        actor->func_00247940();
        actor->clear_update_helper();
        actor->position.y += 100000.0f;
        actor->func_00249960();
    }
}

/** @brief Run the base update, then the actor's blink, countdown, motion and attachment state. */

void FieldNamedActor::update()
{
    FieldObject::update();

    if (is_active())
    {
        u8 flags = unk590_0 | unk590_1;

        if (flags == 0)
        {
            FieldNamedActorBase::update();
        }
        else
        {
            reinterpret_cast<FieldUpdateList*>(&commands)->update_nodes();
        }

        unk56c += g_frame_ticks;

        if (unk590_7 && unk4b5_6 && !unk590_0 && !unk590_1)
        {
            bool all = true;

            for (s32 i = 0; i < 0x18; i++)
            {
                FieldNamedActor* other = static_cast<FieldNamedActor*>(unk500[i]);

                if (other && (other->unk4b5_0 || other->unk4b5_6))
                {
                    u8 other_flags = other->unk590_0 | other->unk590_1;

                    if (other_flags == 0)
                    {
                        all = false;
                        break;
                    }
                }
            }

            if (all)
            {
                func_0023D3C0(0);
                unk4b5_6 = 0;
            }
        }

        if (unk590_3)
        {
            u8 state = unk590_0 | unk590_1;

            if (state)
            {
                unk590_3 = 0;
            }
            else
            {
                const float blink = (s32)unk56c % 32 > 16 ? 1.0f : 0.5f;
                FieldVec4B color = FieldVec4B(1.0f, 1.0f, 1.0f, 1.0f) * blink + FieldVec4B(1.0f, 1.0f, 1.0f, 1.0f);
                apply_color_factor(reinterpret_cast<FieldObject24B6B0*>(this), &color);
            }
        }

        switch (unk58d)
        {
        case 4:
            if ((unk570 -= g_frame_ticks) <= 20.0f)
            {
                unk58d = 5;
                set_flag_and_notify(this);
            }

            break;
        case 5:
            count_down_drop(this);
            break;
        }

        if (unk574 > 0.0f)
        {
            if (unk591_1)
            {
                if ((unk574 -= g_frame_ticks) <= 0.0f)
                {
                    reset_motion_state(this, 0);
                    set_flag_and_notify(this);
                }
            }
            else if (!unk4b5_0)
            {
                unk591_1 = 1;
            }
        }

        switch (unk58d)
        {
        case 7:
            count_down_drop(this);
            break;
        }

        if (unk590_2)
        {
            unk560 += g_frame_ticks;

            if (unk560 >= unk564)
            {
                unk590_2 = 0;
                reinterpret_cast<FieldVec4B&>(color) = unk4f0;

                if (unk568 != -1)
                {
                    blend_mode = unk568;
                }
            }
            else
            {
                float t = unk560 / unk564;
                reinterpret_cast<FieldVec4B&>(color) = unk4e0 + (reinterpret_cast<const FieldVec4B&>(unk4f0) - unk4e0) * t;
                color.w = unk4e0.w + (unk4f0.w - unk4e0.w) * (unk560 / unk564);
            }
        }

        LibBlendTarget* model = static_cast<LibBlendTarget*>(find_first_model_node(this, transform));

        if (model)
        {
            FieldVec4A* scale = &model->unk570;

            if (scale->x != color.x || scale->y != color.y || scale->z != color.z || scale->w != color.w)
            {
                apply_blend_mode((void*)-1);
            }
        }

        if (!unk4b5_0 && !unk590_6)
        {
            set_model_hidden(transform, 0, false);
            unk590_6 = 1;
        }

        if (!unk4b5_0 && !unk591_0)
        {
            unk591_0 = 1;
            set_model_draw_flag(transform);
        }
    }
}

inline void* func_0024B490(const FieldObject24B490* object)
{
    return object->target;
}

inline void* func_0024B4A0(const ResidentContextLoader* context)
{
    return context->current_object;
}

inline ResidentContextLoader* func_0024B4B0(ResidentContextRef* ref)
{
    return ref->context->loader;
}

inline s32 func_0024B4C0(const FieldObject24B4C0* object)
{
    return object->value;
}

// TODO: The search inlines itself twice before calling itself, which only inline_depth(2) reproduces.
#pragma push
#pragma inline_depth(2)
/**
 * @brief Find the first scene node of type 0x100 at or below a node, depth first.
 * @param object Unused; passed down the search.
 * @param node Node to start from.
 * @return The node found, or null.
 */
inline void* find_first_model_node(void* object, void* node)
{
    if (func_0024B4C0(static_cast<const FieldObject24B4C0*>(node)) == 0x100)
    {
        return node;
    }

    LibScene* scene = static_cast<LibScene*>(
        func_0024B490(static_cast<const FieldObject24B490*>(func_0024B4A0(func_0024B4B0(g_field_context_ref)))));
    s32 index = lib_find_entry_index(scene, node);
    s32 count = lib_get_entry_child_count(scene, index);

    for (s32 i = 0; i < count; i++)
    {
        void* found = find_first_model_node(object, lib_get_entry_child(scene, index, i));

        if (found)
        {
            return found;
        }
    }

    return 0;
}
#pragma pop

void FieldObject24B6B0::func_0024B4D0(void* target)
{
    char name[32];
    FieldNamedActor* actor = reinterpret_cast<FieldNamedActor*>(this);
    LibScene* scene = static_cast<LibScene*>(g_field_context_ref->context->loader->current_object->scene);
    s32 index = lib_find_entry_index(scene, target);

    if (scene->entries[index].unk00 == 0)
    {
        LibColorModel* model = static_cast<LibColorModel*>(target);

        if (model->type_id == 0x100 || ((u32)model->type_id >> 8) == 1)
        {
            model->set_blend_mode(value);
            lib_copy_entry_name(scene, lib_find_entry_index(scene, model), name);

            if (strncmp(name, D_31AA60, 6) == 0 || strncmp(name, D_31AA68, 6) == 0 || strncmp(name, D_31AA70, 5) == 0)
            {
                FieldVec4A inverse(1.0f / actor->color.x, 1.0f / actor->color.y, 1.0f / actor->color.z,
                                   1.0f / actor->color.w);

                copy_vector(&model->color_modulation, reinterpret_cast<const LibVector4*>(&inverse));
                model->update_combined_color_factor();
            }
            else
            {
                copy_vector(&model->color_modulation, reinterpret_cast<const LibVector4*>(&actor->color));
                model->update_combined_color_factor();
            }
        }
    }

    s32 count = lib_get_entry_child_count(scene, index);

    for (s32 i = 0; i < count; i++)
    {
        func_0024B4D0(lib_get_entry_child(scene, index, i));
    }
}

void FieldObject24B6B0::func_0024B6B0(s32 value)
{
    if (value != -1)
    {
        this->value = value;
    }

    if (target != 0)
    {
        func_0024B4D0(target);
    }
}

/**
 * @brief Run slot 0x9C with flag 0x80 cleared, unless enabled is set and the actor's item at offset 0x584 is held.
 * @param enabled Bit 0 allows flag 0x80 to stay.
 */
void FieldNamedActor::func_0024B6F0(u8 enabled)
{
    u32 flags = unk4c0;

    unk4c0 = flags & ~0x80;

    if ((enabled & 1) && unk584 != -1 && func_00217600(g_field_context_ref->context->script, unk584))
    {
        unk4c0 = flags;
    }

    func_0023DE90(1);
    unk4c0 = flags;
}

void FieldNamedActor::func_0023DE90(s32 flag)
{
    if (flag)
    {
        reinterpret_cast<FieldUpdateList*>(&commands)->release_nodes();
    }

    if (unk4c0 & 0x80)
    {
        if (unk584 != -1 && func_00217600(g_field_context_ref->context->script, unk584))
        {
            reset_motion_state(this, 1);
        }

        return;
    }

    FieldRigidBody::func_0023DE90(1);
    unk574 = unk578;

    if (unk4c0 & 1)
    {
        unk4b5_2 = 0;
    }

    if (unk4c0 & 2)
    {
        unk4b5_0 = 0;
    }

    if (unk4c0 & 4)
    {
        unk4b5_5 = 1;
    }

    if (unk4c0 & 0x10)
    {
        unk4b5_6 = 1;
    }

    restart_motion(0.0f, FieldVec4A(1.0f, 1.0f, 1.0f, 1.0f), 0);
    apply_color_factor(reinterpret_cast<FieldObject24B6B0*>(this), &FieldVec4A(1.0f, 1.0f, 1.0f, 1.0f));
    set_pair_bytes(static_cast<FieldPairAt08*>(unk448), unk58e, unk58f);

    if (unk590_4)
    {
        if (unk588 != 0)
        {
            unk588->unk24_2 = 1;
        }

        unk588 = new FieldLightingTask;
        unk588->attach(this, 0, transform, &unk592);
        g_update_list->append_node(unk588, -1);
        unk590_4 = 0;
    }

    unk591_0 = 0;
    set_model_draw_flag(transform);
    static_cast<LibTransformOwner*>(transform)->update_transform_matrix();
    func_00433730(*reinterpret_cast<void**>(unk4a0), &unk44c[4], get_position());
    unk590_6 = 0;
    set_model_hidden(transform, 1, false);
}

void FieldNamedActor::bind_source(void* arg0, void* arg1, void* arg2, float value)
{
    if (!unk591_2)
    {
        position = static_cast<FieldObject*>(arg0)->position;
        rotation = static_cast<FieldObject*>(arg0)->rotation;
    }

    FieldRigidBody::bind_source(arg0, arg1, arg2, value);
    reinterpret_cast<FieldMapShapeChannel*>(static_cast<FieldActor*>(g_field_context_ref->context->loader->current_object)->shape_channel)
        ->add_transform_attachment(static_cast<FieldShapeOwner18*>(unk448));

    if (!unk591_2)
    {
        unk480 = position;
        unk490 = rotation;
        unk591_2 = 1;
    }
}

s32 FieldNamedActor::reload()
{
    FieldActor* current = current_field_object();

    if (current == 0)
    {
        return 0;
    }

    if (!(current->activation_delay < 0.0f))
    {
        return 0;
    }

    FieldNamedTransform24BE00* entry =
        static_cast<FieldNamedTransform24BE00*>(lib_find_named_entry(static_cast<LibEntryManager*>(current->scene), unk4c4));
    FieldNameRecord24BE00* record = find_name_record(reinterpret_cast<FieldNameGroup24BE00**>(current->shape_channel));

    if (entry == 0 || record == 0)
    {
        return 1;
    }

    bind_source(entry, record, *reinterpret_cast<void**>(current->shape_channel), unk4a8);
    apply_blend_mode((void*)-1);
    restart_motion(0.0f, color, -1);
    FieldRigidBody::reload();
    set_model_draw_flag(transform);

    if (unk590_1)
    {
        position.y += 100000.0f;

        FieldPairAt08* pair = static_cast<FieldPairAt08*>(unk448);

        if (pair != 0)
        {
            pair->unk08 = 0;
            pair->unk09 = 0;
        }
    }

    if (unk588 != 0)
    {
        unk588->unk18 = transform;
        g_update_list->append_node(unk588, -1);
    }

    return 1;
}

/** Word at offset 0x1E0 of the current field object, whose bit 7 adds 0x200 to an actor's setting mask. */
struct FieldObjectFlags1E0
{
    u8 unk00[0x1E0];
    u32 flags;
};

/**
 * @brief Find the named transform in the current field object's entries.
 * @param current Current field object.
 * @param name Entry name.
 * @return The transform, or null.
 */
static inline FieldNamedTransform24BE00* find_named_transform(FieldActor* current, const char* name)
{
    return static_cast<FieldNamedTransform24BE00*>(lib_find_named_entry(static_cast<LibEntryManager*>(current->scene), name));
}

/**
 * @brief Bind a named resident object and its settings.
 * @param name Object name.
 * @param first First scalar setting.
 * @param mask Setting mask.
 * @param duration Duration setting.
 * @return One when found, zero otherwise.
 */
s32 FieldNamedActor::bind_resident_object(const char* name, float first, u32 mask, float duration)
{
    strncpy_guess(unk4c4, name, 0x10);
    unk4c4[16] = 0;
    FieldActor* current = current_field_object();
    FieldNamedTransform24BE00* entry = find_named_transform(current, unk4c4);
    FieldNameRecord24BE00* record = find_name_record(reinterpret_cast<FieldNameGroup24BE00**>(current->shape_channel));

    if (entry == 0 || record == 0)
    {
        return 0;
    }

    position = entry->unk20;
    rotation = entry->unk30;
    scale = entry->unk40;
    bind_source(entry, record, *reinterpret_cast<void**>(current_field_object()->shape_channel), first);
    unk578 = duration;
    unk574 = duration;
    mask |= (reinterpret_cast<FieldObjectFlags1E0*>(current)->flags & 0x80) ? 0x200 : 0;
    reinterpret_cast<FieldStateCB100*>(this)->func_002CB100(mask);
    unk58e = static_cast<FieldNameRecord24BE00*>(unk448)->unk08;
    unk58f = static_cast<FieldNameRecord24BE00*>(unk448)->unk09;
    return 1;
}

/**
 * @brief Get the actor's bounding sphere in world space.
 * @return Sphere centre, with the radius in w.
 */
FieldVec4B FieldNamedActor::func_0024BFE0()
{
    if (!static_cast<LibTransform*>(this->transform)->matrix_ready)
    {
        static_cast<LibTransform*>(this->transform)->update_transform_matrix();
    }

    LibTransform* transform = static_cast<LibTransform*>(this->transform);
    FieldVec4B sphere;
    sphere.x = transform->base_transform.m[0][3];
    sphere.y = transform->base_transform.m[1][3];
    sphere.z = transform->base_transform.m[2][3];
    sphere.w = 1.0f;
    sphere += static_cast<FieldObject24A950*>(unk448)->sphere;
    sphere.w = static_cast<FieldObject24A950*>(unk448)->sphere.w;
    return sphere;
}

FieldNamedActor::FieldNamedActor()
{
    stop_motion();
    unk574 = -1.0f;
    unk4c0 = 0;
    unk57c = 0;
    unk580 = 0;
    unk58c = 0;
    unk592 = 0;
    unk590_4 = 0;
    unk590_5 = 0;
    unk590_6 = 0;
    unk590_7 = 0;
    unk591_0 = 0;
    unk591_2 = 0;
    unk584 = -1;
    unk588 = 0;
    memset_guess(unk500, 0, sizeof(unk500));
    type_flags |= 0x800;
}

FieldNamedActorBase::~FieldNamedActorBase()
{
}

void FieldNamedActor::stop_motion()
{
    FieldRigidBody::stop_motion();
    unk590_0 = 0;
    unk590_1 = 0;
    unk590_2 = 0;
    unk590_3 = 0;
    unk591_1 = 0;
    unk58d = 0;
    unk56c = 0;
}

/** @brief Run the base handler while state bits 0 and 1 are clear. */
void FieldNamedActor::resolve_collisions()
{
    u8 flags = unk590_0 | unk590_1;

    if (flags == 0)
    {
        FieldRigidBody::resolve_collisions();
    }
}

/** @brief Run the base handler while state bits 0 and 1 are clear. */
void FieldNamedActor::step_physics()
{
    u8 flags = unk590_0 | unk590_1;

    if (flags == 0)
    {
        FieldRigidBody::step_physics();
    }
}
