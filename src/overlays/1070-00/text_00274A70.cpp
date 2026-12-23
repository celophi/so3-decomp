#include "include_asm.h"
#include "overlays/1070-00/text_00274A70.h"
#include "overlays/1070-00/text_00284BF0.h"
#include "overlays/1070-00/text_001E2B40.h"
#include "overlays/1067-00/glow_effects.h"
#include "overlays/1067-00/field_transition.h"
#include "overlays/1067-00/target_shapes.h"
#include "overlays/1067-00/script_object.h"
#include "vu0.h"
#include "overlays/lib/vector_inlines.h"
#include "main/resident_data.h"
#include "overlays/lib/image_model.h"
#include "main/main.h"
#include "overlays/1067-00/field_class_154E20_inlines.h"
#include "overlays/1067-00/grid_frame.h"
#include "overlays/1067-00/field_sounds_inlines.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/1067-00/door_state.h"
#include "overlays/1067-00/character_actor.h"
#include "overlays/lib/texture_scroll_channel.h"
#include "overlays/lib/palette_blend_channel.h"
#include "angle.h"
#include "overlays/lib/scene.h"
#include "overlays/lib/model_entries.h"
#include "overlays/lib/renderer.h"
#include "overlays/lib/animation_channels.h"
#include "overlays/1067-00/actor_face.h"
#include "overlays/1067-00/scene_particles.h"
#include "overlays/1067-00/field_camera.h"
#include "overlays/1067-00/field_change.h"
#include "overlays/1067-00/foot_placement.h"
#include "overlays/1067-00/idle_command_list.h"
#include "overlays/1067-00/map_effects.h"
#include "overlays/1067-00/shadow_object.h"
#include "overlays/1067-00/shape_channel.h"
#include "ee.h"
#include "overlays/lib/transitions.h"
#include "overlays/lib/transform.h"
#include "overlays/lib/shape.h"
#include "overlays/lib/shape_vu0.h"
#include "overlays/lib/transform_inlines.h"
#include "overlays/1067-00/field_random.h"
#include "overlays/lib/quaternion.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "sdk/main/libc_0013CA60.h"
#include "overlays/1067-00/field_delta.h"
#include "overlays/1067-00/field_frame.h"
#include "overlays/1067-00/animated_actor.h"
#include "overlays/1067-00/script_actor_commands.h"
#include "overlays/lib/light.h"
#include "overlays/1067-00/attached_actor.h"
#include "overlays/1067-00/enemy_actor.h"
#include "overlays/1067-00/resource_loader_list.h"
#include "overlays/1067-00/named_actor.h"
#include "overlays/1067-00/release_rings.h"
#include "overlays/1067-00/track_actor.h"
#include "sdk/main/libkernl_00121940.h"
#include "sdk/main/libc_guess_00137290.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "sdk/main/libc_guess_0013CD50.h"
#include "overlays/1067-00/field_runtime.h"
#include "overlays/1067-00/field_light.h"
#include "overlays/1067-00/script_field_commands_inlines.h"
#include "overlays/1067-00/field_loader_storage.h"
#include "overlays/1067-00/retained_field.h"

/** Bits of FieldCharacterActor::update_mode, how MOVE_MODE_TRACK moves the actor. */
enum
{
    TRACK_UPDATE_WALK = 0x1,
    TRACK_UPDATE_FACE_MOVE = 0x2,
    TRACK_UPDATE_KEEP_KEY_TABLE = 0x4
};

/** List node holding one of an actor's alternative models, with vtable D_152EE0 in main data. */
class FieldAlternateModelNode : public FieldListObject
{
public:
    /**
     * @brief Allocate through the Lib heap.
     * @param size Allocation size.
     * @return Storage or null.
     */
    static void* operator new(u32 size);

    /**
     * @brief Release through the Lib heap.
     * @param object Storage to release.
     */
    static void operator delete(void* object);

    /** @brief Start with no model and both flags clear. */
    FieldAlternateModelNode()
    {
        model = 0;
        is_own_model = 0;
        current = 0;
    }

    /** @brief Destroy the model unless it is the actor's current one, then destroy the node. */
    virtual ~FieldAlternateModelNode();

    /**
     * @brief Build a model node's scene from its 'CHAR' resource and move the scene's objects into the main renderer.
     *
     * The scene is built against a temporary renderer. The light list's colour at 0x310 is saved before the build and
     * written back afterwards with negative components clamped to zero.
     * @param resource Model resource.
     * @param key Resource key stored in the node.
     */
    void build_model(void* resource, u32 key);

    u8 unk14[4];
    LibScene* model;
    s32 key;
    u8 is_own_model : 1;
    u8 current : 1;
    u8 unk20_2_7 : 6;
};


void func_001E8430(void* object);

void func_121E80(void* owner, void* object);

extern FieldContextRef* D_001B64B0;
extern void* D_001B6620;
extern u32 D_001B65CC;

struct FieldPointerAt540Local
{
    u8 unk00[0x540];
    const u32* unk540;
};

/** Partial receiver containing the optional child pointer at offset 0x548. */
struct FieldOptionalChild548
{
    u8 unk00[0x548];
    void* unk548;
};

struct FieldIndexedTable75780
{
    u8 unk00[0x10];
    s32 count;
    u8 unk14[0x0C];
    void* table;
};

struct FieldIndexedList75760
{
    u8 unk00[0x14];
    void* table;
};

/** Partial callback interface with a method at offset 0x58. */
class FieldCallbackDispatch58Local
{
public:
    virtual void slot08();

    virtual void slot0c();

    virtual void slot10();

    virtual void slot14();

    virtual void slot18();

    virtual void slot1c();

    virtual void slot20();

    virtual void slot24();

    virtual void slot28();

    virtual void slot2c();

    virtual void slot30();

    virtual void slot34();

    virtual void slot38();

    virtual void slot3c();

    virtual void slot40();

    virtual void slot44();

    virtual void slot48();

    virtual void slot4c();

    virtual void slot50();

    virtual void slot54();

    virtual void callback(u32 first, u32 second);
};

/**
 * @brief Scale a vector in place.
 * @param v Vector to scale.
 * @param scale Factor for all four components.
 * @return Copy of the scaled vector.
 */
static inline FieldVec4A scale_offset(FieldVec4A* v, float scale)
{
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
    v->w *= scale;
    return *v;
}

/**
 * @brief Burst glows from a position: a ring of 64 white glows spread around the rotation given by the target angles,
 *        then 32 floating orange sparks with random velocities.
 * @param position Centre of the burst.
 * @param target Euler angles orienting the ring.
 */
void FieldEffect::burst_glows(FieldVec4A* position, FieldVec4A* target)
{
    FieldVec4A rotation;
    lib_quaternion_from_euler(reinterpret_cast<FieldVec4B*>(&rotation), &target->x);
    LibMatrix44Value matrix = lib_quaternion_to_matrix(reinterpret_cast<const FieldVec4B&>(rotation));
    FieldGlowParticle* cell = 0;
    s32 index = 0;
    FieldVec4A offset;
    float angle = 0.0f;
    offset.y = 0.0f;
    offset.w = 1.0f;

    for (s32 i = 0; i < 64; i++, angle += 0.09817477f)
    {
        if (image_model->claim_cell(reinterpret_cast<LibVector4*>(position), reinterpret_cast<LibCommonGridCell**>(&cell), &index) != -1)
        {
            reinterpret_cast<FieldVec4A&>(cell->tail) = *position;
            float radius = resident_random_range(50, 100);
            offset.x = radius * lib_cosine_degree9(angle);
            offset.z = radius * lib_sine_degree9(angle);
            lib_transform_vector(&matrix, &offset, &cell->velocity);
            offset.x *= 0.75f;
            offset.z *= 0.75f;
            lib_transform_vector(&matrix, &offset, &cell->velocity);
            float shade = resident_random_range(0x80, 0xFF);
            reinterpret_cast<FieldVec4A&>(cell->colour) = FieldVec4A(shade, shade, shade, 128.0f);
            cell->size = resident_random_range(1, 5);
        }
    }

    for (s32 i = 0; i < 32; i++)
    {
        if (image_model->claim_cell(reinterpret_cast<LibVector4*>(position), reinterpret_cast<LibCommonGridCell**>(&cell), &index) != -1)
        {
            cell->timer = 20.0f;
            cell->duration = 20.0f;
            reinterpret_cast<FieldVec4A&>(cell->tail) = *position;
            offset.x = resident_random_range(-32, 32);
            offset.y = resident_random_range(-32, 32);
            offset.z = resident_random_range(-32, 32);
            reinterpret_cast<FieldVec4A&>(cell->velocity) = offset;
            reinterpret_cast<FieldVec4A&>(cell->velocity) = scale_offset(&offset, 0.75f);
            float green = resident_random_range(0x40, 0x80);
            reinterpret_cast<FieldVec4A&>(cell->colour) = FieldVec4A(255.0f, 2.0f * green, green, 128.0f);
            cell->floating = 1;
            cell->size = 1.0f;
        }
    }
}

void func_00237FF0(void* object);

