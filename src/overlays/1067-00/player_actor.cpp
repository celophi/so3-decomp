#include "include_asm.h"
#include "ee.h"
#include "main/resident_data.h"
#include "overlays/lib/quaternion.h"
#include "overlays/lib/vector_inlines.h"
#include "vu0.h"
#include "overlays/1067-00/enemy_actor.h"
#include "overlays/1067-00/event_actor.h"
#include "overlays/1067-00/field_transition.h"
#include "overlays/1067-00/foot_placement.h"
#include "overlays/1067-00/height_map_object.h"
#include "overlays/1067-00/target_shapes.h"
#include "overlays/1067-00/shape_channel.h"
#include "overlays/1067-00/field_frame.h"
#include "overlays/lib/clip_region.h"
#include "overlays/lib/transform.h"
#include "overlays/lib/scene_objects.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/lib/shape.h"
#include "overlays/lib/shape_vu0.h"
#include "overlays/lib/transform_inlines.h"
#include "overlays/lib/camera_context.h"
#include "overlays/1067-00/player_actor.h"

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

extern "C" s32 func_00202310(void* object);

extern "C" void func_42AEC0(LibModel* model);

extern "C" void func_42B000(LibModel* model);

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
