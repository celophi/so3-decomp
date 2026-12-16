#include "include_asm.h"
#include "ee.h"
#include "main/resident_data.h"
#include "overlays/lib/quaternion.h"
#include "overlays/lib/vector_inlines.h"
#include "vu0.h"
#include "overlays/lib/image_capture.h"
#include "overlays/1067-00/text_0021FB80.h"
#include "overlays/1067-00/field_frame.h"
#include "overlays/1067-00/text_0022DC70.h"
#include "overlays/1067-00/text_0028E530.h"
#include "overlays/1067-00/field_packet.h"
#include "overlays/1067-00/field_class_152600.h"
#include "overlays/1067-00/text_0026EE10.h"
#include "overlays/1067-00/text_00212560.h"
#include "overlays/lib/clip_region.h"
#include "overlays/lib/transitions.h"
#include "overlays/lib/transform_owner_inlines.h"
#include "overlays/lib/transform.h"
#include "overlays/lib/camera.h"
#include "overlays/lib/scene_objects.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "overlays/1067-00/text_00257750.h"
#include "overlays/1067-00/text_0022B490.h"
#include "overlays/1067-00/text_002764D0.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "overlays/lib/transform_vu0.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/lib/depth_of_field.h"
#include "overlays/lib/color_model.h"
#include "overlays/lib/shape.h"
#include "overlays/lib/shape_vu0.h"
#include "overlays/lib/transform_inlines.h"
#include "overlays/1067-00/text_0024DE80.h"
#include "overlays/1067-00/text_002AE9E0.h"
#include "overlays/1067-00/text_001E6C50.h"
#include "overlays/1067-00/field_class_154C10.h"
#include "overlays/1067-00/field_delta.h"
#include "overlays/1067-00/text_0024C4B0.h"
#include "overlays/1067-00/field_class_1539D0.h"
#include "overlays/1067-00/vector_load_vu0.h"
#include "overlays/lib/camera_context.h"

// TODO: The transitions inline all six Lib base destructors, and so does the unit's ~LibTransformOwner copy.
#pragma inline_depth(6)




typedef struct FieldContextIndex228E0
{
    u8 unk00[0xB8];
    s32 index;
} FieldContextIndex228E0;

struct FieldObject228E0
{
    u8 unk00[0x5C8];
    u8 state;
};

struct FieldObject224E50
{
    u8 unk00[0x14];
    u32 unk14[8];
};

struct FieldObject22CC0
{
    u8 unk00[0x204];
    u32 flags;
};

struct FieldLinked22EF0
{
    u8 unk00[8];
    u8 flags;
};

struct FieldObject22EF0 : public FieldClass150EB0
{
    u8 unk3c0[0x294];
    FieldLinked22EF0* unk654;
};

typedef struct FieldContext10Object22CC0
{
    u8 unk00[0x24];
    u32 value;
} FieldContext10Object22CC0;

typedef struct FieldContext22CC0
{
    u8 unk00[0x10];
    FieldContext10Object22CC0* unk10;
    u8 unk14[0x28];
    struct FieldClass150060* unk3C;
} FieldContext22CC0;


typedef struct FieldOwner29310
{
    u8 unk00[0x5C4];
    void* linked;
} FieldOwner29310;

typedef struct FieldContext29310
{
    u8 unk00[0x38];
    FieldOwner29310* owner;
} FieldContext29310;

extern "C" s32 func_00202310(void* object);

extern "C" void func_4CEE30(float* vector);

extern "C" void func_42AEC0(LibModel* model);

extern "C" void func_42B000(LibModel* model);

/** Partial scene entry metadata: the entry kind. */
struct LibEntryMetadata
{
    u8 unk00[0xF];
    u8 kind;
};

/** Partial FieldListObject subclass with vtable D_152320 in main data. */
class FieldClass152320 : public FieldListObject
{
public:
    FieldClass152320()
    {
        pending = 0;
        count = 0;

        for (s32 i = 0; i < 4; i++)
        {
            models[i] = 0;
        }
    }

    virtual ~FieldClass152320();

    /**
     * @brief Report this object's default list kind.
     * @return Always 14.
     */
    virtual s32 get_default_list_kind();

    /** @brief Reapply the models' draw setup once while the owner allows it, then clear the request. */
    virtual void update();

    LibModel* models[4];
    FieldClass150F90* owner;
    s8 count;
    u8 pending : 1;
    u8 four_registers : 1;
    u8 unk29_2_7 : 6;
    u8 unk2a[2];
};

FieldClass152320::~FieldClass152320()
{
}

s32 FieldClass152320::get_default_list_kind()
{
    return 14;
}

void FieldClass152320::update()
{
    if (pending && (owner->unk8c_5 ? false : true))
    {
        for (s32 i = 0; i < count; i++)
        {
            if (four_registers)
            {
                func_42AEC0(models[i]);
            }
            else
            {
                func_42B000(models[i]);
            }
        }
    }

    pending = 0;
}

/**
 * @brief Play the owner's stored motion at the given speed, then copy the motion index to the owner.
 * @param arg Pointer to the playback speed.
 */
void FieldClass152340::func_001DDB30(void* arg)
{
    FieldClass152350* actor = owner;
    FieldClass1502E0* motion = actor->unk3a0;

    if (unk0a != -1)
    {
        u16 flags = 4;

        if (unk0c_0)
        {
            flags |= 3;
        }

        float speed = *static_cast<float*>(arg);
        motion->func_001E8E00((unk08 << 16) | actor->unk3ac, flags, speed, speed, 0.0f, 1.0f, -1.0f);
    }

    owner->unk6d0 = unk0a;
}

/**
 * @brief Raise the movement state to 2 (from 0) or 3 once the speed reaches 0.3, unless the actor is held.
 * @param state Movement state word.
 */
void FieldClass152350::func_00203500(s32* state)
{
    if (unk3bb_2)
    {
        return;
    }

    if (*state == 0)
    {
        if (!(unk564 < 0.3f))
        {
            *state = 2;
        }
    }
    else if (!(unk564 < 0.3f))
    {
        *state = 3;
    }
}

/**
 * @brief Run the base handler, then give both attached models the actor's blend mode and color modulation.
 * @param arg Argument passed to the base handler.
 */
void FieldClass152350::func_00204EC0(void* arg)
{
    FieldClass152F00::func_00204EC0(arg);

    LibClass1788B0** models = unk5f0;

    for (s32 i = 0; i < 2; i++)
    {
        if (models[i])
        {
            models[i]->set_blend_mode(unk88);
            models[i]->LibColorModel::set_color_modulation(0, reinterpret_cast<const LibVector4*>(&unk50));
        }
    }
}

/**
 * @brief Set the object's unk50 w to one, then run its slot 0x34 handler with no argument.
 * @param object Field object to reset.
 */
extern "C" void func_0021FE90(FieldClass150F90* object)
{
    object->unk50.w = 1.0f;
    object->func_00204EC0(0);
}

/**
 * @brief Apply the enable state to the scene, re-arming the actor's effect when enabled; the two attached
 * models stay hidden either way.
 * @param enable Whether the actor's scene is enabled.
 */
void FieldClass152350::func_002042A0(u8 enable)
{
    if (!unk7c)
    {
        return;
    }

    if (!enable)
    {
        FieldClass152F00::func_002042A0(enable);
    }
    else if (!unk6d2_6)
    {
        func_00220150(unk6d2_7);
    }

    LibClass1788B0** models = unk5f0;

    for (s32 i = 0; i < 2; i++)
    {
        if (models[i])
        {
            models[i]->draw_flags |= LIB_DRAW_HIDDEN;
        }
    }
}

/**
 * @brief Apply the enable setting, then refresh the attached models and list.
 * @param actor Receiver whose state is updated.
 * @param enable True to enable the receiver.
 * @param update Nonzero to store the setting on the receiver.
 */
extern "C" void func_0021FFA0(FieldClass152350* actor, bool enable, s32 update)
{
    func_00232100(reinterpret_cast<FieldObject2320D0*>(actor), enable, update);

    if (enable)
    {
        if (!actor->unk6d2_6)
        {
            actor->func_00220150(actor->unk6d2_7);
        }

        if (actor->unk7c)
        {
            for (LibTransformOwner* entry = static_cast<LibTransformOwner*>(
                     lib_find_renderable_entry(static_cast<LibEntryManager*>(actor->unk7c), 0));
                 entry != 0;
                 entry = static_cast<LibTransformOwner*>(
                     lib_find_next_renderable_entry(static_cast<LibEntryManager*>(actor->unk7c), entry)))
            {
                if (entry->type_id == 0x120)
                {
                    entry->draw_flags |= LIB_DRAW_HIDDEN;
                }
            }
        }

        if (actor->unk548)
        {
            static_cast<FieldClass150F90*>(actor->unk548)->func_002042A0(0);
        }
    }
    else if (actor->unk6d2_6)
    {
        actor->unk6d2_6 = 0;
        actor->unk6d2_4 = actor->unk6d2_7;
    }

    LibClass1788B0** models = actor->unk5f0;

    for (s32 i = 0; i < 2; i++)
    {
        if (models[i])
        {
            models[i]->draw_flags |= LIB_DRAW_HIDDEN;
        }
    }
}

void func_00220150(void* object, s32 flag)
{
    FieldObject220150* state = static_cast<FieldObject220150*>(object);

    if (state->unk6D3_2 == 0)
    {
        state->unk6D2_6 = 1;
        state->unk6D2_7 = flag;
        state->value = 5.0f;
    }
}

/**
 * @brief Knock the actor back: store the target and duration, reset its state and motion, and play the hit sound.
 * @param actor Actor to knock back.
 * @param position Knock-back target.
 * @param duration Knock-back duration.
 */
extern "C" void func_002201B0(FieldClass152350* actor, const FieldVec4A* position, float duration)
{
    actor->unk610 = *position;
    actor->unk608 = duration;
    actor->unk3b4 = 0xFF;
    actor->unk1f0 = 0.0f;

    if (actor->unk384)
    {
        actor->unk384->func_001DD730();
    }

    actor->func_00202580();
    actor->unk3a0->func_001E8E00(actor->unk3ac | 0x320000, 0, 0.0f, 0.0f, 0.0f, 1.0f, -1.0f);
    FieldClass1502E0* motion = actor->unk3a0;
    motion->unk94 = -2;
    motion->unk88 = 0;
    FieldClass155690* sound = new (0) FieldClass155690;

    if (sound)
    {
        func_0027A550(reinterpret_cast<FieldState2A550*>(sound), -1, reinterpret_cast<const FieldSource2A550*>(actor), 0,
                      (g_field_context_ref->context->update_count & 1) + 0x148, 0x7F, 0, 0);
        reinterpret_cast<FieldClass1557B0*>(g_field_context_ref->context->unk58)->append_node(sound, -1);
    }
}

/**
 * @brief Test whether the object may act now: the base test passes and the field has a current object.
 * @return True when it may.
 */
bool FieldClass152350::func_00204420()
{
    if (!FieldClass152F00::func_00204420())
    {
        return false;
    }

    return g_field_context_ref->context->unk08->current_object ? true : false;
}

/**
 * @brief Check whether the actor may act on the field action button now.
 * @param actor Field actor.
 * @param confirm Nonzero to only check the conditions; zero also needs the button and calls func_001E95B0.
 * @return 1 when allowed (or func_001E95B0's result), otherwise 0. A pending one-shot block is cleared and
 * returns 0.
 */
extern "C" s32 func_00220630(FieldClass152350* actor, s32 confirm)
{
    if (actor->unk6d3_1 && !confirm)
    {
        actor->unk6d3_1 = false;
        return 0;
    }

    ResidentContext* context = g_field_context_ref->context;
    ResidentContextObject38* flags = context->unk38;
    ResidentContext08* loader = context->unk08;

    if (!loader)
    {
        return 1;
    }

    if (!loader->current_object)
    {
        return 1;
    }

    if (!(static_cast<FieldClass154C10*>(loader->current_object)->unk1e0 & 0x1000))
    {
        FieldOwner24E860* target = reinterpret_cast<FieldOwner24E860*>(loader->unke0);

        if (!target)
        {
            return 0;
        }

        if (!func_0024E830(target))
        {
            return 0;
        }
    }

    if (g_field_context_ref->context->unkde_4)
    {
        return 0;
    }

    if (!func_00217600(flags, 0x4E9) && !func_00217600(flags, 0x80F) && !func_00217600(flags, 0x810))
    {
        return 0;
    }

    if (confirm)
    {
        return 1;
    }

    if (func_002B0BC0(reinterpret_cast<FieldFlagOwner2B0BC0*>(g_field_context_ref->context)) ||
        g_field_context_ref->context->unkde_3 ||
        // TODO: The 0xFFFF does nothing to a u16, but without it the button bits load after the mask. I think the
        // original read the held buttons through a macro.
        !(reinterpret_cast<FieldInputState*>(g_field_context_ref->context->input)->button_masks[4] &
          (g_field_context_ref->unk04->unk06 & 0xFFFF)))
    {
        return 0;
    }

    return func_001E95B0(0);
}

extern "C" u8 D_001B6288;

extern "C" u8 D_001B628C;

/**
 * @brief Bind an entry handle and copy its name, unless the handle is the one already excluded.
 * @param object Receiver.
 * @param handle Entry handle to bind.
 * @param flags Flags retained with the handle.
 * @param scale Scalar retained with the handle.
 * @return One when bound, zero when the handle is excluded.
 */
extern "C" s32 func_00225700(void* object, void* handle, u32 flags, float scale);

/**
 * @brief Test whether a sphere moved by the actor's transform touches the record of an earlier shape hit.
 * @param actor Actor whose transform moves the sphere.
 * @param sphere Aligned sphere: centre in xyz, radius in w.
 * @param hit Copy of the shape test result that found the record.
 * @return Whether the sphere touches the record.
 */
extern "C" bool func_00222D20(FieldClass152350* actor, const LibVector4* sphere, const LibShapeTestResult1C* hit);

/**
 * @brief Test whether any of a vector's first three components is nonzero.
 * @param vector Vector to test.
 * @return True when x, y or z is nonzero.
 */
static inline bool is_nonzero_xyz(const FieldVec4A& vector)
{
    return vector.x != 0.0f || vector.y != 0.0f || vector.z != 0.0f;
}

/**
 * @brief Pick the ground entry under the player. Once the player has kept moving into a kind-3 shape for 30 ticks,
 *        start the edge action for the side of the shape's record the player is on and keep a copy of the contact.
 * @param player Player receiver.
 */
extern "C" void func_002207F0(FieldClass152350* player)
{
    FieldClass151640* shape = static_cast<FieldClass151640*>(
        static_cast<FieldClass151510*>(g_field_context_ref->context->unk08->current_object)->unkA8);

    if (shape && shape->func_001DDCD0()->unk00)
    {
        D_001B6288 = 0xFF;
        D_001B628C = 0xFF;
        FieldVec4A query = player->unk20;
        query.y -= 30.0f;
        void* entry = func_0020CC50(shape, &query);

        if (entry)
        {
            func_00225700(g_field_context_ref->context->unk14, entry, 4, 45.0f);
        }
    }

    memset_guess(&player->unk220, 0, sizeof(player->unk220));
    player->FieldClass152430::func_00227CC0();

    if (player->unk220.owner && !player->func_002039C0() && is_nonzero_xyz(player->unk1a0) &&
        player->unk220.owner->unk0b == 3 && !player->unk220.record->unk0c.unk00_0_3)
    {
        float ticks = g_frame_ticks;
        player->unk5e4 += ticks;

        if (player->unk5e4 >= 30.0f && player->unk5ec)
        {
            FieldShapeRecord20* record = player->unk220.record;
            LibTransform* transform = reinterpret_cast<LibTransform*>(player->unk220.owner->unk04);

            if (!transform->matrix_ready)
            {
                transform->update_transform_matrix();
            }

            LibMatrix44Value matrix;
            vu0_start_microprogram_2d0_vf1_vf4(transform->get_transform_matrix());
            vu0_wait_microprogram();
            vu0_store_vf1_vf4(&matrix);
            FieldVec4B local;
            func_00433730(&matrix, &player->unk20, &local);
            const FieldVec4B& offset = reinterpret_cast<const FieldVec4B&>(record->unk10);
            local -= offset;

            if (!(local.x < -record->unk00) && local.x <= record->unk00)
            {
                FieldVec4A direction;
                LibVector4 sphere;

                if (local.z > 0.0f)
                {
                    player->unk3a0->func_001E8E00(player->unk3ac | 0x340000, 4, 0.0f, 0.0f, 0.0f, 1.0f, -1.0f);
                    player->unk6d0 = 0;
                    player->unk6d2_0 = 0;
                    // TODO: Taking the temporary's address is what gives the game's stack slot and register-held address
                    // here.
                    const FieldVec4A* forward = &FieldVec4A(0.0f, 0.0f, -1.0f, 1.0f);
                    direction = *forward;
                }
                else
                {
                    set_vector(&sphere, 0.0f, 80.0f, 30.0f, 30.0f);

                    u8 touching =
                        func_00222D20(player, &sphere, reinterpret_cast<const LibShapeTestResult1C*>(&player->unk220));

                    if (!touching)
                    {
                        return;
                    }

                    player->unk3a0->func_001E8E00(player->unk3ac | 0x380000, 7, 0.0f, 0.0f, 0.0f, 1.0f, -1.0f);
                    player->unk6d0 = 1;
                    player->unk6d2_0 = 1;
                    // TODO: Taking the temporary's address is what gives the game's stack slot and register-held address
                    // here.
                    const FieldVec4A* forward = &FieldVec4A(0.0f, 0.0f, -1.0f, 1.0f);
                    direction = *forward;
                    FieldChannelVolume& volume = static_cast<FieldClass153570*>(player->unkA8)->volume;
                    FieldVec4B* spheres = volume.spheres;
                    float depth = ee_abs(local.z);
                    depth += 30.0f + (record->unk08 + spheres[0].w);
                    player->unk6b0 = depth;
                }

                player->func_002042A0(0);
                matrix = func_004CE930(reinterpret_cast<const FieldVec4B&>(transform->orientation));
                func_00433730(&matrix, &direction, &direction);
                func_004CF640(&direction.x);
                direction.w = 0.0f;
                func_00227740(player, reinterpret_cast<const FieldVec4B*>(&direction), 0.25f);
                player->unk6c0 = direction;
                player->unk204 |= 0x200;
                player->unk204 &= ~0x200000;

                if (player->unk5ec)
                {
                    player->unk5e8 = player->unk5ec->translation.y;
                }
                else
                {
                    player->unk5e8 = 0.0f;
                }

                player->unk650 = player->unk220;
                FieldShapeOwner18* owner = player->unk650.owner;
                owner->unk08[0] = owner->unk08[0] & ~2;
                player->unk6d2_1 = 0;
                player->unk6d2_2 = 0;
            }
            else
            {
                player->unk5e4 = 0.0f;
            }
        }

        return;
    }

    player->unk5e4 = 0.0f;
}

extern u8 D_3013A0[];

/** Object the actor keeps in a numbered slot, with its vtable pointer after 0x14 bytes of data. */
class FieldSlotObject220DB0
{
public:
    u8 unk00[0x14];

    /**
     * @brief Apply the two scalars.
     * @param first First scalar.
     * @param second Second scalar.
     */
    virtual void func_slot08(float first, float second);
};

/**
 * @brief Drop the motion list's current node and release its two blend nodes.
 * @param motion Motion list to clear.
 */
static inline void clear_motion_nodes(FieldClass1502E0* motion)
{
    motion->unk7c = 0;

    for (s32 i = 0; i < 2; i++)
    {
        if (motion->unk80[i])
        {
            motion->unk80[i]->func_001DD7B0();
            motion->unk80[i] = 0;
        }
    }
}

/**
 * @brief Set the motion list's looping animation target and rebind the current node's channel to it.
 * @param motion Motion list to update.
 * @param target Animation target.
 */
static inline void bind_motion_target(FieldClass1502E0* motion, u32 target)
{
    motion->unk8c = target;
    motion->unkb4 |= 0x100;
    FieldClass150280* node = motion->unk7c;

    if (node && motion->unk8c)
    {
        if (node->unk14 && motion->unk8c)
        {
            node->unk28 = lib_animation_find_channel(node->unk14, reinterpret_cast<const void*>(motion->unk8c), 10, 0);
        }
        else
        {
            node->unk28 = 0;
        }
    }
}

/**
 * @brief Clear the shadow track's flag, list and saved keys.
 * @param shadow Shadow track to clear.
 */
static inline void clear_shadow(FieldClass15B890* shadow)
{
    shadow->unk9e_0 = 0;
    shadow->func_001DD730();
    delete[] shadow->unk98;
    shadow->unk98 = 0;
    shadow->func_002DDA70();
}

/**
 * @brief Reset the look-at helper to its defaults, with no target and no head or spine entry.
 * @param look Look-at helper to reset.
 */
static inline void reset_look_at(FieldLookAt588* look)
{
    look->head = 0;
    look->spine = 0;
    look->index = 0;
    look->mode = 1;
    look->flags = 0;
    look->unk5c = 0.0f;
    look->unk58 = 0.0f;
    look->unk60 = 1.0f;
    look->unk64 = 1.0f;
    look->unk6e_0 = 0;
    look->unk6e_1 = 0;
    look->unk6e_2 = 0;
    look->unk50 = 500.0f;
    look->unk10.set(FieldVec4A(0.0f, 0.0f, 1.0f, 1.0f));
    look->unk20.set(FieldVec4A(0.0f, 0.0f, 1.0f, 1.0f));
    look->unk30.set(FieldVec4A(0.0f, 0.0f, 1.0f, 1.0f));
    look->unk40 = 0;
}