void func_00274DB0(FieldUpdateComplete20* object)
{
    func_00237FF0(object);

    if (object->unk20_2)
    {
        return;
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_00274DE0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_00274E50);

void FieldGlowBurst::release()
{
    if (glow_effect != 0)
    {
        lib_object_detach_owner(glow_effect);
        glow_effect->release();
        glow_effect = 0;
    }

    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", __ct__14FieldGlowBurstFv);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_002752C0);

/** Effect whose 150-cell FieldGlowParticles grid holds the glows burst_glows throws (vtable D_156E20 in main data). */
class FieldGlowEffect : public FieldParticleEffect
{
public:
    /** @brief Start with key 7. */
    FieldGlowEffect()
    {
        key = 7;
    }

    /** @brief Destroy the object. */
    virtual ~FieldGlowEffect();

    /**
     * @brief Run one emission step; nothing to do here.
     */
    virtual void emit_step();

    /**
     * @brief Set up the linked image model: primitive 2, fog off, flags.
     * @param target Linked image model.
     */
    virtual void setup_model(LibImageModel* target);

    /** @brief Create the grid for this object. */
    virtual void create_grid();

    /** @brief Run the base update. */
    virtual void update();
};


FieldGlowEffect::~FieldGlowEffect()
{
}

void func_00275390(void* object)
{
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_002753A0);

FieldGlowBurst::~FieldGlowBurst()
{
}

s32 func_002754F0(void* object)
{
    return 4;
}

s32 func_00275500(void* object)
{
    return 0;
}

void func_00275510(void* object)
{
}

float func_00275520(void* object)
{
    return 100.0f;
}

void func_00275530(void* object)
{
}

void func_00275540(void* object)
{
}

void func_00275550(void* object)
{
}

void func_00275560(void* object)
{
}

void func_00275570(void* object)
{
}

void func_00275580(void* object)
{
}

s32 func_00275590(void* object)
{
    return 0;
}

void func_002755A0(void* object)
{
}

void func_002755B0(void* object)
{
}

void func_002755C0(void* object)
{
}

s32 func_002755D0(void* object)
{
    return 0;
}

void func_002755E0(void* object)
{
}

void func_002755F0(void* object)
{
}

void func_00275600(void* object)
{
}

void func_00275610(void* object)
{
}

void func_00275620(void* object)
{
}

s32 func_00275630(void* object)
{
    return 0;
}

void func_00275640(void* object)
{
}

s32 func_00275650(void* object)
{
    return 0;
}

void func_00275660(void* object)
{
}

float func_00275670(void* object)
{
    return 0.0f;
}

void func_00275680(void* object)
{
}

void func_00275690(void* object)
{
}

s32 func_002756A0(void* object)
{
    return 0;
}

void func_002756B0(void* object)
{
}

s32 func_002756C0(void* object)
{
    return 0;
}

void func_002756D0(void* object)
{
}

float func_002756E0(void* object)
{
    return 0.0f;
}

void func_002756F0(void* object)
{
}

FieldGlowParticleArray::FieldGlowParticleArray()
{
    track_bounds = 0;
    cells = 0;
    cell_storage = 0;
    live_cells = 0;
    sub_elements = 0;
    sub_element_storage = 0;
}

void* func_00275760(const void* object, s32 index)
{
    const FieldIndexedList75760* list = (const FieldIndexedList75760*)object;
    return (u8*)list->table + (index * 7 << 4);
}

void* func_00275780(const void* object, s32 index, s32 row)
{
    const FieldIndexedTable75780* table = (const FieldIndexedTable75780*)object;
    s32 offset = index * (table->count - 1) + row;
    return (u8*)table->table + (offset << 6);
}

u32 func_002757A0(const void* object)
{
    return *(const u32*)((const u8*)object + 0x1C);
}

u32 func_002757B0(const void* object)
{
    return *(const u32*)((const u8*)object + 0x0C);
}

u32 func_002757C0(const void* object)
{
    return *(const u32*)((const u8*)object + 0x10);
}

s32 func_002757D0(void* object)
{
    return 1;
}

s32 func_002757E0(const void* object)
{
    const u32* value = (const u32*)((const u8*)object + 0x14);
    return *value != 0;
}

void func_002757F0(void* object, const void* source)
{
    u32* destinationWords = (u32*)object;
    const u32* sourceWords = (const u32*)source;
    destinationWords[3] = sourceWords[3];
    destinationWords[4] = sourceWords[4];
    ((FieldCallbackDispatch58Local*)object)->callback(destinationWords[3], destinationWords[4]);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_00275830);

FieldGlowParticle::FieldGlowParticle()
{
    timer = 15.0f;
    duration = 15.0f;
    trailing = 0;
    floating = 0;
}

FieldGlowParticle::~FieldGlowParticle()
{
}

FieldGlowParticleArray::~FieldGlowParticleArray()
{
    delete[] cell_storage;
    delete live_cells;
    delete[] sub_element_storage;
}

float func_00275F80(void* object)
{
    return 1.0f;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_00275F90);

s32 func_00276020(void* object)
{
    return 9;
}

/**
 * @brief Initialize the receiver, then pass it to the shared owner.
 * @param object Receiver to initialize and process.
 */
void func_00276030(void* object)
{
    func_4D7EB0(object);
    func_121E80(D_001B6620, object);
}

/**
 * @brief Swing a dangling slot's entry transform under gravity towards the ground, keeping it at its rest length
 * from the transform, then turn the entry to point along the result.
 */
void FieldDanglingSlot::swing_under_gravity()
{
    if (!is_initialized)
    {
        is_initialized = 1;

        if (!this->entry->matrix_ready)
        {
            this->entry->update_transform_matrix();
        }

        FieldVec4A anchor;
        LibTransform* entry = this->entry;
        anchor.x = entry->base_transform.m[0][3];
        anchor.y = entry->base_transform.m[1][3];
        anchor.z = entry->base_transform.m[2][3];
        anchor.w = 1.0f;

        if (!this->child->matrix_ready)
        {
            this->child->update_transform_matrix();
        }

        FieldVec4A tip;
        LibTransform* child = this->child;
        tip.x = child->transform.m[0][3];
        tip.y = child->transform.m[1][3];
        tip.z = child->transform.m[2][3];
        tip.w = 1.0f;

        FieldDelta delta = field_delta(anchor, tip);
        rest_length = field_length(delta);
        rest_height = delta.y;
        LibTransform* transform = this->transform;
        delta.x = matrix_row_vector(transform->base_transform, 0).w;
        delta.y = matrix_row_vector(transform->base_transform, 1).w;
        delta.z = matrix_row_vector(transform->base_transform, 2).w;
        delta.w = 1.0f;
        ground_clearance = delta.y - tip.y;
        this->tip = tip;
    }

    if (!this->entry->matrix_ready)
    {
        this->entry->update_transform_matrix();
    }

    FieldVec4A base;
    LibTransform* entry = this->entry;
    ResidentContextRef* context = g_field_context_ref;
    base.x = entry->transform.m[0][3];
    base.y = entry->transform.m[1][3];
    base.z = entry->transform.m[2][3];
    base.w = 1.0f;
    float ground = reinterpret_cast<FieldLoader*>(context->context->loader)
                       ->ground_height_at(reinterpret_cast<const FieldVec4B*>(&this->tip), 0);

    if (!field_motion_flag(owner, ACTOR_FLAG_FLYING))
    {
        fall_speed += 980.665f;
        float y = this->tip.y;
        this->tip.y = y + 0.1f * (fall_speed * g_frame_seconds);

        if (y != ground)
        {
            float limit = ground - ground_clearance;

            if (limit < this->tip.y)
            {
                this->tip.y = limit;
                fall_speed = 0.0f;
            }
        }
    }

    FieldVec4A offset;
    offset.x = this->tip.x - base.x;
    offset.y = this->tip.y - base.y;
    offset.z = this->tip.z - base.z;
    offset.w = this->tip.w;
    offset.w = 1.0f;
    float scale = rest_length / field_vector_length(offset);
    offset.x *= scale;
    offset.y *= scale;
    offset.z *= scale;

    if (field_motion_flag(owner, ACTOR_FLAG_FLYING))
    {
        fall_speed = 10.0f * ((base.y + offset.y - this->tip.y) / g_frame_seconds);
    }

    this->tip.x = base.x + offset.x;
    this->tip.y = base.y + offset.y;
    this->tip.z = base.z + offset.z;
    this->tip.w = base.w;

    if (!this->transform->matrix_ready)
    {
        this->transform->update_transform_matrix();
    }

    LibMatrix44Value matrix = *this->transform->get_transform_matrix();
    matrix.m[0][3] = 0.0f;
    matrix.m[1][3] = 0.0f;
    matrix.m[2][3] = 0.0f;
    vu0_start_microprogram_2d0_vf1_vf4(&matrix);
    vu0_wait_microprogram();
    vu0_store_vf1_vf4(&matrix);
    offset.w = 1.0f;
    lib_transform_vector(&matrix, &offset, &offset);
    offset.y += rest_height;
    FieldVec4B rotation;
    const FieldVec4A& zero = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    base = zero;
    offset.x *= -1.0f;
    offset.y *= -1.0f;
    offset.z *= -1.0f;
    offset.w = 1.0f;
    lib_direction_angles_xz(reinterpret_cast<LibVector4*>(&base), reinterpret_cast<LibVector4*>(&offset), 0.0f);
    lib_quaternion_from_euler(&rotation, &base.x);
    this->entry->set_orientation(reinterpret_cast<const LibVector4*>(&rotation));
    LibTransform* rotated = this->entry;
    rotated->transform_dirty = 1;
    rotated->matrix_ready = 0;
    rotated->unk51 = 0;
    this->entry->update_transform_matrix();
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_002765B0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_00276810);

/**
 * @brief Run the base handler, then copy the position to the attached object and pass the argument on to it.
 * @param arg Argument passed through.
 */
void FieldCharacterActor::apply_blend_mode(void* arg)
{
    FieldAnimatedActor::apply_blend_mode(arg);

    if (reflection)
    {
        FieldObject* attached = reflection;
        reinterpret_cast<FieldVec4B&>(attached->color) = reinterpret_cast<const FieldVec4B&>(color);
        reflection->apply_blend_mode(arg);
    }
}

/**
 * @brief Set the colour of each renderable entry's first kind 6 link to white or black, following the lit flag.
 *
 * Runs only while the refresh flag is set and clears it once the colour is white.
 */
void FieldCharacterActor::apply_lit_colour()
{
    if (!light_refresh)
    {
        return;
    }

    u8 lit = is_lit;
    FieldVec4A color;

    if (lit)
    {
        color = FieldVec4A(1.0f, 1.0f, 1.0f, 1.0f);
    }
    else
    {
        color = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    }

    for (LibModel* entry = static_cast<LibModel*>(lib_find_renderable_entry(scene, 0));
         entry != 0;
         entry = static_cast<LibModel*>(lib_find_next_renderable_entry(scene, entry)))
    {
        LibListSentinel* links = &entry->children.sentinel;

        if (links == 0)
        {
            continue;
        }

        for (LibColorEntry* link = static_cast<LibColorEntry*>(links->next); !at_list_end(links, link);
             link = static_cast<LibColorEntry*>(link->next))
        {
            if (link->kind == 6)
            {
                link->color = color;

                if (!(link->color.x == 1.0f && link->color.y == 1.0f && link->color.z == 1.0f && link->color.w == 1.0f))
                {
                    if (link->unk18 != 1 && link->list)
                    {
                        link->list->unk8d_1 = true;
                    }

                    link->unk18 = 1;
                    link->blend_mode = 0;
                }
                else
                {
                    link->blend_mode = 2;
                }

                break;
            }
        }
    }

    if (lit)
    {
        light_refresh = false;
    }
}

/** @brief Refresh the attachments, then the child objects while the object may act. */
void FieldCharacterActor::apply_motion()
{
    if (is_streamed && !(load_requested && load_finished))
    {
        return;
    }

    FieldActor::apply_motion();

    if (is_active() && slot_count)
    {
        for (s32 i = 0; i < slot_count; i++)
        {
            if (dangling_slots[i] != 0)
            {
                dangling_slots[i]->swing_under_gravity();
            }
        }
    }
}

void func_00276D80(FieldFloatOwner540* object, float value)
{
    object->unk540 = value;

    if (object->unk144 != 0)
    {
        object->unk144->unk90 = value;
    }
}

/**
 * @brief Point a slot at its owner, transform, entry and child.
 * @param slot Slot to fill.
 * @param owner Owning actor.
 * @param transform Owner's transform.
 * @param entry Scene entry.
 * @param child Entry child.
 */
static inline void bind_slot(FieldDanglingSlot* slot, FieldCharacterActor* owner, LibTransform* transform, LibTransform* entry, LibTransform* child)
{
    slot->owner = owner;
    slot->transform = transform;
    slot->entry = entry;
    slot->child = child;
}

extern const char g_dangling_child_prefix[];

extern const char g_dangling_joint_prefix[];

/**
 * @brief Fill the actor's dangling slots from the scene entries whose name starts with "JOINT", each with its first
 * child whose name starts with "GRAVITY".
 * @param create Nonzero to allocate each slot; zero to refill the existing ones, stopping at the first empty one.
 */
void FieldCharacterActor::fill_slots_from_scene(s32 create)
{
    if (slot_count == 0)
    {
        return;
    }

    s32 found = 0;
    s32 count = scene->header->count;

    for (s32 i = 0; i < count; i++)
    {
        LibTransform* entry = static_cast<LibTransform*>(scene->entries[i].handle);

        if (entry == 0)
        {
            continue;
        }

        s32 children = lib_get_entry_child_count(scene, i);

        if (children == 0)
        {
            continue;
        }

        char name[32];
        lib_copy_entry_name(scene, i, name);

        if (strncmp(name, g_dangling_joint_prefix, 5) != 0)
        {
            continue;
        }

        LibTransform* child = 0;

        for (s32 j = 0; j < children; j++)
        {
            lib_copy_entry_name(scene, lib_get_entry_child_index(scene, i, j), name);

            if (strncmp(name, g_dangling_child_prefix, 7) == 0)
            {
                child = static_cast<LibTransform*>(lib_get_entry_child(scene, i, j));
                break;
            }
        }

        if (child == 0)
        {
            continue;
        }

        FieldDanglingSlot* slot;

        if (create)
        {
            slot = new FieldDanglingSlot;
        }
        else
        {
            slot = dangling_slots[found];

            if (slot == 0)
            {
                return;
            }
        }

        bind_slot(slot, this, transform, entry, child);

        if (create)
        {
            slot->is_initialized = 0;
        }

        dangling_slots[found] = slot;
        found++;

        if (found >= slot_count)
        {
            return;
        }
    }
}

void func_00276FE0(FieldCappedByte4A4* object, s8 value)
{
    if (value > 4)
    {
        value = 4;
    }

    object->unk4a4 = value;
    object->unk4a5_0 = 1;
}

void func_00277020(void* receiver)
{
    FieldOptionalChild548* object = (FieldOptionalChild548*)receiver;

    if (object->unk548 != 0)
    {
        func_001E8430(object->unk548);
    }
}

/**
 * @brief Show or hide the actor, then its shadow's marked entries.
 * @param enable Nonzero to show the actor.
 * @param update Nonzero to store the setting on the actor.
 */
void FieldCharacterActor::set_visible(u8 enable, s32 update)
{
    FieldObject::set_visible(enable, update);

    if (reflection != 0)
    {
        set_reflection_visible(reflection, enable);
    }
}

/**
 * @brief Set the motion list's animation target and loop flag, and rebind the current node's channel to it.
 * @param motion Motion list to update.
 * @param target Animation target.
 * @param loop Whether to set MOTION_FLAG_100.
 */
static inline void bind_target(FieldMotionList* motion, u32 target, bool loop)
{
    motion->channel_key = target;

    if (loop)
    {
        motion->flags |= MOTION_FLAG_100;
    }
    else
    {
        motion->flags &= ~0x100;
    }

    FieldMotionNode* node = motion->current;

    if (node && motion->channel_key)
    {
        if (node->animation && motion->channel_key)
        {
            node->channel = lib_animation_find_channel(node->animation, reinterpret_cast<const void*>(motion->channel_key), 10, 0);
        }
        else
        {
            node->channel = 0;
        }
    }
}

extern const char g_character_motion_root_name[];

/**
 * @brief Drop the motion list's current node and release its two blend nodes.
 * @param motion Motion list to clear.
 */
static inline void clear_nodes(FieldMotionList* motion)
{
    motion->current = 0;

    for (s32 i = 0; i < 2; i++)
    {
        if (motion->cache[i])
        {
            motion->cache[i]->release();
            motion->cache[i] = 0;
        }
    }
}

extern const char g_character_transform_name[];

/**
 * @brief Make a model the actor's current scene and bind its transform entries.
 *
 * The motion list replays its current node on the new model, drops its nodes and rebinds its target.
 * @param model Model to switch to.
 * @param flag Nonzero when the model's node is being released.
 */
void FieldCharacterActor::set_current_model(LibScene* model, s32 flag)
{
    if (scene == model)
    {
        return;
    }

    scene = model;
    transform = static_cast<LibTransform*>(lib_find_transform_entry(scene, g_character_transform_name));

    if (transform)
    {
        transform->set_orientation(reinterpret_cast<const LibVector4*>(&rotation));
        transform->set_scale_vector(reinterpret_cast<const LibVector4*>(&scale));
        transform->set_translation_vector(reinterpret_cast<const LibVector4*>(&position));
    }

    FieldMotionList* motion = motion_list;

    if (motion == 0)
    {
        return;
    }

    FieldMotionNode* node = motion->current;

    if (node)
    {
        float start = node->start_frame;
        motion->set_parameters(node->key, motion->flags, start, node->frame,
                              node->frame < 0.0f ? -1.0f * node->frame : 0.0f, node->speed, node->end_frame);
    }

    clear_nodes(motion_list);

    if (flag)
    {
        motion_list->flags &= ~MOTION_SKIP_LISTED;
    }
    else
    {
        motion_list->flags |= MOTION_SKIP_LISTED;
    }

    root_entry = reinterpret_cast<u32>(lib_find_named_entry(scene, g_character_motion_root_name));
    bind_target(motion_list, root_entry, (motion_list->flags & MOTION_FLAG_100) != 0);
}

/**
 * @brief Make one of the actor's model nodes current: the one with the key, or with key -1 the last flagged one.
 * @param actor Actor to update.
 * @param key Node key, or -1.
 */
void select_model_node(FieldCharacterActor* actor, u32 key)
{
    LibListSentinel* node = &actor->alternate_models.sentinel;
    FieldAlternateModelNode* found = 0;

    for (;;)
    {
        node = node->next;

        if (&actor->alternate_models.sentinel == node)
        {
            break;
        }

        FieldAlternateModelNode* shape = reinterpret_cast<FieldAlternateModelNode*>(node);
        shape->current = 0;

        if (key == -1)
        {
            if (shape->is_own_model)
            {
                found = shape;
            }
        }
        else if (key == shape->key)
        {
            found = shape;
        }
    }

    if (found != 0)
    {
        lib_scene_set_hidden(actor->scene, true);
        actor->set_current_model(found->model, found->is_own_model);
        lib_scene_set_hidden(actor->scene, false);
        setup_actor_helpers(actor);
        found->current = 1;
    }
}

/**
 * @brief Detach and release every shape in the actor's list, noting on each whether its record was handed back.
 * @param actor Actor to update.
 */
void release_attached_resources(FieldCharacterActor* actor)
{
    FieldAlternateModelNode* shape;
    LibListSentinel* node = actor->alternate_models.sentinel.next;

    for (;;)
    {
        if (&actor->alternate_models.sentinel == node)
        {
            break;
        }

        shape = reinterpret_cast<FieldAlternateModelNode*>(node);
        node = node->next;

        if (shape->is_own_model && shape->model)
        {
            actor->set_current_model(shape->model, 1);
            shape->current = 1;
        }
        else
        {
            shape->current = 0;
        }

        lib_object_detach_owner(shape);
        shape->release();
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_00277470);

/**
 * @brief Unless TRACK_UPDATE_KEEP_KEY_TABLE is set, go back to the default (or alternate idle) key table and movement
 *        state 0.
 * @param object Actor to reset.
 * @param flags TRACK_UPDATE_ bits.
 */
void reset_key_table(FieldCharacterActor* object, u8 flags)
{
    if ((flags & TRACK_UPDATE_KEEP_KEY_TABLE) == 0)
    {
        object->key_table = object->uses_alternate_idle ? g_alternate_key_table : g_default_key_table;
        object->move_state = 0;
    }
}


/**
 * @brief Switch the actor to MOVE_MODE_TRACK, remembering the mode it leaves, and reset its key table unless
 *        TRACK_UPDATE_KEEP_KEY_TABLE is set.
 * @param flags TRACK_UPDATE_ bits, stored as update_mode.
 * @param value Lean scale.
 */
void FieldCharacterActor::start_track_mode(u8 flags, float value)
{
    if (move_mode != MOVE_MODE_TRACK)
    {
        paused_move_mode = move_mode;
    }

    move_mode = MOVE_MODE_TRACK;
    follows_track = 0;
    this->update_mode = flags;
    this->lean_scale = value;

    if ((flags & TRACK_UPDATE_KEEP_KEY_TABLE) == 0)
    {
        key_table = uses_alternate_idle ? g_alternate_key_table : g_default_key_table;
        move_state = 0;
    }
}

void* func_00277690(const FieldPointerOwner588* object)
{
    if (object->unk588 == 0)
    {
        return 0;
    }

    return object->unk588->unk48;
}

#pragma push
#pragma inline_depth(6)
/**
 * @brief Queue the actor's 0x2E animation on its command list, then switch the list to mode 2, pick the actor's idle
 * table and mark its player.
 * @param actor Actor to update.
 */
void queue_idle_animation(FieldAnimatedActor* actor)
{
    FieldStartAnimationCommand* command = new FieldStartAnimationCommand(actor->motion_set | 0x2E0000, 1, 1.0f, 0.0f, -1.0f, 15.0f, 1);
    actor->idle_commands->append_node(command, -1);

    start_queued_commands(actor->idle_commands, 2);
    actor->motion_options = MOTION_OPTION_ROOT_MOTION;
    actor->key_table = actor->uses_alternate_idle ? g_alternate_key_table : g_default_key_table;

    if (actor->motion_list->current)
    {
        actor->motion_list->current->loop_count = 1;
    }

    actor->move_state = 0;
    actor->motion_list->flags |= MOTION_FLAG_100;
}
#pragma pop

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_00277810);

/**
 * @brief Start the actor: unless it is held, run the base start, mark it started and set up its motion; a held
 * actor only clears its first two state bits.
 * @return Zero when the base start fails, otherwise one.
 */
s32 FieldCharacterActor::reload()
{
    if (!is_streamed)
    {
        if (!start())
        {
            return 0;
        }

        fill_slots_from_scene(0);
    }
    else
    {
        is_unloaded = 0;
        unload_pending = 0;
    }

    return 1;
}

/**
 * @brief Run FieldAnimatedActor's copy and, when it succeeds, set up the actor's helpers.
 * @param other Actor to copy.
 * @return 1 when set up; otherwise 0.
 */
s32 FieldCharacterActor::copy_from(void* other)
{
    if (FieldAnimatedActor::copy_from(other) == 0)
    {
        return 0;
    }

    setup_actor_helpers(this);
    return 1;
}

/**
 * @brief Switch the actor to MOVE_MODE_PUSHED, unless it is in an event, and set its scaled push vector.
 * @param direction Push direction.
 */
void FieldCharacterActor::start_push(const FieldVec4B* direction)
{
    if (actor_flags & ACTOR_FLAG_IN_EVENT)
    {
        return;
    }

    if (move_mode != MOVE_MODE_PUSHED)
    {
        pushed_move_mode = move_mode;
        move_mode = MOVE_MODE_PUSHED;
    }

    pushed_distance = 0.0f;
    push_velocity.set(*direction);
    push_velocity *= 1.5f;
}

/**
 * @brief Test whether an actor can be pushed aside by other characters (ACTOR_FLAG_PUSHABLE).
 * @param actor Actor to test.
 * @return One when it can, otherwise zero.
 */
static inline s32 is_pushable(const FieldActor* actor)
{
    if (actor->actor_flags & ACTOR_FLAG_PUSHABLE)
    {
        return 1;
    }

    return 0;
}

/**
 * @brief Move an actor towards a free spot: first try pushing the touched actor aside, then try the requested move
 *        and moves turned up to 50 degrees either way.
 * @param actor Actor receiver.
 * @param channel Actor's channel.
 * @param other Shape the actor is tested against.
 * @param position Actor position.
 * @param offset Requested move; only x and z are used.
 * @param out Receives the free move that was found.
 * @param target In: actor touched. Out: actor touched, or null.
 * @return Zero when blocked or when the touched actor was pushed, one when the move is free.
 */
u8 character_query_move(FieldCharacterActor* actor, FieldShapeChannel* channel, FieldShapeResource* other,
                            const FieldVec4A* position, const FieldVec4A* offset, FieldVec4A* out,
                            FieldActor** target)
{
    u8 blocked;
    LibVector4 saved[12];
    const FieldActorContact& last = reinterpret_cast<const FieldActorContact&>(g_last_shape_test);
    FieldActorContact hit = last;
    FieldVec4A point;
    u32 flags;
    FieldActor* pushed = *target;
    FieldObjectManager* list = static_cast<FieldObjectManager*>(actor->owner);

    if (pushed)
    {
        flags = pushed->type_flags;

        if ((flags & 8) && !(flags & 0x10) && actor->move_mode != MOVE_MODE_WANDER)
        {
            u8 pushable = is_pushable(pushed);

            if (pushable && static_cast<FieldCharacterActor*>(*target)->move_mode != MOVE_MODE_PUSHED)
            {
                vu0_save_vf1_vf9(saved);
                FieldVec4B direction = reinterpret_cast<const FieldVec4B&>(actor->velocity);
                float heading = atan2f(direction.z, direction.x);
                direction.w = 1.0f;
                lib_normalize4(&direction.x);
                direction *= 100.0f;
                float length = direction.x * direction.x + direction.z * direction.z;
                length = ee_sqrt_in_place(length);
                float turn;
                blocked = 1;

                for (s32 i = 0; i < 4; i++)
                {
                    switch (i)
                    {
                    case 0:
                        turn = 0.7853982f;
                        break;
                    case 1:
                        turn = -0.7853982f;
                        break;
                    case 2:
                        turn = HALF_PI;
                        break;
                    case 3:
                        turn = -HALF_PI;
                        break;
                    }

                    float angle = heading + turn;

                    if (!(angle < TWO_PI))
                    {
                        angle -= TWO_PI;
                    }

                    if (angle < 0.0f)
                    {
                        angle += TWO_PI;
                    }

                    direction.x = length * lib_cosine(angle);
                    direction.z = length * lib_sine(angle);
                    point = *position;
                    point.x = position->x + direction.x;
                    point.y = position->y + direction.y;
                    point.z = position->z + direction.z;
                    point.w = position->w;
                    actor->transform->set_translation_vector(reinterpret_cast<LibVector4*>(&point));
                    actor->transform->update_transform_matrix();
                    mark_transpose_current(actor->transform);
                    blocked = channel->test_resource(other);

                    if (!blocked)
                    {
                        FieldActor* found = actor;
                        blocked = list->find_overlapping_object(&found);

                        if (!blocked)
                        {
                            break;
                        }
                    }
                }

                vu0_restore_vf1_vf9(saved);

                if (!blocked)
                {
                    float angle = heading - turn;

                    if (!(angle < TWO_PI))
                    {
                        angle -= TWO_PI;
                    }

                    if (angle < 0.0f)
                    {
                        angle += TWO_PI;
                    }

                    direction.x = length * lib_cosine(angle);
                    direction.y = 0.0f;
                    direction.z = length * lib_sine_degree9(angle);
                    direction.w = 1.0f;
                    lib_normalize4(&direction.x);
                    FieldCharacterActor* other_actor = static_cast<FieldCharacterActor*>(*target);

                    if (!(other_actor->actor_flags & ACTOR_FLAG_IN_EVENT))
                    {
                        if (other_actor->move_mode != MOVE_MODE_PUSHED)
                        {
                            other_actor->pushed_move_mode = other_actor->move_mode;
                            other_actor->move_mode = MOVE_MODE_PUSHED;
                        }

                        other_actor->pushed_distance = 0.0f;
                        other_actor->push_velocity.set(direction);
                        other_actor->push_velocity *= 1.5f;
                    }

                    return 0;
                }
            }
        }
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

    heading = atan2f(offset->z, offset->x);
    FieldVec4A move(0.0f, 0.0f, 0.0f, 1.0f);
    float step = 0.0f;

    while (step < 0.87266463f)
    {
        step += 0.1308997f;

        for (s32 side = 0; side < 2; side++)
        {
            float angle;

            if (side == 0)
            {
                angle = heading + step;

                if (!(angle <= TWO_PI))
                {
                    angle -= TWO_PI;
                }
            }
            else
            {
                angle = heading - step;

                if (angle < 0.0f)
                {
                    angle += TWO_PI;
                }
            }

            move.x = length * lib_cosine(angle);
            move.z = length * lib_sine(angle);
            float reach = move.x * move.x + move.z * move.z;

            if (ee_sqrt_in_place(reach) <= 30.0f)
            {
                vu0_save_vf1_vf9(saved);
                point.x = position->x + move.x;
                point.y = position->y + move.y;
                point.z = position->z + move.z;
                point.w = position->w;
                actor->transform->set_translation_vector(reinterpret_cast<LibVector4*>(&point));
                actor->transform->update_transform_matrix();
                mark_transpose_current(actor->transform);
                g_shape_test_records = g_hit_shape_records;
                g_second_shape_test_records = other->data->prefix.records;
                blocked = shapes_touch(hit.owner, reinterpret_cast<FieldShapeDescriptor*>(other->data + 1));

                if (!blocked)
                {
                    blocked = channel->test_resource(other);

                    if (!blocked)
                    {
                        *out = move;
                        break;
                    }
                }

                vu0_restore_vf1_vf9(saved);
            }
        }

        if (!blocked)
        {
            break;
        }
    }

    if (blocked)
    {
        return 0;
    }

    *target = 0;
    blocked = 1;
    vu0_save_vf1_vf9(saved);

    if (channel->test_resource(other))
    {
        blocked = 0;
    }
    else
    {
        FieldActor* found = actor;

        if (list->find_overlapping_object(&found))
        {
            blocked = 0;
            *target = found;
        }
    }

    vu0_restore_vf1_vf9(saved);
    return blocked;
}

/**
 * @brief Launch an actor into the air unless it is already airborne.
 * @param object Actor to launch.
 * @param heading Heading it moves along.
 * @param fall_speed Starting vertical speed.
 * @param forward_speed Speed along the heading.
 */
void launch_actor(FieldActor* object, float heading, float fall_speed, float forward_speed)
{
    s32 airborne = (object->actor_flags & ACTOR_FLAG_AIRBORNE) ? 1 : 0;

    if (!airborne)
    {
        object->fall_speed = fall_speed;
        object->forward_speed = forward_speed;
        object->move_heading = heading;
        object->actor_flags |= ACTOR_FLAG_AIRBORNE;
    }
}

/**
 * @brief End the actor's event: clear ACTOR_FLAG_IN_EVENT, go back to the movement mode it had before the event, turn
 *        back to its pre-event rotation unless ACTOR_FLAG_NO_EVENT_TURN or ACTOR_FLAG_NO_TURN_BACK forbid it, and hold the face for 15 ticks.
 */
void FieldCharacterActor::end_event()
{
    actor_flags &= ~ACTOR_FLAG_IN_EVENT;
    move_mode = event_move_mode;

    if ((actor_flags & ACTOR_FLAG_NO_EVENT_TURN) == 0 && (actor_flags & ACTOR_FLAG_NO_TURN_BACK) == 0)
    {
        set_rotation_and_facing(this, &event_rotation, 0.25f);
    }

    event_face_timer = 15.0f;
}

/**
 * @brief Run FieldActor's handler, then take the actor's ground position and pending pose, and unless flag
 * 0x20 is set, turn towards the focus actor over a quarter second.
 */
void FieldCharacterActor::run_event_script()
{
    FieldActor::run_event_script();

    if (event_face_timer == 0.0f)
    {
        event_rotation = rotation;
    }

    if (move_mode == MOVE_MODE_PUSHED)
    {
        event_move_mode = pushed_move_mode;
    }
    else
    {
        event_move_mode = move_mode;
    }

    move_mode = MOVE_MODE_NONE;

    if (!has_actor_flags(ACTOR_FLAG_NO_EVENT_TURN))
    {
        FieldVec4B direction = g_field_context_ref->context->player->position;
        direction -= reinterpret_cast<const FieldVec4B&>(position);
        direction.y = 0.0f;
        direction.w = 0.0f;
        face_direction(&direction, 0.25f);
        velocity = *reinterpret_cast<FieldVec4A*>(&direction);
    }
}

/**
 * @brief Release the character's shadow, if it has one.
 * @param object Character actor.
 */
void field_character_release_shadow(void* object)
{
    FieldCharacterActor* owner = static_cast<FieldCharacterActor*>(object);
    FieldReflectionObject* attached = owner->reflection;

    if (attached != 0)
    {
        attached->release();
        owner->reflection = 0;
    }
}

/** @brief Play the actor's idle motion, then go back to its default (or alternate idle) key table and movement state 0. */
void FieldCharacterActor::play_idle_motion()
{
    FieldAnimatedActor::play_idle_motion();
    key_table = uses_alternate_idle ? g_alternate_key_table : g_default_key_table;
    move_state = 0;
}

/**
 * @brief Set the movement state; MOVE_STATE_SCRIPTED also clears the eye blend's morph weight and value.
 * @param state Movement state.
 */
void FieldCharacterActor::set_character_move_state(s32 state)
{
    this->move_state = state;

    if (state == MOVE_STATE_SCRIPTED)
    {
        FieldFaceBlendState* blend = this->eye_blend;

        if (blend != 0)
        {
            if (blend->morph != 0)
            {
                lib_morph_target_set_weight(blend->morph, 0.0f);
            }

            if (blend->cells != 0)
            {
                blend->cells->frame = 0;
            }
        }
    }
}

/**
 * @brief Pass a mouth shape to the actor's face cells, or to its four mouth morphs when it has none.
 *
 * When the mouth opens or closes, or the face's hold timer has run out, the face takes the shape and the timer
 * restarts at a random 5 to 14. Without face cells, shape zero fades every mouth morph with a goal back to
 * zero; otherwise the morph numbered by the shape fades to the weight and the others fade out, over 5 frames.
 * @param mouth_shape Mouth shape, or zero for closed; nonzero also sets blink_timer to 5.
 * @param weight Weight from 0 to 1 for the morph numbered by the shape.
 */
void FieldCharacterActor::send_face_event(u8 mouth_shape, float weight)
{
    if (mouth_shape)
    {
        blink_timer = 5.0f;
    }

    if (face)
    {
        if ((mouth_shape == 0 && face->expression) || (mouth_shape != 0 && !face->expression))
        {
            face_hold_timer = 0.0f;
        }

        if (face_hold_timer <= 0.0f)
        {
            face->expression = mouth_shape;
            face_hold_timer = field_random_spread(10) + 5;
        }
    }
    else if (mouth_shape == 0)
    {
        for (s32 i = 0; i < 4; i++)
        {
            FieldMorphFade* slot = mouth_morphs[i];

            if (slot && slot->goal != 0.0f)
            {
                slot->start(0.0f, 5.0f);
            }
        }
    }
    else
    {
        float scaled = 100.0f * weight;

        for (s32 i = 0; i < 4; i++)
        {
            FieldMorphFade* slot = mouth_morphs[i];

            if (slot)
            {
                if (i + 1 != mouth_shape)
                {
                    if (slot->goal != 0.0f)
                    {
                        slot->start(0.0f, 5.0f);
                    }
                }
                else
                {
                    slot->start(scaled, 5.0f);
                }
            }
        }
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_002788C0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_00278F00);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_00279040);

/**
 * @brief Reset the look-at helper to its defaults, with no target and no head or spine entry.
 */
void FieldLookAtState::reset_look_at()
{
    head = 0;
    spine = 0;
    index = 0;
    mode = 1;
    flags = 0;
    gesture_angle = 0.0f;
    gesture_time = 0.0f;
    turn_speed = 1.0f;
    gesture_speed = 1.0f;
    tracking = 0;
    nod_rising = 0;
    nod_falling = 0;
    max_distance = 500.0f;
    head_angles.set(FieldVec4B(0.0f, 0.0f, 1.0f, 1.0f));
    look_angles.set(FieldVec4B(0.0f, 0.0f, 1.0f, 1.0f));
    look_direction.set(FieldVec4B(0.0f, 0.0f, 1.0f, 1.0f));
    target_object = 0;
}

/**
 * @brief Load the 'CHAR' model of every alternative model node, then make sure the actor's own model has a flagged
 * node, refresh the actor and parent its transform to the field root's.
 * @param key Load key passed through to the base load.
 * @return 1 on success, 0 when the actor is not ready or the node can't be allocated.
 */
s32 FieldCharacterActor::load_resource(s32 key)
{
    if (!FieldAnimatedActor::load_resource(key))
    {
        return 0;
    }

    FieldAlternateModelNode* found = 0;
    LibListSentinel* node = &alternate_models.sentinel;

    for (;;)
    {
        node = node->next;

        if (&alternate_models.sentinel == node)
        {
            break;
        }

        FieldAlternateModelNode* shape = reinterpret_cast<FieldAlternateModelNode*>(node);

        if (shape->is_own_model)
        {
            found = shape;
        }
        else
        {
            void* resource = g_field_context_ref->context->archives->find_entry_data('CHAR', shape->key, 0);

            if (resource != 0)
            {
                g_building_object = this;
                shape->build_model(resource, shape->key);
                g_building_object = 0;
            }
        }
    }

    if (found == 0)
    {
        found = new FieldAlternateModelNode;

        if (found == 0)
        {
            return 0;
        }

        alternate_models.append_node(found, -1);
    }

    LibScene* model = scene;
    found->is_own_model = 1;
    found->model = model;
    found->current = 1;
    setup_actor_helpers(this);

    if (transform)
    {
        FieldObjectManager* root = g_field_context_ref->context->object_manager;

        if (root != 0)
        {
            transform->parent_transform = &root->root_transform;
        }
    }

    return 1;
}

/**
 * @brief Take the base ground height, then track the ground ahead of the actor and the slope towards it.
 * @return Ground height.
 */
float FieldCharacterActor::query_ground_height()
{
    ground_height = FieldActor::query_ground_height();

    if (has_actor_flags(ACTOR_FLAG_ON_EDGE | ACTOR_FLAG_FLYING))
    {
        if (position.y < ground_height)
        {
            ground_height = position.y;
        }

        ground_ahead = ground_height;
        previous_ground_ahead = ground_height;
    }
    else
    {
        previous_ground_ahead = ground_ahead;
        FieldVec4B ahead(0.0f, 0.0f, 5.0f, 1.0f);
        LibMatrix44Value rotation_matrix = lib_quaternion_to_scaled_matrix(reinterpret_cast<const FieldVec4B&>(rotation));
        lib_transform_vector(&rotation_matrix, &ahead, &ahead);
        ahead.x += position.x;
        ahead.z += position.z;
        ahead.y = ground_height;
        FieldLoader* scene = g_field_context_ref->context->loader;
        g_shape_test_mask = actor_kind == 0 ? 2 : 1;
        g_second_shape_test_mask = 0xFF;
        ground_ahead = scene->ground_height_at(&ahead, 0);
        previous_slope = slope;
        slope = atan2f(ground_height - ground_ahead, 5.0f);
    }

    return ground_height;
}

static const float STEER_TURN_STEP = 10.0f * DEGREES_TO_RADIANS;

/**
 * @brief Read the actor's float at offset 0xA4.
 * @param actor Actor to read.
 * @return The value at offset 0xA4.
 */
static inline float actor_unka4(const FieldCharacterActor* actor)
{
    return actor->height;
}

/**
 * @brief Steer the actor towards a target, turning away from walls in front of it.
 * @param target Target position.
 * @param reset Nonzero clears the steering state and the output.
 * @param out Receives the velocity.
 * @param direction Direction to use instead of the one towards the target, or null.
 * @return Zero when there is no current object to test against, otherwise one.
 */
s32 FieldCharacterActor::steer_towards(const FieldVec4A* target, bool reset, FieldVec4B* out, const FieldVec4A* direction)
{
    FieldVec4B result(0.0f, 0.0f, 0.0f, 0.0f);

    if (reset)
    {
        actor_flags &= ~ACTOR_FLAG_STEERING;
        steer_blocked = 0;
        const FieldVec4A* zero = &FieldVec4A(0.0f);
        out->set(*zero);
    }
    else
    {
        FieldVec4B offset;

        if (direction)
        {
            offset.set(*direction);
        }
        else
        {
            offset = reinterpret_cast<const FieldVec4B&>(*target) - reinterpret_cast<const FieldVec4B&>(position);
        }

        if (field_motion_flag(this, ACTOR_FLAG_NO_COLLISION))
        {
            offset.w = 1.0f;
            lib_normalize4(&offset.x);
            result.set(offset);
        }
        else
        {
            float distance = field_vector_length(reinterpret_cast<const FieldVec4A&>(offset));
            actor_flags |= ACTOR_FLAG_STEERING;

            if (!steer_blocked)
            {
                steer_heading = atan2f(offset.z, offset.x);
                steer_offset = 0.0f;
                steer_hold = 3;
            }

            g_shape_test_mask = 1;
            g_second_shape_test_mask = 0xFF;
            FieldVec4B side(0.0f, 0.0f, 0.0f, 0.0f);
            FieldVec4B ahead(0.0f, 0.0f, 0.0f, 0.0f);
            float angle = steer_heading + steer_offset;

            if (angle < -PI)
            {
                angle += TWO_PI;
            }

            if (angle >= PI)
            {
                angle -= TWO_PI;
            }

            if (!shape_channel)
            {
                return 0;
            }

            float reach = 0.75f * static_cast<FieldBoundShapeChannel*>(shape_channel)->volume.spheres[0].w;
            side.x = reach * lib_cosine_degree9(HALF_PI + angle);
            side.z = reach * lib_sine_degree9(HALF_PI + angle);
            float step = 100.0f * steer_hold;
            ahead.x = step * lib_cosine_degree9(angle);
            ahead.z = step * lib_sine_degree9(angle);
            FieldActor* current = static_cast<FieldActor*>(g_field_context_ref->context->loader->current_object);

            if (!current)
            {
                return 0;
            }

            FieldShapeResource* shape = current->shape_channel->get_shape();

            if (!shape)
            {
                return 0;
            }

            FieldListLinks* list = g_field_context_ref->context->object_manager->list_head();
            FieldVec4B from;
            FieldVec4B to;
            from = reinterpret_cast<const FieldVec4B&>(position) + side;
            from.y -= 15.0f;
            to = from + ahead;
            s32 hit = collision_hits_segment(shape, &from, &to) & 0xFF;
            hit = (hit | list->test_listed_shapes(this, &from, &to)) & 0xFF;
            from.y -= 0.75f * actor_unka4(this);
            to.y -= 0.75f * actor_unka4(this);
            hit = (hit | collision_hits_segment(shape, &from, &to)) & 0xFF;
            hit = (hit | list->test_listed_shapes(this, &from, &to)) & 0xFF;
            from = reinterpret_cast<const FieldVec4B&>(position) - side;
            from.y -= 15.0f;
            to = from + ahead;
            hit = (hit | collision_hits_segment(shape, &from, &to)) & 0xFF;
            hit = (hit | list->test_listed_shapes(this, &from, &to)) & 0xFF;
            from.y -= 0.75f * actor_unka4(this);
            to.y -= 0.75f * actor_unka4(this);
            hit = (hit | collision_hits_segment(shape, &from, &to)) & 0xFF;
            hit = (hit | list->test_listed_shapes(this, &from, &to)) & 0xFF;

            if (hit)
            {
                steer_blocked = 1;
                steer_hold--;

                if (steer_hold <= 0)
                {
                    steer_hold = 3;

                    if (steer_offset == 0.0f)
                    {
                        steer_offset += STEER_TURN_STEP;
                    }
                    else if (steer_offset > 0.0f)
                    {
                        steer_offset = -steer_offset;
                    }
                    else if ((steer_offset = STEER_TURN_STEP + -1.0f * steer_offset) > PI)
                    {
                        actor_flags &= ~ACTOR_FLAG_STEERING;
                        steer_blocked = 0;
                    }
                }

                result.set(velocity);
                result.w = 1.0f;
                lib_normalize4(&result.x);
                result *= move_speed;
            }
            else
            {
                float heading = atan2f(offset.z, offset.x);
                float difference = heading - angle;

                if (difference > PI)
                {
                    angle += TWO_PI;
                    difference = heading - angle;
                }

                if (difference < -PI)
                {
                    angle -= TWO_PI;
                    difference = heading - angle;
                }

                if (difference < STEER_TURN_STEP && difference > -STEER_TURN_STEP)
                {
                    steer_heading = heading;
                    steer_blocked = 0;
                }
                else if (difference >= 0.0f)
                {
                    steer_heading = STEER_TURN_STEP + angle;
                }
                else
                {
                    steer_heading = angle - STEER_TURN_STEP;
                }

                steer_offset = 0;
                steer_hold = 3;
                float scale = 1.0f;

                if (distance > 300.0f)
                {
                    scale += (distance - 300.0f) / 200.0f;

                    if (scale > 1.75f)
                    {
                        scale = 1.75f;
                    }
                }

                float speed = move_speed * scale;
                result.x = lib_cosine_degree9(angle);
                result.y = 0.0f;
                result.z = lib_sine_degree9(angle);
                result.w = 1.0f;
                lib_normalize4(&result.x);
                result *= speed;
            }
        }
    }

    out->set(result);
    return 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_0027AE40);

/**
 * @brief Record a newly overlapping shape.
 * @param shape Shape to record.
 * @return One for a new entry, otherwise zero.
 */
s32 FieldCharacterActor::record_overlapping_shape(FieldEventShape* shape)
{
    s32 i;

    for (i = 0; i < 8; i++)
    {
        if (shape_contacts[i].shape && shape_contacts[i].shape->script_offset == shape->script_offset &&
            shape_contacts[i].shape->event_arg == shape->event_arg)
        {
            shape_contacts[i].active = 1;
            return 0;
        }
    }

    for (i = 0; i < 8; i++)
    {
        if (!shape_contacts[i].shape)
        {
            shape_contacts[i].shape = shape;
            shape_contacts[i].active = 1;
            return 1;
        }
    }

    return 0;
}

/**
 * @brief Test a cylindrical shape's enable bit.
 * @param shape Shape to test.
 * @return True when it is enabled.
 */
static inline bool cylinder_enabled(const FieldScriptCylinderShape* shape)
{
    if (shape->triggers & 1)
    {
        return true;
    }

    return false;
}

/**
 * @brief Test a rectangular shape's enable bit.
 * @param shape Shape to test.
 * @return True when it is enabled.
 */
static inline bool rectangle_enabled(const FieldScriptRectShape* shape)
{
    if (shape->triggers & 1)
    {
        return true;
    }

    return false;
}

/**
 * @brief Drop recorded shapes that were removed or disabled, then run the context's shape list for the actor and its
 * slot-19 handler.
 * @param kind Shape evaluation kind; zero also allows the actor's own handler.
 * @return Bit 0 when a shape dispatched a command, bit 1 when the actor's handler fired.
 */
u8 FieldCharacterActor::update_overlapping_shapes(u8 kind)
{
    s32 i;

    for (i = 0; i < 8; i++)
    {
        FieldEventShape* shape = shape_contacts[i].shape;

        if (shape)
        {
            if (!(shape->shape_kind & EVENT_SHAPE_CONDITIONAL))
            {
                if (shape->shape_kind & EVENT_SHAPE_RECT)
                {
                    if (!rectangle_enabled(static_cast<FieldScriptRectShape*>(shape)))
                    {
                        shape_contacts[i].shape = 0;
                    }
                }
                else
                {
                    if (!cylinder_enabled(static_cast<FieldScriptCylinderShape*>(shape)))
                    {
                        shape_contacts[i].shape = 0;
                    }
                }
            }
            else
            {
                shape_contacts[i].shape = 0;
            }

            if (shape->shape_kind & EVENT_SHAPE_RECT)
            {
                if ((static_cast<FieldScriptRectShape*>(shape)->triggers & EVENT_TRIGGER_ACTORS) != EVENT_TRIGGER_PLAYER || !g_field_context_ref->context->script->event_active)
                {
                    shape_contacts[i].active = 0;
                }
            }
            else if ((static_cast<FieldScriptCylinderShape*>(shape)->triggers & EVENT_TRIGGER_ACTORS) != EVENT_TRIGGER_PLAYER || !g_field_context_ref->context->script->event_active)
            {
                shape_contacts[i].active = 0;
            }
        }
        else
        {
            shape_contacts[i].active = 0;
        }
    }

    u8 result = 0;
    ResidentContext* context = g_field_context_ref->context;

    if (context->loader && context->loader->map_ready && (kind != 0 || !context->script->event_active) &&
        test_script_shapes(context->event_shapes, this, kind))
    {
        result |= 1;
    }

    if (kind == 0)
    {
        context = g_field_context_ref->context;

        if (!context->script->event_active && !context->action_prompt_active && run_contact_handler())
        {
            result |= 2;
        }
    }

    for (i = 0; i < 8; i++)
    {
        if (!shape_contacts[i].active)
        {
            shape_contacts[i].shape = 0;
        }
    }

    return result;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_0027C3B0);

#pragma push
#pragma inline_depth(6)
#pragma auto_inline on
/**
 * @brief Run the actor's base update unless the field is paused or the actor is busy.
 * @return True while the actor reports itself busy, otherwise false.
 */
bool FieldCharacterActor::update_unless_paused()
{
    if (g_field_context_ref->context->state_flags.menu_open || field_event_skip_prompt_open(g_field_context_ref))
    {
        return 0;
    }

    if (!is_active())
    {
        if (motions_pending && !FieldAnimatedActor::load_next_animations() && !field_motion_flag(this, ACTOR_FLAG_FLYING) && !in_base_update)
        {
            in_base_update = 1;
            position.y = query_ground_height();
        }

        this->FieldActor::update();
        return 0;
    }

    in_base_update = 0;
    return 1;
}
#pragma pop

/**
 * @brief Reload the actor's resource, then reset its state flags.
 * @return Zero when the resource could not be loaded, otherwise one.
 */
s32 FieldCharacterActor::reload_after_hold()
{
    if (!load_resource(resource_key))
    {
        return 0;
    }

    u8 flag = models_hidden;

    if (flag)
    {
        set_models_visible(!flag);
    }

    play_idle_motion();
    motions_pending = 1;
    base_motions_loaded = 0;
    next_load_index = 0;
    return 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_0027C630);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_0027C780);

void func_0027D2F0(void* object)
{
}

/**
 * @brief Run the base unload, then let go of the actor's shape models, held request and motion state.
 * @param mode Release mode; zero also forgets that a streamed actor's resources finished loading.
 */
void FieldCharacterActor::unload(s32 mode)
{
    FieldAnimatedActor::unload(mode);
    LibListSentinel* node = &alternate_models.sentinel;

    for (;;)
    {
        node = node->next;

        if (&alternate_models.sentinel == node)
        {
            break;
        }

        FieldAlternateModelNode* shape = reinterpret_cast<FieldAlternateModelNode*>(node);

        if (!shape->current && shape->model != 0)
        {
            shape->model->destroy();
            shape->model = 0;
        }

        shape->model = 0;
        shape->current = false;
    }

    motions_pending = false;
    base_motions_loaded = false;

    if (is_streamed)
    {
        saved_motion.key = -1;

        if (load_requested && load_finished)
        {
            g_field_context_ref->context->archives->decrement_counters(resource_key, motion_set);
        }

        load_requested = false;
        is_unloaded = false;

        if (!mode)
        {
            load_finished = false;
        }
    }

    if (reflection)
    {
        reflection->release();
        reflection = 0;
    }

    release_actor_helpers(this, mode);

    if (transform)
    {
        transform->parent_transform = 0;
    }
}

/**
 * @brief Free the helpers setup_actor_helpers creates (feet, eye blend, morphs, face state, map effect) and clear
 * the look-at helper's two counters.
 * @param actor Actor to update.
 * @param mode Release mode; the actor's own release passes zero.
 */
void release_actor_helpers(FieldCharacterActor* actor, s32 mode)
{
    FieldLookAtState* look_at = static_cast<FieldLookAtState*>(actor->look_at);

    if (look_at)
    {
        look_at->head = 0;
        look_at->target_object = 0;
    }

    operator delete(actor->left_foot);
    actor->left_foot = 0;
    operator delete(actor->right_foot);
    actor->right_foot = 0;
    operator delete(actor->eye_blend);
    actor->eye_blend = 0;

    for (s32 i = 0; i < 4; i++)
    {
        operator delete(actor->mouth_morphs[i]);
        actor->mouth_morphs[i] = 0;
    }

    for (s32 i = 0; i < 6; i++)
    {
        operator delete(actor->expression_morphs[i]);
        actor->expression_morphs[i] = 0;
    }

    operator delete(actor->face);
    actor->face = 0;
    operator delete(actor->map_effect);
    actor->map_effect = 0;
}

/** @brief Clear the parent link, release the motion state, child and resources, free the slots, then release the base. */
void FieldCharacterActor::release()
{
    if (transform)
    {
        transform->parent_transform = 0;
    }

    release_actor_helpers(this, 0);

    if (reflection)
    {
        reflection->release();
        reflection = 0;
    }

    release_attached_resources(this);

    for (s32 i = 0; i < 4; i++)
    {
        if (dangling_slots[i])
        {
            delete dangling_slots[i];
            dangling_slots[i] = 0;
        }
    }

    FieldActor::release();
}

FieldCharacterActor::~FieldCharacterActor()
{
    FieldArchiveList* resources = g_field_context_ref->context->archives;

    if (load_finished)
    {
        resources->release_character_resources(resource_key, motion_set);
    }

    operator delete(look_at);
    look_at = 0;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_0027D710);


/** @brief Destroy the model unless it is the actor's current one, then destroy the node. */
FieldAlternateModelNode::~FieldAlternateModelNode()
{
    if (!current && model != 0)
    {
        model->destroy();
        model = 0;
    }

    model = 0;
    current = 0;
}

/** @brief Destroy the queue object. */
FieldWaitActorCommandsTask::~FieldWaitActorCommandsTask()
{
}

/**
 * @brief Initialize the receiver, then pass it to the shared owner.
 * @param object Receiver to initialize and process.
 */
void func_0027DB50(void* object)
{
    func_4D7EB0(object);
    func_121E80(D_001B6620, object);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_0027DB80);

/**
 * @brief Show or hide the models of every enemy actor, as the operand's bit 0 says.
 * @param count Argument count (unused).
 * @return Always one.
 */
s32 FieldDisplayScript::set_enemy_models_visible(u32 count)
{
    FieldListLinks* head = g_field_context_ref->context->object_manager->list_head();
    FieldListLinks* link = head;

    while (true)
    {
        link = link->next;

        if (head == link)
        {
            break;
        }

        FieldObject* object = static_cast<FieldObject*>(link);

        if (object->type_flags & FIELD_TYPE_ENEMY)
        {
            object->set_models_visible((*current & 1) != 0);
        }
    }

    return 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_0027DCA0);

/**
 * @brief Show or hide every enemy actor, as the operand's bit 0 says.
 * @param count Argument count (unused).
 * @return Always one.
 */
s32 FieldDisplayScript::set_enemies_visible(u32 count)
{
    FieldListLinks* head = g_field_context_ref->context->object_manager->list_head();
    FieldListLinks* link = head;

    while (true)
    {
        link = link->next;

        if (head == link)
        {
            break;
        }

        FieldObject* object = static_cast<FieldObject*>(link);

        if (object->type_flags & FIELD_TYPE_ENEMY)
        {
            object->set_visible((*current & 1) != 0, 1);
        }
    }

    return 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_0027DE80);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_0027DFE0);

/**
 * @brief Switch the player to its shadow copies (bit 0 set) or shadow models in five seconds.
 * @param count Argument count (unused).
 * @return Always one.
 */
s32 FieldDisplayScript::schedule_player_shadow_switch(u32 count)
{
    void* player = g_field_context_ref->context->player;

    if (player != 0)
    {
        schedule_shadow_switch(player, (*current & 1) != 0);
    }

    return 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_0027E0B0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_0027E1F0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_0027E330);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_0027E480);

