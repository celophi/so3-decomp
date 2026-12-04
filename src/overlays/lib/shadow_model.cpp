#include "angle.h"
#include "ee.h"
#include "gs.h"
#include "include_asm.h"
#include "overlays/lib/scratchpad_texture_cache.h"
#include "overlays/lib/segment_vu0.h"
#include "overlays/lib/box_cull_vu0.h"
#include "overlays/lib/animation.h"
#include "overlays/lib/image_model.h"
#include "overlays/lib/panel.h"
#include "overlays/lib/light_glare.h"
#include "overlays/lib/text_widget.h"
#include "overlays/lib/quaternion_vu0.h"
#include "overlays/lib/quaternion_inlines.h"
#include "overlays/lib/vector.h"
#include "overlays/lib/trig_vu0.h"
#include "overlays/lib/vector_vu0.h"
#include "overlays/lib/matrix_vu0.h"
#include "overlays/lib/model.h"
#include "overlays/lib/scene_objects.h"
#include "overlays/lib/light_vu0.h"
#include "overlays/lib/render_channel.h"
#include "overlays/lib/scene.h"
#include "main/resident_data.h"
#include "sdk/main/libgraph_0012EAC8.h"
#include "sdk/main/libc_guess_00137290.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "sdk/main/libkernl_00121940.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "clamp.h"
#include "overlays/lib/vector_inlines.h"
#include "main/system.h"
#include "main/utility.h"
#include "overlays/lib/item_allocation.h"

struct LibVectorField850View
{
    u8 pad00[0x850];
    LibVector4 value850;
};

/** @brief Destroy the list receiver and its sentinel. */
inline LibListReceiver::~LibListReceiver()
{
}

// TODO: The container's destructor inlines LibCallbackTransform's, which text_0044ABE0 keeps out of line, so the base
// destructor is only inline in this unit.
inline LibCallbackTransform::~LibCallbackTransform()
{
}

/** @brief Delete the attached list object, then destroy the drawing widget. */
inline LibTextWidget::~LibTextWidget()
{
    if (unkfc != 0)
    {
        delete unkfc;
        unkfc = 0;
    }
}

/** Extra shadow model a LibClass1788B0 keeps for each light past its first (vtables D_1787A0 and D_178854). */
class LibClass1787A0 : public LibClass1788B0
{
public:
    /** @brief Create the shadow model with no light and no lifetime. */
    LibClass1787A0()
    {
        lifetime = 0;
        light_index = -1;
        type_id = 0x111;
    }

    /** @brief Destroy the model. */
    virtual ~LibClass1787A0();

    /** @brief Draw the model the way a plain LibModel does. */
    virtual void render();

    /**
     * @brief Clear the packet-in-flight flag and mark the packet sent.
     * @param channel DMA channel; unused.
     */
    virtual void complete_dma(u32 channel);

    /**
     * @brief Set the light this shadow is drawn for.
     * @param index Light number in the caster's shadow light list.
     */
    void set_light_index(s8 index)
    {
        light_index = index;
    }

    /**
     * @brief Count one frame off the shadow's lifetime.
     * @return True when the lifetime ran out.
     */
    bool expire()
    {
        if (--lifetime == 0)
        {
            return true;
        }

        return false;
    }

    s8 light_index;
    s32 lifetime;
    u8 unk878[8];
};

/** @brief Destroy the model. */
LibClass1787A0::~LibClass1787A0()
{
}

/**
 * @brief Report no box-culling centre.
 * @param output Unused.
 * @return Zero.
 */
s32 LibClass1788B0::get_box_cull_center(void* output)
{
    return 0;
}

/**
 * @brief Return the before packet's size.
 * @return Eleven.
 */
s32 LibClass1788B0::get_before_packet_size()
{
    return 11;
}

/**
 * @brief Return the after packet's size.
 * @return One.
 */
s32 LibClass1788B0::get_after_packet_size()
{
    return 1;
}

extern "C" u8 D_001B65B0;
extern "C" s32 D_001B65B4;
extern "C" LibMatrix44Value D_0050CBC0;
extern "C" LibMatrix44Value D_0050CC00;

/**
 * @brief Step the manager's current camera with Lib's two camera work buffers when the step is enabled.
 * @param manager Display manager whose camera to step.
 */
void func_004C8390(LibDisplayManager* manager)
{
    if (D_001B65B0 && manager->current_display != 0)
    {
        func_004E22B0(static_cast<LibCamera*>(manager->current_display), D_001B65B4, &D_0050CBC0, &D_0050CC00);
    }
}