/**
 * @brief Reset the player's look-at helper, when it has one, and point it back at the player.
 * @param player Player whose helper to reset.
 */
static inline void restart_look_at(FieldClass152350* player)
{
    if (player->unk588)
    {
        reset_look_at(static_cast<FieldLookAt588*>(player->unk588));
        func_0028F690(static_cast<FieldLookAt588*>(player->unk588), player);
    }
}

// TODO: The game calls the look-at reset's vector helpers here instead of inlining them while the vector copies
// stay inline, which only an inline depth of two with the reset nested in another helper reproduces.
#pragma push
#pragma inline_depth(2)
/**
 * @brief Put the player back in its default state: clear its motion vectors and flags, the foot placement, the blend,
 * the shadow track and the motion list, then, with a model, reset the look-at helper and the slot objects.
 * @param player Player to reset.
 * @param keep Nonzero to keep the current hold flag and counters.
 */
extern "C" void func_00220DB0(FieldClass152350* player, s32 keep)
{
    player->unk180 = FieldVec4A(0.0f, 0.0f, 0.0f, 1.0f);
    player->unk190 = FieldVec4A(0.0f, 0.0f, 0.0f, 1.0f);
    player->unk1a0 = FieldVec4A(0.0f, 0.0f, 0.0f, 1.0f);
    player->unk1c0 = FieldVec4A(0.0f, 0.0f, 0.0f, 1.0f);
    player->unk620 = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    player->unk3a4 = 0.0f;
    player->unk3a8 = 0;
    player->unk630 = 1.0f;
    player->unk634 = 1.0f;
    player->unk1f8 = 1.0f;
    player->unk568 = 20.0f;
    player->unk63c = 0;
    player->unk640 = 16.0f;
    player->unk638 = 0.0f;
    player->unk390 = player->unk30;
    player->unk3b4 = 0;
    player->unk388 = D_3013A0;
    player->unk6d2_3 = 0;
    player->unk5c0 = -1;

    FieldResourceDescriptor* resource = &D_303CB0[g_field_context_ref->context->unk08->unkb8];

    if (!resource->auxiliary_file_offset)
    {
        player->unk5c8 = 1;
    }
    else
    {
        player->unk5c8 = 9;
    }

    player->unk4a5_3 = 1;
    player->unk4a5_4 = 1;
    player->unk50.w = 1.0f;
    player->func_00204EC0(0);

    if (!keep)
    {
        player->func_00220150(0);
    }
    else
    {
        player->func_00220150(player->unk6d2_7);
    }

    func_00203F30(player, 1);

    if (player->unk57c)
    {
        static_cast<FieldFootPlacement*>(player->unk57c)->unka4 = 0.0f;
    }

    if (player->unk580)
    {
        static_cast<FieldFootPlacement*>(player->unk580)->unka4 = 0.0f;
    }

    if (!keep)
    {
        player->unk5c9 = 0;
        player->unk5ca = 0;
        player->unk5c6 = 0;
        player->unk5c5 = 0;
        player->unk5c4 = 0;
    }

    player->unk600 = 0;

    if (player->unk584)
    {
        func_0028F8F0(player->unk584, 1.0f, 0.0f, 4);
    }

    func_00226CC0(player, 0, 0, 0, false);
    memset_guess(&player->unk650, 0, sizeof(player->unk650));
    player->func_00203A30();
    // TODO: Taking the temporary's address is what gives the game's stack slot order here.
    const FieldVec4A* one = &FieldVec4A(1.0f, 1.0f, 1.0f, 1.0f);
    reinterpret_cast<FieldVec4B&>(player->unk50) = *one;
    player->func_00204EC0(0);
    player->unk204 &= ~0x1928034B;
    func_002040E0(player, 0.0f);

    if (player->unk144)
    {
        clear_shadow(static_cast<FieldClass15B890*>(player->unk144));
    }

    if (player->unk3a0)
    {
        clear_motion_nodes(player->unk3a0);

        FieldClass150280* node = player->unk3a0->unk7c;

        if (node)
        {
            node->unk5c = 1;
            node->unk50 = 0;
        }

        player->unk3a0->func_001E8E00(player->unk3ac, 4, 0.0f, 0.0f, 0.0f, 1.0f, -1.0f);
        bind_motion_target(player->unk3a0, player->unk380);
        player->unk3a0->unkb4 &= ~0x200;
    }

    if (player->unk7c)
    {
        restart_look_at(player);

        func_004728A0(static_cast<LibEntryManager*>(player->unk7c),
                      static_cast<FieldClass152410*>(g_field_context_ref->context->unk14)->unk308->fog_enabled, 0);

        for (s32 i = 0; i < 6; i++)
        {
            if (player->unk5a4[i])
            {
                static_cast<FieldSlotObject220DB0*>(player->unk5a4[i])->func_slot08(0.0f, 0.0f);
            }
        }

        for (s32 i = 0; i < 4; i++)
        {
            if (player->unk590[i])
            {
                static_cast<FieldSlotObject220DB0*>(player->unk590[i])->func_slot08(0.0f, 0.0f);
            }
        }

        player->func_00204370(1, 1);
    }
}
#pragma pop

extern "C" FieldShapeRecord20* D_001B6438;

/**
 * @brief Run FieldClass152F00's query handler; the player overrides it while the field allows normal play.
 * @param actor Actor receiver.
 * @param channel Actor's channel.
 * @param other Shape the actor is tested against.
 * @param position Actor position.
 * @param offset Requested move.
 * @param out Receives the move that was free.
 * @param target In: actor to push. Out: actor touched.
 * @return Zero when blocked, one when free.
 */
extern "C" s32 func_00232AE0(FieldClass152F00* actor, FieldClass154D20* channel, FieldClass1515D0* other,
                             const FieldVec4A* position, const FieldVec4A* offset, FieldVec4A* out,
                             FieldClass152430** target);

/**
 * @brief Test whether an actor is held (bit 0x40000 at offset 0x204).
 * @param actor Actor to test.
 * @return One when held, otherwise zero.
 */
static inline s32 is_held(const FieldClass152430* actor)
{
    if (actor->unk204 & 0x40000)
    {
        return 1;
    }

    return 0;
}

/**
 * @brief Push an actor along the player's facing when it is pushable and either held or in state 2.
 * @param player Player doing the push.
 * @param actor Actor to push.
 */
static inline void push_actor(FieldClass152350* player, FieldClass152430* actor)
{
    if (!(actor->unk78 & 8))
    {
        return;
    }

    u8 held = is_held(actor);

    if (held || static_cast<FieldClass152F00*>(actor)->unk5c4 == 2)
    {
        FieldVec4B direction = reinterpret_cast<const FieldVec4B&>(player->unk1c0);
        direction.w = 1.0f;
        func_004CF640(&direction.x);
        func_00232A60(static_cast<FieldClass152F00*>(actor), &direction);
    }
}

/**
 * @brief Test a move against a shape; when it is blocked, try headings up to 70 degrees either side in 7-degree
 *        steps and take the first one that is free.
 * @param player Player receiver.
 * @param channel Player's channel.
 * @param other Shape the player is tested against.
 * @param position Player position.
 * @param offset Requested move; only x and z are used.
 * @param out Receives the free move that was found.
 * @param target In: actor to push. Out: actor touched, or null.
 * @return Zero when a move was found or the player is blocked, one when the move is free.
 */
extern "C" s32 func_00221450(FieldClass152350* player, FieldClass154D20* channel, FieldClass1515D0* other,
                             const FieldVec4A* position, const FieldVec4A* offset, FieldVec4A* out,
                             FieldClass152430** target)
{
    u8 blocked;

    if (g_field_context_ref->context->unk38->unk4c8_0)
    {
        return func_00232AE0(player, channel, other, position, offset, out, target);
    }

    FieldListOwner94* list = reinterpret_cast<FieldListOwner94*>(player->owner);
    FieldClass152430* actor = *target;

    if (actor)
    {
        push_actor(player, actor);
    }

    float heading;
    float length = offset->z * offset->z + offset->x * offset->x;

    if (length == 0.0f)
    {
        return 0;
    }

    length = ee_sqrt_in_place(length);

    if (!(length <= 30.0f))
    {
        return 0;
    }

    LibVector4 point;
    LibVector4 saved[12];
    heading = func_00142148(offset->z, offset->x);
    // TODO: The whole 0x60 bytes are copied here, so I think D_0050CB30 is really a FieldShapeContact60.
    const FieldShapeContact60& last = reinterpret_cast<const FieldShapeContact60&>(D_0050CB30);
    FieldShapeContact60 hit = last;
    FieldClass152430* found = 0;
    FieldVec4A move(0.0f, 0.0f, 0.0f, 1.0f);
    float step = 0.0f;

    while (step < 1.22173059f)
    {
        step += 0.122173056f;

        for (s32 side = 0; side < 2; side++)
        {
            float angle;

            if (side == 0)
            {
                angle = heading + step;

                if (!(angle < 6.2831855f))
                {
                    angle -= 6.2831855f;
                }
            }
            else
            {
                angle = heading - step;

                if (angle < 0.0f)
                {
                    angle += 6.2831855f;
                }
            }

            move.x = length * lib_cosine_degree9(angle);
            move.z = length * lib_sine_degree9(angle);
            vu0_save_vf1_vf9(saved);
            point.x = position->x + move.x;
            point.y = position->y + move.y;
            point.z = position->z + move.z;
            point.w = position->w;
            point.w = 1.0f;
            static_cast<LibTransform*>(player->unk80)->set_translation_vector(&point);
            static_cast<LibTransform*>(player->unk80)->update_transform_matrix();
            mark_transpose_current(static_cast<LibTransform*>(player->unk80));
            D_001B656C = D_001B6438;
            D_001B6570 = other->unk00->prefix.unk0c;
            blocked = func_0045EBD0(hit.owner, reinterpret_cast<FieldShapeOwner18*>(other->unk00 + 1));

            if (!blocked)
            {
                blocked = func_0020D330(channel, other);

                if (!blocked)
                {
                    found = player;
                    blocked = func_001DDD30(list, &found);

                    if (blocked)
                    {
                        push_actor(player, found);
                    }
                    else
                    {
                        found = 0;
                    }
                }
            }

            vu0_restore_vf1_vf9(saved);

            if (!blocked)
            {
                *out = move;
                break;
            }
        }

        if (!blocked)
        {
            break;
        }
    }

    if (blocked)
    {
        *target = found;
        return 0;
    }

    *target = 0;
    vu0_save_vf1_vf9(saved);
    blocked = func_0020D330(channel, other);

    if (!blocked)
    {
        found = player;

        if (func_001DDD30(list, &found))
        {
            *target = found;
            blocked = 1;
        }
    }

    vu0_restore_vf1_vf9(saved);

    if (blocked)
    {
        return 0;
    }

    return 1;
}

/**
 * @brief Pass the actor's display offset and a packet word built from its key to the field display.
 * @param actor Actor receiver.
 */
extern "C" void func_00227090(FieldClass152430* actor);

static inline bool object_list_end(const FieldClass150060* list, const FieldClass150060* node)
{
    if (list == node)
    {
        return true;
    }

    return false;
}

static inline FieldVec4A difference(const FieldVec4A& first, const FieldVec4A& second)
{
    FieldVec4A result = first;
    result.x -= second.x;
    result.y -= second.y;
    result.z -= second.z;
    return result;
}

static inline float planar_length(FieldVec4A offset)
{
    float squared = offset.x * offset.x + offset.z * offset.z;
    return ee_sqrt_in_place(squared);
}

/**
 * @brief Find the first live actor touching the player and fire its contact handler.
 * @param player Player actor.
 * @return 1 when an actor was touched, otherwise 0.
 */
extern "C" s32 func_00221A70(FieldClass152350* player)
{
    FieldClass150060* list = reinterpret_cast<FieldClass150060*>(g_field_context_ref->context->unk04);

    if (*reinterpret_cast<s32*>(reinterpret_cast<u8*>(list) + 0xC) == 1)
    {
        return 0;
    }

    FieldClass150060* link = list;

    for (;;)
    {
        link = link->unk08;

        if (!link)
        {
            break;
        }

        if (object_list_end(list, link))
        {
            break;
        }

        FieldClass152430* actor = static_cast<FieldClass152430*>(link);
        u32 flags = actor->unk78;

        if (!(flags & 0x2) || (flags & 0x10))
        {
            continue;
        }

        if (!actor->func_00204420() || !(actor->unk90 <= -2.0f) || !actor->unk200)
        {
            continue;
        }

        bool touch = false;

        if (actor->unk78 & 0x20)
        {
            if (!(player->unk638 <= 0.0f) || (player->unk204 & 0x200))
            {
                continue;
            }

            if (static_cast<FieldClass152FE0*>(actor)->unk69f_0)
            {
                touch = true;
            }
        }

        if (!touch)
        {
            float height = actor->unkA4;
            const FieldVec4A* position = &actor->unk20;

            if (player->unk20.y < actor->unk20.y - height || !(player->unk20.y - player->unkA4 <= actor->unk20.y))
            {
                continue;
            }

            float distance = planar_length(difference(*position, player->unk20));
            float radius = actor->unkA0;
            distance -= player->unkA0 + 1.2f * radius;

            if (!(distance <= 0.0f))
            {
                continue;
            }
        }
        else
        {
            if (!actor->unkA8)
            {
                continue;
            }

            D_001B6288 = 0xFF;
            D_001B628C = 0xFF;
            FieldClass154D20* shape = actor->unkA8;

            if (!func_0045F5A0(player->unkA8->func_001DDCD0(), shape))
            {
                continue;
            }
        }

        func_00227090(actor);

        if (D_001B6428)
        {
            D_001B6428->unk48 = 5.0f;
        }

        return 1;
    }

    return 0;
}

/**
 * @brief Return a vector's xyz length.
 * @param vector Vector to measure.
 * @return Length.
 */
static inline float vector_length(const FieldVec4A* vector)
{
    FieldVec4A length;
    vu0_length_xyz(&length, vector);
    return length.x;
}

/**
 * @brief Test the actor's motion flags.
 * @param actor Actor to test.
 * @param mask Flag bits.
 * @return One when any of the bits is set.
 */
static inline u8 field_motion_flag(const FieldClass152430* actor, u32 mask)
{
    return (actor->unk204 & mask) ? 1 : 0;
}

/** Nearest actor found so far and its distance from the player. */
struct FieldActionTarget
{
    FieldClass152430* actor;
    float distance;
    u8 unk08;
};

extern "C" void func_00256C20(FieldClass1539D0* actor, u8 short_wait);

/**
 * @brief Read the word after a list's links.
 * @param list List to read.
 * @return List state.
 */
static inline s32 list_state(const void* list)
{
    return *reinterpret_cast<const s32*>(reinterpret_cast<const u8*>(list) + 0xC);
}

/**
 * @brief Run the nearest actor the player can act on: start its event or its script, and turn the player to it.
 * @param player Player actor.
 */
extern "C" void func_00221CE0(FieldClass152350* player)
{
    if (g_field_context_ref->context->unkde_3)
    {
        return;
    }

    if (field_motion_flag(player, 0x200))
    {
        return;
    }

    FieldClass150060* list = reinterpret_cast<FieldClass150060*>(g_field_context_ref->context->unk04);

    if (list_state(list) == 1)
    {
        return;
    }

    FieldActionTarget nearest;
    FieldVec4A view = difference(static_cast<FieldClass152410*>(g_field_context_ref->context->unk14)->unk30.unk10,
                                 static_cast<FieldClass152410*>(g_field_context_ref->context->unk14)->unk250.unk10);
    FieldVec4A player_head;
    LibMatrix44Value player_matrix;
    LibMatrix44Value player_inverse;
    float range = vector_length(&view);

    if (range < 1000.0f)
    {
        range = 100.0f;
    }
    else if (range > 2000.0f)
    {
        range = 150.0f;
    }
    else
    {
        range = 100.0f + 0.05f * (range - 1000.0f);
    }

    nearest.actor = 0;
    nearest.distance = 3.4028235e38f;
    nearest.unk08 = 0;
    FieldClass150060* link = list;
    bool prepared = false;

    for (;;)
    {
        link = link->unk08;

        if (!link)
        {
            break;
        }

        if (object_list_end(list, link))
        {
            break;
        }

        FieldClass152430* actor = static_cast<FieldClass152430*>(link);
        u32 flags = actor->unk78;

        if (!(flags & 0x2) || (flags & 0x10))
        {
            continue;
        }

        if (field_motion_flag(actor, 0x40))
        {
            continue;
        }

        flags = actor->unk78;

        if (flags & 0x200)
        {
            if (static_cast<FieldClass1539D0*>(actor)->func_00257060() || static_cast<FieldClass1539D0*>(actor)->unk5f5_1)
            {
                continue;
            }
        }
        else if (!(flags & 0x8) || !actor->unk1fc)
        {
            continue;
        }

        if (!actor->unk80 || !actor->func_00204420())
        {
            continue;
        }

        LibTransform* transform = static_cast<LibTransform*>(actor->unk80);
        FieldVec4A position;
        position.x = transform->transform.m[0][3];
        position.y = transform->transform.m[1][3];
        position.z = transform->transform.m[2][3];
        position.w = 1.0f;

        float height = actor->unkA4;

        if (player->unk20.y < position.y - 0.5f * height || !(player->unk20.y - 120.0f <= position.y))
        {
            continue;
        }

        FieldVec4A offset = difference(position, player->unk20);
        float distance = offset.x * offset.x + offset.z * offset.z;
        distance = ee_sqrt_in_place(distance);
        float radius = actor->unkA0;
        distance -= 0.5f * (player->unkA0 + radius);

        if (actor->unk78 & 0x200)
        {
            if (!(distance <= 0.55f * range))
            {
                continue;
            }
        }
        else if (!(distance <= range))
        {
            continue;
        }

        if (actor->unk78 & 0x208)
        {
            LibMatrix44Value inverse(static_cast<LibTransform*>(player->unk80)->transform);
            inverse.m[0][3] = 0.0f;
            inverse.m[1][3] = 0.0f;
            inverse.m[2][3] = 0.0f;
            vu0_start_microprogram_2d0_vf1_vf4(&inverse);
            vu0_wait_microprogram();
            vu0_store_vf1_vf4(&inverse);
            FieldVec4A local;
            offset.y = 0.0f;
            offset.w = 1.0f;
            func_00433730(&inverse, &offset, &local);
            float angle = func_00142148(local.x, local.z);

            if (!(angle <= 0.7853982f) || angle < -0.7853982f)
            {
                continue;
            }
        }

        FieldClass151510* scene = static_cast<FieldClass151510*>(g_field_context_ref->context->unk08->current_object);

        if (field_motion_flag(actor, 0x4000000) && scene)
        {
            FieldClass154D20* shape = scene->unkA8;

            if (shape)
            {
                if (!prepared)
                {
                    D_001B6288 = 0xFF;
                    D_001B628C = 0xFF;
                    prepared = true;
                    player_matrix.set(*static_cast<LibTransform*>(player->unk80)->get_transform_matrix());
                    vu0_start_microprogram_2d0_vf1_vf4(&player_matrix);
                    vu0_wait_microprogram();
                    vu0_store_vf1_vf4(&player_inverse);
                    LibTransform* head = reinterpret_cast<LibTransform*>(func_00232710(reinterpret_cast<FieldObject32710*>(player)));

                    if (head)
                    {
                        player_head.x = head->base_transform.m[0][3];
                        player_head.y = head->base_transform.m[1][3];
                        player_head.z = head->base_transform.m[2][3];
                        player_head.w = 1.0f;
                        func_00433730(&player_inverse, &player_head, &player_head);
                        player_head.z += 15.0f;
                    }
                    else
                    {
                        const FieldVec4A* fallback = &FieldVec4A(0.0f, -150.0f, 15.0f, 1.0f);
                        player_head = *fallback;
                    }
                }

                FieldVec4A actor_head;
                LibMatrix44Value actor_matrix = *static_cast<LibTransform*>(actor->unk80)->get_transform_matrix();
                LibMatrix44Value actor_inverse;
                vu0_start_microprogram_2d0_vf1_vf4(&actor_matrix);
                vu0_wait_microprogram();
                vu0_store_vf1_vf4(&actor_inverse);
                LibTransform* head = 0;

                if (actor->unk78 & 0x8)
                {
                    head = reinterpret_cast<LibTransform*>(func_00232710(reinterpret_cast<FieldObject32710*>(actor)));
                }

                if (head)
                {
                    actor_head.x = head->base_transform.m[0][3];
                    actor_head.y = head->base_transform.m[1][3];
                    actor_head.z = head->base_transform.m[2][3];
                    actor_head.w = 1.0f;
                    func_00433730(&actor_inverse, &actor_head, &actor_head);
                    actor_head.z += 15.0f;
                }
                else if (actor->unk78 & 0x8)
                {
                    const FieldVec4A* fallback = &FieldVec4A(0.0f, -150.0f, 15.0f, 1.0f);
                    actor_head = *fallback;
                }
                else
                {
                    const FieldVec4A* fallback = &FieldVec4A(0.0f, -30.0f, 0.0f, 1.0f);
                    actor_head = *fallback;
                }

                FieldVec4B query[2];
                FieldVec4A point = player_head;
                point.x += 15.0f;
                actor_head.x -= 15.0f;
                func_00433730(&player_matrix, &point, &query[0]);
                func_00433730(&actor_matrix, &actor_head, &query[1]);

                if (func_0020D1A0(shape, query))
                {
                    point.x -= 30.0f;
                    actor_head.x += 30.0f;
                    func_00433730(&player_matrix, &point, &query[0]);
                    func_00433730(&actor_matrix, &actor_head, &query[1]);

                    if (func_0020D1A0(shape, query))
                    {
                        continue;
                    }
                }
            }
        }

        if (nearest.distance > distance)
        {
            nearest.distance = distance;
            nearest.actor = actor;
        }
    }

    if (nearest.actor)
    {
        if (nearest.actor->unk78 & 0x200)
        {
            FieldClass1539D0* event = static_cast<FieldClass1539D0*>(nearest.actor);
            bool in_reach;

            if (event->unk20.y + 75.0f < player->unk20.y)
            {
                in_reach = false;
            }
            else
            {
                in_reach = true;
            }

            func_00256C20(event, in_reach);

            if (in_reach)
            {
                player->unk3a0->func_001E8E00(player->unk3ac | 0x3A0000, 0, 0.0f, 0.0f, 0.0f, 1.0f, -1.0f);
                player->func_00200110(0xFF);
                FieldClass155690* sound = new (0) FieldClass155690;
                func_0027A550(reinterpret_cast<FieldState2A550*>(sound), -1, reinterpret_cast<const FieldSource2A550*>(player), 0, 0x14E, 0x7F, 0, 0);
                reinterpret_cast<FieldClass1557B0*>(g_field_context_ref->context->unk58)->append_node(sound, -1);
            }
        }
        else
        {
            nearest.actor->func_002270D0();
            player->unk204 |= 0x40;
        }

        FieldVec4B direction = nearest.actor->unk20;
        direction -= reinterpret_cast<const FieldVec4B&>(player->unk20);
        direction.y = 0.0f;
        direction.w = 0.0f;
        func_00227740(player, &direction, 0.25f);
        const FieldVec4A* still = &FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
        player->unk1c0 = *still;
        player->unk5c6 = player->unk5c4;
    }
}