/**
 * @brief Wait for pending releases, then remove the requested resource entries.
 * @param count Operand count.
 * @return Zero while waiting, otherwise one.
 */
s32 FieldDisplayScript::remove_resource_entries(u32 count)
{
    FieldReleaseRings* rings = g_field_context_ref->context->release_rings;

    if (rings->has_pending())
    {
        delay = 1.0f;
        return 0;
    }

    u32 key = *current++;
    FieldArchiveList* resources = g_field_context_ref->context->archives;

    if (count > 1)
    {
        s32 remaining = count - 1;

        while (remaining > 0)
        {
            u32 first = *current++;
            u32 second = *current++;
            resources->destroy_matching_listed(first, second, key);
            remaining -= 2;
        }
    }
    else if (key != 0xFFFFFFFF)
    {
        remove_loader_by_key(g_field_context_ref->context->loader_manager, key, 0);
    }

    return 1;
}

/**
 * @brief Wait until the resource loader with the operand key has finished.
 * @param count Argument count (unused).
 * @return Zero while waiting, otherwise one.
 */
s32 FieldDisplayScript::wait_for_resource_loader(u32 count)
{
    u32 key = *current;
    u8 status = loader_state_for_key(g_field_context_ref->context->loader_manager, key, 0);

    switch (status)
    {
    case 0xFE:
    {
        FieldResourceLoaderList* manager = g_field_context_ref->context->loader_list;
        FieldListLinks* node = manager->list_head();

        while (true)
        {
            node = node->next;

            if (manager->list_head() == node)
            {
                break;
            }

            FieldRangeLoader* loader = static_cast<FieldRangeLoader*>(node);
            u8 kind = loader->get_load_kind();

            if (!kind && key == loader->key)
            {
                delay = 1.0f;
                return 0;
            }
        }

        return 1;
    }
    case 5:
        return 1;
    case 0xFF:
    {
        FieldResourceLoaderList* manager = g_field_context_ref->context->loader_list;
        FieldListLinks* node = manager->list_head();

        while (true)
        {
            node = node->next;

            if (manager->list_head() == node)
            {
                break;
            }

            FieldRangeLoader* loader = static_cast<FieldRangeLoader*>(node);
            u8 kind = loader->get_load_kind();

            if (!kind && key == loader->key)
            {
                delay = 1.0f;
                return 0;
            }
        }
    }

        break;
    default:
        delay = 1.0f;
        return 0;
    }

    return 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_0027E880);

