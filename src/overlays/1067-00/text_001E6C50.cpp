#include "include_asm.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/1067-00/text_001E6C50.h"
#include "overlays/1067-00/field_runtime.h"
#include "main/resident_data.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "overlays/1067-00/text_0022DC70.h"
#include "overlays/lib/animation_channels.h"
#include "overlays/lib/field_runtime.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/lib/panel.h"
#include "overlays/lib/text_widget.h"
#include "overlays/lib/tracks.h"
#include "overlays/1067-00/text_00200710.h"
#include "overlays/1067-00/text_00212560.h"
#include "overlays/1067-00/text_0021FB80.h"
#include "overlays/1067-00/field_class_153400.h"
#include "overlays/1067-00/field_frame.h"
#include "overlays/1067-00/text_0023D390.h"
#include "overlays/1067-00/text_00272360.h"
#include "overlays/1067-00/text_0027D380.h"
#include "overlays/1067-00/text_002764D0.h"
#include "overlays/1067-00/text_001FF260.h"
#include "overlays/1067-00/text_002AE9E0.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "main/sound.h"
#include "vu0.h"

extern "C" void* D_001B64F8;

extern "C" void func_44B210(LibCallbackTransform* object);

/* Lib.bin data, not owned by this overlay: GS register values passed to resident_packet_set_alpha_2. */
extern "C" u64 D_4ED330[];

/**
 * @brief Subtract the center's xyz components from the point, preserving the point's w.
 * @param point Point to measure from.
 * @param center Center to subtract.
 * @return Displacement vector.
 */
static inline FieldVec4B field_difference(const FieldVec4A& point, const FieldVec4A& center)
{
    FieldVec4B result(point);
    result.x -= center.x;
    result.y -= center.y;
    result.z -= center.z;
    return result;
}

/**
 * @brief Test whether a circular-list walk has reached its head.
 * @param head List head.
 * @param node Current node.
 * @return Whether the node is the head.
 */
static inline bool field_is_list_head(const void* head, const void* node)
{
    if (head == node)
    {
        return true;
    }

    return false;
}

/**
 * @brief Measure the vector's xyz length.
 * @param v Displacement vector.
 * @return Length of the xyz components.
 */
static inline float field_length(const FieldVec4B& v)
{
    FieldVec4A out;
    vu0_length_xyz(&out, &v);
    return out.x;
}

/**
 * @brief Test whether a distance is within a supplied radius.
 * @param distance Measured distance.
 * @param radius Maximum distance.
 * @return Whether the distance is at most the radius.
 */
static inline bool field_within_radius(float distance, float radius)
{
    if (distance <= radius)
    {
        return true;
    }

    return false;
}

/** @brief Cull eligible shapes against the reference sphere and update visible vertices. */

/**
 * @brief Test the owner array's terminal flag.
 * @param owner Current owner record.
 * @return Whether the record terminates its array.
 */
static inline bool field_owner_is_last(const FieldShapeOwner18* owner)
{
    if (owner->unk0a & 0x20)
    {
        return true;
    }

    return false;
}

/**
 * @brief Create the indexed owner's successive shape records.
 * @param manager Shape manager to append to.
 * @param owner Owner containing a shape-record index.
 * @param data Shape-record arrays.
 */
static inline void field_append_indexed_shapes(FieldClass1504C0* manager, FieldShapeOwner18* owner, FieldShapeData10* data)
{
    FieldShapeRecord20* records = data->unk0c;

    if (owner->unk0e == -1)
    {
        return;
    }

    FieldShapeRecord20* record = &records[owner->unk0e];

    for (;;)
    {
        manager->append_shape(owner, record);

        if (record->unk0c.unk00_5)
        {
            break;
        }

        record++;
    }
}

FieldClass1501F0::~FieldClass1501F0()
{
}

void FieldClass150220::func_001E6CF0(FieldRecord150220* source)
{
    unk18 = source;
}

void FieldClass150220::func_001E6D00()
{
    unk20_0 = 0;
}

void FieldClass1501F0::func_001E73D0(const FieldMatrix44* matrix)
{
    if (unk20_0)
    {
        return;
    }

    func_00433730(matrix, &unk1c0, &unk1d0);
    unk20_0 = 1;
}

// The pole copy leaves no dead stack store but the ring copies do; vector member types unresolved.
// TODO: The index has to be computed once, after the origin is built, and the copy has to be this helper's return
// value; an out parameter is the only form I found that does both.
/**
 * @brief Reset one ring point of the sphere to (0, 0, 0, 1).
 * @param object Sphere whose point is reset.
 * @param n Receives the point's index.
 * @param ring Ring index.
 * @param i Point index in the ring.
 * @return A copy of the point.
 */
static inline FieldVec4B reset_ring_point(FieldClass1501F0* object, s32& n, s32 ring, s32 i)
{
    FieldVec4A origin(0.0f, 0.0f, 0.0f, 1.0f);
    n = ring * 8 + i + 1;
    return object->unk30[n] = origin;
}

/**
 * @brief Move a centre by an offset.
 * @param center Centre to move.
 * @param offset Offset to add.
 */
static inline void add_center(FieldVec4B& center, const FieldVec4A& offset)
{
    center += offset;
}

/**
 * @brief Store the scaled source radius at offset 0x1E0 and, with a matrix, build a pole and three rings of eight
 * points at offset 0x30 on a dome of that radius; set the vector at offset 0x1C0 from the matrix translation (or
 * from the source centre without one) plus the source centre.
 * @param source Source record, stored at offset 0x18; its first float is the radius.
 * @param matrix Optional 4x4 matrix.
 * @param scale Scale applied to the radius stored at offset 0x1E0.
 */
void FieldClass1501F0::func_001E6D80(FieldRecord150220* source, const FieldMatrix44* matrix, float scale)
{
    unk18 = source;
    unk1e0 = scale * source->unk00;

    if (matrix)
    {
        float radius = source->unk00;
        float pitch = 0.3926991f;
        unk30[0].set(FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f));
        unk30[0].y += radius;

        for (s32 ring = 0; ring < 3; ring++, pitch += 0.3926991f)
        {
            float yaw = 0.0f;
            float height = radius * lib_cosine(pitch);
            float width = radius * lib_sine_degree9(pitch);

            for (s32 i = 0; i < 8; i++)
            {
                s32 n;

                reset_ring_point(this, n, ring, i);
                unk30[n].y += height;
                unk30[n].x += width * lib_cosine(yaw);
                unk30[n].z += width * lib_sine_degree9(yaw);
                yaw += 0.7853982f;
            }
        }

        unk1c0.x = matrix->m[0][3];
        unk1c0.y = matrix->m[1][3];
        unk1c0.z = matrix->m[2][3];
        unk1c0.w = 1.0f;
        const FieldVec4A* offset = &source->unk10;
        add_center(unk1c0, *offset);
    }
    else
    {
        unk1c0.set(source->unk10);
        unk1c0.w = 1.0f;
    }
}

FieldVec4A* FieldClass150250::func_001E6FC0(s32 face)
{
    if (unk130[face].w == 0.0f)
    {
        FieldVec4A points[3];

        switch (face)
        {
        case 0:
            points[0] = unkb0[0];
            points[1] = unkb0[4];
            points[2] = unkb0[5];
            break;
        case 1:
            points[0] = unkb0[0];
            points[1] = unkb0[1];
            points[2] = unkb0[3];
            break;
        case 2:
            points[0] = unkb0[5];
            points[1] = unkb0[4];
            points[2] = unkb0[6];
            break;
        case 3:
            points[0] = unkb0[0];
            points[1] = unkb0[2];
            points[2] = unkb0[6];
            break;
        case 4:
            points[0] = unkb0[1];
            points[1] = unkb0[5];
            points[2] = unkb0[7];
            break;
        case 5:
            points[0] = unkb0[2];
            points[1] = unkb0[3];
            points[2] = unkb0[7];
            break;
        }

        func_0023E2F0(points, &unk130[face]);
    }

    return &unk130[face];
}

extern "C" const char D_31A7D8[] = "Bip01";

void FieldClass150250::func_001E73D0(const FieldMatrix44* matrix)
{
    s32 i;

    if (unk20_0)
    {
        return;
    }

    vu0_load_matrix(matrix);

    for (i = 0; i < 8; i++)
    {
        func_004336E0(&unk30[i], &unkb0[i]);
    }

    func_004336E0(&unk190, &unk1a0);
    unk20_0 = 1;
}

void FieldClass150250::func_001E6D80(FieldRecord150220* source, const FieldMatrix44* matrix, float scale)
{
    const FieldVec4A* center = &source->unk10;
    unk18 = source;

    for (s32 i = 0; i < 8; i++)
    {
        unk30[i] = *center;
        unk30[i].w = 1.0f;
    }

    unk30[0].x += source->unk00;
    unk30[0].y -= source->unk04;
    unk30[0].z += source->unk08;
    unk30[1].x += source->unk00;
    unk30[1].y -= source->unk04;
    unk30[1].z -= source->unk08;
    unk30[2].x += source->unk00;
    unk30[2].y += source->unk04;
    unk30[2].z += source->unk08;
    unk30[3].x += source->unk00;
    unk30[3].y += source->unk04;
    unk30[3].z -= source->unk08;
    unk30[4].x -= source->unk00;
    unk30[4].y -= source->unk04;
    unk30[4].z += source->unk08;
    unk30[5].x -= source->unk00;
    unk30[5].y -= source->unk04;
    unk30[5].z -= source->unk08;
    unk30[6].x -= source->unk00;
    unk30[6].y += source->unk04;
    unk30[6].z += source->unk08;
    unk30[7].x -= source->unk00;
    unk30[7].y += source->unk04;
    unk30[7].z -= source->unk08;
    unk190 = *center;

    if (matrix)
    {
        vu0_load_matrix(matrix);

        for (s32 i = 0; i < 8; i++)
        {
            func_004336E0(&unk30[i], &unk30[i]);
        }
    }
}