/**
 * @brief Chain the model's after block in with a DMA reference, unless the model has a display manager or D_001B65B0
 *        is clear.
 * @param block Block address (uncached).
 * @param address Address of the model's draw packet.
 * @return End of what was written.
 */
s32 LibClass1788B0::build_after_packet(s32 block, s32 address)
{
    if (!D_001B65B0)
    {
        return block;
    }

    if (display_manager)
    {
        return block;
    }

    *(u64*)block = DMA_TAG(10, DMA_TAG_ID_REF, address + 0x780);
    return block + 0x10;
}

/**
 * @brief Copy a matrix's four rows, each as one 128-bit value.
 * @param rows Destination rows.
 * @param matrix Matrix to copy.
 */
static inline void copy_matrix_rows(LibVector4* rows, const LibMatrix44Value* matrix)
{
    ((unsigned __int128*)rows)[0] = ((const unsigned __int128*)matrix)[0];
    ((unsigned __int128*)rows)[1] = ((const unsigned __int128*)matrix)[1];
    ((unsigned __int128*)rows)[2] = ((const unsigned __int128*)matrix)[2];
    ((unsigned __int128*)rows)[3] = ((const unsigned __int128*)matrix)[3];
}

/** One matrix and the VIF codes that unpack it into VU1 data memory. */
struct LibMatrixUpload
{
    union
    {
        u32 vif_codes[4];
        unsigned __int128 vif_qword;
    };

    LibVector4 rows[4];
};

/** Packet that uploads the two camera matrices ahead of a model's own packet. */
struct LibCameraMatrixPacket
{
    u64 dma_tag;
    u64 unk08;
    LibMatrixUpload first;
    LibMatrixUpload second;
};

/**
 * @brief Upload the two camera work matrices before the model's packet when it has no display manager of its own.
 * @param block Packet to write.
 * @param address Unused.
 * @return The end of the written packet.
 */
s32 LibClass1788B0::build_before_packet(s32 block, s32 address)
{
    if (!D_001B65B0)
    {
        return block;
    }

    if (display_manager)
    {
        return block;
    }

    LibCameraMatrixPacket* packet = reinterpret_cast<LibCameraMatrixPacket*>(block);
    packet->dma_tag = DMA_TAG(10, DMA_TAG_ID_CNT, 0);
    packet->first.vif_qword = 0;
    packet->first.vif_codes[3] = VIF_UNPACK(VIF_UNPACK_V4_32, 4, 0x34);
    copy_matrix_rows(packet->first.rows, &D_0050CBC0);
    packet->second.vif_qword = 0;
    packet->second.vif_codes[3] = VIF_UNPACK(VIF_UNPACK_V4_32, 4, 0x3D);
    copy_matrix_rows(packet->second.rows, &D_0050CC00);
    return block + sizeof(LibCameraMatrixPacket);
}

/** @brief Draw the model the way a plain LibModel does. */
void LibClass1787A0::render()
{
    LibModel::render();
}

/**
 * @brief Clear the packet-in-flight flag and mark the packet sent.
 * @param channel DMA channel; unused.
 */
void LibClass1787A0::complete_dma(u32 channel)
{
    dma_pending = 0;
    unk62 = 1;
}

/** @brief Draw the attached objects whose packets are built, then the model, or finish at once when it's hidden. */
void LibClass1788B0::render()
{
    for (s32 i = 2; i >= 0; i--)
    {
        LibTransformOwner* child = unk83c[i];

        if (child && child->unk63)
        {
            child->render();
        }
    }

    if (unk826)
    {
        LibModel::complete_dma(0);
    }
    else
    {
        LibModel::render();
    }
}

/**
 * @brief Make a copy of the model built from this one and linked to it.
 * @return The copy, or null when it couldn't be built.
 */
LibTransformOwner* LibClass1788B0::clone()
{
    LibClass1788B0* copy = new (0) LibClass1788B0;

    if (copy == 0)
    {
        return 0;
    }

    if (!copy->func_004C8720(0, this))
    {
        return 0;
    }

    add_clone(copy);
    lib_object_set_list_kind(this, LIB_LIST_KIND_LATE_MODEL);
    return copy;
}

/**
 * @brief Build from a model of the source class, sharing its owner.
 * @param links Update list for the new model.
 * @param source Model to copy.
 * @return Nonzero on success.
 */
s32 LibClass1788B0::func_004C8680(LibUpdateList* links, LibClass173380* source)
{
    if (!LibModel::build_from(links, source))
    {
        return 0;
    }

    LibModel* owner = source->unk830;
    unk838 = owner;
    owner->unk790++;
    unk821 = source->unk836;
    unk822 = source->unk837;
    unk825 = source->unk835;
    unk823 = source->unk834;
    sphere_radius_scale = source->unk848;
    copy_vector(&unk850, &source->unk820);
    unk82c = source->unk854;
    unk830 = source->unk858;
    return 1;
}