s32 func_0027EA30(void* receiver)
{
    FieldPointerAt540Local* object = (FieldPointerAt540Local*)receiver;
    D_001B65CC = *object->unk540;
    D_001B64B0->context->unkd4 = *object->unk540;
    return 1;
}

s32 func_0027EA60(void* object)
{
    return 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_0027EA70);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_0027EB00);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_0027EC40);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_0027EDB0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_0027EEB0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_0027F020);

/**
 * Light with vtable D_150670 in main data, created by the script command at 0x1F33E0. Its transform slots point at
 * this overlay's copies.
 */
class FieldScriptLight : public LibLight
{
public:
    virtual ~FieldScriptLight();

    /**
     * @brief Allocate through the Lib heap.
     * @param size Allocation size.
     * @return Storage or null.
     */
    static void* operator new(u32 size);

    /**
     * @brief Release storage through the Lib heap.
     * @param object Storage to release.
     */
    static void operator delete(void* object);

    /**
     * @brief Default transform hook that performs no work.
     */
    virtual void render();

    /**
     * @brief Store the translation coordinates and mark the transform dirty.
     * @param x Horizontal translation.
     * @param y Vertical translation.
     * @param z Third translation component.
     */
    virtual void set_translation(float x, float y, float z);

    /**
     * @brief Copy the translation vector and mark the transform dirty.
     * @param value Translation vector to copy.
     */
    virtual void set_translation_vector(const LibVector4* value);