void func_002227F0(void* object)
{
    func_00233660((FieldObject232640*)object);

    while (!func_00202310(object))
    {
    }
}

/**
 * @brief Destroy the actor's two attached models and its owned effect object.
 * @param object Actor whose models are released.
 */
static inline void release_attachments(FieldClass152350* object)
{
    for (s32 i = 0; i < 2; i++)
    {
        if (object->unk5f0[i])
        {
            object->unk5f0[i]->destroy();
            object->unk5f0[i] = 0;
        }
    }

    if (object->unk5f8)
    {
        lib_object_detach_owner(object->unk5f8);
        object->unk5f8->destroy();
        object->unk5f8 = 0;
    }
}

/**
 * @brief Destroy the actor's two attached models and its owned effect object.
 * @param object Actor whose models are released.
 * @param other Unused.
 */
extern "C" void func_00222840(FieldClass152350* object, void* other)
{
    release_attachments(object);
}

/**
 * @brief Select the initial state from the current resource's auxiliary file offset.
 * @param object Object whose state is set to one for a zero offset, or nine otherwise.
 */
void func_002228E0(FieldObject228E0* object)
{
    FieldContextIndex228E0* context = (FieldContextIndex228E0*)g_field_context_ref->context->unk08;
    FieldResourceDescriptor* resource = &D_303CB0[context->index];

    if (resource->auxiliary_file_offset == 0)
    {
        object->state = 1;
    }
    else
    {
        object->state = 9;
    }
}

/** Partial kind-0x1C scene entry. */
struct FieldEntry222930
{
    u8 unk00[0x220];
    float unk220;
    u8 unk224[4];
    float unk228;
};

extern "C" u8 D_001B658C;
extern "C" u8 D_001B6590;
extern LibRenderer* D_001B6598;
extern "C" const char D_31A8A8[];

/**
 * @brief Load the actor's scene, then attach a draw-setup object and up to two outline models to its kind-0x120
 * models, find its named entry and kind-0x1C entry, and pick the initial state.
 * @param actor Actor to load.
 */
extern "C" void func_00222930(FieldClass152350* actor)
{
    actor->unk6d3_0 = 0;
    D_001B658C = 1;
    D_001B6590 = 1;
    D_001B6598 = static_cast<LibRenderer*>(g_renderer);
    u8 loaded = func_002351F0(actor, actor->unk74);
    D_001B6590 = 0;
    D_001B6598 = 0;
    D_001B658C = 0;

    if (!loaded)
    {
        return;
    }

    actor->unk5f8 = reinterpret_cast<LibListObject*>(new (0) FieldClass152320());

    if (actor->unk5f8)
    {
        reinterpret_cast<FieldClass152320*>(actor->unk5f8)->owner = actor;
        g_update_list->append_node(actor->unk5f8, -1);
    }

    LibTransformOwner* entry = static_cast<LibTransformOwner*>(lib_find_renderable_entry(static_cast<LibEntryManager*>(actor->unk7c), 0));
    s32 count = 0;

    for (; entry != 0;
         entry = static_cast<LibTransformOwner*>(
             lib_find_next_renderable_entry(static_cast<LibEntryManager*>(actor->unk7c), entry)))
    {
        if (entry->type_id == 0x120)
        {
            actor->unk6d3_0 = 1;
            FieldClass152320* setup = reinterpret_cast<FieldClass152320*>(actor->unk5f8);

            if (setup && setup->count < 4)
            {
                setup->models[setup->count] = static_cast<LibModel*>(entry);
                setup->count++;
            }

            LibClass173380* model = static_cast<LibClass173380*>(entry);
            model->unk85c = 0;
            model->LibModelBase::children.unk88 = 2;

            if (count < 2)
            {
                actor->unk5f0[count] = new (0) LibClass1788B0();

                if (actor->unk5f0[count])
                {
                    LibClass1788B0* outline = actor->unk5f0[count];
                    outline->func_004C8680(static_cast<LibRenderer*>(g_renderer), model);
                    outline->unk820 = 1;
                    outline->unk59c = outline->unk820 ? 2 : 0;
                    outline->unk59d_0 = 1;
                    outline->unk860 = 4.0f;
                    outline->unk864 = 50.0f;
                    outline->unk868 = 131.0f;
                    outline->draw_flags |= 1;
                    count++;
                }
            }
        }
    }

    actor->unk8c_0 = 0;
    actor->unk5ec = static_cast<LibTransform*>(lib_find_named_entry(static_cast<LibEntryManager*>(actor->unk7c), D_31A8A8));
    actor->func_0020BE50();

    FieldContextIndex228E0* context = (FieldContextIndex228E0*)g_field_context_ref->context->unk08;
    FieldResourceDescriptor* resource = &D_303CB0[context->index];

    if (resource->auxiliary_file_offset == 0)
    {
        actor->unk5c8 = 1;
    }
    else
    {
        actor->unk5c8 = 9;
    }

    actor->unk5e0 = 0;
    s32 i;
    s32 total;
    LibManagedEntry* current;
    LibEntryManager* manager = static_cast<LibEntryManager*>(actor->unk7c);
    total = manager->header->count;
    i = 0;

    // TODO: A plain for loop gives the same code, but with the entry pointer loaded before the guard and the
    // manager, pointer and count in other registers. A guarded do-while with named locals is the only form that
    // matches.
    if (i < total)
    {
        current = manager->entries;

        do
        {
            if (current->metadata->kind == 0x1C)
            {
                actor->unk5e0 = reinterpret_cast<u32>(static_cast<LibEntryManager*>(actor->unk7c)->entries[i].handle);
                reinterpret_cast<FieldEntry222930*>(actor->unk5e0)->unk228 = 150.0f;
                break;
            }

            i++;
            current++;
        } while (i < total);
    }

    func_00203F30(actor, 1);
}

s32 func_00222CC0(FieldObject22CC0* object)
{
    FieldContext22CC0* context;
    u32 value;

    if (object->flags & 0x200)
    {
        return 0;
    }

    context = (FieldContext22CC0*)g_field_context_ref->context;
    value = context->unk10->value;

    if (value != 0)
    {
        return func_001EF150(context->unk3C, reinterpret_cast<FieldClass152430*>(object), value);
    }

    return 0;
}

/**
 * @brief Test whether a sphere moved by the actor's transform touches the record of an earlier shape hit.
 * @param actor Actor whose transform moves the sphere.
 * @param sphere Aligned sphere: centre in xyz, radius in w.
 * @param hit Copy of the shape test result that found the record.
 * @return Whether the sphere touches the record.
 */
extern "C" bool func_00222D20(FieldClass152350* actor, const LibVector4* sphere, const LibShapeTestResult1C* hit)
{
    LibTransform* transform = reinterpret_cast<LibTransform*>(static_cast<FieldShapeOwner18*>(hit->unk04)->unk04);
    D_001B6574 = transform;

    if (!transform->matrix_ready)
    {
        transform->update_transform_matrix();
    }

    if (!transpose_is_current(transform))
    {
        transpose_transform(transform);
    }

    refresh_shape_scale(transform);
    LibMatrix44Value transposed;
    LibMatrix44Value inverse;
    LibVector4 scales;
    const LibMatrix44Value* matrix = &transform->transposed_transform;
    float scale = func_0045DAC0(static_cast<LibTransform*>(actor->unk80), &transposed, &inverse);
    scales.x = transform->unk204;
    scales.y = scale;
    vu0_load_shape_pair(matrix, &transposed, &scales);
    return func_0045D060(static_cast<FieldShapeRecord20*>(hit->unk0c), sphere, &transposed);
}

/**
 * @brief Clear the actor's 0x200 and 0x200000 flags, mark its linked object and enable it.
 * @param actor Actor to update.
 */
void func_00222EF0(FieldClass150EB0* actor)
{
    FieldObject22EF0* object = static_cast<FieldObject22EF0*>(actor);

    object->unk204 &= ~0x00200200;

    if (object->unk654)
    {
        object->unk654->flags |= 2;
    }

    object->func_002042A0(1);
}

/**
 * @brief Get the length of a vector's xyz part.
 * @param v Vector to measure.
 * @return The length.
 */
static inline float vector_length_xyz(const FieldVec4B& v)
{
    FieldVec4A out;
    vu0_length_xyz(&out, &v);
    return out.x;
}

extern "C" u16 D_302520[];
extern "C" s16 D_302522[];
extern "C" s16 D_302524[];

/**
 * @brief Test bits of an actor's word at offset 0x204.
 * @param actor Actor to test.
 * @param mask Bits to test.
 * @return One when any bit in mask is set.
 */
static inline u8 actor_flags_set(FieldClass150EB0* actor, u32 mask)
{
    return (actor->unk204 & mask) ? 1 : 0;
}

/**
 * @brief Fill a motion callback.
 * @param callback Callback to fill.
 * @param owner Actor that plays the motion.
 * @param key Motion key.
 * @param index Movement state after the motion.
 * @param reversed Whether to play it backwards.
 */
static inline void queue_motion(FieldClass152340* callback, FieldClass152350* owner, u16 key, s16 index, u8 reversed)
{
    callback->owner = owner;
    callback->unk08 = key;
    callback->unk0a = index;
    callback->unk0c_0 = reversed;
}

/**
 * @brief Wrap a value into one period, keeping its sign.
 * @param value Value to wrap.
 * @param period Period length.
 * @return The value less its whole periods.
 */
static inline float field_wrap(float value, float period)
{
    s32 turns = value / period;
    return value - turns * period;
}

// TODO: Guessed. The zero and identity vectors are copied through a register, and their temporaries sit below the
// named locals; binding them to a reference local or casting them gives one or the other, not both.
/**
 * @brief Pass a vector through by reference.
 * @param v Vector.
 * @return The same vector.
 */
static inline const FieldVec4A& vector_ref(const FieldVec4A& v)
{
    return v;
}

/**
 * @brief Move the actor by a velocity for this frame, climbing while flag 0x200 is set.
 * @param velocity Requested velocity.
 * @param mode Movement mode; the player's input passes one.
 * @return The velocity actually applied.
 */
FieldVec4B FieldClass152350::func_00202CF0(const FieldVec4B& velocity, s32 mode)
{
    FieldVec4B moved(0.0f, 0.0f, 0.0f, 1.0f);

    if (actor_flags_set(this, 0x200))
    {
        unk1c0 = vector_ref(FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f));
        D_001B6288 = 2;
        D_001B628C = 0xFF;
        unk20.w = 1.0f;
        float height = reinterpret_cast<FieldClass153CD0*>(g_field_context_ref->context->unk08)
                           ->func_00259270(reinterpret_cast<FieldVec4B*>(&unk20), 0);

        if ((unk6d0 >= 3 && unk6d0 < 5 && height - 4.0f < unk20.y && !(4.0f + height <= unk20.y)) || unk6d0 == -1)
        {
            unk3b4 = 0;
            unk388 = D_3013A0;
            unk5e4 = 0.0f;
            unk3a8 = 0.0f;
            unk3a4 = 0.0f;
            unk3a0->func_001E8E00(unk3ac, 4, 0.0f, 0.0f, unk6d0 == -1 ? 0.0f : 8.0f, 1.0f, -1.0f);
            unk204 &= ~0x00200200;

            if (unk650.owner)
            {
                unk650.owner->unk08[0] |= 2;
            }

            func_002042A0(1);
            unk1c0 = unk6c0;
            unk1c0.y = 0.0f;
            func_00227840();
        }
        else
        {
            bool turning = true;
            u8 backward = unk6d2_0;
            LibMatrix44Value rotation = func_004CE930(reinterpret_cast<FieldVec4B&>(unk30));

            if (unk6d0 >= 3)
            {
                float side = ee_abs(velocity.x);
                float forward = ee_abs(velocity.z);

                if (forward > side)
                {
                    unk6d2_2 = 0;
                }
                else if (forward < side)
                {
                    unk6d2_2 = 1;
                }

                if (!unk6d2_2)
                {
                    if (velocity.z > 0.0f)
                    {
                        backward = 0;
                    }
                    else if (velocity.z < 0.0f)
                    {
                        backward = 1;
                    }

                    if (unk6d0 == 5)
                    {
                        unk6d0 = 3;
                        unk3a0->restart_current(0);

                        u16 flags = 4;

                        if (backward)
                        {
                            flags |= 3;
                        }

                        unk3a0->func_001E8E00(unk3ac | 0x360000, flags, 0.0f, 0.0f, 0.0f, 1.0f, -1.0f);
                        FieldVec4B step(0.0f, 0.0f, -20.0f, 1.0f);
                        turning = false;
                        func_00433730(&rotation, &step, &step);
                        reinterpret_cast<FieldVec4B&>(unk20) += step;
                    }
                }
                else
                {
                    if (velocity.x < 0.0f)
                    {
                        backward = 0;
                    }
                    else if (velocity.x > 0.0f)
                    {
                        backward = 1;
                    }

                    if (unk6d0 != 5)
                    {
                        unk6d0 = 5;
                        unk3a0->restart_current(0);

                        u16 flags = 4;

                        if (backward)
                        {
                            flags |= 3;
                        }

                        unk3a0->func_001E8E00(unk3ac | 0x330000, flags, 0.0f, 0.0f, 0.0f, 1.0f, -1.0f);
                        FieldVec4B step(0.0f, 0.0f, 20.0f, 1.0f);
                        turning = false;
                        func_00433730(&rotation, &step, &step);
                        reinterpret_cast<FieldVec4B&>(unk20) += step;
                    }
                }
            }
            else
            {
                unk6d2_2 = 0;
            }

            if (turning)
            {
                if (unk6d2_0 != backward)
                {
                    u16 key = D_302520[unk6d0 * 3];
                    u16 flags = 4;

                    if (backward)
                    {
                        flags |= 2;
                    }

                    float start;

                    if (unk3a0->unk7c)
                    {
                        LibAnimation* animation = unk3a0->unk7c->unk14;
                        float length = animation->unk64;
                        start = field_wrap(unk3a0->unk7c->unk2c, length);
                    }
                    else
                    {
                        start = 0.0f;
                    }

                    unk3a0->func_001E8E00(unk3ac | (key << 16), flags, start, 0.0f, 0.0f, 1.0f, -1.0f);
                }
                else
                {
                    s32 next;

                    if (backward)
                    {
                        next = D_302524[unk6d0 * 3];
                    }
                    else
                    {
                        next = D_302522[unk6d0 * 3];
                    }

                    u16 key = next == -1 ? 0xFFFF : D_302520[next * 3];
                    queue_motion(&unk5d0, this, key, next, unk6d2_0);
                    unk3a0->restart_current(&unk5d0);
                }
            }

            unk6d2_0 = backward;
            D_001B6574 = reinterpret_cast<LibTransform*>(unk650.unk14);
            bool blocked = false;

            if (!unk6d2_2)
            {
                if (velocity.z > 0.0f && unk6d0 > 1)
                {
                    blocked = true;
                    LibVector4 sphere;
                    set_vector(&sphere, 0.0f, -185.0f, 30.0f, 30.0f);

                    if (!func_00222D20(this, &sphere, reinterpret_cast<const LibShapeTestResult1C*>(&unk650)))
                    {
                        FieldVec4B probe(0.0f, -145.0f, 90.0f, 1.0f);
                        func_00433730(static_cast<LibTransformOwner*>(unk80)->get_transform_matrix(), &probe, &probe);
                        float ground = reinterpret_cast<FieldClass153CD0*>(g_field_context_ref->context->unk08)
                                           ->func_00259270(&probe, 0);

                        if (probe.y - 10.0f < ground && !(30.0f + probe.y <= ground) && probe.y != ground)
                        {
                            unk3a0->func_001E8E00(unk3ac | 0x380000, 4, 0.0f, 0.0f, 0.0f, 1.0f, -1.0f);
                            func_002042A0(0);
                            unk6d0 = 1;
                            unk204 |= 0x200000;
                            FieldVec4B direction = unk6c0;
                            direction.y = 0.0f;
                            func_00227740(this, &direction, 1.0f);
                            unk1c0 = unk6c0;
                            unk1c0.y = 0.0f;
                        }
                        else
                        {
                            blocked = false;
                        }
                    }
                }
                else if (velocity.z < 0.0f && unk6d0 > 1)
                {
                    blocked = true;
                }
            }

            if (unk6d0 < 3)
            {
                FieldClass1502E0* motion = unk3a0;
                moved = motion->func_001E81D0(reinterpret_cast<void*>(unk6d2_0), 1.5f);
            }
            else
            {
                FieldVec4A probe;

                if (velocity.x > 0.0f)
                {
                    probe = vector_ref(FieldVec4A(60.0f, -50.0f, 30.0f, 30.0f));
                }
                else
                {
                    probe = vector_ref(FieldVec4A(-60.0f, -50.0f, 30.0f, 30.0f));
                }

                if ((!unk6d2_2 && !blocked) ||
                    (unk6d2_2 && !func_00222D20(this, reinterpret_cast<const LibVector4*>(&probe), reinterpret_cast<const LibShapeTestResult1C*>(&unk650))))
                {
                    moved.set(vector_ref(FieldVec4A(0.0f, 0.0f, 0.0f, 1.0f)));
                }
                else
                {
                    moved = unk3a0->func_001E81D0(reinterpret_cast<void*>(unk6d2_0), vector_length_xyz(velocity));
                }
            }

            if (unk6d0 != 5)
            {
                moved.x = 0.0f;
            }
            else
            {
                moved.y = 0.0f;
            }

            if (unk6d0 > 1)
            {
                moved.z = 0.0f;
            }
            else if (unk6d2_0)
            {
                if (unk6b0 > 0.0f)
                {
                    moved.z *= 1.3f;
                    unk6b0 = unk6b0 - moved.z;
                }
                else
                {
                    moved.z = 0.0f;
                }
            }
            else
            {
                moved.z *= 1.3f;
            }

            func_00433730(&rotation, &moved, &moved);
            LibVector4& translation = unk5ec->translation;
            translation.y = unk5e8;

            if (unk6d0 == 5)
            {
                translation.x = 0.0f;
            }
        }
    }
    else
    {
        moved = FieldClass150EB0::func_00202CF0(velocity, mode);
    }

    return moved;
}

/**
 * @brief Run the player's update while the field is busy or the player can't be moved.
 * @param player Player to update.
 */
extern "C" void func_00235E80(FieldClass152350* player);

extern "C" FieldVec4B func_00225610(FieldClass152410* camera, FieldVec4B direction);

/**
 * @brief Test whether the player moves along the world axes instead of the camera's.
 * @param player Player to test.
 * @return One when flag 0x200 is set, otherwise zero.
 */
static inline s32 has_world_axes(const FieldClass152350* player)
{
    if (player->unk204 & 0x200)
    {
        return 1;
    }

    return 0;
}

/**
 * @brief Keep the player's position as the previous one and reset the velocity.
 * @param player Player to update.
 */
static inline void begin_player_frame(FieldClass152350* player)
{
    // TODO: This is begin_motion_frame, but only a reference to the temporary gives the game's stack layout here.
    player->unk170 = player->unk20;
    const FieldVec4A& rest = FieldVec4A(0.0f, 0.0f, 0.0f, 1.0f);
    player->unk190 = rest;
}

/**
 * @brief Move the player from the left stick, or from the d-pad when the stick is centred: running scales by twice
 * unk634 unless the walk button is held, walking by unk630, and small deflections are ignored. The move turns with
 * the camera unless flag 0x200 is set, and while unk640 counts down the player stands still.
 * @param player Player to move.
 */