/**
 * @brief Build from another model of this class, sharing its owner.
 * @param links Update list for the new model.
 * @param source Model to copy.
 * @return Nonzero on success.
 */
s32 LibClass1788B0::func_004C8720(LibUpdateList* links, LibClass1788B0* source)
{
    if (!LibModel::build_from(links, source))
    {
        return 0;
    }

    LibModel* owner = source->unk838;
    unk838 = owner;
    owner->unk790++;
    unk820 = source->unk820;
    unk59c = unk820 ? 2 : 0;
    unk59d_0 = 1;
    unk821 = source->unk821;
    unk822 = source->unk822;
    unk825 = source->unk825;
    unk823 = source->unk823;
    sphere_radius_scale = source->sphere_radius_scale;
    unk850.set(source->unk850);
    unk82c = source->unk82c;
    unk830 = source->unk830;
    unk860 = source->unk860;
    set_unk864(source->unk864, source->unk868);
    return 1;
}

/**
 * @brief Return the model's bounding sphere with its radius scaled.
 * @return Bounding sphere.
 */
const LibVector4* LibClass1788B0::get_bounding_sphere()
{
    LibVector4 sphere;
    copy_vector(&sphere, LibModel::get_bounding_sphere());
    sphere.w *= sphere_radius_scale;
    copy_vector(&bounding_sphere, &sphere);
    return &bounding_sphere;
}

/** Ground the second kind of shadow model is cast on, or null for none. */
extern "C" LibShadowGround* D_001B65AC;

/**
 * @brief Set this shadow model up for one of the caster's lights: the shadow plane (case 1: a flat plane through the
 *        caster; case 2: the ground under three projected points), the light's shadow matrix, the shadow's fade, then
 *        the packet.
 * @param index Light number in the caster's shadow light list.
 * @param matrix Camera.
 * @param context Packet building context.
 * @param scale Light weight scale.
 */