    /**
     * @brief Copy the translation vector and mark the transform dirty.
     * @param value Translation vector to copy.
     */
    virtual void copy_translation(const LibVector4* value);

    /**
     * @brief Build the rotation quaternion from three angles and mark the transform dirty.
     * @param x First rotation angle.
     * @param y Second rotation angle.
     * @param z Third rotation angle.
     */
    virtual void set_rotation(float x, float y, float z);

    /**
     * @brief Build the rotation quaternion from an angle vector and mark the transform dirty.
     * @param value Rotation angles to convert.
     */
    virtual void set_rotation_vector(const LibVector4* value);

    /**
     * @brief Build the rotation quaternion from an angle vector and mark the transform dirty.
     * @param value Rotation angles to convert.
     */
    virtual void convert_rotation(const LibVector4* value);

    /**
     * @brief Copy the rotation quaternion and mark the transform dirty.
     * @param value Quaternion to copy.
     */
    virtual void set_orientation(const LibVector4* value);

    /**
     * @brief Copy the rotation quaternion and mark the transform dirty.
     * @param value Quaternion to copy.
     */
    virtual void copy_orientation(const LibVector4* value);

    /**
     * @brief Store the quaternion components and mark the transform dirty.
     * @param x First quaternion component.
     * @param y Second quaternion component.
     * @param z Third quaternion component.
     * @param w Scalar quaternion component.
     */
    virtual void set_orientation_components(float x, float y, float z, float w);