void FieldClass150220::func_001E73D0(const FieldMatrix44* matrix)
{
    unk20_0 = 1;
}

FieldClass150250::~FieldClass150250()
{
}

void FieldClass150250::func_001E6D00()
{
    s32 i;
    unk20_0 = 0;

    for (i = 0; i < 6; i++)
    {
        unk130[i].w = 0.0f;
    }
}

/** @brief Clear the animation pointers, flag bit 1 at offset 0x66 and the list owner. */
void FieldClass150280::func_001E7560()
{
    unk14 = 0;
    unk18 = 0;
    flags.bit1 = 0;
    owner = 0;
}

/**
 * @brief Move the loaded animation to its last frame and reset the attached Lib vector state.
 */
void FieldClass150280::func_001E7590()
{
    if (unk14)
    {
        unk2c = unk14->unk64 - 1.0f;
        lib_animation_apply_frame(unk14, unk2c, 0);
        LibAnimationTarget* state = unk18;
        state->has_translation = 0;
        state->has_orientation = 0;
        state->has_scale = 0;
        clear_vector(&state->translation_delta);
        state->translation_delta.w = 1.0f;
        clear_vector(&state->orientation_delta);
        state->orientation_delta.w = 1.0f;
        clear_vector(&state->scale_delta);
        state->scale_delta.w = 1.0f;
        LibVector4 origin;
        origin.x = 0.0f;
        origin.y = 0.0f;
        origin.z = 0.0f;
        origin.w = 1.0f;
        copy_vector(&unk18->channel_translation, &origin);
        LibVector4 zero;
        zero.x = 0.0f;
        zero.y = 0.0f;
        zero.z = 0.0f;
        zero.w = 0.0f;
        copy_vector(&unk18->channel_rotation, &zero);
        copy_vector(&unk18->channel_scale, &origin);
    }
    else
    {
        unk2c = 0.0f;
    }
}

/**
 * @brief Evaluate the attached channel at the current animation key.
 * @return Evaluated float, or zero when no channel is attached.
 */
float FieldClass150280::func_001E7660()
{
    if (unk28)
    {
        float value;
        unk28->evaluate(unk2c, &value);
        return value;
    }

    return 0.0f;
}

/**
 * @brief Load the animation when needed and reset its playback range and attached state.
 * @param start First playback frame.
 * @param end Last playback frame.
 */
void FieldClass150280::func_001E76B0(float start, float end)
{
    if (!flags.bit3)
    {
        void* heap = resident_exchange_allocation_heap(g_field_context_ref->context->unk70);

        if (!lib_animation_bind_channels(unk14, unk1c->unk7c, 0))
        {
            resident_exchange_allocation_heap(heap);
            return;
        }

        resident_exchange_allocation_heap(heap);
        flags.bit3 = 1;
    }

    unk14->started = 0;
    LibVector4 initial;
    initial.x = 0.0f;
    initial.y = 0.0f;
    initial.z = 0.0f;
    initial.w = 0.0f;
    unk18->set_translation_vector(&initial);
    LibAnimationTarget* state = unk18;
    state->has_translation = 0;
    state->has_orientation = 0;
    state->has_scale = 0;
    clear_vector(&state->translation_delta);
    state->translation_delta.w = 1.0f;
    clear_vector(&state->orientation_delta);
    state->orientation_delta.w = 1.0f;
    clear_vector(&state->scale_delta);
    state->scale_delta.w = 1.0f;
    lib_animation_bind_state(unk14, unk18, D_31A7D8);
    lib_animation_read_channel_pose(unk14, unk18);
    unk2c = start;
    unk50 = 0;
    unk58 = 2;
    unk5c = -1;
    unk64 = 0;
    unk60 = 1.0f;
    unk30 = start;
    unk34 = end;
    unk28 = 0;
    unk20 = 0;
    unk24 = 0;
    unk40.set(FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f));
    flags.bit0 = 0;
    flags.bit2 = 0;
    flags.bit4 = 0;
    flags.bit5 = 0;
    flags.bit6 = 0;
}

/**
 * @brief Evaluate a node's attached channel at its current animation key.
 * @param node Node to evaluate.
 * @return Evaluated value, or zero when no channel is attached.
 */
static inline float node_value(FieldClass150280* node)
{
    if (node->unk28)
    {
        float value;
        node->unk28->evaluate(node->unk2c, &value);
        return value;
    }

    return 0.0f;
}

/**
 * @brief Advance the node's animation by a time step and return its current vector.
 * @param arg Pointer argument passed through by FieldClass1502E0::func_001E81D0; not used here.
 * @param flag8 Flag bit 8 of the list's halfword at offset 0xB4.
 * @param flag9 Flag bit 9 of the list's halfword at offset 0xB4.
 * @param step Time step.
 * @return The node's vector.
 */
FieldVec4A FieldClass150280::func_001E78B0(void* arg, bool flag8, bool flag9, float step)
{
    float zero;
    u8 suppressed = 0;
    u8 completed = 0;
    s32 loops = 0;
    s32 status = 0;
    float old_key = unk2c;
    float increment = unk60 * (step * g_frame_ticks);

    if ((!unk50 || unk5c < 0) && flags.bit5 && (!flags.bit0 || unk5c != -1))
    {
        increment = 0.0f;
    }

    if (flags.bit2)
    {
        unk2c -= increment;
        func_004B43C0(unk14, unk2c, 0);
        zero = 0.0f;
        completed = unk2c <= zero;
    }
    else
    {
        zero = 0.0f;

        if (zero != increment)
        {
            unk2c += increment;
            loops = (s32)(unk2c / unk14->unk64);
            float frame = unk5c > 1 ? unk2c - (float)loops * unk14->unk64 : unk2c;

            if (unk24 && !flag9 && (unk24->draw_flags & 0x59) && flags.bit6)
            {
                status = func_004B46E0(unk14, unk18, frame, 0);
            }
            else if (unk2c < 0.0f)
            {
                status = lib_animation_apply_frame(unk14, frame, 0);
            }
            else
            {
                flags.bit6 = 1;
                status = func_004B43C0(unk14, frame, 0);
            }
        }
        else
        {
            func_004B46E0(unk14, unk18, old_key, 0);
        }

        if (unk34 != -1.0f)
        {
            if (!(unk2c < unk34))
            {
                completed = true;
            }
        }
        else if (!(unk2c < 0.0f) && (status > 0 || loops > 0))
        {
            if (unk5c < 0)
            {
                completed = loops >= 1 && unk58 != 0;
            }
            else
            {
                completed = loops >= unk5c && unk58 != 0;
            }
        }
    }

    if (completed)
    {
        flags.bit5 = 1;
        float residual = unk2c - (float)loops * (float)unk14->unk64;

        if (unk50 && unk5c >= 0)
        {
            FieldClass1DD400* callback = unk50;
            unk50 = 0;
            callback->func_001DDB30(&residual);
            unk58 = 1;
        }
        else if (flags.bit0)
        {
            switch (unk5c)
            {
            case -1:
                unk2c = unk30;
                residual = unk30;
                func_004B43C0(unk14, residual, 2);
                func_004C2CD0(unk18);
                break;
            case -2:
                if (unk34 != -1.0f)
                {
                    unk2c = unk34;
                }
                else
                {
                    unk2c = old_key;
                }

                residual = unk2c;
                break;
            }
        }
        else
        {
            unk2c = old_key;

            if (unk5c != -2)
            {
                suppressed = true;
            }
        }
    }

    if (unk20 && !suppressed)
    {
        unk20->set_orientation(&unk18->orientation);
        unk20->set_scale_vector(&unk18->scale);
        LibVector4 position;
        FieldVec4A vector(0.0f, 0.0f, 0.0f, 0.0f);
        copy_vector(&position, &unk18->translation);
        u32 kind = (u32)unk54 >> 16;

        if ((flag8 && node_value(this) != 0.0f) || (unk2c < zero && !flags.bit4))
        {
            if (kind < 42 || kind > 46)
            {
                if (!(old_key < zero) && !(unk2c < zero) && unk58 == 2)
                {
                    unk40.set(reinterpret_cast<const FieldVec4A&>(unk18->translation_delta));
                }
                else
                {
                    unk18->translation_delta.set(FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f));

                    if (unk2c < 0.0f)
                    {
                        unk40.set(FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f));
                    }
                }

                position.z = 0.0f;
                vector = reinterpret_cast<const FieldVec4A&>(unk40);
            }
        }

        unk20->set_translation_vector(&position);
        return vector;
    }

    return FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
}

void func_001E7E90(FieldVectorSlots50* object, const unsigned __int128* value)
{
    object->ready = 1;
    object->slots[0] = *value;
}

void func_001E7EB0(FieldVectorSlots50* object, const unsigned __int128* value)
{
    object->ready = 1;
    object->slots[2] = *value;
}

void func_001E7ED0(FieldVectorSlots50* object, const unsigned __int128* value)
{
    object->ready = 1;
    object->slots[1] = *value;
}

FieldClass150280::~FieldClass150280()
{
    if (flags.bit1)
    {
        FieldClass1502E0* list = unk1c->unk3a0;

        if (list && list->unk90 && unk14 == list->unk90->unk00)
        {
            list->unk90->func_001E9050();
        }

        if (flags.bit3 && unk14)
        {
            lib_animation_release_channels(unk14);
        }

        flags.bit3 = 0;

        if (unk14)
        {
            unk14->destroy();
            unk14 = 0;
        }

        if (unk18)
        {
            unk18->destroy();
            unk18 = 0;
        }
    }
}