void LibClass1788B0::func_004C8860(s32 index, void* matrix, void* context, float scale)
{
    LibModel* caster = unk838;
    LibShadowLightList* lights = &caster->shadow_lights;

    switch (unk823)
    {
    case 1:
    {
        FieldVec4B origin;
        origin.x = caster->transform.m[0][3];
        origin.y = caster->transform.m[1][3];
        origin.z = caster->transform.m[2][3];
        origin.w = 1.0f;
        unk850.x = 0.0f;
        unk850.y = 1.0f;
        unk850.z = 0.0f;
        unk850.w = -origin.y + unk860;
        break;
    }
    case 2:
    {
        if (D_001B65AC == 0)
        {
            break;
        }

        FieldVec4B origin;
        FieldVec4B lowered;
        FieldVec4B first;
        FieldVec4B second;
        FieldVec4B third;
        LibMatrix44Value shadow;
        FieldVec4B direction;
        origin.x = caster->transform.m[0][3];
        origin.y = caster->transform.m[1][3];
        origin.z = caster->transform.m[2][3];
        origin.w = 1.0f;
        lowered.x = origin.x;
        lowered.y = origin.y - unk868;
        lowered.z = origin.z;
        lowered.w = origin.w;
        unk850.x = 0.0f;
        unk850.y = -1.0f;
        unk850.z = 0.0f;
        unk850.w = D_001B65AC->get_height(&origin, this);
        LibLight* light = lights->lights[index];

        if (light->kind & 3)
        {
            const FieldVec4B* position = reinterpret_cast<const FieldVec4B*>(&light->position);
            lib_build_projective_shadow_matrix(&shadow, (const FieldVec4A*)position, (const FieldVec4A*)&unk850);
            direction = origin - *position;
            lib_normalize_vector3(&direction.x);
        }
        else
        {
            const FieldVec4B* position = reinterpret_cast<const FieldVec4B*>(&light->direction);
            lib_build_directional_shadow_matrix(&shadow, (const FieldVec4A*)position, (const FieldVec4A*)&unk850);
            direction.set(*position);
        }

        vu0_dot_matrix_rows(&shadow, &origin, &first);
        // TODO: The game divides by w here and never uses the result.
        float inverse = 1.0f / first.w;
        vu0_divide_by_w(&first, &first);
        vu0_dot_matrix_rows(&shadow, &lowered, &second);
        inverse = 1.0f / second.w;
        vu0_divide_by_w(&second, &second);
        float abs_x = ee_abs(direction.x);
        third.w = 1.0f;
        float abs_z = ee_abs(direction.z);

        if (abs_x < 0.000001f && abs_z < 0.000001f)
        {
            third.x = first.x + unk864;
            third.y = 0.0f;
            third.z = first.z;
        }
        else
        {
            third.x = first.x + direction.z * unk864;
            third.y = 0.0f;
            third.z = first.z - direction.x * unk864;
        }

        first.y = D_001B65AC->get_height(&first, this) - unk860;
        second.y = D_001B65AC->get_height(&second, this) - unk860;
        third.y = D_001B65AC->get_height(&third, this) - unk860;
        func_004CC7A0(&unk850.x, &first.x, &second.x, &third.x);

        if (unk850.y < 0.0f)
        {
            unk850 *= -1.0f;
        }

        break;
    }
    }

    LibMatrix44Value projection;
    LibLight* light = lights->lights[index];

    if (light->kind & 3)
    {
        lib_build_projective_shadow_matrix(&projection, (const FieldVec4A*)&light->position, (const FieldVec4A*)&unk850);
    }
    else
    {
        lib_build_directional_shadow_matrix(&projection, (const FieldVec4A*)&light->direction, (const FieldVec4A*)&unk850);
    }

    if (unk821 || unk822)
    {
        LibVector4 color;
        *reinterpret_cast<unsigned __int128*>(&color) = *reinterpret_cast<const unsigned __int128*>(&base_color_factor);
        float alpha = 1.0f;

        if (unk821)
        {
            alpha = 0.01f * (unk82c * (lights->weights[index] * scale));

            if (alpha <= 0.0f)
            {
                return;
            }
        }

        if (unk822)
        {
            FieldVec4B position;
            position.x = transform.m[0][3];
            position.y = transform.m[1][3];
            position.z = transform.m[2][3];
            position.w = 1.0f;
            float distance = unk850.w + (unk850.x * position.x + unk850.y * position.y + unk850.z * position.z);
            float length_squared = unk850.x * unk850.x + unk850.y * unk850.y + unk850.z * unk850.z;

            if (!(distance <= 0.0f) && unk823 != 1)
            {
                alpha = 0.0f;
            }
            else
            {
                float fade = 0.001f * (unk830 * (-distance * ee_rsqrt_in_place(length_squared, 1.0f)));

                if (!(fade <= 1.0f))
                {
                    alpha /= fade;
                }
            }
        }

        if (alpha <= 0.001f)
        {
            return;
        }

        alpha = ee_min(alpha, 1.0f);
        color.w = alpha;
        *reinterpret_cast<unsigned __int128*>(&base_color_factor) = *reinterpret_cast<const unsigned __int128*>(&color);
        update_combined_color_factor();
    }

    vu0_multiply_matrix_output_first(&transform, &projection, &transform);
    transform_dirty = 1;
    unk66 = 1;
    LibModel::build_packet(matrix, context);
}

/** @brief Destroy the three held objects, then destroy the model. */
void LibClass1788B0::destroy()
{
    for (s32 i = 0; i < 3; i++)
    {
        if (unk83c[i] != 0)
        {
            unk83c[i]->destroy();
            unk83c[i] = 0;
        }
    }

    LibModel::destroy();
}

/** Most lights a LibClass1788B0 shadow draws shadows for. */
extern "C" u8 D_001B6294;

/** Frames a LibClass1788B0 shadow's extra child lives without being chosen again. */
extern "C" s32 D_001B6298;

/**
 * @brief Pick the caster's strongest lights (up to unk825), keep one child shadow model per extra light, and build the
 *        shadows of the children and this model.
 * @param matrix Camera.
 * @param context Packet building context.
 */