extern "C" void func_00223A40(FieldClass152350* player)
{
    ResidentContext08* scene = g_field_context_ref->context->unk08;

    if (g_field_context_ref->context->unk38->unk4c8_0 || (player->unk204 & 0x40) || (scene && !scene->unkf5_5))
    {
        func_00235E80(player);
        return;
    }

    FieldVec4B move(0.0f, 0.0f, 0.0f, 1.0f);

    if (player->unk640 > 0.0f)
    {
        float ticks = g_frame_ticks;
        player->unk640 -= ticks;
        const FieldVec4A& still = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
        player->unk180 = still;
        const FieldVec4A& none = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
        player->unk190 = none;
        player->unk170 = player->unk20;
        player->func_00202CF0(move, 1);
        return;
    }

    begin_player_frame(player);
    FieldInputState* input = reinterpret_cast<FieldInputState*>(g_field_context_ref->context->input);
    s32 stick_x = input->axes[2];
    s32 stick_y = input->axes[3];

    if (stick_x || stick_y)
    {
        move.x = stick_x / 80.0f;
        move.z = -stick_y / 80.0f;

        ResidentContextRef* ref = g_field_context_ref;
        u16 walk = ref->unk04->unk02;

        if (!(reinterpret_cast<FieldInputState*>(ref->context->input)->button_masks[0] & walk) && !player->unk6d2_3)
        {
            move.x *= 2.0f * player->unk634;
            move.z *= 2.0f * player->unk634;

            if (ee_max_tied(ee_abs(move.x), ee_abs(move.z)) < 1.5f)
            {
                move = FieldVec4B(0.0f, 0.0f, 0.0f, 1.0f);
            }
        }
        else if (ee_max_tied(ee_abs(move.x), ee_abs(move.z)) < 0.5f)
        {
            move = FieldVec4B(0.0f, 0.0f, 0.0f, 1.0f);
        }
        else
        {
            move.x *= player->unk630;
            move.z *= player->unk630;
        }
    }

    if (vector_length_xyz(move) == 0.0f)
    {
        if (reinterpret_cast<FieldInputState*>(g_field_context_ref->context->input)->button_masks[0] & 0x80)
        {
            move.x = -1.0f;
        }

        if (reinterpret_cast<FieldInputState*>(g_field_context_ref->context->input)->button_masks[0] & 0x20)
        {
            move.x = 1.0f;
        }

        if (reinterpret_cast<FieldInputState*>(g_field_context_ref->context->input)->button_masks[0] & 0x10)
        {
            move.z = 1.0f;
        }

        if (reinterpret_cast<FieldInputState*>(g_field_context_ref->context->input)->button_masks[0] & 0x40)
        {
            move.z = -1.0f;
        }

        u16 walk = g_field_context_ref->unk04->unk02;

        if (!(reinterpret_cast<FieldInputState*>(g_field_context_ref->context->input)->button_masks[0] & walk) &&
            !player->unk6d2_3)
        {
            move.x *= 2.0f * player->unk634;
            move.z *= 2.0f * player->unk634;
        }
        else
        {
            move.x *= player->unk630;
            move.z *= player->unk630;
        }
    }

    float speed = ee_max(ee_abs(move.x), ee_abs(move.z));
    lib_normalize_vector3(&move.x);
    move.x *= speed;
    move.z *= speed;
    u8 world_axes = has_world_axes(player);

    if (!world_axes)
    {
        FieldClass152410* camera = static_cast<FieldClass152410*>(g_field_context_ref->context->unk14);
        move = func_00225610(camera, move);
    }

    reinterpret_cast<FieldVec4B&>(player->unk1c0) = move;
    move = player->func_00202CF0(move, 1);
    reinterpret_cast<FieldVec4B&>(player->unk190) = move - reinterpret_cast<const FieldVec4B&>(player->unk180) +
                                                    reinterpret_cast<const FieldVec4B&>(player->unk620);

    FieldClass150280* motion = player->unk3a0->unk7c;

    if (motion && motion->unk2c < 0.0f)
    {
        // TODO: Taking the temporary's address is what gives the game's stack slot and register-held address here.
        const FieldVec4A* zero = &FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
        player->unk190 = *zero;
    }

    if (player->unk584)
    {
        func_0028F970(player->unk584);
    }
}

/**
 * @brief Clear a foot's first flag when its second is set, and its third when its fourth is set.
 * @param foot Foot to settle.
 */
static inline void settle_foot(FieldFootPlacement* foot)
{
    if (foot->unkac_0 && foot->unkac_1)
    {
        foot->unkac_0 = 0;
    }

    if (foot->unkac_2 && foot->unkac_3)
    {
        foot->unkac_2 = 0;
    }
}

/**
 * @brief Test the buttons pressed this frame against a mask.
 * @param mask Buttons to test.
 * @return The pressed buttons in the mask.
 */
static inline u32 buttons_pressed(u32 mask)
{
    return reinterpret_cast<FieldInputState*>(g_field_context_ref->context->input)->button_masks[4] & mask;
}

/**
 * @brief Subtract the first three components of one vector from a copy of another.
 * @param left Vector to subtract from.
 * @param right Vector to subtract.
 * @return The difference, with left's fourth component.
 */
static inline FieldVec4B offset_from(const FieldVec4B& left, const FieldVec4B& right)
{
    FieldVec4B result(left);
    return result.subtract(right);
}

/**
 * @brief Count down the timers, run the field update and the move, turn the camera from the shoulder buttons and
 * blink the actor while it is invulnerable.
 */
void FieldClass152350::update()
{
    if (!func_002377D0(this))
    {
        return;
    }

    if (actor_flags_set(this, 0x400000) && unk604 > 0.0f)
    {
        unk604 -= g_frame_ticks;

        if (unk604 <= 0.0f)
        {
            unk604 = 0.0f;
            unk204 &= ~0x400000;
        }
    }

    if (unk6d2_6 && unk5f8)
    {
        if (unk5fc > 0.0f)
        {
            unk5fc -= g_frame_ticks;
        }
        else
        {
            unk6d2_6 = 0;
            u8 hidden = unk6d2_7;
            LibEntryManager* entries = static_cast<LibEntryManager*>(unk7c);
            LibTransformOwner* found = 0;

            if (entries)
            {
                for (LibTransformOwner* entry = static_cast<LibTransformOwner*>(lib_find_renderable_entry(entries, 0));
                     entry != 0; entry = static_cast<LibTransformOwner*>(lib_find_next_renderable_entry(entries, entry)))
                {
                    if (entry->type_id == 0x120)
                    {
                        if (hidden)
                        {
                            entry->draw_flags |= LIB_DRAW_HIDDEN;
                        }
                        else
                        {
                            entry->draw_flags &= ~LIB_DRAW_HIDDEN;
                        }

                        found = entry;
                    }
                }
            }

            LibClass1788B0** models = static_cast<FieldClass152350*>(g_field_context_ref->context->unk18)->unk5f0;

            for (s32 i = 0; i < 2; i++, models++)
            {
                LibClass1788B0* model = *models;

                if (model)
                {
                    if (hidden)
                    {
                        model->draw_flags &= ~LIB_DRAW_HIDDEN;
                    }
                    else
                    {
                        model->draw_flags |= LIB_DRAW_HIDDEN;
                    }
                }
            }

            if (unk548)
            {
                static_cast<FieldClass150F90*>(unk548)->func_002042A0(hidden);
            }

            if (found && unk5f8)
            {
                FieldClass152320* effect = reinterpret_cast<FieldClass152320*>(unk5f8);
                effect->four_registers = hidden;
                effect->pending = 1;
            }

            unk6d2_4 = hidden;
        }
    }

    if (g_field_context_ref->context->unk38->unk4c8_0)
    {
        switch (unk5c4)
        {
        case 6:
            if (unk608 > 0.0f)
            {
                unk608 -= g_frame_ticks;
            }
            else
            {
                reinterpret_cast<FieldVec4B&>(unk610) *= 0.85f;
            }

            reinterpret_cast<FieldVec4B&>(unk190) =
                offset_from(reinterpret_cast<FieldVec4B&>(unk610), reinterpret_cast<FieldVec4B&>(unk180));
            unk1c0 = vector_ref(FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f));
            unk1f0 = 0.0f;
            break;

        default:
            unk2e0 = 1;
            FieldClass152F00::update();
            unk2e0 = 0;
            break;
        }

        return;
    }

    if (unk548)
    {
        unk548->update();
    }

    if (!g_field_context_ref->context->unkdd.unk4 && unk640 <= 0.0f && !(func_002374D0(this, 0) & 2) &&
        !func_00221A70(this) && !func_00220630(this, 0) &&
        buttons_pressed(g_field_context_ref->unk04->unk00))
    {
        func_00221CE0(this);
    }

    unk544 += field_frame_ticks();
    FieldClass150EB0::update();

    if (unk63c <= 0.0f)
    {
        if (func_00233950(this))
        {
            unk63c = 15.0f;
        }
    }
    else
    {
        unk63c -= field_frame_ticks();
        unk568 = 0.0f;

        if (unk57c)
        {
            settle_foot(static_cast<FieldFootPlacement*>(unk57c));
        }

        if (unk580)
        {
            settle_foot(static_cast<FieldFootPlacement*>(unk580));
        }
    }

    if (unk588)
    {
        func_0028E890(static_cast<FieldLookAt588*>(unk588));
    }

    if (!actor_flags_set(this, 0x200))
    {
        float x = ee_abs(unk1c0.x);
        float z = ee_abs(unk1c0.z);

        if (x > 0.001f || z > 0.001f)
        {
            FieldVec4B velocity = reinterpret_cast<const FieldVec4B&>(unk1c0);
            velocity.w = 0.0f;
            func_00227740(this, &velocity, 0.25f);
            float angle = unk30.x * unk1d0.x + unk30.y * unk1d0.y + unk30.z * unk1d0.z + unk30.w * unk1d0.w;
            angle = func_00141F48(angle);
            unk1f0 = 0.5f * angle / 3.1415927f;

            if (static_cast<FieldClass152410*>(g_field_context_ref->context->unk14)->unk36e == 3)
            {
                unk1f0 *= 6.0f;
            }
            else if (unk6d2_3)
            {
                unk1f0 *= 3.0f;
            }
        }
        else if (static_cast<FieldClass152410*>(g_field_context_ref->context->unk14)->unk36e == 3)
        {
            unk1f0 = 0.0f;
        }
    }

    FieldClass1514D0* view = &static_cast<FieldClass152410*>(g_field_context_ref->context->unk14)->unk30;

    if (!(view->unk70 & 0x80 ? true : false))
    {
        ResidentContext* context = g_field_context_ref->context;

        if (static_cast<FieldClass152410*>(context->unk14)->unk36e != 3)
        {
            u32 held = reinterpret_cast<FieldInputState*>(context->input)->button_masks[0];

            if (held & 0x400)
            {
                func_0020A600(view, 2.0943952f * field_frame_seconds(), 10.0f);
            }
            else if (held & 0x800)
            {
                func_0020A600(view, -2.0943952f * field_frame_seconds(), 10.0f);
            }
            else if (reinterpret_cast<FieldInputState*>(context->input)->button_masks[4] & 8)
            {
                func_0020A470(view, view->unk130, 15.0f);
            }
        }
    }

    func_00231B90(this);

    if (unk638 > 0.0f)
    {
        ResidentContext08* scene = g_field_context_ref->context->unk08;

        if (scene)
        {
            if (!scene->unke0)
            {
                unk638 = 0.0f;
            }
            else if (scene)
            {
                FieldClass154C10* current = static_cast<FieldClass154C10*>(scene->current_object);

                if (!func_0024E830(reinterpret_cast<FieldOwner24E860*>(scene->unke0)) && current &&
                    !(current->unk1e0 & 0x1000) && (scene->unkb8 < 0xCD || scene->unkb8 > 0xD2))
                {
                    unk638 = 0.0f;
                }
            }

            unk638 -= field_frame_ticks();

            if (unk638 > 0.0f)
            {
                if (g_field_context_ref->context->update_count & 2)
                {
                    unk50.w = 0.1f;
                }
                else
                {
                    unk50.w = 1.0f;
                }

                func_00204EC0(reinterpret_cast<void*>(2));
            }
            else
            {
                unk50.w = 1.0f;
                func_00204EC0(0);
            }
        }
    }

    if (unk5e0)
    {
        float length = vector_length_xyz(reinterpret_cast<FieldVec4B&>(unk180));
        reinterpret_cast<FieldEntry222930*>(unk5e0)->unk220 = length;
    }
}

FieldClass152350::~FieldClass152350()
{
}

/** @brief Start with no attached models or effect, the scale at one and the state bits clear. */
FieldClass152350::FieldClass152350()
{
    unk5d0.unk08 = 0;
    unk70 = 0;
    unk2e0 = 0;
    unk74 = 0;
    unk5e4 = 0;
    unk5c8 = 1;
    unk600 = 0;
    memset_guess(&unk650, 0, sizeof(unk650));
    memset_guess(unk280, 0, sizeof(unk280));
    unk620 = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    unk6d2_3 = 0;
    unk6d2_4 = 0;
    unk6d2_5 = 0;
    unk6d2_6 = 0;
    unk6d3_0 = 0;
    unk6d3_1 = 0;
    unk6d3_2 = 0;
    unk5f0[0] = 0;
    unk5f0[1] = 0;
    unk5f8 = 0;
    unk5e0 = 0;
    unk630 = 1.0f;
    unk634 = 1.0f;
    unk638 = 0.0f;
    unk63c = 0;
    unk640 = 0.0f;
    set_type_bits(0x10);
}

/** @brief Destroy the two attached models and the owned effect object, then run the base handler. */
void FieldClass152350::func_001DD7B0()
{
    release_attachments(this);
    FieldClass152F00::func_001DD7B0();
}

s32 func_00224C30(void* object)
{
    return 0;
}

/** @brief Destroy the inherited input node. */
FieldInputState::~FieldInputState()
{
}

/**
 * @brief Report this object's default list kind.
 * @return Always 0.
 */
s32 FieldInputState::get_default_list_kind()
{
    return 0;
}