    /**
     * @brief Store the scale components and mark the transform dirty.
     * @param x Horizontal scale factor.
     * @param y Vertical scale factor.
     * @param z Third scale factor.
     */
    virtual void set_scale(float x, float y, float z);

    /**
     * @brief Copy the scale vector and mark the transform dirty.
     * @param value Scale vector to copy.
     */
    virtual void set_scale_vector(const LibVector4* value);

    /**
     * @brief Copy the scale vector and mark the transform dirty.
     * @param value Scale vector to copy.
     */
    virtual void copy_scale(const LibVector4* value);

    /**
     * @brief Clear the inherited state byte.
     */
    virtual void set_default_draw_bucket();

    /**
     * @brief Default output hook that returns zero.
     * @param output Caller output; unused.
     * @return Zero.
     */
    virtual s32 get_box_cull_center(void* output);

    /**
     * @brief Test whether the supplied value is negative.
     * @param value Value to test.
     * @param mode Additional caller mode; unused.
     * @return One if the value is negative, otherwise zero.
     */
    virtual s32 set_fade_alpha(float value, float mode);

    /**
     * @brief Read the stored translation vector.
     * @return Pointer to the translation vector.
     */
    virtual const LibVector4* get_bounding_sphere();

    /**
     * @brief Default matrix hook that performs no work.
     * @param matrix Caller matrix; unused.
     * @param context Caller context; unused.
     */
    virtual void build_packet(const void* matrix, void* context);