FieldClass150280::FieldClass150280()
{
    unk14 = 0;
    unk18 = 0;
    unk50 = 0;
    unk20 = 0;
    unk24 = 0;
    unk28 = 0;
    unk54 = -1;
    unk2c = 0.0f;
    unk58 = 2;
    unk40.set(FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f));
    unk64 = 0;
    unk60 = 1.0f;
    unk34 = -1.0f;
    unk30 = 0.0f;
    unk5c = -1;
    flags.bit0 = 0;
    flags.bit1 = 0;
    flags.bit2 = 0;
    flags.bit3 = 0;
    flags.bit4 = 0;
    flags.bit5 = 0;
    flags.bit6 = 0;
}

FieldVec4B FieldClass1502E0::func_001E81D0(void* arg, float step)
{
    FieldVec4B result(0.0f, 0.0f, 0.0f, 1.0f);

    if (unk7c && unkac <= 0.0f)
    {
        result = unk7c->func_001E78B0(arg, unkb4 & 0x100 ? true : false, unkb4 & 0x200 ? true : false, step);
        unkb8 = unk7c->unk58;

        if (unk90 && !(unk7c->unk2c < 0.0f))
        {
            delete unk90;
            unk90 = 0;
        }
    }

    return result;
}

s32 FieldClass1502E0::func_001E82B0(s32 key)
{
    if (find(key))
    {
        return 0;
    }

    void* data = func_00201EA0(g_field_context_ref->context->unk2c, 'ANIM', key, 0);

    if (!data)
    {
        return 0;
    }

    FieldClass150280* item = new(0) FieldClass150280;

    if (!item)
    {
        return 0;
    }

    FieldClass150EB0* owner = unk78;
    item->unk14 = new(0) LibAnimation;
    item->unk18 = new(0) LibAnimationTarget;
    item->flags.bit1 = 1;
    item->unk54 = key;
    item->unk1c = owner;
    LibAnimation* anim = item->unk14;

    if (anim->entries)
    {
        lib_animation_release_channels(anim);
        delete[] anim->entries;
    }

    anim->targets_bound = 0;

    if (!anim->resource_is_borrowed)
    {
        operator delete(anim->resource_data);
    }

    anim->resource_is_borrowed = 1;
    anim->resource_data = (void*)(((u32)data + 0x7F) & ~0x7F);
    func_004BFE10(item->unk14, item->unk1c->unk7c);
    append_node(item, -1);
    return 1;
}

FieldKeyedListNode54* func_001E8490(FieldKeyedListNode54* list, u32 key)
{
    FieldKeyedListNode54* node = list;

    for (;;)
    {
        node = node->next;

        if (list == node)
        {
            break;
        }

        if (key == node->unk54)
        {
            return node;
        }
    }

    return 0;
}

/**
 * @brief Read a cached animation node's resource key.
 * @param item Cached node.
 * @return The node's key.
 */
static inline s32 cached_key(const FieldClass150280* item)
{
    return item->unk54;
}

/**
 * @brief Read the owner's animation target.
 * @param owner Animation owner.
 * @return The owner's target.
 */
static inline void* owner_key(const FieldClass150EB0* owner)
{
    return owner->unk7c;
}

/**
 * @brief Read an animation node's animation.
 * @param item Animation node.
 * @return The node's animation.
 */
static inline LibAnimation* item_animation(const FieldClass150280* item)
{
    return item->unk14;
}

/**
 * @brief Test whether a list walk is back at its head.
 * @param head List head.
 * @param current Node the walk reached.
 * @return Whether current is the head.
 */
static inline bool field_list_ended(const void* head, const void* current)
{
    if (head == current)
    {
        return true;
    }

    return false;
}

/**
 * @brief Find the animation node with a key.
 * @param list Animation list.
 * @param key Resource key.
 * @return The node, or null.
 */
static inline FieldClass150280* field_find_animation(FieldClass1502E0* list, u32 key)
{
    FieldClass150060* head = reinterpret_cast<FieldClass150060*>(&list->sentinel);
    FieldClass150060* node = head;

    for (;;)
    {
        node = node->unk08;

        if (field_list_ended(head, node))
        {
            break;
        }

        if (key == static_cast<FieldClass150280*>(node)->unk54)
        {
            return static_cast<FieldClass150280*>(node);
        }
    }

    return 0;
}

/**
 * @brief Bind a node's animation to its owner's target.
 * @param item Animation node.
 * @return Whether the bind succeeded.
 */
static inline bool field_bind_animation(FieldClass150280* item)
{
    if (!func_004BFE10(item->unk14, item->unk1c->unk7c))
    {
        return false;
    }

    return true;
}

/**
 * @brief Set a node's callback and its flags.
 * @param item Animation node.
 * @param callback Callback object.
 * @param flags Callback flags.
 */
static inline void field_set_callback(FieldClass150280* item, FieldClass1DD400* callback, s32 flags)
{
    item->unk5c = flags;
    item->unk50 = callback;
}

/** @brief Select and prepare the requested animation, applying a transition from the previous node when requested. */
void FieldClass1502E0::func_001E84E0()
{
    if (!(unkac <= 0.0f) && unk78->unk7c)
    {
        FieldClass150280* previous = unk7c;
        delete unk90;
        unk90 = 0;

        if (!(unkb4 & 0x400))
        {
            unk7c = field_find_animation(this, unk98);

            if (!unk7c)
            {
                for (s32 family = 0; D_301100[family] != -2; family++)
                {
                    if ((unk98 >> 16) == D_301100[family])
                    {
                        for (s32 variant = 1; variant < 8; variant++)
                        {
                            const s16* mapping = D_301380[variant];

                            if (mapping[family] != -1)
                            {
                                unk7c = field_find_animation(this, (mapping[family] << 16) | (u16)unk98);

                                if (unk7c)
                                {
                                    break;
                                }
                            }
                        }

                        break;
                    }
                }
            }
        }
        else
        {
            unk7c = 0;
        }

        if (!unk7c)
        {
            s32 slot = 2;

            if (unka8 == 0.0f)
            {
                for (slot = 0; slot < 2; slot++)
                {
                    if (unk80[slot] && cached_key(unk80[slot]) == unk98)
                    {
                        unkb6 = slot;
                        break;
                    }
                }
            }

            if (slot >= 2)
            {
                FieldResourceList14* context = g_field_context_ref->context->unk2c;
                void* data = func_00201EA0(context, 'ANIM', unk98, 0);

                if (!data)
                {
                    for (s32 family = 0; D_301100[family] != -2; family++)
                    {
                        if ((unk98 >> 16) == D_301100[family])
                        {
                            for (s32 variant = 1; variant < 8; variant++)
                            {
                                const s16* mapping = D_301380[variant];

                                if (mapping[family] != -1)
                                {
                                    data = func_00201EA0(context, 'ANIM', (mapping[family] << 16) | (u16)unk98, 0);

                                    if (data)
                                    {
                                        break;
                                    }
                                }
                            }

                            break;
                        }
                    }

                    if (!data)
                    {
                        float step = g_frame_ticks;
                        unkac -= step;

                        if (unkac <= 0.0f)
                        {
                            unkb8 = 1;
                        }

                        return;
                    }
                }

                unkb6 ^= 1;

                if (unk80[unkb6])
                {
                    unk80[unkb6]->func_001DD7B0();
                    unk80[unkb6] = 0;
                }

                unk80[unkb6] = new(0) FieldClass150280;
                FieldClass150280* item = unk80[unkb6];

                if (!item)
                {
                    return;
                }

                FieldClass150EB0* owner;
                u32 key;
                key = unk98;
                owner = unk78;
                item->unk14 = new(0) LibAnimation;
                item->unk18 = new(0) LibAnimationTarget;
                item->flags.bit1 = 1;
                item->unk54 = key;
                item->unk1c = owner;
                item->unk14->set_resource(data);

                if (!field_bind_animation(item))
                {
                    return;
                }
            }

            unk7c = unk80[unkb6];
        }

        unk7c->func_001E76B0(unk9c, unka4);
        unk7c->unk2c = unka0;
        field_set_callback(unk7c, unk88, unk94);

        if (unkb4 & 1)
        {
            unk7c->func_001E7590();
        }

        if (unkb4 & 2)
        {
            unk7c->flags.bit2 = 1;
        }

        unk7c->unk60 = unkb0;
        unk7c->flags.bit0 = unkb4 & 4 ? true : false;
        unk7c->flags.bit4 = unkb4 & 8 ? true : false;
        LibEntryManager* target = reinterpret_cast<LibEntryManager*>(unk78->unk7c);

        if (!target)
        {
            unk7c->unk20 = 0;
        }
        else
        {
            unk7c->unk20 = static_cast<LibOrientedTransform*>(lib_find_named_entry(target, D_31A7D8));

            if (unk78->unk3b4 != 0xFF && unk78->unk3b4 != 0x10000)
            {
                LibTransformOwner* entry = static_cast<LibTransformOwner*>(lib_find_renderable_entry(target, 0));
                float greatest = -3.4028235e38f;
                LibTransformOwner* best = 0;

                while (entry)
                {
                    if (entry->type_id == 0x100)
                    {
                        float value = entry->get_bounding_sphere()->w;

                        if (!(value <= greatest))
                        {
                            greatest = value;
                            best = entry;
                        }
                    }

                    entry = static_cast<LibTransformOwner*>(lib_find_next_renderable_entry(target, entry));
                }

                unk7c->unk24 = best;
            }
            else
            {
                unk7c->unk24 = 0;
            }
        }

        unk88 = 0;

        if (unk8c)
        {
            FieldClass150280* item = unk7c;
            LibAnimation* animation = item->unk14;
            u32 key = unk8c;

            if (animation && key)
            {
                item->unk28 = lib_animation_find_channel(animation, reinterpret_cast<const void*>(key), 10, 0);
            }
            else
            {
                item->unk28 = 0;
            }
        }

        if (unka8 != 0.0f && unk7c != previous && previous)
        {
            if (!unkbc_0)
            {
                unk90 = new(0) FieldClass150320(unk7c->unk14, target, unka8);
            }

            float frame = func_004BDE00(item_animation(unk7c), owner_key(unk78), item_animation(previous), unka8);
            FieldVec4A length;
            const FieldVec4B& value = previous->unk40;
            vu0_length_xyz(&length, &value);

            if (length.x < 30.0f)
            {
                unk7c->unk40.set(value);
            }

            unk7c->unk2c = frame;
        }

        FieldClass150280* item = unk7c;
        LibAnimation* animation = item->unk14;
        float total = animation->unk64;
        float frame = item->unk2c;
        float cycles = (float)(s32)(frame / total);
        cycles *= total;
        lib_animation_apply_frame(animation, frame - cycles, 0);
        unkac = -1.0f;

        if (previous && previous != unk7c)
        {
            if (previous->flags.bit3 && previous->unk14)
            {
                lib_animation_release_channels(previous->unk14);
            }

            previous->flags.bit3 = 0;
        }
    }
}

