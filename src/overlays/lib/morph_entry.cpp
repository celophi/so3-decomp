#include "angle.h"
#include "ee.h"
#include "gs.h"
#include "include_asm.h"
#include "overlays/lib/scratchpad_texture_cache.h"
#include "overlays/lib/segment_vu0.h"
#include "overlays/lib/box_cull_vu0.h"
#include "overlays/lib/animation_channels.h"
#include "overlays/lib/panel.h"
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

/** @brief Destroy the entry. */
LibClass1789C0::~LibClass1789C0()
{
}

/**
 * @brief Return the entry's type code.
 * @return 67.
 */
s32 LibClass1789C0::func_slot14()
{
    return 67;
}

/** Model that owns morph targets; only the flag a morph target sets is known. */
struct LibMorphOwner
{
    u8 unk00[0x8D];
    u8 unk8d_0 : 1;
    u8 morph_dirty : 1;
    u8 unk8d_2 : 6;
};

/**
 * @brief Return the absolute value of a float (one abs.s).
 * @param value Value to convert.
 * @return Absolute value.
 */
static inline float morph_abs(float value)
{
    return __s_abs(value);
}

/**
 * @brief Set a morph target's weight, clamped to its shape's range, and mark its owner when it becomes active.
 * @param target Morph target.
 * @param weight New weight.
 */
void lib_morph_target_set_weight(LibMorphTarget* target, float weight)
{
    float previous = target->weight;
    target->weight = weight;
    float clamped = ee_min(weight, target->shape->max_weight);
    clamped = ee_max(clamped, target->shape->min_weight);
    target->clamped_weight = clamped;

    float previous_size = morph_abs(previous);

    if (morph_abs(clamped) < 1e-5f)
    {
        if (target->idle_frames == 0 && !(previous_size < 1e-5f))
        {
            target->idle_frames = 3;
        }
    }
    else
    {
        if (target->active != 1)
        {
            LibMorphOwner* owner = (LibMorphOwner*)target->owner;

            if (owner)
            {
                owner->morph_dirty = 1;
            }
        }

        target->active = 1;
        target->idle_frames = 0;
    }
}

/**
 * @brief Note whether every bit is set, count the idle frames down and rewind the records.
 * @param root Model transform; unused.
 * @return Zero on the step the countdown ends, otherwise one.
 */
s32 LibClass1789C0::func_slot1C(LibTransform* root)
{
    if (shape->bit_count == shape->unk08)
    {
        unk19 = 1;
    }
    else
    {
        unk19 = 0;
    }

    if (idle_frames != 0 && --idle_frames == 0)
    {
        if (unk18 && list)
        {
            list->unk8d_1 = 1;
        }

        unk18 = 0;
        return 0;
    }

    cursor = records;
    return 1;
}

/**
 * @brief Use a morph shape resource without owning it, and apply its weight.
 * @param value Resource data.
 */
void LibClass1789C0::set_borrowed_data(void* value)
{
    data = value;
    data_is_borrowed = 1;
    shape = reinterpret_cast<LibMorphShape*>(static_cast<u8*>(value) + 0x10);
    u32* words = shape->words;
    u32 count = shape->bit_count;
    bits.borrow_words(count, words);
    records = reinterpret_cast<u8*>(shape) + shape->records_offset;
    lib_morph_target_set_weight(reinterpret_cast<LibMorphTarget*>(this), shape->weight);
}

/** @brief Start as an unattached entry of kind 2 with unk54 set to three. */
LibClass1789C0::LibClass1789C0()
{
    unk19 = 0;
    unk0f = 2;
    weight = 0.0f;
    idle_frames = 3;
}

/** @brief Start unattached, with unk0e set. */
LibClass174C90::LibClass174C90()
{
    unk0e = 1;
}

// TODO: The light's destructor inlines its base's, which text_0046AE20 keeps out of line, so the base destructor is
// only inline in this unit.
/** @brief Destroy the look-at transform. */
inline LibLookAtTransform::~LibLookAtTransform()
{
}