    /**
     * @brief Return the default transform creation result.
     * @return Null.
     */
    virtual LibTransformOwner* clone();

    /**
     * @brief Default receiver hook that performs no work.
     */
    virtual void release_clone();

    /**
     * @brief Read the additional local translation.
     * @return Stored translation vector; only xyz is used to build the offset matrix.
     */
    virtual const LibVector4* get_offset_translation() const;

    /**
     * @brief Read the additional local rotation.
     * @return Stored quaternion in x, y, z, w order.
     */
    virtual const LibVector4* get_offset_rotation() const;

    /**
     * @brief Read the additional local scale.
     * @return Stored scale vector; only xyz is used to build the offset matrix.
     */
    virtual const LibVector4* get_offset_scale() const;

    /**
     * @brief Return the object transformation matrix.
     * @return Transformation matrix.
     */
    virtual const LibMatrix44Value* get_transform_matrix();

    /**
     * @brief Copy the look-at target and inherited transform state.
     * @param source Transform to copy.
     */
    virtual void copy_look_at_state(const LibLookAtTransform* source);

    u8 unk2a0[0x10];
};


/**
 * @brief Create a light-following actor and its light from the script operands.
 * @param count Argument count (unused).
 * @return Always one.
 */
s32 FieldDisplayScript::create_light_actor(u32 count)
{
    FieldLightActor* actor = new FieldLightActor;

    if (!actor)
    {
        return 1;
    }

    LibLight* light = new FieldScriptLight;

    if (!light)
    {
        return 1;
    }

    actor->object_id = *current++;
    LibVector4 position;
    position.x = (float)(s32)*current++;
    position.y = (float)(s32)*current++;
    position.z = (float)(s32)*current++;
    light->set_translation_vector(&position);
    light->kind = *(const u8*)current;
    light->falloff = *current++ >> 8;
    field_light_update_attenuation(light);
    light->mask = *current++;
    u32 flags = *current++;

    if (flags & 0x1)
    {
        light->has_cutoff = 1;
    }
    else
    {
        light->has_cutoff = 0;
    }

    if (flags & 0x4)
    {
        light->unk290 = 1;
    }
    else
    {
        light->unk290 = 0;
    }

    if (flags & 0x10)
    {
        light->unk288 = 1;
    }
    else
    {
        light->unk288 = 0;
    }

    if (flags & 0x20)
    {
        light->unk289 = 1;
    }
    else
    {
        light->unk289 = 0;
    }

    if (flags & 0x40)
    {
        light->unk28e = 1;
    }
    else
    {
        light->unk28e = 0;
    }

    if (flags & 0x80)
    {
        light->unk28a = 1;
    }
    else
    {
        light->unk28a = 0;
    }

    if (flags & 0x100)
    {
        light->unk28c = 1;
    }
    else
    {
        light->unk28c = 0;
    }

    light->color.w = *(const float*)current++;
    u32 color = *current++;
    light->color.x = (float)(color & 0xFF) / 255.0f;
    light->color.y = (float)((color >> 8) & 0xFF) / 255.0f;
    light->color.z = (float)((color >> 16) & 0xFF) / 255.0f;
    float near = *(const float*)current++;
    light->range = *(const float*)current++;
    field_light_update_attenuation(light);
    float range = *(const float*)current++;
    light->unk284 = *(const float*)current++;
    light->cone_angle = *(const float*)current++;
    lib_light_update_cone(light);
    light->outer_cone_angle = *(const float*)current++;
    lib_light_update_cone(light);
    light->unk274 = near;
    light->cutoff_distance = range;
    field_light_update_attenuation(light);
    g_light_list->append_node(light, -1);
    actor->light = light;
    actor->bind_transform(light);
    g_field_context_ref->context->object_manager->append_node(actor, LibUpdateList::DEFAULT_NODE_KIND);
    return 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_0027F710);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", __dt__18LibLookAtTransformFv);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_0027F840);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_0027F980);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_0027FAC0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_0027FC90);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_0027FE40);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_0027FF70);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_002800A0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_00280150);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_00280260);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_00280370);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_002804F0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_00280630);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_00280810);