void FieldClass1502E0::func_001E8E00(u32 key, u16 flags, float a, float b, float c, float d, float e)
{
    unkac = 300.0f;
    unk98 = key;
    unk9c = a;
    unka0 = b;
    unka8 = c;
    unkb0 = d;
    unkb8 = 2;
    unkb4 = (unkb4 & ~0xFF) | flags;
    unka4 = e;
}

FieldClass1502E0::~FieldClass1502E0()
{
    s32 i;
    delete unk90;
    unk90 = 0;
    unk7c = 0;

    for (i = 0; i < 2; i++)
    {
        if (unk80[i])
        {
            unk80[i]->func_001DD7B0();
            unk80[i] = 0;
        }
    }

    func_001DD730();
}

FieldClass1502E0::FieldClass1502E0()
{
    unk7c = 0;
    unk8c = 0;
    unk90 = 0;
    unkb6 = 0;
    unkac = 0.0f;
    unkb8 = 2;
    unk94 = -1;
    unkb0 = 1.0f;
    unka4 = -1.0f;
    unk80[0] = 0;
    unk80[1] = 0;
    unk88 = 0;
    unkb4 = 0x100;
    unkbc_0 = 0;
}

void FieldClass150320::func_001E9050()
{
    FieldSavedChannelEntry* entry = unk04;

    if (entry)
    {
        for (s32 i = 0; i < unk08; i++, entry++)
        {
            LibClass173180* channel = lib_animation_channel_at(unk00, entry->index, 0);

            if (channel)
            {
                func_001E9390(channel);
                channel->release();
            }

            lib_animation_set_entry_channel(unk00, entry->index, entry->channel, entry->kind, entry->type, entry->flags);
        }

        delete[] unk04;
        unk04 = 0;
    }
}

FieldClass150320::~FieldClass150320()
{
    func_001E9050();
}

/**
 * @brief Save type-6 animation entries and replace their channels with pooled channels.
 * @param animation Animation whose entries are updated.
 * @param owner Owner argument; unused.
 * @param duration Duration argument; unused.
 */
FieldClass150320::FieldClass150320(LibAnimation* animation, void* owner, float duration)
{
    unk00 = animation;
    unk04 = 0;
    FieldSavedChannelEntry* temporary = new(0) FieldSavedChannelEntry[1024];
    FieldSavedChannelEntry* saved = temporary;
    s32 count = 0;
    s32 total = animation->entry_count;

    for (s32 index = 0; index < total; index++)
    {
        LibClass173180* original = lib_animation_channel_at(animation, index, 0);
        LibClass173180* replacement;
        LibAnimationEntry14* entry = animation->cached_entry;

        if (entry && entry->type == 6)
        {
            saved->index = index;
            saved->type = entry->type;
            saved->kind = entry->kind;
            saved->flags = entry->flags;
            saved->channel = original;
            replacement = func_001E93E0(g_slerp_quaternion_track_pool);
            replacement->allocate_keys(original->get_key_capacity() + 1);
            LibVector4 value;
            original->evaluate(0.0f, &value);
            replacement->append_key(&value, 0, 0, 0.0f);
            lib_animation_set_entry_channel(animation, index, replacement, 1, 4, entry->flags);
            count++;
            saved++;

            if (count >= 1024)
            {
                break;
            }
        }
    }

    unk08 = count;

    if (count > 0)
    {
        void* heap = resident_exchange_allocation_heap(0);
        u32 size = count * sizeof(FieldSavedChannelEntry);
        unk04 = new(0) FieldSavedChannelEntry[count];
        resident_exchange_allocation_heap(heap);

        if (unk04)
        {
            memcpy_guess(unk04, temporary, size);
        }
    }

    operator delete(temporary);
}

s16 func_001E9380(const FieldHalfword3A* object)
{
    return object->unk3a;
}

/**
 * @brief Release the vector channel's owned entry array and clear its array pointer.
 * @param channel Vector channel whose entry array is released.
 */
extern "C" void func_001E9390(LibClass173180* channel)
{
    LibSlerpQuaternionTrackBase* vector = static_cast<LibSlerpQuaternionTrackBase*>(channel);

    if (!vector->state.external_keys)
    {
        delete[] vector->key_array;
    }

    vector->key_array = 0;
}

// TODO: Like lib's copy, this pool allocator only matches at level 4; it probably came from a level 4 file.
#pragma push
#pragma optimization_level 4

/**
 * @brief Acquire and reset the next available channel in the pool.
 * @param pool Channel pool; may be null.
 * @return Acquired channel, or null when there is no pool or none is available.
 */
LibPooledSlerpQuaternionTrack* func_001E93E0(LibTrackPool<LibPooledSlerpQuaternionTrack>* pool)
{
    if (pool == 0)
    {
        return 0;
    }

    return pool->allocate();
}

#pragma pop

void func_001E94F0(LibSlerpQuaternionTrackBase* object)
{
    object->key_array = 0;
    object->state.before_mode = 1;
    object->state.after_mode = 1;
    object->state.key_capacity = 0;
    object->state.key_count = 0;
    object->state.search_index = -1;
    object->state.cycle_count = 0;
    object->state.segment_lower = -1;
    object->state.segment_upper = -1;
    object->state.extends_segment = 0;
    object->state.external_keys = 0;
}