void LibClass1788B0::build_packet(const void* matrix, void* context)
{
    if (unk838 == 0)
    {
        return;
    }

    if (unk838->type_id == 2)
    {
        return;
    }

    if (!unk838->unk63)
    {
        func_004A59D0(unk838, context);
    }

    LibModel* caster = unk838;
    s32 count = caster->shadow_lights.count;
    LibShadowLightList* lights = &caster->shadow_lights;

    if (count == 0)
    {
        return;
    }

    s32 limit = unk825;

    if (D_001B6294 < limit)
    {
        limit = D_001B6294;
    }

    s32 visible = 0;
    float total = unk834;
    s8 order[4];

    for (s32 i = 0; i < count; i++)
    {
        if (!lights->unk04[i])
        {
            continue;
        }

        if (lights->lights[i]->unk291)
        {
            FieldVec4B position;
            position.x = transform.m[0][3];
            position.y = transform.m[1][3];
            position.z = transform.m[2][3];
            position.w = 1.0f;

            if (!(lights->lights[i]->position.y <= position.y))
            {
                continue;
            }
        }

        float weight = lights->weights[i];

        if (!(weight <= 0.0f))
        {
            order[visible++] = i;
        }

        if (weight < 0.0f)
        {
            total += weight;
            total = ee_max(0.0f, total);
        }
    }

    if (visible == 0)
    {
        return;
    }

    if (total == 0.0f)
    {
        return;
    }

    for (s32 i = 0; i < 3; i++)
    {
        if (unk83c[i])
        {
            static_cast<LibClass1787A0*>(unk83c[i])->light_index = -1;

            if (static_cast<LibClass1787A0*>(unk83c[i])->expire())
            {
                LibClass1788B0* child = static_cast<LibClass1788B0*>(unk83c[i]);

                if (child->unk838)
                {
                    if (child->unk838->unk790)
                    {
                        child->unk838->unk790--;
                    }

                    child->unk838 = 0;
                }

                unk83c[i]->destroy();
                unk83c[i] = 0;
            }
        }
    }

    if (1 < visible)
    {
        for (s32 i = 0; i < visible; i++)
        {
            for (s32 j = i + 1; j < visible; j++)
            {
                if (lights->weights[order[i]] < lights->weights[order[j]])
                {
                    s8 swap = order[i];
                    order[i] = order[j];
                    order[j] = swap;
                }
            }
        }

        if (limit < visible)
        {
            visible = limit;
        }

        for (s32 i = 1; i < visible; i++)
        {
            if (unk83c[i - 1] == 0)
            {
                LibClass1787A0* child = new (0) LibClass1787A0;

                if (child)
                {
                    if (child->func_004C8720(0, this))
                    {
                        unk83c[i - 1] = child;
                    }
                    else
                    {
                        child->destroy();
                    }
                }
            }

            if (unk83c[i - 1])
            {
                static_cast<LibClass1787A0*>(unk83c[i - 1])->lifetime = D_001B6298;
                static_cast<LibClass1787A0*>(unk83c[i - 1])->set_light_index(order[i]);
            }
        }
    }

    bool drawn = false;

    for (s32 i = 2; i >= 0; i--)
    {
        if (unk83c[i] == 0)
        {
            continue;
        }

        s32 index = static_cast<LibClass1787A0*>(unk83c[i])->light_index;
        unk83c[i]->unk63 = 0;

        if (index >= 0)
        {
            unk83c[i]->unk62 = 0;
            unk83c[i]->update_transform_matrix();
            static_cast<LibClass1788B0*>(unk83c[i])->func_004C8860(index, const_cast<void*>(matrix), context, total);

            if (unk83c[i]->unk63)
            {
                drawn = true;
            }
        }
    }

    unk826 = 0;
    func_004C8860(order[0], const_cast<void*>(matrix), context, total);

    if (drawn && !unk63)
    {
        unk63 = 1;
        unk826 = 1;
    }
}

extern "C" void func_004C94D0(void* object, const unsigned __int128* value)
{
    LibVectorField850View* state = (LibVectorField850View*)object;
    copy_vector(&state->value850, (const LibVector4*)value);
}

/** @brief Construct the model with its defaults. */
LibClass1788B0::LibClass1788B0()
{
    type_id = 0x110;
    unk826 = 0;
    unk820 = 0;
    unk823 = 0;
    unk824 = 0;
    unk838 = 0;
    unk850 = FieldVec4A(0.0f, 1.0f, 0.0f, 1.0f);
    unk821 = 0;
    unk822 = 0;
    unk82c = 100.0f;
    unk830 = 50.0f;
    unk834 = 1.0f;
    unk825 = 4;
    unk67 = 0;

    for (s32 i = 0; i < 3; i++)
    {
        unk83c[i] = 0;
    }
}

// TODO: The light's destructor inlines its base's, which text_0046AE20 keeps out of line, so the base destructor is
// only inline in this unit.
/** @brief Destroy the look-at transform. */
inline LibLookAtTransform::~LibLookAtTransform()
{
}
extern "C" void func_004CC7A0(float* plane, const float* origin, const float* first, const float* second);
extern "C" void lib_build_directional_shadow_matrix(LibMatrix44Value* output, const FieldVec4A* direction, const FieldVec4A* plane);
extern "C" void lib_build_projective_shadow_matrix(LibMatrix44Value* output, const FieldVec4A* light, const FieldVec4A* plane);