/**
 * @brief Set the selected character's step sound, or clear it and set its ground kind and sound bank.
 * @param count Number of operand words.
 * @return Always one.
 */
s32 FieldDisplayScript::set_step_sound(u32 count)
{
    FieldCharacterActor* actor = (FieldCharacterActor*)find_owner();

    if (actor == 0 || !(actor->type_flags & FIELD_TYPE_CHARACTER))
    {
        return 1;
    }

    s32 ground_kind = *current++;
    s32 sound_bank = *current++;
    s32 sound = -1;

    if (count > 2)
    {
        sound = *current;
    }

    if (sound != -1)
    {
        actor->step_sound = sound;
    }
    else
    {
        actor->step_sound = -1;

        if (ground_kind >= 0)
        {
            actor->step_ground_kind = ground_kind;
        }

        if (sound_bank >= 0)
        {
            actor->step_sound_bank = sound_bank;
        }
    }

    return 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_00280A90);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_00280B10);

/**
 * @brief Set or clear the mask in the selected actor's tint flags, as the second operand's bit 0 says.
 * @param count Argument count (unused).
 * @return Always one.
 */
s32 FieldDisplayScript::set_tint_flags(u32 count)
{
    FieldActor* actor = (FieldActor*)find_owner();

    if (actor == 0)
    {
        return 1;
    }

    const u32* operand = current++;
    u32 mask = *operand;

    if (*current & 1)
    {
        actor->tint_flags |= mask;
    }
    else
    {
        actor->tint_flags &= ~mask;
    }

    return 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_00280D40);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_00280EE0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_002810B0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_00281130);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_00281320);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_00281470);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_002815B0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_002817D0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_00281900);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", __mi__FRC10FieldVec4BRC10FieldVec4B);

void func_00281CE0(FieldWordState18* object, u32 value)
{
    object->unk18 = value;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", __ct__16FieldCommandNodeFv);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_00281D40);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_00281E90);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_00281FC0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_00282110);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_00282250);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_00282390);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_002824C0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_00282680);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_002827B0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_00282910);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_00282A40);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_00282B90);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_00282EB0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_00283050);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_002832B0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_00283450);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_00283650);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_00283970);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_00283B00);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_00283C50);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_00283D90);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_00284290);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_002843F0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_00284530);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_002846E0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_00284870);

/**
 * @brief Test whether a resident actor still has pending commands.
 * @return True when a matching actor has pending commands.
 */
static inline bool field_actor_commands_pending()
{
    FieldListLinks* list = g_field_context_ref->context->object_manager->list_head();
    FieldListLinks* node = list;

    for (;;)
    {
        node = node->next;

        if (list == node)
        {
            break;
        }

        FieldObject* actor = static_cast<FieldObject*>(node);

        if (actor->type_flags & FIELD_TYPE_CHARACTER)
        {
            FieldCharacterActor* state = static_cast<FieldCharacterActor*>(actor);

            if (state->is_resident() && state->commands.is_finished())
            {
                return true;
            }
        }
    }

    return false;
}

/** @brief Keep the resident script waiting until actor commands finish, then unlink and queue this object. */
void FieldWaitActorCommandsTask::update()
{
    if (field_actor_commands_pending())
    {
        g_field_context_ref->context->script->delay = 1.0f;
    }
    else
    {
        lib_object_detach_owner(this);
        release();
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_00284A00);