void FieldClass150330::func_001DD7B0()
{
    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

s32 func_001E95B0(s32 flag)
{
    if (!flag || g_field_context_ref->context->unkde_3)
    {
        if (!D_001B6428)
        {
            FieldClass1504F0* object = new(0) FieldClass1504F0;

            if (object)
            {
                object->unk4d_2 = flag;
                g_update_list->append_node(object, -1);
                return 1;
            }
        }
    }
    else
    {
        g_field_context_ref->context->unkde_3 = 0;
    }

    return 0;
}

/**
 * @brief Append one line segment between two vertices to a packet.
 *
 * Both vertices go through VU0 microprogram 0. Nothing is drawn when both
 * land off the same side of the viewport.
 * @param packet Packet to append to.
 * @param from First vertex.
 * @param to Second vertex.
 * @param color Packed colour, alpha in the top byte.
 */
void FieldClass150330::func_001E9690(ResidentPacket* packet, const FieldVec4B* from, const FieldVec4B* to, u32 color)
{
    LibVector4 start;
    LibVector4 end;
    s32 bounds[4];
    vu0_start_microprogram_vf5(from);
    u64* cursor = reinterpret_cast<u64*>(resident_packet_reserve(packet, 3));

    if (!cursor)
    {
        return;
    }

    vu0_wait_microprogram();
    vu0_read_vf6(&start);
    vu0_start_microprogram_vf5(to);
    LibCameraContext* display = g_display;
    bounds[0] = GS_COORDINATE_CENTRE - display->display_area.width / 2;
    bounds[1] = GS_COORDINATE_CENTRE - display->display_area.height / 2;
    bounds[2] = GS_COORDINATE_CENTRE + display->display_area.width / 2;
    bounds[3] = GS_COORDINATE_CENTRE + display->display_area.height / 2;
    vu0_wait_microprogram();
    vu0_read_vf6(&end);

    if (start.x < bounds[0] && end.x < bounds[0])
    {
        return;
    }

    if (start.x > bounds[2] && end.x > bounds[2])
    {
        return;
    }

    if (start.y < bounds[1] && end.y < bounds[1])
    {
        return;
    }

    if (start.y > bounds[3] && end.y > bounds[3])
    {
        return;
    }

    if (start.x < 0.0f)
    {
        start.x = 0.0f;
    }

    if (end.x > 4098.0f)
    {
        end.x = 4098.0f;
    }

    if (start.y < 0.0f)
    {
        start.y = 0.0f;
    }

    if (end.y > 4098.0f)
    {
        end.y = 4098.0f;
    }

    *cursor++ = GIF_TAG_NREG(4) | GIF_TAG_FLG_REGLIST | GIF_TAG_EOP | 1;
    GsGifTag* tag = reinterpret_cast<GsGifTag*>(cursor - 1);
    tag->registers = 0;
    tag->fields.register0 = GIF_REGISTER_RGBAQ;
    tag->fields.register1 = GIF_REGISTER_XYZ2;
    tag->fields.register2 = GIF_REGISTER_XYZ2;
    tag->fields.register3 = GIF_REGISTER_NOP;
    cursor++;
    *reinterpret_cast<u32*>(cursor) = color;
    cursor++;
    *cursor++ = (s64)(s32)(16.0f * start.x) | ((s64)(s32)(16.0f * start.y) << 16) | ((s64)(s32)start.z << 32);
    *cursor++ = (s64)(s32)(16.0f * end.x) | ((s64)(s32)(16.0f * end.y) << 16) | ((s64)(s32)end.z << 32);
    cursor++;
    resident_packet_align_cursor(packet, reinterpret_cast<u8*>(cursor));
}

void FieldClass150330::func_001E9A50()
{
    if (!unk24 || !unk28 || !unk20)
    {
        return;
    }

    if (!unk3c_3_5 && !unk18)
    {
        return;
    }

    unk3c_0 = 1;

    if (!unk20->matrix_ready)
    {
        unk20->update_transform_matrix();
    }

    const void* matrix = unk20->get_transform_matrix();

    for (s32 index = 0; index < unk38; index++)
    {
        func_00433730(matrix, &unk24[index], &unk28[index]);
    }
}

/**
 * @brief Read the receiver's embedded transformation matrix.
 * @param object Matrix-owning receiver.
 * @return Pointer to the stored matrix; no update is performed.
 */
extern "C" const FieldMatrix44* field_get_transform_matrix(const FieldModelMatrix90* object)
{
    return &object->transform;
}

void FieldClass150330::func_001E9B80(const FieldVec4B* low, const FieldVec4B* high)
{
    unk38 = 8;
    unk3a = 12;
    unk24 = new(0) FieldVec4B[unk38];
    unk28 = new(0) FieldVec4B[unk38];
    unk2c = new(0) FieldIndexPair[unk3a];
    unk24[0] = FieldVec4A(high->x, low->y, high->z, 1.0f);
    unk24[1] = FieldVec4A(low->x, low->y, high->z, 1.0f);
    unk24[2] = FieldVec4A(low->x, low->y, low->z, 1.0f);
    unk24[3] = FieldVec4A(high->x, low->y, low->z, 1.0f);
    unk24[4] = FieldVec4A(high->x, high->y, high->z, 1.0f);
    unk24[5] = FieldVec4A(low->x, high->y, high->z, 1.0f);
    unk24[6] = FieldVec4A(low->x, high->y, low->z, 1.0f);
    unk24[7] = FieldVec4A(high->x, high->y, low->z, 1.0f);
    unk2c[0] = FieldIndexPair(0, 1);
    unk2c[1] = FieldIndexPair(1, 2);
    unk2c[2] = FieldIndexPair(2, 3);
    unk2c[3] = FieldIndexPair(3, 0);
    unk2c[4] = FieldIndexPair(4, 5);
    unk2c[5] = FieldIndexPair(5, 6);
    unk2c[6] = FieldIndexPair(6, 7);
    unk2c[7] = FieldIndexPair(7, 4);
    unk2c[8] = FieldIndexPair(0, 4);
    unk2c[9] = FieldIndexPair(1, 5);
    unk2c[10] = FieldIndexPair(2, 6);
    unk2c[11] = FieldIndexPair(3, 7);
}

FieldIndexPair::FieldIndexPair()
{
}

void FieldClass150330::func_001E9EA0(float radius)
{
    s32 vertex = 0;
    s32 edge = 0;
    s32 ring_start;
    unk38 = 14;
    unk3a = 30;
    unk24 = new(0) FieldVec4B[unk38];
    unk28 = new(0) FieldVec4B[unk38];
    unk2c = new(0) FieldIndexPair[unk3a];

    for (s32 band = 0; band < 4; band++)
    {
        if (band == 0)
        {
            unk24[vertex].set(FieldVec4A(0.0f, radius, 0.0f, 1.0f));
            vertex++;
        }
        else if (band == 3)
        {
            unk24[vertex].set(FieldVec4A(0.0f, -radius, 0.0f, 1.0f));

            for (s32 i = 0; i < 6; i++)
            {
                unk2c[edge + i] = FieldIndexPair(ring_start + i, vertex);
            }

            return;
        }
        else
        {
            ring_start = vertex;
            float pitch = 1.5707964f - 1.0471976f * band;
            float ring = radius * lib_cosine(pitch);
            float height = radius * lib_sine_degree9(pitch);

            for (s32 i = 0; i < 6; i++)
            {
                float yaw = 1.0471976f * i;
                unk24[vertex].set(FieldVec4A(ring * lib_cosine(yaw), height, ring * lib_sine_degree9(yaw), 1.0f));
                vertex++;
            }

            switch (band)
            {
            case 1:
                for (s32 i = 0; i < 6; i++)
                {
                    unk2c[edge++] = FieldIndexPair(0, i + ring_start);
                    unk2c[edge++] = FieldIndexPair(i + ring_start, ring_start + (i == 5 ? 0 : i + 1));
                }

                break;
            default:
                for (s32 i = 0; i < 6; i++)
                {
                    unk2c[edge++] = FieldIndexPair(i + ring_start - 6, i + ring_start);
                    unk2c[edge++] = FieldIndexPair(i + ring_start, ring_start + (i == 5 ? 0 : i + 1));
                }

                break;
            }
        }
    }
}

void FieldClass150330::func_001EA2E0(FieldShapeOwner18* owner, FieldShapeRecord20* record, u32 color, s32 flag)
{
    unk3c_2 = flag;
    unk18 = owner;
    unk1c = record;
    unk14 = color;
    unk20 = unk18->unk04;
    FieldVec4B size = *(const FieldVec4B*)record;

    if (unk3c_2)
    {
        size *= 1.05f;
    }

    switch (record->unk0c.unk00_0_3)
    {
    case 0:
    {
        FieldVec4B low(size);
        FieldVec4B high(size);
        low *= -1.0f;
        func_001E9B80(&low, &high);
        break;
    }
    case 1:
        if (unk3c_2)
        {
            FieldVec4B low(FieldVec4A(size.x, size.x, size.x, 1.0f));
            FieldVec4B high(low);
            low *= -1.0f;
            func_001E9B80(&low, &high);
        }
        else
        {
            func_001E9EA0(size.x);
        }

        break;
    }

    for (s32 i = 0; i < unk38; i++)
    {
        unk24[i] += unk1c->unk10;
    }
}

FieldClass150330::~FieldClass150330()
{
    if (unk28)
    {
        delete[] unk28;
        unk28 = 0;
    }

    if (unk2c)
    {
        delete[] unk2c;
        unk2c = 0;
    }

    if (unk24)
    {
        delete[] unk24;
        unk24 = 0;
    }
}

FieldClass150330::FieldClass150330()
{
    unk3c_0 = 0;
    unk3c_1 = 1;
    unk3c_2 = 0;
    unk24 = 0;
    unk28 = 0;
    unk2c = 0;
    unk38 = 0;
    unk3a = 0;
    unk18 = 0;
    unk1c = 0;
    unk20 = 0;
    unk3c_3_5 = 0;
    unk30 = 0;
}

void FieldClass1504C0::func_001EA730()
{
    FieldClass150060* node = reinterpret_cast<FieldClass150060*>(&unk38.sentinel);

    for (;;)
    {
        node = node->unk08;

        if (!node || field_is_list_head(&unk38.sentinel, node))
        {
            break;
        }

        FieldClass150330* item = static_cast<FieldClass150330*>(node);

        switch (item->unk3c_3_5)
        {
        case 0:
        {
            if (!unkc4_2)
            {
                continue;
            }

            if (item->unk1c->unk0c.unk00_4 && unkc0 % 3 != 0)
            {
                continue;
            }

            if (unkc4_0)
            {
                FieldShapeOwner18* owner = item->unk18;
                const void* matrix = owner->unk04->get_transform_matrix();
                FieldVec4A point(owner->unk10);
                float radius = point.w;
                point.w = 1.0f;
                func_00433730(matrix, &point, &point);

                if (!field_within_radius(field_length(field_difference(point, unkb0)), unkb0.w + radius))
                {
                    item->unk3c_1 = 0;
                    continue;
                }

                item->unk3c_1 = 1;
            }

            break;
        }
        case 1:
            if (!unkc4_3)
            {
                continue;
            }

            break;
        case 2:
            if (!unkc4_4)
            {
                continue;
            }

            break;
        }

        if (item->unk3c_1)
        {
            item->func_001E9A50();
        }
    }
}

/** @brief Advance the counter at offset 0xC0, then call func_001EA730 when the pointer at offset 0x30 and flag bit 1 at offset 0xC4 are set. */
void FieldClass1504C0::update()
{
    unkc0++;

    if (unk30 == 0 || !unkc4_1)
    {
        return;
    }

    func_001EA730();
}

void FieldClass1504C0::func_001EAA10(ResidentPacket* packet)
{
    FieldClass150060* node = reinterpret_cast<FieldClass150060*>(&unk38.sentinel);

    for (;;)
    {
        node = node->unk08;

        if (!node || reinterpret_cast<FieldClass150060*>(&unk38.sentinel) == node)
        {
            break;
        }

        FieldClass150330* item = static_cast<FieldClass150330*>(node);

        if (!item->unk3c_1)
        {
            continue;
        }

        switch (item->unk3c_3_5)
        {
        case 0:
            if (!unkc4_2)
            {
                continue;
            }

            if (item->unk1c->unk0c.unk00_4 && unkc0 % 3 != 0)
            {
                continue;
            }

            break;
        case 1:
            if (!unkc4_3)
            {
                continue;
            }

            break;
        case 2:
            if (!unkc4_4)
            {
                continue;
            }

            break;
        }

        if (!item->unk3c_0 || g_field_context_ref->context->unkdd.unk7)
        {
            continue;
        }

        if (item->unk30 < 1.0f)
        {
            item->unk30 += g_frame_ticks / 15.0f;
        }

        u32 color = (item->unk14 & 0xFFFFFF) | ((u32)(128.0f * item->unk30) << 24);

        for (s32 i = 0; i < item->unk3a; i++)
        {
            item->func_001E9690(packet, &item->unk28[item->unk2c[i].unk00], &item->unk28[item->unk2c[i].unk02], color);
        }
    }
}

inline FieldClass150490::~FieldClass150490()
{
}

void FieldClass1504C0::func_001EAC90(ResidentPacket* packet)
{
    if (unk30 == 0 || !unkc4_1)
    {
        return;
    }

    packet->unk15 = 1;
    resident_packet_set_alpha_2(packet, D_4ED330[0]);
    resident_packet_add_register(packet, 0x48, 0x3000D);
    resident_packet_set_prim(packet, 0x2C1);
    func_001EAA10(packet);
    resident_packet_add_register(packet, 0x48, 0x5000D);
}

FieldClass1504C0::~FieldClass1504C0()
{
    FieldClass150060* current;
    FieldClass150060* node = (reinterpret_cast<FieldClass150060*>(&unk38.sentinel))->unk08;

    for (;;)
    {
        current = node;

        if (!node || reinterpret_cast<FieldClass150060*>(&unk38.sentinel) == node)
        {
            break;
        }

        node = node->unk08;
        lib_object_detach_owner(current);
        static_cast<FieldListObject*>(current)->func_001DD7B0();
    }
}

/**
 * @brief Create and attach shapes from successive records until the record's terminal flag is set.
 * @param owner Shape owner.
 * @param record First shape record.
 */
void FieldClass1504C0::func_001EAE60(FieldShapeOwner18* owner, FieldShapeRecord20* record)
{
    for (s32 i = 0;; i++)
    {
        append_shape(owner, &record[i]);

        if (record[i].unk0c.unk00_5)
        {
            break;
        }
    }
}

/**
 * @brief Create and attach shapes from the owner's indexed record run.
 * @param owner Shape owner.
 * @param data Shape state and record arrays.
 */
void FieldClass1504C0::func_001EAF60(FieldShapeOwner18* owner, FieldShapeData10* data)
{
    FieldShapeRecord20* records = data->unk0c;
    s16 start = owner->unk0e;

    if (start == -1)
    {
        return;
    }

    for (s32 i = 0;; i++)
    {
        append_shape(owner, &(records + start)[i]);

        if ((records + start)[i].unk0c.unk00_5)
        {
            break;
        }
    }
}

/**
 * @brief Create shapes for an owner array and its nested owner arrays.
 * @param owner First owner record.
 * @param data Shape state and record arrays.
 */
void FieldClass1504C0::func_001EB070(FieldShapeOwner18* owner, FieldShapeData10* data)
{
    for (;;)
    {
        if (owner->unk0e != -1)
        {
            field_append_indexed_shapes(this, owner, data);
        }

        FieldShapeOwner18* child = owner->unk00;

        if (child)
        {
            for (;;)
            {
                if (child->unk0e != -1)
                {
                    FieldShapeRecord20* records = data->unk0c;
                    s16 index = func_001EB2E0(child);

                    if (index != -1)
                    {
                        func_001EAE60(child, &records[index]);
                    }
                }

                if (child->unk00)
                {
                    FieldShapeOwner18* nested = func_001EB2D0(child);

                    for (;;)
                    {
                        if (func_001EB2E0(nested) != -1)
                        {
                            func_001EAF60(nested, data);
                        }

                        if (func_001EB2D0(nested))
                        {
                            func_001EB070(func_001EB2D0(nested), data);
                        }

                        if (func_001EB2C0(nested))
                        {
                            break;
                        }

                        nested = func_001EB2B0(nested);
                    }
                }

                if (field_owner_is_last(child))
                {
                    break;
                }

                child++;
            }
        }

        if (field_owner_is_last(owner))
        {
            break;
        }

        owner++;
    }
}

extern "C" FieldShapeOwner18* func_001EB2B0(FieldShapeOwner18* owner)
{
    return owner + 1;
}

s32 func_001EB2C0(const FieldShapeOwner18* record)
{
    return (record->unk0a & 0x20) != 0;
}

FieldShapeOwner18* func_001EB2D0(const FieldShapeOwner18* record)
{
    return record->unk00;
}

s16 func_001EB2E0(const FieldShapeOwner18* record)
{
    return record->unk0e;
}

/**
 * @brief Bind shape data, create the owner's indexed shapes, and process its children.
 * @param owner Owner descriptor.
 * @param data Shape data and state entries.
 */
void FieldClass1504C0::func_001EB2F0(FieldShapeOwner18* owner, FieldShapeData10* data)
{
    unk30 = owner;
    unk34 = data;
    unkc4_0 = 0;
    unkc4_2 = 1;

    if (owner->unk0e != -1)
    {
        field_append_indexed_shapes(this, owner, unk34);
    }

    if (owner->unk00)
    {
        func_001EB070(owner->unk00, unk34);
    }
}

void FieldClass1504F0::func_001EB590()
{
    if (unk14)
    {
        FieldVec4A scale(1.0f, 1.0f, 1.0f, 1.0f);
        func_00249880(reinterpret_cast<FieldObject24B6B0*>(unk14), &scale);
        unk14->unk590_2 = 0;
        unk14->unk590_3 = 0;
        unk14 = 0;
    }

    lib_object_detach_owner(this);
    func_001DD7B0();
    FieldObject220150* state = (FieldObject220150*)g_field_context_ref->context->unk18;
    state->unk6D3_1 = 1;
}

void FieldClass1504C0::func_001DD7B0()
{
    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

void func_001EB690(FieldCountOwner34* object, s32 count)
{
    FieldCountTarget* target = object->unk34;

    if (target)
    {
        target->unkfc = count;
        target->unk3c = 1;
    }
}

/**
 * @brief Read which of some buttons were just pressed.
 * @param mask Buttons to read.
 * @return The pressed buttons in the mask.
 */
static inline u32 pressed_buttons(u32 mask)
{
    return reinterpret_cast<FieldInputState*>(g_field_context_ref->context->input)->button_masks[4] & mask;
}

/**
 * @brief Test whether the actor has started to disappear.
 * @param actor Actor to test.
 * @return Nonzero once either state bit is set.
 */
static inline u8 is_disappearing(const FieldClass153400* actor)
{
    return actor->unk590_0 | actor->unk590_1;
}

/**
 * @brief Stop marking an actor, resetting its color unless it has started to disappear.
 * @param actor Marked actor.
 */
static inline void unmark_actor(FieldClass153400* actor)
{
    u8 flags = actor->unk590_0 | actor->unk590_1;

    if (!flags)
    {
        func_00249880(reinterpret_cast<FieldObject24B6B0*>(actor), &FieldVec4A(1.0f, 1.0f, 1.0f, 1.0f));
        actor->unk590_2 = 0;
    }

    actor->unk590_3 = 0;
}

/**
 * @brief Stop marking the target unless there is none, and forget it.
 * @param action Action holding the target.
 */
static inline void clear_target(FieldClass1504F0* action)
{
    FieldClass153400* target = action->unk14;

    if (target)
    {
        unmark_actor(target);
        action->unk14 = 0;
    }
}

/**
 * @brief Reset the target's color and marks unless there is none, and forget it.
 * @param action Action holding the target.
 */
static inline void drop_target(FieldClass1504F0* action)
{
    if (action->unk14)
    {
        FieldVec4A scale(1.0f, 1.0f, 1.0f, 1.0f);
        func_00249880(reinterpret_cast<FieldObject24B6B0*>(action->unk14), &scale);
        action->unk14->unk590_2 = 0;
        action->unk14->unk590_3 = 0;
        action->unk14 = 0;
    }
}

/**
 * @brief Drop the target, release the action and block the player's action button once.
 * @param action Action to finish.
 */
static inline void finish_action(FieldClass1504F0* action)
{
    drop_target(action);
    lib_object_detach_owner(action);
    action->func_001DD7B0();
    static_cast<FieldClass152350*>(g_field_context_ref->context->unk18)->unk6d3_1 = 1;
}

/**
 * @brief Show or hide a container.
 * @param container Container to change.
 * @param visible Nonzero to show it.
 */
static inline void set_visible(LibContainer* container, u8 visible)
{
    container->unkab = visible;
}

/**
 * @brief Set an actor's scale.
 * @param actor Actor to change.
 * @param scale New scale.
 */
static inline void set_scale(FieldClass153400* actor, const FieldVec4A& scale)
{
    reinterpret_cast<FieldVec4B&>(actor->unk50) = scale;
}

/**
 * @brief Get the actor's shape owners.
 * @param actor Actor to read.
 * @return First shape owner.
 */
static inline FieldShapeOwner18* actor_shapes(const FieldClass153400* actor)
{
    return static_cast<FieldShapeOwner18*>(actor->unk448);
}

/**
 * @brief Test whether the actor can be picked at all.
 * @param actor Actor to test.
 * @return Whether flag 8 is clear.
 */
static inline bool can_pick(const FieldClass153400* actor)
{
    if (actor->unk4c0 & 8)
    {
        return false;
    }

    return true;
}

/**
 * @brief Test whether item 499 works on the actor.
 * @param actor Actor to test.
 * @return Whether flag 0x800 is set.
 */
static inline bool takes_item_499(const FieldClass153400* actor)
{
    if (actor->unk4c0 & 0x800)
    {
        return true;
    }

    return false;
}

/**
 * @brief Test whether item 498 works on the actor.
 * @param actor Actor to test.
 * @return Whether flag 0x20 is set.
 */
static inline bool takes_item_498(const FieldClass153400* actor)
{
    if (actor->unk4c0 & 0x20)
    {
        return true;
    }

    return false;
}

/**
 * @brief Test bits of the actor's word at offset 0x204.
 * @param actor Actor to test.
 * @param mask Bits to test.
 * @return One when any of the bits is set, otherwise zero.
 */
static inline u8 has_unk204_bits(const FieldClass152430* actor, u32 mask)
{
    return (actor->unk204 & mask) ? 1 : 0;
}

/**
 * @brief Show a number in a widget.
 * @param widget Number widget.
 * @param value Number to show.
 */
static inline void show_number(LibObject174F20* widget, u32 value)
{
    widget->numeric_value = value;
    widget->needs_redraw = 1;
}

// TODO: The command and transition constructors are all inlined here, deeper than the default inline depth goes.
#pragma push
#pragma inline_depth(6)
/** @brief Pick the object the player can act on, mark it, and run the action the player starts on it. */
void FieldClass1504F0::update()
{
    if (func_002B0BC0(reinterpret_cast<FieldFlagOwner2B0BC0*>(g_field_context_ref->context)))
    {
        return;
    }

    if (!unk4d_2)
    {
        resident_sound_play(g_sound, 5, 0, 0, 127, 64, 0);
        unk4d_2 = 1;
    }

    if (!func_00220630(static_cast<FieldClass152350*>(g_field_context_ref->context->unk18), 1) || g_field_context_ref->context->unkde_4)
    {
        g_field_context_ref->context->unkde_3 = 0;
        finish_action(this);
        return;
    }

    if (g_field_context_ref->context->unkdd.unk6 && unk4d_0)
    {
        unk4d_0 = 0;
        func_44B210(&static_cast<LibCallbackTransform&>(*unk18));
        clear_target(this);

        if (unk40)
        {
            unk40->func_001DD7B0();
            unk40 = 0;
        }

        if (unk20)
        {
            unk20->destroy();
            unk20 = 0;
        }

        for (s32 i = 0; i < 2; i++)
        {
            if (unk2c[i])
            {
                unk2c[i]->destroy();
                unk2c[i] = 0;
            }

            if (unk34[i])
            {
                unk34[i]->destroy();
                unk34[i] = 0;
            }
        }
    }

    if (!g_field_context_ref->context->unkdd.unk6 && !unk4d_0)
    {
        unk4d_0 = 1;
        lib_queue_display_object(g_field_runtime, unk18);
        void* data = func_00201EA0(g_field_context_ref->context->unk2c, 0x535953, 0, 0);

        if (data)
        {
            unk3c = lib_load_resource_slot(g_field_runtime, (void*)(((u32)data + 127) & ~127));
            unk20 = new (0) LibTextWidget;

            if (unk20 && unk20->init_resource_rectangle(16.0f, 56.0f, 352.0f, 48.0f, unk3c, 1, 0))
            {
                lib_container_attach_widget(unk18, unk20);
                func_001ED160();
            }
        }
    }

    if (g_field_context_ref->context->unkdd.unk6)
    {
        return;
    }

    if ((pressed_buttons(g_field_context_ref->unk04->unk06)) && !g_field_context_ref->context->unk38->unk4c8_0)
    {
        resident_sound_play(g_sound, 2, 0, 0, 127, 64, 0);
        g_field_context_ref->context->unkde_3 = 0;
        finish_action(this);
        return;
    }

    if (g_field_context_ref->context->unkdd.unk4 || g_field_context_ref->context->unkde_2 ||
        (g_field_context_ref->context->unkde_1 && !g_field_context_ref->context->unkdd.unk1))
    {
        finish_action(this);
        return;
    }

    FieldClass152350* player = static_cast<FieldClass152350*>(g_field_context_ref->context->unk18);

    if (unk4c)
    {
        switch (unk4c)
        {
        case 1:
            if ((unk44 -= field_frame_ticks()) <= 0.0f)
            {
                if (unk40)
                {
                    unk40->func_001DD7B0();
                    unk40 = 0;
                }

                func_0024A8C0(unk14);
                const FieldVec4A* white = &FieldVec4A(1.0f, 1.0f, 1.0f, 1.0f);
                set_scale(unk14, *white);
                unk14->func_00204EC0(0);
                unk14 = 0;
                unk4c = 2;
                unk44 = 40.0f;

                if (!unk4d_3)
                {
                    FieldClass155D20* effect = new (0) FieldClass155D20;
                    static_cast<FieldClass154E90*>(g_field_context_ref->context->unk54)->append_node(effect, -1);
                }
            }

            break;

        case 2:
            if (unk4d_3)
            {
                unk44 = 0.0f;
            }
            else
            {
                unk44 -= field_frame_ticks();
            }

            if (unk44 <= 0.0f)
            {
                FieldClass150D30* command = new FieldClass150D30(player->unk3ac | 0x310000, 1, 3.0f, 0.0f, -1.0f, 0.0f, 0);
                player->unk384->append_node(command, -1);
                func_002004E0(static_cast<FieldClass150D50*>(player->unk384), 0);
                unk4c = 3;
                unk44 = 15.0f;
            }

            break;

        case 3:
            if ((unk44 -= field_frame_ticks()) <= 0.0f)
            {
                if (!unk4d_3)
                {
                    g_field_context_ref->context->unk38->unk4c8_0 = 0;
                }

                unk4c = 0;
                unk4d_3 = 0;
            }

            break;
        }

        return;
    }

    if (g_field_context_ref->context->unk38->unk4c8_0)
    {
        if (!unk4d_7)
        {
            unk18->unkab = 0;

            drop_target(this);

            if (unk40)
            {
                unk40->func_001DD7B0();
                unk40 = 0;
            }

            unk4d_7 = 1;
        }

        return;
    }

    if (unk4d_7)
    {
        set_visible(unk18, 1);
        unk4d_3 = 0;
        unk4d_7 = 0;
    }

    if (unk48 > 0.0f)
    {
        unk48 -= g_frame_ticks;
        return;
    }

    if (reinterpret_cast<FieldInputState*>(g_field_context_ref->context->input)->button_masks[4] & 1)
    {
        FieldClass155540* transition = new (0) FieldClass155540;

        if (func_00278760(transition, 0, 0, 0, 50.0f))
        {
            g_update_list->append_node(transition, -1);
        }

        return;
    }

    if (has_unk204_bits(player, 0x200))
    {
        return;
    }

    ItemCreationCategoryRecord* item_499 = &static_cast<ResidentObject1B64F8*>(D_001B64F8)->item_types[499];
    ItemCreationCategoryRecord* item_498 = &static_cast<ResidentObject1B64F8*>(D_001B64F8)->item_types[498];
    FieldFlaggedListObject* head = static_cast<FieldFlaggedListObject*>(g_field_context_ref->context->unk04);
    ResidentContextObject38* state = g_field_context_ref->context->unk38;
    FieldVec4A position = player->unk20;
    float height = player->unkA4;
    FieldClass153400* actor = reinterpret_cast<FieldClass153400*>(head);
    FieldClass153400* best;
    LibTransform* transform = static_cast<LibTransform*>(player->unk80);

    if (!transform->matrix_ready)
    {
        transform->update_transform_matrix();
    }

    LibMatrix44Value matrix;
    vu0_start_microprogram_2d0_vf1_vf4(transform->get_transform_matrix());
    vu0_wait_microprogram();
    vu0_store_vf1_vf4(&matrix);
    FieldVec4A center = position;
    center.y -= 0.25f * height;
    float best_distance = 3.4028235e38f;

    for (;;)
    {
        actor = reinterpret_cast<FieldClass153400*>(actor->unk08);

        if (field_is_list_head(head, actor))
        {
            break;
        }

        u32 flags = actor->unk78;

        if (!(flags & 0x800))
        {
            continue;
        }

        if (flags & 0x200)
        {
            continue;
        }

        if (!actor->func_00204420())
        {
            continue;
        }

        if (is_disappearing(actor))
        {
            continue;
        }

        if (!can_pick(actor))
        {
            continue;
        }

        if (!unk4d_6)
        {
            bool usable = false;

            if (func_00217600(state, 0x810) && item_499->inventory_count > 0 && takes_item_499(actor))
            {
                usable = true;
            }

            if (func_00217600(state, 0x80F) && item_498->inventory_count > 0 && takes_item_498(actor))
            {
                usable = true;
            }

            if (!usable)
            {
                continue;
            }
        }

        FieldVec4B low;
        FieldVec4B high;
        func_0023DB10(actor, reinterpret_cast<FieldVec4A*>(&low), reinterpret_cast<FieldVec4A*>(&high));

        if (position.y < low.y)
        {
            continue;
        }

        if (!(position.y - height <= high.y))
        {
            continue;
        }

        low -= FieldVec4B(150.0f, 150.0f, 150.0f, 150.0f);
        high += FieldVec4B(150.0f, 150.0f, 150.0f, 150.0f);

        if (position.x < low.x)
        {
            continue;
        }

        if (!(position.x < high.x))
        {
            continue;
        }

        if (position.z < low.z)
        {
            continue;
        }

        if (!(position.z < high.z))
        {
            continue;
        }

        FieldVec4B sphere = func_0024BFE0(actor);
        FieldVec4B offset = reinterpret_cast<const FieldVec4B&>(center) - sphere;
        float distance = field_length(offset) - sphere.w;

        if (!(distance <= 150.0f))
        {
            continue;
        }

        sphere.set(*actor->get_position());
        sphere.w = 1.0f;
        func_00433730(&matrix, &sphere, &sphere);
        float angle = func_00142148(sphere.x, sphere.z);

        if (!(angle <= 0.7853982f))
        {
            continue;
        }

        if (angle < -0.7853982f)
        {
            continue;
        }

        if (best_distance <= distance)
        {
            continue;
        }

        best_distance = distance;
        best = actor;
    }

    if (best_distance == 3.4028235e38f)
    {
        clear_target(this);

        if (unk40)
        {
            unk40->func_001DD7B0();
            unk40 = 0;
        }
    }
    else
    {
        FieldClass153400* target = unk14;

        if (target != best)
        {
            if (target)
            {
                unmark_actor(target);
            }

            best->unk590_2 = 0;

            u8 flags = best->unk590_0 | best->unk590_1;

            if (!flags)
            {
                best->unk590_3 = 1;
            }

            if (unk40)
            {
                unk40->func_001DD7B0();
                unk40 = 0;
            }

            unk40 = new (0) FieldClass1504C0;
            unk40->unkc4_5 = 1;
            unk40->unkc4_1 = 1;
            unk40->func_001EB2F0(actor_shapes(best), *reinterpret_cast<FieldShapeData10**>(
                                                         static_cast<FieldClass151510*>(g_field_context_ref->context->unk08->current_object)->unkA8));
            static_cast<LibUpdateList&>(*static_cast<FieldClass1534B0*>(g_field_context_ref->context->unk48)).append_node(unk40, -1);
        }

        unk14 = best;
    }

    bool usable = false;

    if (unk4d_6 || (!unk4d_6 && func_00217600(state, 0x80F) && item_498->inventory_count > 0) || (func_00217600(state, 0x810) && item_499->inventory_count > 0))
    {
        usable = true;
    }

    if ((pressed_buttons(g_field_context_ref->unk04->unk00)) && unk14 && usable)
    {
        unk4c = 1;
        unk44 = 20.0f;
        g_field_context_ref->context->unk38->unk4c8_0 = 1;
        FieldClass152350* user = static_cast<FieldClass152350*>(g_field_context_ref->context->unk18);
        FieldClass150D30* command = new FieldClass150D30(user->unk3ac | 0x2F0000, 1, 2.0f, 0.0f, -1.0f, 10.0f, 0);
        user->unk384->append_node(command, -1);
        command = new FieldClass150D30(user->unk3ac | 0x300000, 0x100, 1.5f, 0.0f, -1.0f, 0.0f, 0);
        user->unk384->append_node(command, -1);
        func_002004E0(static_cast<FieldClass150D50*>(user->unk384), 0);
        ResidentContextObject38* items = g_field_context_ref->context->unk38;

        if (!func_00217600(items, 0x4E9))
        {
            if (item_499->inventory_count > 0 && takes_item_499(unk14))
            {
                show_number(unk34[0], func_00217320(reinterpret_cast<FieldScriptObject151D40*>(items), 500, -1));
            }

            if (item_498->inventory_count > 0 && takes_item_498(unk14))
            {
                show_number(unk34[1], func_00217320(reinterpret_cast<FieldScriptObject151D40*>(items), 499, -1));
            }
        }
    }
}
#pragma pop

s32 func_001ECF10(const FieldGatedObject448* object)
{
    if (!object->unk80 || !object->unk448 || object->unk8c_5)
    {
        return 0;
    }

    return 1;
}

/**
 * @brief Detach and queue the object once, request detachment of its container, and clear the current instance.
 */
void FieldClass1504F0::func_001DD7B0()
{
    if (!unk4d_1)
    {
        lib_object_detach_owner(this);
        resident_enqueue_object(g_resident_release_queues, this);

        if (unk18)
        {
            static_cast<LibCallbackTransform&>(*unk18).destroy();
            unk18 = 0;
        }

        unk4d_1 = 1;
        D_001B6428 = 0;
    }
}

FieldClass1504F0::~FieldClass1504F0()
{
    if (unk3c != -1)
    {
        lib_release_resource_slot(g_field_runtime, unk3c);
    }

    if (unk40)
    {
        unk40->func_001DD7B0();
        unk40 = 0;
    }

    FieldClass153400* target = unk14;

    if (target)
    {
        u8 flags = target->unk590_0 | target->unk590_1;

        if (!flags)
        {
            FieldVec4A scale(1.0f, 1.0f, 1.0f, 1.0f);
            func_00249880(reinterpret_cast<FieldObject24B6B0*>(target), &scale);
            target->unk590_2 = 0;
        }

        target->unk590_3 = 0;
    }

    g_field_context_ref->context->unk64->unk48 = 0;
}

/**
 * @brief Configure the active HUD widgets from the resident flags and resources.
 */
void FieldClass1504F0::func_001ED160()
{
    unk4d_6 = 0;
    unk4d_4 = 0;
    unk4d_5 = 0;
    ResidentContextObject38* state = g_field_context_ref->context->unk38;
    ResidentHudSection1B4* section = (ResidentHudSection1B4*)resident_find_entry(resident_get_entry_table(resident_get_system()), 4);

    if (func_00217600(state, 0x4E9))
    {
        unk4d_6 = 1;
    }
    else
    {
        if (func_00217600(state, 0x810))
        {
            unk4d_4 = 1;
        }

        if (func_00217600(state, 0x80F))
        {
            unk4d_5 = 1;
        }
    }

    for (s32 index = 0; index < 2; index++)
    {
        if (unk24[index])
        {
            unk24[index]->unk3d = 0;
        }

        if (unk2c[index])
        {
            unk2c[index]->unk3d = 0;
        }

        if (unk34[index])
        {
            unk34[index]->unk3d = 0;
        }
    }

    LibWidget* first_panel = unk24[0];
    first_panel->unk18.unk00 = 0.0f;
    first_panel->needs_redraw = 1;
    unk24[0]->unk3d = 1;

    if (!unk2c[0])
    {
        unk2c[0] = new(0) LibTextWidget;
    }

    if (!unk34[0])
    {
        unk34[0] = new(0) LibObject174F20;
    }

    if (!func_00217600(state, 0x4E9))
    {
        ItemCreationCategoryRecord* resource = &((ResidentObject1B64F8*)D_001B64F8)->item_types[499];
        float offset = 0.0f;

        if (func_00217600(state, 0x810))
        {
            LibUiRect16* position = &unk24[0]->unk18;

            if (unk2c[0])
            {
                if (lib_text_init_resource_rectangle(unk2c[0], unk3c, 0x20, 0, 16.0f + position->unk00, 8.0f + position->unk04, 352.0f, 48.0f))
                {
                    LibDrawWidget* widget = unk2c[0];
                    widget->draw_scale = 0.8f;
                    widget->needs_redraw = 1;
                    unk2c[0]->unk3d = 1;
                }

                lib_container_attach_widget(unk18, unk2c[0]);
            }

            if (unk34[0])
            {
                lib_numeric_widget_init_rectangle(unk34[0], resource->inventory_count, 0, 0, 92.0f + position->unk00, 8.0f + position->unk04, 0.0f, 0.0f);
                LibDrawWidget* widget = unk34[0];
                widget->horizontal_align = 0;
                widget->needs_redraw = 1;
                unk34[0]->unk3d = 1;
                lib_container_attach_widget(unk18, unk34[0]);
            }

            offset += 124.0f;
        }
        else
        {
            unk24[0]->unk3d = 0;
        }

        ItemCreationCategoryRecord* second_resource = &((ResidentObject1B64F8*)D_001B64F8)->item_types[498];

        if (func_00217600(state, 0x80F))
        {
            LibWidget* second_panel = unk24[1];
            second_panel->unk18.unk00 = offset;
            second_panel->needs_redraw = 1;
            unk24[1]->unk3d = 1;
            LibUiRect16* position = &unk24[1]->unk18;

            if (!unk2c[1])
            {
                unk2c[1] = new(0) LibTextWidget;
            }

            if (unk2c[1])
            {
                if (lib_text_init_resource_rectangle(unk2c[1], unk3c, 0x21, 0, 16.0f + position->unk00, 8.0f + position->unk04, 352.0f, 48.0f))
                {
                    LibDrawWidget* widget = unk2c[1];
                    widget->draw_scale = 0.9f;
                    widget->needs_redraw = 1;
                    unk2c[1]->unk3d = 1;
                }

                lib_container_attach_widget(unk18, unk2c[1]);
            }

            if (!unk34[1])
            {
                unk34[1] = new(0) LibObject174F20;
            }

            if (unk34[1])
            {
                lib_numeric_widget_init_rectangle(unk34[1], second_resource->inventory_count, 0, 0, 80.0f + position->unk00, 8.0f + position->unk04, 0.0f, 0.0f);
                LibDrawWidget* widget = unk34[1];
                widget->horizontal_align = 0;
                widget->needs_redraw = 1;
                unk34[1]->unk3d = 1;
                lib_container_attach_widget(unk18, unk34[1]);
            }
        }
        else
        {
            unk24[1]->unk3d = 0;
        }
    }
    else
    {
        LibWidget* special_panel = unk24[0];
        special_panel->unk18.unk08 = 264.0f;
        special_panel->needs_redraw = 1;
        LibUiRect16* position = &unk24[0]->unk18;

        if (unk2c[0])
        {
            if (lib_text_init_resource_rectangle(unk2c[0], unk3c, 0x22, 0, 16.0f + position->unk00, 8.0f + position->unk04, 352.0f, 48.0f))
            {
                LibDrawWidget* widget = unk2c[0];
                widget->draw_scale = 0.8f;
                widget->needs_redraw = 1;
                unk2c[0]->unk3d = 1;
            }

            lib_container_attach_widget(unk18, unk2c[0]);
        }

        if (unk34[0])
        {
            lib_numeric_widget_init_rectangle(unk34[0], section->unk1b0, 0, 0, 208.0f + position->unk00, 8.0f + position->unk04, 0.0f, 0.0f);
            LibDrawWidget* widget = unk34[0];
            widget->horizontal_align = 0;
            widget->needs_redraw = 1;
            unk34[0]->unk3d = 1;
            lib_container_attach_widget(unk18, unk34[0]);
        }
    }
}