/** @brief Detach the input and queue it for release. */
void FieldInputState::func_001DD7B0()
{
    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

/**
 * @brief Read the pressure of one pad button.
 * @param object Unused.
 * @param slot Pad slot.
 * @param button Single button bit.
 * @return The button's pressure, 0 for no button or an unpressurised one, or -1 when the pad is not analog.
 */
extern "C" s32 func_00224D10(void* object, s32 slot, u32 button)
{
    u8 pressures[12];

    if (!button)
    {
        return 0;
    }

    if (!resident_pad_get_pressures(g_input_system, slot, pressures, 0, 11))
    {
        return -1;
    }

    switch (button)
    {
    case 0x20:
        return pressures[0];
    case 0x80:
        return pressures[1];
    case 0x10:
        return pressures[2];
    case 0x40:
        return pressures[3];
    case 0x1000:
        return pressures[4];
    case 0x2000:
        return pressures[5];
    case 0x4000:
        return pressures[6];
    case 0x8000:
        return pressures[7];
    case 0x400:
        return pressures[8];
    case 0x800:
        return pressures[9];
    case 0x100:
        return pressures[10];
    case 0x200:
        return pressures[11];
    }

    return 0;
}

/**
 * @brief Clear all transient control words.
 * @param unused Unused reset argument.
 */
void FieldInputState::clear(s32 unused)
{
    button_masks[0] = 0;
    button_masks[1] = 0;
    button_masks[2] = 0;
    button_masks[3] = 0;
    button_masks[4] = 0;
    button_masks[5] = 0;
    button_masks[6] = 0;
    button_masks[7] = 0;
}

/**
 * @brief Copy both pads' buttons into the runtime, or clear them while time is stopped.
 * @param runtime Field runtime.
 */
extern "C" void func_464E40(FieldRuntime* runtime);

/** @brief Read both pads' button masks and the first pad's sticks, then clear the latched presses. */
void FieldInputState::update()
{
    if (0.0f == g_frame_ticks)
    {
        button_masks[0] = 0;
        button_masks[1] = 0;
        button_masks[2] = 0;
        button_masks[3] = 0;
        button_masks[4] = 0;
        button_masks[5] = 0;
        button_masks[6] = 0;
        button_masks[7] = 0;
    }
    else
    {
        button_masks[0] = resident_pad_get_held(g_input_system, 0);
        button_masks[2] = resident_pad_get_held_since_clear(g_input_system, 0);
        button_masks[4] = resident_pad_get_pressed(g_input_system, 0);
        button_masks[6] = resident_pad_get_repeated(g_input_system, 0);
    }

    button_masks[1] = resident_pad_get_held(g_input_system, 1);
    button_masks[3] = resident_pad_get_held_since_clear(g_input_system, 1);
    button_masks[5] = resident_pad_get_pressed(g_input_system, 1);
    button_masks[7] = resident_pad_get_repeated(g_input_system, 1);
    resident_pad_get_sticks(g_input_system, 0, &axes[0], &axes[1], &axes[2], &axes[3]);
    func_464E40(g_field_runtime);
    resident_pad_clear_latched(g_input_system, 0);
    resident_pad_clear_latched(g_input_system, 1);
}

/**
 * @brief Report this object's default list kind.
 * @return Always 2.
 */
s32 FieldClass152410::get_default_list_kind()
{
    return 2;
}

void FieldClass152410::func_001DD7B0()
{
    if (depth_of_field != 0)
    {
        lib_object_detach_owner(depth_of_field);
        depth_of_field->destroy();
        depth_of_field = 0;
    }

    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

/** @brief Fit the camera's screen bounds to the display, using this object's near and far depths. */
extern "C" void func_00225040(FieldClass152410* owner)
{
    LibCamera* camera = owner->unk308;

    if (camera == 0)
    {
        return;
    }

    float near_depth;
    float far_depth;
    far_depth = owner->unk348;
    near_depth = owner->unk344;

    if (!owner->unk370_3)
    {
        s32 half_width = g_display->display_area.width / 2;
        s32 half_height = g_display->display_area.height / 2;
        resident_find_entry(resident_get_entry_table(resident_get_system()), 1);
        camera->screen_min.x = GS_COORDINATE_CENTRE - half_width;
        camera->screen_min.y = GS_COORDINATE_CENTRE - half_height;
        camera->screen_min.z = near_depth;
        camera->screen_min.w = 1.0f;
        camera->screen_max.x = GS_COORDINATE_CENTRE + half_width;
        camera->screen_max.y = GS_COORDINATE_CENTRE + half_height;
        camera->screen_max.z = far_depth;
        camera->screen_max.w = 1.0f;
    }
}

/**
 * @brief Set the camera's depth range and fill the screen bounds for the display unless they are locked; a zero depth
 * resets the range instead.
 * @param owner Camera controller.
 * @param name Name of the scene camera to set, or null for the controller's own camera.
 * @param near_depth Near depth.
 * @param far_depth Far depth.
 */
void func_00225150(FieldClass152410* owner, const char* name, float near_depth, float far_depth)
{
    if (near_depth == 0.0f || far_depth == 0.0f)
    {
        func_00225420(owner);
        return;
    }

    LibCamera* camera;
    owner->unk344 = near_depth;
    owner->unk348 = far_depth;

    if (name)
    {
        FieldClass150F90* scene = g_field_context_ref->context->unk08->current_object;

        if (scene && scene->unk7c)
        {
            camera =
                static_cast<LibCamera*>(lib_find_named_entry(static_cast<const LibEntryManager*>(scene->unk7c), name));
        }
    }
    else
    {
        camera = owner->unk308;
    }

    if (camera)
    {
        if (!owner->unk370_3)
        {
            s32 half_width = g_display->display_area.width / 2;
            s32 half_height = g_display->display_area.height / 2;
            resident_find_entry(resident_get_entry_table(resident_get_system()), 1);
            camera->screen_min.x = GS_COORDINATE_CENTRE - half_width;
            camera->screen_min.y = GS_COORDINATE_CENTRE - half_height;
            camera->screen_min.z = near_depth;
            camera->screen_min.w = 1.0f;
            camera->screen_max.x = GS_COORDINATE_CENTRE + half_width;
            camera->screen_max.y = GS_COORDINATE_CENTRE + half_height;
            camera->screen_max.z = far_depth;
            camera->screen_max.w = 1.0f;
        }

        camera->unk3d2 = 0;
    }
}

extern LibCamera* g_scene_camera;

// TODO: func_002263B0 has this inlined while other units call it, and a static inline wrapper moves its first copy;
// a scoped auto_inline on the definition is the only way I've found to get both.
#pragma push
#pragma auto_inline on
/**
 * @brief Set a camera's pixel aspect from the display size, widened for a 16:9 screen, then reset the scene camera to
 * the plain 4:3 aspect and a 90 degree field of view.
 * @param owner Camera controller.
 * @param camera Camera to update, or null for the controller's own.
 */
extern "C" void func_002252D0(FieldClass152410* owner, LibCamera* camera)
{
    if (!camera)
    {
        camera = owner->unk308;
    }

    LibSystemSettings* settings =
        (LibSystemSettings*)resident_find_entry(resident_get_entry_table(resident_get_system()), 1);

    if (settings->widescreen)
    {
        camera->pixel_aspect = (1.7777778f * (1.3333334f * (1.0714285f * (float)g_display->display_area.height) /
                                              (float)g_display->display_area.width)) /
                               1.3333334f;
    }
    else
    {
        camera->pixel_aspect =
            (1.3333334f * (1.0714285f * (float)g_display->display_area.height)) / (float)g_display->display_area.width;
    }

    g_scene_camera->pixel_aspect =
        (1.3333334f * (1.0714285f * (float)g_display->display_area.height)) / (float)g_display->display_area.width;
    g_scene_camera->horizontal_fov = 1.5707964f;
}
#pragma pop

/**
 * @brief Reset the camera's depth range to 40 to 1000000 and clear the name, filling the screen bounds for the
 * display unless they are locked.
 * @param owner Camera controller.
 */
extern "C" void func_00225420(FieldClass152410* owner)
{
    LibCamera* camera = owner->unk308;

    if (!owner->unk370_3)
    {
        s32 half_width = g_display->display_area.width / 2;
        s32 half_height = g_display->display_area.height / 2;
        resident_find_entry(resident_get_entry_table(resident_get_system()), 1);
        camera->screen_min.x = GS_COORDINATE_CENTRE - half_width;
        camera->screen_min.y = GS_COORDINATE_CENTRE - half_height;
        camera->screen_min.z = 40.0f;
        camera->screen_min.w = 1.0f;
        camera->screen_max.x = GS_COORDINATE_CENTRE + half_width;
        camera->screen_max.y = GS_COORDINATE_CENTRE + half_height;
        camera->screen_max.z = 1000000.0f;
        camera->screen_max.w = 1.0f;
    }

    owner->unk308->unk3d2 = 1;
    owner->unk344 = 40.0f;
    owner->unk348 = 1000000.0f;
    memset_guess(owner->unk34c, 0, 0x11);
}

/** Partial receiver of a named operand record. */
struct FieldObject225790
{
    u8 unk00[0x308];
    void* excluded;
    u8 unk30c[8];
    void* resource;
    char name[0x11];
    u32 flags;
    float scale;
};

/**
 * @brief Create the camera's depth-of-field effect if needed, then set its focus acceleration and capture count.
 * @param camera Camera owning the effect.
 * @param count Captures to create.
 * @param acceleration Focus acceleration.
 */
void func_00225550(FieldClass152410* camera, u32 count, float acceleration)
{
    if (!camera->depth_of_field)
    {
        camera->depth_of_field = new (0) LibClass1745F0(g_display, g_display_manager);

        if (camera->depth_of_field)
        {
            static_cast<LibUpdateList*>(g_update_list)->append_node(camera->depth_of_field, -1);
        }
        else
        {
            return;
        }
    }

    camera->depth_of_field->focus_acceleration = acceleration;
    camera->depth_of_field->set_capture_count(count);
}

/**
 * @brief Transform a direction by the camera's matrix and reverse it, with negative zeros cleared and w = 1.
 * @param camera Camera whose matrix to use.
 * @param direction Direction to transform.
 * @return The reversed, transformed direction.
 */
extern "C" FieldVec4B func_00225610(FieldClass152410* camera, FieldVec4B direction)
{
    func_00433730(&camera->unk30.unk1D0, &direction, &direction);
    direction *= -1.0f;

    if (ee_abs(direction.x) == 0.0f)
    {
        direction.x = 0.0f;
    }

    if (ee_abs(direction.y) == 0.0f)
    {
        direction.y = 0.0f;
    }

    if (ee_abs(direction.z) == 0.0f)
    {
        direction.z = 0.0f;
    }

    direction.w = 1.0f;
    return direction;
}

/**
 * @brief Bind an entry handle and copy its name, unless the handle is the one already excluded.
 * @param object Receiver.
 * @param handle Entry handle to bind.
 * @param flags Flags retained with the handle.
 * @param scale Scalar retained with the handle.
 * @return One when bound, zero when the handle is excluded.
 */
extern "C" s32 func_00225700(void* object, void* handle, u32 flags, float scale)
{
    if (static_cast<FieldObject225790*>(object)->excluded == handle)
    {
        return 0;
    }

    lib_copy_handle_entry_name(
        static_cast<const LibEntryManager*>(g_field_context_ref->context->unk08->current_object->unk7c), handle,
        static_cast<FieldObject225790*>(object)->name);
    static_cast<FieldObject225790*>(object)->resource = handle;
    static_cast<FieldObject225790*>(object)->flags = flags;
    static_cast<FieldObject225790*>(object)->scale = scale;
    return 1;
}

extern "C" void* func_00258F30(struct FieldClass153CD0* loader, const char* name);

/**
 * @brief Copy a 17-byte operand record and select the resident receiver.
 * @param object Receiver selected by the resident state.
 * @param source Packed operand record to retain.
 * @param flags Flags retained with the record.
 * @return Always one.
 */
s32 func_00225790(void* object, const void* source, u32 flags)
{
    static_cast<FieldObject225790*>(object)->resource = func_00258F30(
        reinterpret_cast<FieldClass153CD0*>(g_field_context_ref->context->unk08), static_cast<const char*>(source));
    memcpy_guess(static_cast<FieldObject225790*>(object)->name, source, 0x11);
    static_cast<FieldObject225790*>(object)->flags = flags;
    return 1;
}

extern "C" const char D_31A8B0[];

/**
 * @brief Aim a camera controller over a duration.
 * @param object Camera controller.
 * @param source Source passed to the controller's aim handler.
 * @param duration Time the changes take.
 */
extern "C" void func_0020A090(FieldClass1514D0* object, void* source, float duration);

/**
 * @brief Make an object the display manager's current display.
 * @param manager Display manager.
 * @param display Object to show.
 */
static inline void show_display(LibDisplayManager* manager, LibListObject* display)
{
    manager->current_display = display;
}

/**
 * @brief Subtract the first three components of one vector from another.
 * @param left Vector to subtract from.
 * @param right Vector to subtract.
 * @return The difference, with left's fourth component.
 */
static inline FieldVec4B vector_difference(const FieldVec4B& left, const FieldVec4B& right)
{
    FieldVec4B result(left);
    const FieldVec4B* origin = &right;
    result.x -= origin->x;
    result.y -= origin->y;
    result.z -= origin->z;
    return result;
}

/**
 * @brief Switch to the camera queued by name: aim along the named camera's view on the first switch, make the new
 * camera current with the queued motion, fit it to the display and copy it to the field's own camera and transform.
 * @param owner Camera owner.
 */
extern "C" void func_00225800(FieldClass152410* owner)
{
    if (owner->unk370_3)
    {
        return;
    }

    if (!owner->next_camera)
    {
        return;
    }

    LibTransform* target = owner->next_camera->look_at_target;

    if (!owner->unk370_1)
    {
        FieldClass150F90* scene = g_field_context_ref->context->unk08->current_object;

        if (scene->unk7c)
        {
            LibCamera* named = static_cast<LibCamera*>(
                lib_find_named_entry(static_cast<const LibEntryManager*>(scene->unk7c), D_31A8B0));

            if (named && named->look_at_target)
            {
                owner->unk370_1 = 1;
                reinterpret_cast<FieldVec4B&>(owner->unk20) =
                    vector_difference(*reinterpret_cast<const FieldVec4B*>(&named->look_at_target->translation),
                                      *reinterpret_cast<const FieldVec4B*>(&named->translation));

                if (owner->unk20.x < 0.001f && owner->unk20.x > -0.001f)
                {
                    owner->unk20.x = 0.0f;
                }

                if (owner->unk20.z < 0.001f && owner->unk20.z > -0.001f)
                {
                    owner->unk20.z = 0.0f;
                }

                owner->unk20.y = 0.0f;
                owner->unk20.w = 1.0f;
                func_004CF640(&owner->unk20.x);
                owner->unk20.w = 1.0f;
            }
        }
    }

    owner->unk308 = owner->next_camera;
    owner->next_camera = 0;
    memcpy_guess(owner->camera_name, owner->next_camera_name, 0x11);
    memset_guess(owner->next_camera_name, 0, 0x11);
    owner->unk250.func_00209160(target, 0);

    if (owner->next_flags & 4)
    {
        func_0020A090(&owner->unk30, owner->unk308, owner->next_duration);
    }
    else
    {
        owner->unk30.func_00209160(owner->unk308, owner->next_flags);
    }

    if (target)
    {
        func_002252D0(owner, owner->unk308);
        LibCamera* camera = owner->unk308;

        if (camera)
        {
            float near_depth;
            float far_depth;
            far_depth = owner->unk348;
            near_depth = owner->unk344;

            if (!owner->unk370_3)
            {
                s32 half_width = g_display->display_area.width / 2;
                s32 half_height = g_display->display_area.height / 2;
                resident_find_entry(resident_get_entry_table(resident_get_system()), 1);
                camera->screen_min.x = GS_COORDINATE_CENTRE - half_width;
                camera->screen_min.y = GS_COORDINATE_CENTRE - half_height;
                camera->screen_min.z = near_depth;
                camera->screen_min.w = 1.0f;
                camera->screen_max.x = GS_COORDINATE_CENTRE + half_width;
                camera->screen_max.y = GS_COORDINATE_CENTRE + half_height;
                camera->screen_max.z = far_depth;
                camera->screen_max.w = 1.0f;
            }
        }

        float fov = owner->unk334;
        LibCamera* view = owner->unk308;

        if (fov < 1.0f)
        {
            fov = 1.0f;
        }

        if (fov > 44.0f)
        {
            fov = 44.0f;
        }

        view->unk24c = fov;
    }

    func_00225150(owner, owner->unk34c[0] ? owner->unk34c : 0, owner->unk344, owner->unk348);
    owner->unk308->set_depth_range(10, 0xFFFFF0);
    func_001DE400(static_cast<FieldFlaggedListObject*>(g_field_context_ref->context->unk04),
                  owner->unk308->fog_enabled);
    show_display(g_display_manager, owner->unk308);
    owner->camera->copy_view_and_fog(owner->unk308);
    owner->camera->set_translation_vector(&owner->unk308->translation);
    owner->camera->set_orientation(&owner->unk308->orientation);
    owner->camera->set_scale_vector(&owner->unk308->scale);
    LibTransform* look_at = owner->unk308->look_at_target;
    owner->transform->set_translation_vector(&look_at->translation);
    owner->transform->set_orientation(&look_at->orientation);
    owner->transform->set_scale_vector(&look_at->scale);
}

/**
 * @brief Follow the field camera's targets.
 * @param owner Camera owner.
 */
extern "C" void func_00225800(FieldClass152410* owner);

/**
 * @brief Install the camera on its first update, otherwise follow the targets; then refresh the view distance and ease
 * the field of view.
 */
void FieldClass152410::update()
{
    if (unk370_4)
    {
        camera->fog_enabled = 0;
        LibVector4 position;
        set_vector(&position, 10000000.0f, 10000000.0f, 10000000.0f, 10000000.0f);
        camera->set_translation_vector(&position);
        float roll = unk30.unk94;
        LibCamera* view = camera;
        view->roll_angle = roll;
        copy_vector(&position, &LibClass173490Entry(0.0f, 0.0f, 10000000.0f, 1.0f));
        transform->set_translation_vector(&position);
        show_display(g_display_manager, camera);
        unk308 = camera;
        unk370_4 = false;
    }
    else
    {
        func_00225800(this);
    }

    unk250.func_00208E60();
    unk30.func_00208E60();
    const FieldVec4A* focus = &unk250.unk10;
    FieldDelta offset = field_delta(unk30.unk10, *focus);
    unk304 = field_length(offset);

    if (!(unk340 <= 0.0f))
    {
        float ticks = g_frame_ticks;
        unk340 -= ticks;
        unk334 += unk33c;

        if (unk340 <= 0.0f)
        {
            unk340 = 0.0f;
            unk334 = unk338;
        }

        LibCamera* view = unk308;

        if (view)
        {
            float angle = unk334;

            if (angle < 1.0f)
            {
                angle = 1.0f;
            }

            if (!(angle <= 44.0f))
            {
                angle = 44.0f;
            }

            view->unk24c = angle;
        }
    }

    if (unk370_2)
    {
        unk370_2 = false;

        LibCamera* view = unk308;

        if (view)
        {
            view->transform_dirty = 1;
            view->matrix_ready = 0;
            view->unk51 = 0;
            func_001DD5E0(static_cast<FieldClass150060*>(g_field_context_ref->context->unk04));
        }
    }
}

// TODO: The motion destructor is out of line in text_001FF260 but inlined here, so it is only inline in this unit.
/** @brief Destroy the motion. */
inline FieldClass150D00::~FieldClass150D00()
{
}

/** @brief Destroy the camera and transform, stop the motion, then destroy the members and the list node. */
FieldClass152410::~FieldClass152410()
{
    if (camera != 0)
    {
        camera->destroy();
        camera = 0;
    }

    if (transform != 0)
    {
        transform->destroy();
        transform = 0;
    }

    func_00209640(reinterpret_cast<FieldMotionF0*>(&unk30));
}

extern "C" const char D_31A8C0[];

/**
 * @brief Select one of a motion's entries.
 * @param motion Motion to update.
 * @param key Entry to select.
 * @param option Selection option.
 */
extern "C" void func_001FF5A0(FieldClass150D00* motion, s32 key, u32 option);

/**
 * @brief Reset the camera owner to the default camera: restart both motions, rebind them to the camera, queue a
 *        mode-two callback and drop the depth of field.
 * @param owner Field context owner.
 * @param flag Value for bit 1 at offset 0x370.
 */
extern "C" void func_00226110(FieldClass152410* owner, s32 flag)
{
    owner->unk30.unk70 &= ~0x81;
    owner->unk30.unk184 = 10.0f;
    owner->unk30.unk210_2 = 1;
    u8 previous = owner->unk30.unk210_0_1;
    owner->unk30.unk210_0_1 = false;

    if (previous)
    {
        func_00209CF0(reinterpret_cast<FieldMotionAngle*>(&owner->unk30), 0.0f, 30.0f);
    }

    func_001FF5A0(&owner->unk250, 0, 0);
    owner->unk30.unk08->func_002DDA70();
    owner->unk250.unk08->func_002DDA70();
    memcpy_guess(owner->camera_name, D_31A8C0, 0x10);
    owner->camera_name[0x10] = 0;
    owner->unk370_4 = 1;
    owner->unk30.func_00209160(owner->camera, 0xB);
    owner->unk250.func_00209160(owner->camera->look_at_target, 8);
    owner->unk36e = 0;
    owner->unk334 = 22.4f;
    FieldClass150630* command = new FieldClass150630;

    if (command)
    {
        command->unk18 = 0;
        command->unk19 = 1;
        command->unk1a = 0;
        command->unk1c = 2;
        g_update_list->append_node(command, -1);
    }

    owner->unk370_0 = 1;
    owner->unk370_1 = flag;

    if (owner->depth_of_field != 0)
    {
        lib_object_detach_owner(owner->depth_of_field);
        owner->depth_of_field->destroy();
        owner->depth_of_field = 0;
    }
}

/**
 * @brief Set bit 4 at offset 0x370 and reattach both motion states to the camera.
 * @param owner Field context owner.
 */
static inline void rebind_motions(FieldClass152410* owner)
{
    owner->unk370_4 = 1;
    owner->unk30.func_00209160(owner->camera, 0xB);
    owner->unk250.func_00209160(owner->camera->look_at_target, 8);
}

/**
 * @brief Set bit 4 at offset 0x370 and reattach both motion states to the camera.
 * @param owner Field context owner.
 */
void func_00226340(FieldClass152410* owner)
{
    rebind_motions(owner);
}

/**
 * @brief Create the field camera and its look-at transform if they are missing, reset them to the default view and
 *        show the camera.
 * @param owner Camera controller.
 */
extern "C" void func_002263B0(FieldClass152410* owner)
{
    owner->unk30.unk00 = 0;
    func_002094E0(reinterpret_cast<FieldMotionF0*>(&owner->unk30));
    owner->unk30.unkB0 = 1.0f;
    owner->unk250.unk00 = 0;

    if (!owner->camera)
    {
        owner->camera = new (0) LibCamera(g_display);
    }

    owner->camera->initialize_projection(g_display);

    if (!owner->transform)
    {
        owner->transform = new (0) LibTransform;
    }

    owner->camera->look_at_target = owner->transform;
    LibVector4 position;
    set_vector(&position, 1000000.0f, 0.0f, 0.0f, 1.0f);
    owner->camera->set_translation_vector(&position);
    owner->camera->roll_angle = owner->unk30.unk94;
    owner->camera->horizontal_fov = 1.5707964f;
    LibVector4 translation;
    set_vector(&translation, 0.0f, 0.0f, 0.0f, 0.0f);
    owner->transform->set_translation_vector(&translation);
    LibVector4 orientation;
    set_vector(&orientation, 0.0f, 0.0f, 0.0f, 0.0f);
    owner->transform->set_orientation(&orientation);
    LibVector4 scale;
    set_vector(&scale, 1.0f, 1.0f, 1.0f, 1.0f);
    owner->transform->set_scale_vector(&scale);
    LibCamera* camera = owner->camera;

    if (!owner->unk370_3)
    {
        s32 half_width = g_display->display_area.width / 2;
        s32 half_height = g_display->display_area.height / 2;
        resident_find_entry(resident_get_entry_table(resident_get_system()), 1);
        camera->screen_min.x = GS_COORDINATE_CENTRE - half_width;
        camera->screen_min.y = GS_COORDINATE_CENTRE - half_height;
        camera->screen_min.z = 40.0f;
        camera->screen_min.w = 1.0f;
        camera->screen_max.x = GS_COORDINATE_CENTRE + half_width;
        camera->screen_max.y = GS_COORDINATE_CENTRE + half_height;
        camera->screen_max.z = 1000000.0f;
        camera->screen_max.w = 1.0f;
    }

    owner->camera->set_depth_range(10, 0xFFE3D0);
    owner->camera->unk3d2 = 1;
    owner->camera->set_centre(2048.0f, 2048.0f);
    owner->camera->width_scale = 1.0f;
    owner->camera->unk270 = 0.25f;
    func_002252D0(owner, owner->camera);
    g_display_manager->append_node(owner->camera, -1);
    rebind_motions(owner);
}

/** @brief Name the default camera and set the default view distances and flags. */
FieldClass152410::FieldClass152410()
{
    memset_guess(camera_name, 0, sizeof(camera_name));
    memcpy_guess(camera_name, D_31A8C0, 0x10);
    memset_guess(unk34c, 0, sizeof(unk34c));
    next_camera = 0;
    unk308 = 0;
    camera = 0;
    transform = 0;
    depth_of_field = 0;
    unk36e = 0;
    unk334 = 22.4f;
    unk340 = 0;
    unk370_0 = 1;
    unk370_1 = false;
    unk370_2 = false;
    unk370_3 = false;
    unk344 = 40.0f;
    unk348 = 1000000.0f;
    unk370_4 = false;
}

/**
 * @brief Run the base handler.
 * @param other Other object.
 * @return Status result.
 */
s32 FieldClass152430::func_00204480(void* other)
{
    return FieldClass151510::func_00204480(other);
}

/** @brief Detach the actor and every actor attached to it, then run the base handler. */
void FieldClass152430::func_001DD7B0()
{
    func_00226CC0(this, 0, 0, 0, false);
    FieldClass150060* head = (FieldClass150060*)g_field_context_ref->context->unk04;
    FieldClass150060* current = head;

    while (true)
    {
        current = current->unk08;

        if (head == current)
        {
            break;
        }

        FieldClass152430* actor = static_cast<FieldClass152430*>(current);

        if (actor->unk78 & 0x2)
        {

            if (actor->test_unk148() && this == actor->unk148)
            {
                func_00226CC0(actor, 0, 0, 0, false);
            }
        }
    }

    FieldClass150F90::func_001DD7B0();
}

/**
 * @brief Put a scene entry's model and every descendant's model in a draw layer.
 * @param object Receiver, passed down unchanged.
 * @param bits Remaining flag bits, passed down unchanged.
 * @param bucket Draw layer; zero clears the display manager.
 * @param index Entry index.
 * @param table Scene with the entries.
 */
extern "C" void func_00226A50(void* object, u32 bits, u8 bucket, s32 index, void* table)
{
    LibEntryManager* manager = static_cast<LibEntryManager*>(table);
    LibManagedEntry* entry = &manager->entries[index];

    if (entry->unk00)
    {
        return;
    }

    if (entry->metadata->kind == 1)
    {
        LibTransformOwner* model = static_cast<LibTransformOwner*>(entry->handle);

        if (((u32)model->type_id >> 8) == 1)
        {
            model->layer = bucket;

            if (bucket)
            {
                model->display_manager = reinterpret_cast<LibSceneLayerTable*>(g_renderer)->get_display_manager(bucket);
            }
            else
            {
                model->display_manager = 0;
            }
        }
    }

    s32 count = lib_get_entry_child_count(manager, index);

    for (s32 i = 0; i < count; i++)
    {
        func_00226A50(object, bits, bucket, lib_get_entry_child_index(manager, index, i), table);
    }
}

/**
 * @brief Forward a flag word to func_00226A50: bit 0 passes bucket zero, otherwise the lowest set bit above bit 0
 * gives a bucket from 1 to 32.
 * @param object Receiver.
 * @param flags Flag word.
 * @param index Entry index.
 * @param table Entry table.
 */
extern "C" void func_00226B90(void* object, u32 flags, s32 index, void* table)
{
    if (flags & 1)
    {
        func_00226A50(object, 0, 0, index, table);
        return;
    }

    u32 bits = flags >> 1;

    if (bits == 0)
    {
        return;
    }

    u8 bucket;

    for (bucket = 1; bucket <= 32; bucket++)
    {
        if (bits & 1)
        {
            break;
        }

        bits >>= 1;
    }

    func_00226A50(object, flags >> 1, bucket, index, table);
}

/**
 * @brief Forward a flag word to func_00226A50 with the actor's entry: bit 0 passes bucket zero, otherwise the lowest
 * set bit above bit 0 gives a bucket from 1 to 32.
 * @param flags Flag word.
 */
void FieldClass152430::func_00226C10(u32 flags)
{
    void* table = unk7c;
    s32 index = lib_find_entry_index(static_cast<LibEntryManager*>(table), unk80);

    if (flags & 1)
    {
        func_00226A50(this, 0, 0, index, table);
        return;
    }

    u32 bits = flags >> 1;

    if (bits == 0)
    {
        return;
    }

    u8 bucket;

    for (bucket = 1; bucket <= 32; bucket++)
    {
        if (bits & 1)
        {
            break;
        }

        bits >>= 1;
    }

    func_00226A50(this, flags >> 1, bucket, index, table);
}

/**
 * @brief Copy a matrix row by row.
 * @param matrix Destination matrix.
 * @param other Source matrix.
 * @return A copy of the destination, built from its rows.
 */
static inline LibMatrix44Value assign_matrix_rows(LibMatrix44Value& matrix, const LibMatrix44Value& other)
{
    matrix_row_vector(matrix, 0) = matrix_row_vector(other, 0);
    matrix_row_vector(matrix, 1) = matrix_row_vector(other, 1);
    matrix_row_vector(matrix, 2) = matrix_row_vector(other, 2);
    matrix_row_vector(matrix, 3) = matrix_row_vector(other, 3);
    return LibMatrix44Value(matrix_row_vector(matrix, 0), matrix_row_vector(matrix, 1), matrix_row_vector(matrix, 2), matrix_row_vector(matrix, 3));
}

/**
 * @brief Attach an actor to a parent, or detach it, keeping its position, rotation and scale.
 * @param actor Actor to attach.
 * @param parent New parent, or null to detach.
 * @param name Name of the parent's entry to attach to, or null or empty for its own transform.
 * @param force Nonzero to attach again to the same parent, without converting the placement to the parent's space.
 * @param keep_offset Nonzero to store the parent only, leaving the transform alone.
 * @return 1 when done, 0 when the actor has no transform or the parent has no such entry.
 */
extern "C" s32 func_00226CC0(FieldClass152430* actor, FieldFlaggedListObject* parent, const char* name, s32 force, s32 keep_offset)
{
    void* previous = actor->unk148;

    if (previous == parent && !force)
    {
        return 1;
    }

    if (parent && !keep_offset && !actor->unk80)
    {
        return 0;
    }

    if (parent)
    {
        actor->unk148 = parent;

        if (keep_offset)
        {
            actor->unk2e2_0 = 1;
        }
        else
        {
            if (actor->unk148 && !force)
            {
                LibTransform* transform = static_cast<LibTransform*>(actor->unk80);
                actor->unk20.x = transform->transform.m[0][3];
                actor->unk20.y = transform->transform.m[1][3];
                actor->unk20.z = transform->transform.m[2][3];
                actor->unk20.w = 1.0f;
            }

            actor->unk2e2_0 = 0;
            LibTransform* point;

            if (!name || !name[0])
            {
                point = static_cast<LibTransform*>(reinterpret_cast<FieldClass150F90*>(parent)->unk80);
            }
            else
            {
                memcpy_guess(actor->unk150, name, 16);
                actor->unk150[16] = 0;

                if (!parent->unk7c)
                {
                    return 0;
                }

                point = static_cast<LibTransform*>(lib_find_named_entry(static_cast<LibEntryManager*>(parent->unk7c), actor->unk150));

                if (!point)
                {
                    actor->unk148 = 0;
                    return 0;
                }
            }

            if (!force)
            {
                LibMatrix44Value matrix;

                if (!point->matrix_ready)
                {
                    point->update_transform_matrix();
                }

                func_004CF1C0(&point->base_transform, &matrix);

                if (!static_cast<LibTransform*>(actor->unk80)->matrix_ready)
                {
                    static_cast<LibTransform*>(actor->unk80)->update_transform_matrix();
                }

                assign_matrix_rows(matrix, func_004CF7C0(matrix, *static_cast<LibTransform*>(actor->unk80)->get_transform_matrix()));
                actor->unk20.x = matrix.m[0][3];
                actor->unk20.y = matrix.m[1][3];
                actor->unk20.z = matrix.m[2][3];
                lib_matrix_to_quaternion(reinterpret_cast<FieldVec4B*>(&actor->unk30), &matrix);
            }

            actor->unk14c = static_cast<LibTransform*>(actor->unk80)->parent_transform;
            static_cast<LibTransform*>(actor->unk80)->parent_transform = point;
            static_cast<LibTransform*>(actor->unk80)->set_translation_vector(reinterpret_cast<LibVector4*>(&actor->unk20));
            static_cast<LibTransform*>(actor->unk80)->set_orientation(reinterpret_cast<LibVector4*>(&actor->unk30));
            static_cast<LibTransform*>(actor->unk80)->set_scale_vector(reinterpret_cast<LibVector4*>(&actor->unk40));
            LibTransform* transform = static_cast<LibTransform*>(actor->unk80);
            transform->transform_dirty = 1;
            transform->matrix_ready = 0;
            transform->unk51 = 0;
            static_cast<LibTransform*>(actor->unk80)->update_transform_matrix();
        }
    }
    else
    {
        if (previous && !actor->unk2e2_0 && actor->unk80)
        {
            if (!static_cast<LibTransform*>(actor->unk80)->matrix_ready)
            {
                static_cast<LibTransform*>(actor->unk80)->update_transform_matrix();
            }

            LibTransform* transform = static_cast<LibTransform*>(actor->unk80);
            actor->unk20.x = transform->transform.m[0][3];
            actor->unk20.y = transform->transform.m[1][3];
            actor->unk20.z = transform->transform.m[2][3];
            actor->unk20.w = 1.0f;
            lib_matrix_to_quaternion(reinterpret_cast<FieldVec4B*>(&actor->unk30), static_cast<LibTransform*>(actor->unk80)->get_transform_matrix());
            static_cast<LibTransform*>(actor->unk80)->parent_transform = actor->unk14c;
            static_cast<LibTransform*>(actor->unk80)->set_translation_vector(reinterpret_cast<LibVector4*>(&actor->unk20));
            static_cast<LibTransform*>(actor->unk80)->set_orientation(reinterpret_cast<LibVector4*>(&actor->unk30));
            static_cast<LibTransform*>(actor->unk80)->set_scale_vector(reinterpret_cast<LibVector4*>(&actor->unk40));
            static_cast<LibTransform*>(actor->unk80)->update_transform_matrix();
        }

        actor->unk14c = 0;
        actor->unk148 = 0;
        actor->unk2e2_0 = 0;
    }

    return 1;
}

/**
 * @brief Pass the actor's display offset and a packet word built from its key to the field display.
 * @param actor Actor receiver.
 */
extern "C" void func_00227090(FieldClass152430* actor)
{
    reinterpret_cast<FieldClass151D40*>(g_field_context_ref->context->unk38)->func_0021DC60(actor->unk200, (actor->unk70 << 16) | 0x204);
}

/** @brief Jump the field script to the actor's script offset with its event packet, then set flag 0x40. */
void FieldClass152430::func_002270D0()
{
    reinterpret_cast<FieldClass151D40*>(g_field_context_ref->context->unk38)
        ->func_0021DC60(unk1fc, (unk70 << 16) | 0x203);
    unk204 |= 0x40;
}

void func_00227130(void* object)
{
    FieldClass150F90* actor = static_cast<FieldClass150F90*>(object);
    actor->func_00204A10(actor->unk74);
}

/**
 * @brief Load the actor resource through the base, make sure the motion list exists and apply the actor's 'ATRC'
 *        resource.
 * @param key Resource key, or -1.
 * @return One on success, zero otherwise.
 */
s32 FieldClass152430::func_00204A10(s32 key)
{
    if (!FieldClass151510::func_00204A10(key))
    {
        return 0;
    }

    if (!unk144)
    {
        unk144 = new FieldClass15B890;
    }

    void* resource = func_00201EA0(g_field_context_ref->context->unk2c, 'ATRC', key, &unk2e1);

    if (resource)
    {
        func_0020BF50(resource);
    }

    return 1;
}

/**
 * @brief Run the base handler, reattach the actor to its parent and rebuild the saved motion tracks.
 * @return One on success, zero when the base handler or the reattachment fails.
 */
s32 FieldClass152430::func_00205140()
{
    if (!FieldClass150F90::func_00205140())
    {
        return 0;
    }

    if (unk148 && !func_00226CC0(this, static_cast<FieldFlaggedListObject*>(unk148), unk150, 1, unk2e2_0))
    {
        return 0;
    }

    if (unk144)
    {
        static_cast<FieldClass15B890*>(unk144)->func_002DBC50();
    }

    return 1;
}

/**
 * @brief Restore the saved parent transform, run the base handler, save the motion tracks and free the owned buffer.
 * @param value Release mode; the release ring passes zero, and only then are the tracks saved.
 */
void FieldClass152430::func_00204E40(s32 value)
{
    if (unk148 && unk80)
    {
        static_cast<LibTransform*>(unk80)->parent_transform = unk14c;
        unk14c = 0;
    }

    FieldClass151510::func_00204E40(value);

    if (!value && unk144)
    {
        static_cast<FieldClass15B890*>(unk144)->func_002DBDC0(&unk20);
    }

    if (unk2e1 && unkAC)
    {
        unk2e1 = 0;
        delete unkAC;
        unkAC = 0;
    }
}

/**
 * @brief Return the receiver's heading.
 * @param object Field receiver.
 * @return Heading in radians, from its rotation applied to the x axis.
 */
float func_002273B0(FieldClass152430* object)
{
    LibMatrix44Value matrix;

    vu0_start_microprogram_720_vf5(&object->unk30);
    matrix_row_vector(matrix, 3).x = 0.0f;
    matrix_row_vector(matrix, 3).y = 0.0f;
    matrix_row_vector(matrix, 3).z = 0.0f;
    matrix_row_vector(matrix, 3).w = 1.0f;
    vu0_wait_microprogram();
    vu0_store_rows_vf8_vf10(&matrix);
    FieldVec4B forward(1.0f, 0.0f, 0.0f, 1.0f);
    func_00433730(&matrix, &forward, &forward);
    return func_00142148(forward.z, forward.x);
}

/**
 * @brief Copy the position, drop it to the ground unless held, then reset the cached position and motion.
 * @param value Vector to copy, or null to keep the current one.
 */
void FieldClass152430::func_00205710(const FieldVec4A* value)
{
    if (value)
    {
        unk20 = *value;
    }

    if (!test_unk204(0x202))
    {
        unk20.y = func_00227840();
    }

    unk170 = unk20;
    unk180 = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    unk190 = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
}

/**
 * @brief Set the actor's rotation, aim its facing along the rotated z axis, and optionally interpolate the turn.
 * @param object Actor to update.
 * @param vector New rotation.
 * @param duration Interpolation duration; zero updates immediately.
 */
void func_002274F0(void* object, const FieldVector2624* vector, float duration)
{
    FieldClass152430* actor = static_cast<FieldClass152430*>(object);
    LibMatrix44Value matrix;

    actor->unk1d0 = *reinterpret_cast<const FieldVec4A*>(vector);
    vu0_start_microprogram_720_vf5(&actor->unk1d0);
    matrix_row_vector(matrix, 3).x = 0.0f;
    matrix_row_vector(matrix, 3).y = 0.0f;
    matrix_row_vector(matrix, 3).z = 0.0f;
    matrix_row_vector(matrix, 3).w = 1.0f;
    vu0_wait_microprogram();
    vu0_store_rows_vf8_vf10(&matrix);
    FieldVec4B forward(0.0f, 0.0f, 1.0f, 1.0f);
    func_00433730(&matrix, &forward, &forward);
    actor->unk1a0 = reinterpret_cast<const FieldVec4A&>(forward);

    if (duration == 0.0f)
    {
        actor->unk1f0 = 0.0f;
        actor->unk30 = actor->unk1d0;
        func_002040E0(actor, 2.0f);
    }
    else
    {
        actor->unk1e0 = actor->unk30;
        actor->unk1f0 = duration * actor->unk1f8;
        actor->unk1f4 = 0.0f;
    }
}

/**
 * @brief Update the actor heading, optionally interpolating it.
 * @param actor Actor whose orientation to update.
 * @param heading Heading in radians.
 * @param duration Interpolation duration; zero updates immediately.
 */
void func_00227610(FieldClass152430* actor, float heading, float duration)
{
    FieldVec4A direction;
    FieldVec4A angles;
    direction.x = -lib_sine(heading);
    direction.y = 0.0f;
    direction.z = lib_cosine(heading);
    angles.x = 0.0f;
    angles.y = 0.0f;
    angles.z = 0.0f;
    angles.w = 1.0f;
    lib_direction_angles_xz(reinterpret_cast<LibVector4*>(&angles), reinterpret_cast<LibVector4*>(&direction), 0.0f);
    lib_quaternion_from_euler(reinterpret_cast<FieldVec4B*>(&actor->unk1d0), &angles.x);
    actor->unk1a0 = direction;

    if (duration == 0.0f)
    {
        actor->unk1f0 = 0.0f;
        actor->unk30 = actor->unk1d0;
        func_002040E0(actor, 2.0f);
    }
    else
    {
        actor->unk1e0 = actor->unk30;
        actor->unk1f0 = duration * actor->unk1f8;
        actor->unk1f4 = 0.0f;
    }
}

/**
 * @brief Build a four-float value, pass it through the library helper, and copy it to output.
 * @param unused0 Unused first argument.
 * @param unused1 Unused second argument.
 * @param output Destination for the four floats.
 * @param unused2 Unused float argument.
 */
void func_002276F0(void* unused0, const void* unused1, float* output, float unused2)
{
    float vector[4];
    vector[0] = 0.0f;
    vector[1] = 0.0f;
    vector[2] = 0.0f;
    vector[3] = 1.0f;
    func_4CEE30(vector);
    lib_quaternion_from_euler(reinterpret_cast<FieldVec4B*>(output), vector);
}

/**
 * @brief Turn the actor to face a direction, optionally interpolating it.
 * @param actor Actor whose orientation to update.
 * @param vector Direction to face.
 * @param duration Interpolation duration; zero updates immediately.
 */
void func_00227740(FieldClass152430* actor, const FieldVec4B* vector, float duration)
{
    FieldVec4A direction = *reinterpret_cast<const FieldVec4A*>(vector);
    FieldVec4A angles;
    direction.w = 1.0f;

    if (actor->test_unk204(0x2) && actor->test_unk204(0x800000))
    {
        direction.y = 0.0f;
    }

    float z_angle = vector->w;
    angles.x = 0.0f;
    angles.y = 0.0f;
    angles.z = 0.0f;
    angles.w = 1.0f;
    lib_direction_angles_xz(reinterpret_cast<LibVector4*>(&angles), reinterpret_cast<LibVector4*>(&direction), z_angle);
    lib_quaternion_from_euler(reinterpret_cast<FieldVec4B*>(&actor->unk1d0), &angles.x);
    actor->unk1a0 = *reinterpret_cast<const FieldVec4A*>(vector);

    if (duration == 0.0f)
    {
        actor->unk1f0 = 0.0f;
        actor->unk30 = actor->unk1d0;
        func_002040E0(actor, 2.0f);
    }
    else
    {
        actor->unk1e0 = actor->unk30;
        actor->unk1f0 = duration * actor->unk1f8;
        actor->unk1f4 = 0.0f;
    }
}

/**
 * @brief Select the shape layer for the actor's kind and query the scene's ground height at the actor's position.
 * @return Ground height.
 */
float FieldClass152430::func_00227840()
{
    FieldClass153CD0* scene = reinterpret_cast<FieldClass153CD0*>(g_field_context_ref->context->unk08);
    D_001B6288 = unk2e0 == 0 ? 2 : 1;
    D_001B628C = 0xFF;
    FieldVec4B position = reinterpret_cast<const FieldVec4B&>(unk20);
    position.w = 1.0f;

    if (test_unk204(0x100))
    {
        position.y += 25.0f;
        return scene->func_00259270(&position, 0);
    }
    else
    {
        return scene->func_00259270(&position, 0);
    }
}

/**
 * @brief Measure the vector's squared xyz length.
 * @param v Vector to measure.
 * @return Squared length of the xyz components.
 */
static inline float field_length_squared(const FieldVec4B& v)
{
    FieldVec4A out;
    vu0_length_squared_xyz(&v, &out);
    return out.x;
}

/**
 * @brief Read a transform's position from its combined matrix.
 * @param transform Transform to read.
 * @param position Receives the position, with w set to one.
 */
static inline void field_carrier_position(const LibTransform* transform, FieldVec4B* position)
{
    position->x = transform->base_transform.m[0][3];
    position->y = transform->base_transform.m[1][3];
    position->z = transform->base_transform.m[2][3];
    position->w = 1.0f;
}

/**
 * @brief Read the frame's tick count.
 * @return Ticks elapsed this frame.
 */
static inline float field_ticks()
{
    return g_frame_ticks;
}

/** @brief Apply the motion step, settle on the ground or follow the carrier, then sync the transform. */
void FieldClass152430::func_001DE3B0()
{
    FieldVec4B step = reinterpret_cast<const FieldVec4B&>(unk180) + reinterpret_cast<const FieldVec4B&>(unk190);
    reinterpret_cast<FieldVec4B&>(unk20) += step;

    if (!unk148)
    {
        if (!field_motion_flag(this, 0xA00))
        {
            float ground;

            if (!field_motion_flag(this, 0x8000000) &&
                (field_length_squared(step) || field_motion_flag(this, 0x180) || !unk2e0))
            {
                ground = func_00227840();
                unk204 &= ~0x80;
            }
            else
            {
                ground = unk20.y;
            }

            if (field_motion_flag(this, 2))
            {
                if (ground < unk20.y)
                {
                    unk20.y = ground;
                }
            }
            else
            {
                if (field_motion_flag(this, 0x100))
                {
                    unk20c += 0.05f * (980.665f * g_frame_seconds);
                    unk20c -= 0.01f * unk20c * field_ticks();
                    float height = unk170.y + unk20c * field_ticks();

                    if (height < ground || field_motion_flag(this, 0x1000000))
                    {
                        ground = height;
                    }
                    else
                    {
                        unk20c = -(unk20c / 32.0f);

                        if (unk20c < 1.0f)
                        {
                            unk204 &= ~0x100;
                            unk20c = 0.0f;
                        }
                    }
                }
                else
                {
                    unk20c = 0.0f;
                }

                unk20.y = ground;
            }
        }
    }
    else if (unk2e2_0)
    {
        FieldClass150F90* carrier = static_cast<FieldClass150F90*>(unk148);
        const LibTransform* transform = static_cast<const LibTransform*>(carrier->unk80);
        FieldVec4B position;

        if ((carrier->unk78 & 0x2100) || !transform)
        {
            position.set(static_cast<FieldClass150F90*>(unk148)->unk20);
        }
        else
        {
            field_carrier_position(transform, &position);
        }

        reinterpret_cast<FieldVec4B&>(unk20).set(position);
    }

    func_00204FC0(this);
    reinterpret_cast<FieldVec4B&>(unk180) =
        reinterpret_cast<const FieldVec4B&>(unk20) - reinterpret_cast<const FieldVec4B&>(unk170);
}

extern "C" void func_45F2B0(void* first, void* second);

/**
 * @brief Return a vector's xyz length.
 * @param v Vector to measure.
 * @return Length of the xyz components.
 */
static inline float field_vector_length(const FieldVec4B& v)
{
    FieldVec4A out;
    vu0_length_xyz(&out, &v);
    return out.x;
}

/**
 * @brief Test whether the actor's vector at offset 0x1C0 is nonzero.
 * @param actor Actor to test.
 * @return True when x, y or z is nonzero.
 */
static inline bool has_velocity(const FieldClass152430* actor)
{
    return actor->unk1c0.x != 0.0f || actor->unk1c0.y != 0.0f || actor->unk1c0.z != 0.0f;
}

/**
 * @brief Move the actor's transform to a position and rebuild its matrices.
 * @param actor Actor to move.
 * @param position New position.
 */
static inline void move_transform(FieldClass152430* actor, const void* position)
{
    static_cast<LibTransform*>(actor->unk80)->set_translation_vector(static_cast<const LibVector4*>(position));
    static_cast<LibTransform*>(actor->unk80)->update_transform_matrix();
    mark_transpose_current(static_cast<LibTransform*>(actor->unk80));
}

/** @brief Test this frame's motion against the field and the other actors, and keep the part of it that is free. */
void FieldClass152430::func_00227CC0()
{
    memset_guess(&unk280, 0, sizeof(unk280));

    if (unk204 & 0x200)
    {
        return;
    }

    unk204 &= ~0x20007000;
    FieldClass151510* scene = static_cast<FieldClass151510*>(g_field_context_ref->context->unk08->current_object);

    if (!unkA8 || !scene || field_motion_flag(this, 8))
    {
        return;
    }

    if (!scene->unkA8)
    {
        return;
    }

    u8 blocked;
    D_001B6288 = unk2e0 == 0 ? 2 : 1;
    D_001B628C = 0xFF;
    FieldClass154D20* channel = scene->unkA8;
    FieldClass1515D0* other = unkA8->func_001DDCD0();
    unk20.w = 1.0f;
    unk180.w = 1.0f;
    unk190.w = 1.0f;
    FieldClass152430* found;
    FieldVec4B motion = reinterpret_cast<const FieldVec4B&>(unk180) + reinterpret_cast<const FieldVec4B&>(unk190);
    FieldVec4B correction(0.0f, 0.0f, 0.0f, 0.0f);
    FieldVec4B position = reinterpret_cast<const FieldVec4B&>(unk20);

    if (!field_motion_flag(this, 0x202))
    {
        if (field_length_squared(motion))
        {
            FieldVec4B probe = position + motion;
            ResidentContextRef* ref = g_field_context_ref;
            motion.y = reinterpret_cast<FieldClass153CD0*>(ref->context->unk08)->func_00259270(&probe, 0) - position.y;

            if (!(ee_abs(motion.y) <= 100.0f))
            {
                motion.y = 0.0f;
            }
        }
        else
        {
            motion.y = 0.0f;
        }
    }

    blocked = func_0020CE40(reinterpret_cast<FieldClass151640*>(channel), other, reinterpret_cast<FieldVec4A*>(&position));

    if (blocked)
    {
        const LibShapeTestResult1C& last = D_0050CB30;
        D_001B6438 = D_001B656C;
        FieldVec4B normal = position - reinterpret_cast<const FieldVec4B&>(unk20);
        func_004CF640(&normal.x);
        normal *= -reinterpret_cast<FieldShapeRecord20*>(last.unk10)->unk00;
        normal += position;
        func_45F2B0(last.unk04, last.unk08);
        vu0_load_vf8(&normal);

        if (func_0045EA10(static_cast<FieldShapeRecord20*>(last.unk0c), static_cast<FieldShapeRecord20*>(last.unk10)))
        {
            correction = position - reinterpret_cast<const FieldVec4B&>(unk20);
        }

        unk204 |= 0x20000000;
    }

    FieldVec4B moved = position + motion;
    move_transform(this, &moved);

    if (func_0020D330(channel, other))
    {
        const FieldVec4B* zero = &FieldVec4B(0.0f, 0.0f, 0.0f, 0.0f);
        blocked = true;
        D_001B6438 = D_001B656C;
        correction.set(*zero);
        position.set(unk20);
    }

    found = 0;
    FieldListOwner94* list = reinterpret_cast<FieldListOwner94*>(this->owner);

    if (!blocked)
    {
        found = this;

        if (func_001DDD30(list, &found))
        {
            blocked = true;
            D_001B6438 = D_001B656C;
        }
    }
    else
    {
        const FieldShapeContact60& last = reinterpret_cast<const FieldShapeContact60&>(D_0050CB30);
        unk220 = last;
    }

    if (blocked)
    {
        const FieldVec4B* zero = &FieldVec4B(0.0f, 0.0f, 0.0f, 0.0f);
        reinterpret_cast<FieldVec4B&>(unk190).set(*zero);
        const FieldShapeContact60& last = reinterpret_cast<const FieldShapeContact60&>(D_0050CB30);
        FieldShapeContact60 hit = last;
        FieldVec4B destination = motion + correction;

        if (!field_motion_flag(this, 0x200) && func_002039A0(channel, other, reinterpret_cast<const FieldVec4A*>(&position),
                                                             reinterpret_cast<const FieldVec4A*>(&destination), reinterpret_cast<FieldVec4A*>(&motion), &found))
        {
            unk204 |= 0x4000;
            reinterpret_cast<FieldVec4B&>(unk180).set(motion);
            const FieldVec4B* zero = &FieldVec4B(0.0f, 0.0f, 0.0f, 0.0f);
            correction.set(*zero);
        }
        else
        {
            if (found)
            {
                unk204 |= 0x1000;
            }
            else
            {
                unk204 |= 0x2000;
            }

            FieldVec4B step = motion;
            bool moved_any = false;

            if (!field_motion_flag(this, 2))
            {
                step.y = 0.0f;
            }

            LibVector4 saved[12];
            float length;
            func_45F2B0(hit.owner, hit.unk08);

            for (;;)
            {
                motion *= 0.5f;
                length = field_vector_length(motion);

                if (length < 10.0f && !blocked && !moved_any)
                {
                    break;
                }

                if (length <= 0.0f)
                {
                    break;
                }

                if (length <= 5.0f)
                {
                    const FieldVec4B* zero = &FieldVec4B(0.0f, 0.0f, 0.0f, 0.0f);
                    step.set(*zero);
                    motion.set(step);
                }

                moved_any = true;

                if (blocked)
                {
                    step -= motion;
                }
                else
                {
                    step += motion;
                }

                destination = position + step;
                vu0_load_vf8(&destination);
                blocked = func_0045EA10(hit.record, static_cast<FieldShapeRecord20*>(hit.unk10));

                if (blocked)
                {
                    continue;
                }

                vu0_save_vf1_vf9(saved);
                move_transform(this, &destination);
                blocked = func_0020D330(channel, other);

                if (!blocked)
                {
                    found = this;
                    blocked = func_001DDD30(list, &found);
                }

                vu0_restore_vf1_vf9(saved);
            }

            bool still = false;

            if (unk70)
            {
                if (!found)
                {
                    still = true;
                }
                else if (found->unk70)
                {
                    still = true;
                }
            }
            else if (!found || (found && !has_velocity(found)))
            {
                still = true;
            }

            bool stuck = moved_any;

            if (!stuck && length == 0.0f)
            {
                stuck = true;
            }

            if (still && blocked && stuck)
            {
                const FieldShapeContact60& last = reinterpret_cast<const FieldShapeContact60&>(D_0050CB30);
                reinterpret_cast<FieldShapeContact60&>(unk280) = last;

                if (found && !(found->unk78 & 0x200))
                {
                    step.set(found->unk20);
                    reinterpret_cast<FieldVec4B&>(unk180) = reinterpret_cast<const FieldVec4B&>(unk20) - step;
                }
                else
                {
                    FieldVec4B offset(0.0f, 0.0f, 0.0f, 1.0f);
                    s32 count = unk2e0 == 0 ? 2 : 1;

                    for (s32 i = 0; i < count; i++)
                    {
                        float turn = 0.0f;
                        float heading = func_00142148(unk180.z, unk180.x);
                        float radius = i == 0 ? 60.0f : 200.0f;

                        while (!(turn <= -6.2831855f))
                        {
                            float angle = heading + turn;
                            offset.x = radius * lib_cosine_degree9(angle);
                            offset.z = radius * lib_sine_degree9(angle);
                            position.x = unk20.x + offset.x;
                            position.y = unk20.y + offset.y;
                            position.z = unk20.z + offset.z;
                            position.w = unk20.w;
                            move_transform(this, &position);
                            blocked = func_0020D330(channel, other);

                            if (!blocked)
                            {
                                found = this;
                                blocked = func_001DDD30(list, &found);

                                if (!blocked)
                                {
                                    reinterpret_cast<FieldVec4B&>(unk180).set(offset);
                                    break;
                                }
                            }

                            turn -= 0.2617994f;
                        }

                        if (!blocked)
                        {
                            break;
                        }
                    }

                    if (blocked)
                    {
                        const FieldVec4B* zero = &FieldVec4B(0.0f, 0.0f, 0.0f, 0.0f);
                        reinterpret_cast<FieldVec4B&>(unk180).set(*zero);
                    }
                }

                unk180.w = 1.0f;
                func_004CF640(&unk180.x);
                reinterpret_cast<FieldVec4B&>(unk180) *= 5.0f;
            }
            else if (moved_any)
            {
                reinterpret_cast<FieldVec4B&>(unk180).set(step);
            }
            else
            {
                const FieldVec4B* zero = &FieldVec4B(0.0f, 0.0f, 0.0f, 0.0f);
                reinterpret_cast<FieldVec4B&>(unk180).set(*zero);
            }
        }
    }

    static_cast<LibTransform*>(unk80)->set_translation_vector(reinterpret_cast<const LibVector4*>(&unk20));
    static_cast<LibTransform*>(unk80)->update_transform_matrix();
    reinterpret_cast<FieldVec4B&>(unk180) += correction;

    if (!field_motion_flag(this, 2))
    {
        unk180.y = 0.0f;
    }
}

/** @brief Update the base actor and its node list, then advance the turn toward the target rotation. */
void FieldClass152430::update()
{
    FieldClass151510::update();
    reinterpret_cast<FieldClass1502A0*>(&unkc4)->update_nodes();

    if (unk1f0 == 0.0f)
    {
        return;
    }

    unk1f4 += g_frame_seconds;
    lib_quaternion_slerp_async(reinterpret_cast<FieldVec4B*>(&unk30), reinterpret_cast<FieldVec4B*>(&unk1e0), reinterpret_cast<FieldVec4B*>(&unk1d0), unk1f4 / unk1f0);

    if (!(unk1f4 < unk1f0))
    {
        unk1f0 = 0.0f;
        unk30 = unk1d0;
    }
}

/**
 * @brief Copy the vector at 0x20 to 0x170, set the vectors at 0x180 and 0x190 to (0, 0, 0, 1), clear 0x1F0 and
 * flag bit 0, then call slot 30.
 */
void FieldClass152430::func_00228DD0()
{
    unk170 = unk20;
    unk180 = FieldVec4A(0.0f, 0.0f, 0.0f, 1.0f);
    unk190 = FieldVec4A(0.0f, 0.0f, 0.0f, 1.0f);
    unk1f0 = 0.0f;
    unk204 &= ~1;
    func_00203A30();
}

// TODO: Out of line in text_0022DC70, inlined into ~FieldClass152430 here; the game's copy follows it.
inline FieldClass152E50::~FieldClass152E50()
{
}

// TODO: Out of line in text_00207AF0, inlined into ~FieldClass152430 here.
inline FieldClass151510::~FieldClass151510()
{
    if (unkA8)
    {
        delete unkA8;
        unkA8 = 0;
    }
}

/** @brief Release the shadow, the owned buffer and the camera's hold on this actor, then destroy the command list. */
FieldClass152430::~FieldClass152430()
{
    delete unk144;
    unk144 = 0;

    if (unk2e1 && unkAC)
    {
        ::operator delete(unkAC);
        unkAC = 0;
    }

    FieldClass152410* camera = static_cast<FieldClass152410*>(g_field_context_ref->context->unk14);

    if (camera)
    {
        func_001FF4A0(reinterpret_cast<FieldFlaggedPointerA0*>(&camera->unk250), this);
    }
}

/** @brief Release the scalar track and record array, then destroy the list. */
FieldClass15B890::~FieldClass15B890()
{
    if (unk90)
    {
        unk90->func_001DF230();
        unk90 = 0;
    }

    delete[] unk98;
    unk98 = 0;
}

/** @brief Start with no motion, unit scale, the command list owned by this actor, and type bit 0x2 set. */
FieldClass152430::FieldClass152430()
{
    unkc4.unk7c = this;
    func_00228DD0();
    unk204 = 0;
    unk144 = 0;
    unk1fc = 0;
    unk200 = 0;
    unk20c = 0.0f;
    unk210 = 0;
    unk2e0 = 0;
    unk1a0 = FieldVec4A(0.0f, 0.0f, 0.0f, 1.0f);
    unk1c0 = FieldVec4A(0.0f, 0.0f, 0.0f, 1.0f);
    unk208 = 0;
    unk148 = 0;
    unk14c = 0;
    unk2e2_0 = 0;
    unk1f8 = 1.0f;
    unkB0 = 0;
    unk2e1 = 0;
    memset_guess(&unk220, 0, sizeof(unk220));
    memset_guess(unk150, 0, 0x11);
    unk78 |= 2;
}

/** @brief Free the buffer and release the transition's texture. */
FieldClass1524C0::~FieldClass1524C0()
{
    ::operator delete(buffer);
    buffer = 0;
    g_texture_cache->release_texture(0x4A6F686E, 0x40);
}

/**
 * @brief Return the list kind the transition is added to.
 * @return Always 3.
 */
s32 FieldClass152600::get_default_list_kind()
{
    return 3;
}

/** @brief Use the transition's own draw bucket. */
void FieldClass152600::set_default_draw_bucket()
{
    draw_bucket = draw_bucket_default;
}

/** @brief Allocate the transition's packet from the field context's heap. */
void FieldClass1524C0::allocate_packet()
{
    void* heap = resident_exchange_allocation_heap(g_field_context_ref->context->unk6c);
    packet = new (0) FieldClass1525F0(0x100);
    resident_exchange_allocation_heap(heap);
}


/**
 * @brief Finish the transition's packet.
 * @param arg Unused.
 */
void FieldClass1524C0::func_001DDB30(void* arg)
{
    lib_finish_packet(this);
}

/** @brief Clear the field object's link to this transition. */
void FieldClass1524C0::unlink()
{
    FieldContext29310* context = (FieldContext29310*)g_field_context_ref->context;
    FieldOwner29310* owner = context->owner;

    if (this == owner->linked)
    {
        owner->linked = 0;
    }
}

/** @brief Mark the transition drawn and queue its packet chunks, with the completion callback on the last one. */
void FieldClass1524C0::render()
{
    FieldTransitionChunk* chunk = chunks;
    u32* extra = extra_packets;

    dma_pending = 1;

    for (s32 i = 0; i < chunk_count; i++)
    {
        if (i < extra_count)
        {
            func_4DC4F0(g_packet_queue, 3, 0, *extra, 0, 0);
            extra++;
        }

        func_4DC4F0(g_packet_queue, 2, 0, chunk->address & 0x0FFFFFFF, chunk->size, 0);
        chunk++;
    }

    func_4DC4F0(g_packet_queue, 2, 0, chunk->address & 0x0FFFFFFF, chunk->size, static_cast<FieldClass1DD400*>(this));
}

/**
 * @brief Add the drawing state packet to the transition's packet: TEXFLUSH, TEXCLUT, TEX1_2, ALPHA_2, TEST_2, TEXA
 * and the display's depth buffer as ZBUF_2.
 * @param transition Transition whose packet to extend.
 */
extern "C" void func_0022A1E0(FieldClass152600* transition);

/** Screen strip in the transition's buffer: its texture request, its upload packet and its pixels. */
struct FieldCaptureStrip
{
    u16 width;
    u16 height;
    s32 size;
    u8 unk08[0x18];
    u64 bitbltbuf;
    u8 unk28[0x58];
    u8 pixels[0x10];
};

extern "C" u64 D_4ED330[];

struct LibRingPacket;

extern "C" LibRingPacket* func_004DB410(LibPacketRing* ring, const LibRingPacket* packet, u64 value);

extern LibPacketRing* D_001B6644;

/**
 * @brief Draw the captured screen strips once the capture has been sent: upload each strip's pixels through the DMA
 *        chain and draw it as a sprite, then add the state packet and close the last chunk.
 * @param matrix View matrix; unused.
 * @param context Packet building context; unused.
 */
void FieldClass1524C0::build_packet(const void* matrix, void* context)
{
    unk63 = 0;
    dma_pending = 0;

    if (!packet)
    {
        return;
    }

    if (capture_state < 2 || !(capture_frame + 1 < g_field_context_ref->context->update_count) || !buffer)
    {
        return;
    }

    chunk_count = 0;
    extra_count = 0;
    // TODO: only the byte-offset address keeps this separate from the other uses of chain, as the game has it.
    chain_cursor = reinterpret_cast<u64*>(reinterpret_cast<u32>(reinterpret_cast<u8*>(this) + 0x140) | UNCACHED_SEGMENT);
    resident_packet_rewind(packet);
    chunks[chunk_count].address = reinterpret_cast<u32>(resident_packet_reserve(packet, 0));
    packet->unk15 = 1;
    resident_packet_set_alpha_2(packet, D_4ED330[0]);
    u64* cursor = reinterpret_cast<u64*>(resident_packet_reserve(packet, 5));

    if (!cursor)
    {
        return;
    }

    cursor[0] = GIF_TAG_NREG(1) | GIF_TAG_EOP | 5;
    reinterpret_cast<GsGifTag*>(cursor)->fields.register0 = GIF_REGISTER_AD;
    cursor[2] = 1;
    cursor[3] = 0x15;
    cursor[4] = 0x356;
    cursor[5] = GS_REGISTER_PRIM;
    cursor[6] = color;
    cursor[7] = GS_REGISTER_RGBAQ;
    cursor[8] = 0x30000;
    cursor[9] = GS_REGISTER_TEST_2;
    cursor[10] = g_display->get_depth_buffer(0) | (1ULL << 32);
    cursor[11] = GS_REGISTER_ZBUF_2;
    resident_packet_align_cursor(packet, reinterpret_cast<u8*>(cursor + 12));
    u32 texture = g_texture_cache->find_texture(
        reinterpret_cast<LibTextureRequest*>((reinterpret_cast<u32>(buffer) + 0x7F) & ~0x7F), 0x4A6F686E, 0x40, 0xFF,
        0, 1, 0);

    if (texture < 2)
    {
        g_texture_cache->release_unstamped();
        texture = g_texture_cache->find_texture(
            reinterpret_cast<LibTextureRequest*>((reinterpret_cast<u32>(buffer) + 0x7F) & ~0x7F), 0x4A6F686E, 0x40,
            0xFF, 0, 1, 0);

        if (texture < 2)
        {
            g_texture_cache->reset();
            texture = g_texture_cache->find_texture(
                reinterpret_cast<LibTextureRequest*>((reinterpret_cast<u32>(buffer) + 0x7F) & ~0x7F), 0x4A6F686E,
                0x40, 0xFF, 0, 1, 0);
        }
    }

    if (texture > 1)
    {
        unk9d4 = texture;
    }
    else
    {
        return;
    }

    float scale_x;
    float scale_y;
    g_display->get_area_scale(&scale_x, &scale_y);
    FieldCaptureStrip* strip =
        reinterpret_cast<FieldCaptureStrip*>((reinterpret_cast<u32>(buffer) + 0x7F) & ~0x7F);
    s32 i;
    s32 left = 0x800 - g_display->display_area.width / 2;
    s32 top = 0x800 - g_display->display_area.height / 2;

    for (i = 0; i < unk9cc; i++)
    {
        if ((((reinterpret_cast<u32>(chain_cursor) & 0x0FFFFFFF) - reinterpret_cast<u32>(chain)) >> 4) < 0x7E)
        {
            u32 upload = reinterpret_cast<u32>(func_004DB410(
                D_001B6644, reinterpret_cast<const LibRingPacket*>(strip),
                (strip->bitbltbuf & ~(0x3FFFULL << 32)) | (((u64)unk9d4 >> 6) << 32)));
            s32 blocks = (strip->size + 15) / 16;
            *chain_cursor = DMA_TAG(7, DMA_TAG_ID_REF, upload + 0x10);
            chain_cursor += 2;
            *chain_cursor = DMA_TAG(blocks, DMA_TAG_ID_REF, strip->pixels);
            chain_cursor += 2;
            *chain_cursor = DMA_TAG(0, DMA_TAG_ID_END, 0);
            chain_cursor += 2;
            extra_packets[extra_count] = reinterpret_cast<u32>(chain_cursor - 6) & 0x0FFFFFFF;
            extra_count++;
        }

        resident_packet_add_register(packet, GS_REGISTER_TEXFLUSH, 0);
        resident_packet_set_tex0_2(packet, g_texture_cache->entries[g_texture_cache->slot_entries[0xFF]].tex0);
        cursor = reinterpret_cast<u64*>(resident_packet_reserve(packet, 4));

        if (!cursor)
        {
            return;
        }

        reinterpret_cast<GsGifTag*>(cursor)->tag = GIF_TAG_NREG(4) | GIF_TAG_FLG_REGLIST | GIF_TAG_EOP | 1;
        reinterpret_cast<GsGifTag*>(cursor)->registers = 0;
        reinterpret_cast<GsGifTag*>(cursor)->fields.register0 = GIF_REGISTER_UV;
        reinterpret_cast<GsGifTag*>(cursor)->fields.register1 = GIF_REGISTER_XYZ2;
        reinterpret_cast<GsGifTag*>(cursor)->fields.register2 = GIF_REGISTER_UV;
        reinterpret_cast<GsGifTag*>(cursor)->fields.register3 = GIF_REGISTER_XYZ2;
        cursor[2] = 0x80008;
        cursor[3] = ((u64)D_001B6694 << 32) | (((s64)(top * 16) << 16) | ((left + i * 0x40) * 16));
        cursor[4] = (s32)((strip->width * 16 + 8) | ((strip->height * 16 - 8) << 16));
        cursor[5] = ((u64)D_001B6694 << 32) | (((left + (i + 1) * 0x40) * 16) | ((s64)((strip->height + top) * 16 - 8) << 16));
        cursor[6] = 0x8000;
        cursor[7] = 0;
        resident_packet_align_cursor(packet, reinterpret_cast<u8*>(cursor + 8));
        // TODO: the two spellings of the end address keep it out of a common subexpression, as the game has it.
        u32 size = (reinterpret_cast<u32>(cursor + 8) - chunks[chunk_count].address) >> 4;
        chunks[chunk_count++].size = size;
        chunks[chunk_count].address = reinterpret_cast<u32>(cursor) + 0x40;
        strip = reinterpret_cast<FieldCaptureStrip*>(reinterpret_cast<u8*>(strip) + (unk9c8 & ~0xF));
    }

    func_0022A1E0(this);
    cursor = reinterpret_cast<u64*>(resident_packet_reserve(packet, 0));
    cursor[0] = GIF_TAG_EOP;
    cursor[1] = 0;
    resident_packet_align_cursor(packet, reinterpret_cast<u8*>(cursor + 2));
    // TODO: the no-op cast makes the compiler load the start address before computing the end, as the game does.
    chunks[chunk_count].size = (reinterpret_cast<u32>(cursor + 2) - static_cast<u32>(chunks[chunk_count].address)) >> 4;
    unk63 = 1;
}

/** Image capture with the field heap's operator new and delete; vtable 0x152560. */
class FieldClass152560 : public LibImageCapture
{
public:
    /** @brief Set the capture's type. */
    FieldClass152560()
    {
        type_id = 0x400D;
    }

    /**
     * @brief Allocate storage from the field heap.
     * @param size Size in bytes.
     * @return Storage.
     */
    static void* operator new(u32 size);

    /**
     * @brief Release storage through the Lib heap.
     * @param object Storage to release.
     */
    static void operator delete(void* object);

    virtual ~FieldClass152560();

    u8 unk210[0x10];
};

/**
 * @brief Halve a value in double precision.
 * @param value Value.
 * @return Half of it.
 */
static float field_transition_unused_scale(float value)
{
    // TODO: FieldClass1524C0::update only gets its registers when an earlier function in this file has called a
    // two-argument double helper. Nothing before it in the game does, so I think the original had one the linker
    // removed; this stands in for it.
    return (float)(0.5 * value);
}

/** @brief Capture the screen into the buffer in 64-pixel strips, then run the transition once they're stored. */
void FieldClass1524C0::update()
{
    if (!g_texture_cache)
    {
        destroy();
        return;
    }

    switch (capture_state)
    {
    case 0:
        if (elapsed < 0.0f && buffer && (g_field_context_ref->context->render_count & 1))
        {
            float scale_x;
            float scale_y;
            g_display->get_area_scale(&scale_x, &scale_y);
            u8* texture = reinterpret_cast<u8*>((reinterpret_cast<u32>(buffer) + 0x7F & ~0x7F) | 0x20000000);
            u32 image_size = (unk9c8 - 0x80) >> 4;

            for (s32 i = 0; i < unk9cc; i++)
            {
                LibTextureRequest* request = reinterpret_cast<LibTextureRequest*>(texture);
                u64* packet = reinterpret_cast<u64*>(texture);
                memset_guess(texture, 0, 0x80);
                request->width = 0x40;
                request->height = (u32)(1.0f + 224.0f * scale_y);
                request->psm = 0;
                request->size = unk9c8 - 0x80;
                request->width_log2 = 6;
                request->height_log2 = 9;
                packet[2] = GIF_TAG_NREG(1) | 4;
                reinterpret_cast<GsGifTag*>(packet + 2)->fields.register0 = GIF_REGISTER_AD;
                packet[4] = 0x10000ULL << 32;
                packet[5] = GS_REGISTER_BITBLTBUF;
                packet[6] = 0;
                packet[7] = GS_REGISTER_TRXPOS;
                packet[8] = (u64)(448.0f * scale_y / 2.0f) << 32 | 0x40;
                packet[9] = GS_REGISTER_TRXREG;
                packet[10] = 0;
                packet[11] = GS_REGISTER_TRXDIR;
                packet[14] = (s64)(s32)image_size | (GIF_TAG_EOP | GIF_TAG_FLG_IMAGE | GIF_TAG_NREG(1));
                captures[i] = new FieldClass152560;

                if (captures[i])
                {
                    captures[i]->default_draw_bucket = unk9d9;
                    captures[i]->unk65 = 1;
                    lib_image_capture_store(captures[i], texture + 0x80, g_display->buffers[0].environment.context1.frame.base_pointer << 5, unk9cc, 0,
                                            i * 0x40, 0, request->width, request->height);
                    static_cast<LibRenderer*>(g_renderer)->append_node(captures[i], -1);
                }

                texture += unk9c8 & ~0xF;
            }

            color = start_color;
            capture_state = 1;
            capture_frame = g_field_context_ref->context->update_count;
        }

        return;
    case 1:
        if (capture_frame + 1 >= g_field_context_ref->context->update_count)
        {
            return;
        }

        capture_state = 2;

        for (s32 i = 0; i < unk9cc; i++)
        {
            if (captures[i])
            {
                captures[i]->destroy();
                captures[i] = 0;
            }
        }
    }

    FieldClass152600::update();
}

/**
 * @brief Start the transition.
 * @param first Starting colour.
 * @param second Unused.
 * @param duration Time the transition runs for.
 * @param mode Transition mode.
 * @param flag Unused.
 * @param angle Start angle.
 * @param third Third start value.
 * @return Nonzero when the transition started.
 */
s32 FieldClass1524C0::start(u32 first, u32 second, float duration, s8 mode, u32 flag, float angle, float third)
{
    float scale_x;
    float scale_y;

    color = first;
    this->duration = duration;
    this->mode = mode;
    this->angle = angle;
    unkcc = third;
    capture_state = 0;
    elapsed = 0.0f;
    elapsed = -1.0f;
    unkf4 = 0;
    start_color = 0x80808080;
    end_color = 0;
    g_display->get_area_scale(&scale_x, &scale_y);
    unk9c8 = ((s32)(224.0f * scale_y + 1.0f) * 256 + 0xFF) & ~0x7F;
    unk9cc = (((u32)(640.0f * scale_x) + 0x3F) & ~0x3F) >> 6;
    buffer = func_00433880(unk9cc * unk9c8 + 0x80, 0);

    if (buffer == 0)
    {
        return 0;
    }

    unkac = 4.0f;
    return 1;
}

/** @brief Clear the timers and mode, cover the whole screen and allocate the packet. */
inline void FieldClass152600::reset()
{
    color = 0;
    elapsed = 0.0f;
    mode = 0;
    draw_bucket_default = 9;
    s32 half_width = g_display->display_area.width / 2;
    s32 half_height = g_display->display_area.height / 2;
    rect.y = 0;
    rect.x = 0;
    rect.width = half_width + half_width;
    rect.height = half_height + half_height;
    depth = D_001B6694 - 0x3F;
    allocate_packet();
}

/** @brief Reset as the base does, one step deeper, without a buffer. */
void FieldClass1524C0::reset()
{
    FieldClass152600::reset();
    depth = D_001B6694 - 0x3E;
    buffer = 0;
    unk9d4 = 0;
}

/** @brief Clear the attached objects and the buffer. */
FieldClass1524C0::FieldClass1524C0()
{
    type_id = 0x400A;
    draw_bucket_default = 10;
    LibVector4 origin;
    origin.w = 1.0f;
    origin.x = 0.0f;
    origin.y = 0.0f;
    origin.z = D_001B6694;
    set_translation_vector(&origin);
    capture_state = 0;
    buffer = 0;

    for (s32 i = 0; i < 16; i++)
    {
        captures[i] = 0;
    }

    unk9d9 = 8;
    FlushCache(0);
}

/** Partial timed object with its elapsed and limit times and its mode bytes. */
struct FieldTimer2A160
{
    u8 unk00[0xA4];
    float elapsed;
    float limit;
    u8 unkAC[0x46];
    s8 unkF2;
    s8 mode;
};

/**
 * @brief Report whether the timed object is still running: modes 1 and 2 run until their flag is set, others
 * until the elapsed time reaches the limit.
 * @param object Timed object.
 * @return One while running, zero otherwise.
 */
extern "C" s32 func_0022A160(void* object)
{
    FieldTimer2A160* timer = static_cast<FieldTimer2A160*>(object);

    if ((timer->mode == 1 || timer->mode == 2) && timer->unkF2 == 0)
    {
        return 1;
    }

    if (timer->elapsed >= timer->limit)
    {
        return 0;
    }

    return 1;
}

/**
 * @brief Finish the transition's packet.
 * @param arg Unused.
 */
void FieldClass152600::func_001DDB30(void* arg)
{
    lib_finish_packet(this);
}

/** GIF A+D packet with the transition's texture, blend, test and depth buffer state. */
struct FieldTransitionStatePacket
{
    GsGifTag tag;
    GsRegisterValue registers[7];
};

/**
 * @brief Add the drawing state packet to the transition's packet: TEXFLUSH, TEXCLUT, TEX1_2, ALPHA_2, TEST_2, TEXA
 * and the display's depth buffer as ZBUF_2.
 * @param transition Transition whose packet to extend.
 */
extern "C" void func_0022A1E0(FieldClass152600* transition)
{
    FieldTransitionStatePacket* state =
        reinterpret_cast<FieldTransitionStatePacket*>(resident_packet_reserve(transition->packet, 8));

    if (state == 0)
    {
        return;
    }

    state->tag.tag = GIF_TAG_NREG(1) | GIF_TAG_EOP | 7;
    state->tag.registers = 0;
    state->tag.fields.register0 = GIF_REGISTER_AD;
    state->registers[0].data = 1;
    state->registers[0].address = GS_REGISTER_TEXFLUSH;
    state->registers[1].data = 4;
    state->registers[1].address = GS_REGISTER_TEXCLUT;
    state->registers[2].data = 0x61;
    state->registers[2].address = GS_REGISTER_TEX1_2;
    state->registers[3].data = 0x44;
    state->registers[3].address = GS_REGISTER_ALPHA_2;
    state->registers[4].data = 0x5000D;
    state->registers[4].address = GS_REGISTER_TEST_2;
    state->registers[5].data = 0x8000008080ULL;
    state->registers[5].address = GS_REGISTER_TEXA;
    state->registers[6].data = g_display->get_depth_buffer(0);
    state->registers[6].address = GS_REGISTER_ZBUF_2;
    resident_packet_align_cursor(transition->packet, reinterpret_cast<u8*>(state + 1));
}

/** @brief Mark the transition drawn and submit its packet. */
void FieldClass152600::render()
{
    dma_pending = 1;
    resident_packet_submit(packet, static_cast<FieldClass1DD400*>(this));
}

/**
 * @brief Get the ALPHA_2 table entry for the start flag's blend mode.
 * @param mode Blend mode.
 * @return Table entry, or the mode itself when it has no entry of its own.
 */
static inline s8 blend_mode_index(s8 mode)
{
    switch (mode)
    {
    case 0:
        return 2;
    case 1:
        return 7;
    case 2:
        return 1;
    }

    return mode;
}

/**
 * @brief Build the transition's packet: a full-screen rectangle (mode 0), a strip over the corner points (mode 1) or
 * a fan out of the centre (mode 2), blended by the start flag's ALPHA_2 mode.
 * @param matrix Unused transform.
 * @param context Draw context.
 */
void FieldClass152600::build_packet(const void* matrix, void* context)
{
    LibScreenBounds bounds;
    u32 inner;
    u32 outer;

    unk63 = 0;
    dma_pending = 0;

    if (!packet)
    {
        return;
    }

    resident_packet_rewind(packet);
    FieldClass1525F0* buffer = packet;
    buffer->unk15 = 1;
    func_0022A1E0(this);
    LibCameraContext* display = g_display;
    bounds.left = 0x800 - display->display_area.width / 2;
    bounds.top = 0x800 - display->display_area.height / 2;
    bounds.right = display->display_area.width / 2 + 0x800;
    bounds.bottom = display->display_area.height / 2 + 0x800;
    rect.y = 0;
    rect.x = 0;
    rect.width = bounds.right - bounds.left;
    rect.height = bounds.bottom - bounds.top;
    s8 blend = blend_mode_index(unkf4);
    resident_packet_set_alpha_2(packet, D_004ED320[blend]);

    if (mode == 1 || mode == 2)
    {
        if (!done)
        {
            inner = color;
            outer = start_color;
        }
        else
        {
            inner = end_color;
            outer = color;
        }
    }

    u32 z = depth + index;

    switch (mode)
    {
    case 0:
    {
        u32 fill = color;
        resident_packet_add_rectangle(packet, rect.x, rect.y, rect.width, rect.height, z, fill);
        break;
    }
    case 1:
    {
        u64* cursor = reinterpret_cast<u64*>(resident_packet_reserve(packet, 6));

        if (!cursor)
        {
            return;
        }

        cursor[0] = GIF_TAG_NREG(10) | GIF_TAG_FLG_REGLIST | GIF_TAG_EOP | 1;
        cursor++;
        cursor[0] = 0;
        GsGifTag* tag = reinterpret_cast<GsGifTag*>(cursor - 1);
        tag->fields.register0 = GIF_REGISTER_PRIM;
        tag->fields.register1 = GIF_REGISTER_RGBAQ;
        tag->fields.register2 = GIF_REGISTER_XYZ2;
        tag->fields.register3 = GIF_REGISTER_RGBAQ;
        tag->fields.register4 = GIF_REGISTER_XYZ2;
        tag->fields.register5 = GIF_REGISTER_RGBAQ;
        tag->fields.register6 = GIF_REGISTER_XYZ2;
        tag->fields.register7 = GIF_REGISTER_RGBAQ;
        tag->fields.register8 = GIF_REGISTER_XYZ2;
        tag->fields.register9 = GIF_REGISTER_NOP;
        cursor++;
        *cursor = 0x24C;
        cursor++;
        *reinterpret_cast<u32*>(cursor) = inner;
        cursor++;
        *cursor = (u64)z << 32 | ((s64)((corners[0].x + 0x800) << 4) | (s64)((corners[0].y + 0x800) << 4) << 16);
        cursor++;
        *reinterpret_cast<u32*>(cursor) = outer;
        cursor++;
        *cursor = (u64)z << 32 | ((s64)((corners[1].x + 0x800) << 4) | (s64)((corners[1].y + 0x800) << 4) << 16);
        cursor++;
        *reinterpret_cast<u32*>(cursor) = inner;
        cursor++;
        *cursor = (u64)z << 32 | ((s64)((corners[3].x + 0x800) << 4) | (s64)((corners[3].y + 0x800) << 4) << 16);
        cursor++;
        *reinterpret_cast<u32*>(cursor) = outer;
        cursor++;
        *cursor = (u64)z << 32 | ((s64)((corners[2].x + 0x800) << 4) | (s64)((corners[2].y + 0x800) << 4) << 16);
        cursor++;
        resident_packet_align_cursor(packet, reinterpret_cast<u8*>(cursor));
        break;
    }
    case 2:
    {
        u64* cursor = reinterpret_cast<u64*>(resident_packet_reserve(packet, 0x16));

        if (!cursor)
        {
            return;
        }

        float step_angle = 0.0f;
        float spread_x = ee_abs(angle);
        float spread_y = ee_abs(unkcc);

        for (s32 i = 0; i < 18; i++)
        {
            switch (i)
            {
            case 0:
            {
                cursor[0] = GIF_TAG_NREG(6) | GIF_TAG_FLG_REGLIST | GIF_TAG_EOP | 1;
                cursor++;
                cursor[0] = 0;
                GsGifTag* tag = reinterpret_cast<GsGifTag*>(cursor - 1);
                tag->fields.register0 = GIF_REGISTER_PRIM;
                tag->fields.register1 = GIF_REGISTER_RGBAQ;
                tag->fields.register2 = GIF_REGISTER_XYZ2;
                tag->fields.register3 = GIF_REGISTER_RGBAQ;
                tag->fields.register4 = GIF_REGISTER_XYZ2;
                tag->fields.register5 = GIF_REGISTER_NOP;
                cursor++;
                *cursor = 0x24D;
                cursor++;
                *reinterpret_cast<u32*>(cursor) = inner;
                cursor++;
                *cursor = (u64)z << 32 | ((s64)(((s32)angle + 0x800) << 4) | (s64)(((s32)unkcc + 0x800) << 4) << 16);
                cursor++;
                continue;
            }
            case 2:
            {
                cursor++;
                cursor[0] = GIF_TAG_NREG(2) | GIF_TAG_FLG_REGLIST | GIF_TAG_EOP | 8;
                cursor++;
                cursor[0] = 0;
                GsGifTag* tag = reinterpret_cast<GsGifTag*>(cursor - 1);
                tag->fields.register0 = GIF_REGISTER_RGBAQ;
                tag->fields.register1 = GIF_REGISTER_XYZ2;
                cursor++;
                break;
            }
            case 10:
            {
                cursor[0] = GIF_TAG_NREG(2) | GIF_TAG_FLG_REGLIST | GIF_TAG_EOP | 8;
                cursor++;
                cursor[0] = 0;
                GsGifTag* tag = reinterpret_cast<GsGifTag*>(cursor - 1);
                tag->fields.register0 = GIF_REGISTER_RGBAQ;
                tag->fields.register1 = GIF_REGISTER_XYZ2;
                cursor++;
                break;
            }
            }

            *reinterpret_cast<u32*>(cursor) = outer;
            cursor++;
            *cursor = (u64)z << 32 | ((s64)(s32)(16.0f * (angle + ((s32)((0.9375f * rect.width + spread_x) * lib_cosine(step_angle)) + 0x800))) |
                                      (s64)(s32)(16.0f * (unkcc + ((s32)((0.9375f * rect.height + spread_y) * -lib_sine(step_angle)) + 0x800))) << 16);
            step_angle += 0.3926991f;
            cursor++;
        }

        resident_packet_align_cursor(packet, reinterpret_cast<u8*>(cursor));
        break;
    }
    default:
        break;
    }

    unk63 = 1;
}

/** Partial owner holding the table of linked objects. */
typedef struct FieldOwner2AA90
{
    u8 unk00[0x5A4];
    void* linked[256];
} FieldOwner2AA90;

/** Partial field context holding the link-table owner. */
typedef struct FieldContext2AA90
{
    u8 unk00[0x38];
    FieldOwner2AA90* owner;
} FieldContext2AA90;

/** @brief Clear this transition's slot in the field object's link table when it still holds the transition. */
void FieldClass152600::unlink()
{
    void** links = ((FieldContext2AA90*)g_field_context_ref->context)->owner->linked;
    void** link = &links[index];

    if (this == *link)
    {
        *link = 0;
    }
}

/**
 * @brief Blend the colour for the time so far and advance the transition; once it is over, restart a two-way
 * transition or destroy a finished one.
 */
void FieldClass152600::update()
{
    if (g_field_context_ref->context->unkdd.unk4)
    {
        destroy();
        return;
    }

    color = 0;

    if (duration == 0.0)
    {
        color = end_color;
    }
    else
    {
        for (s32 shift = 0; shift < 32; shift += 8)
        {
            s32 from = (start_color >> shift) & 0xFF;
            s32 to = (end_color >> shift) & 0xFF;
            color |= (s32)(from + elapsed * (to - from) / duration) << shift;
        }
    }

    if (elapsed < duration)
    {
        float step = unkf5_0 ? 1.0f : g_frame_ticks;

        if (unkac > 0.0f)
        {
            unkac -= step;
        }
        else
        {
            elapsed += step;
        }
    }
    else if ((mode == 1 || mode == 2) && !done)
    {
        done = 1;
        elapsed = 0.0f;
        color = start_color;
    }
    else if ((end_color & 0xFF000000) != 0x80000000)
    {
        destroy();
        return;
    }
}

/**
 * @brief Start the transition.
 * @param first Start colour.
 * @param second End colour.
 * @param duration Time the transition runs for.
 * @param mode Transition mode.
 * @param flag Byte kept at 0xF4.
 * @param angle Start angle of the corner points.
 * @param third Value kept at 0xCC.
 * @return Always 1.
 */
s32 FieldClass152600::start(u32 first, u32 second, float duration, s8 mode, u32 flag, float angle, float third)
{
    color = first;
    this->duration = duration;
    this->mode = mode;
    this->angle = angle;
    unkcc = third;
    done = 0;
    elapsed = 0.0f;
    depth = D_001B6694 - 0x3F;
    draw_bucket_default = 9;
    elapsed = 0.0f;
    unkf4 = flag;
    color = first;
    start_color = first;
    end_color = second;

    if (this->mode == 1)
    {
        this->duration /= 2.0f;
        float corner_angle = 2.3561945f + this->angle;

        for (s32 i = 0; i < 4; i++)
        {
            corners[i].x = (s32)(1.5f * (0.75f * rect.width) * lib_cosine(corner_angle));
            corners[i].y = (s32)(1.5f * (0.75f * rect.height) * -lib_sine(corner_angle));
            corner_angle += 1.5707964f;
        }
    }

    unkac = 5.0f;
    return 1;
}

/** @brief Destroy the packet. */
FieldClass152600::~FieldClass152600()
{
    delete packet;
    packet = 0;
}

FieldClass1525F0::~FieldClass1525F0()
{
    if (!unk14)
    {
        delete unk04;
    }
}

/** @brief Allocate the transition's packet from the field context's heap. */
void FieldClass152600::allocate_packet()
{
    void* heap = resident_exchange_allocation_heap(g_field_context_ref->context->unk6c);
    packet = new (0) FieldClass1525F0(0x80);
    resident_exchange_allocation_heap(heap);
}


/** @brief Clear the rectangle and corner points, reset the transition and place it at the screen depth. */
FieldClass152600::FieldClass152600()
{
    unk65 = 1;
    draw_flags = 0x400;
    type_id = 0x4004;
    unkac = 0.0f;
    index = 0;
    reset();
    LibVector4 origin;
    origin.x = 0.0f;
    origin.w = 1.0f;
    origin.y = 0.0f;
    origin.z = D_001B6694;
    set_translation_vector(&origin);
    unkf5_0 = 0;
    FlushCache(0);
}

/** @brief Destroy the capture. */
FieldClass152560::~FieldClass152560()
{
}

// TODO: Field keeps its own copy of this (0x22B440) next to the capture's destructor, so it's inline in this unit.
inline void LibImageCapture::set_default_draw_bucket()
{
    draw_bucket = default_draw_bucket;
}

