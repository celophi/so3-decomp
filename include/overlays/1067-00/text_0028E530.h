#ifndef SO3_OVERLAYS_1067_00_TEXT_0028E530_H
#define SO3_OVERLAYS_1067_00_TEXT_0028E530_H

#include "types.h"
#include "main/resident_data.h"
#include "overlays/lib/vector.h"


#ifdef __cplusplus
class FieldClass150EB0;
#else
typedef struct FieldClass150EB0 FieldClass150EB0;
#endif

#ifdef __cplusplus
class FieldClass150F90;
class LibModel;
#else
typedef struct FieldClass150F90 FieldClass150F90;
typedef struct LibModel LibModel;
#endif
struct LibBlendSubTarget;
struct LibMorphTarget;

/** Partial object that shows one cell of a sheet: the cell index at 0x48 and a pointer to the cell count at 0x54. */
typedef struct FieldCellTarget
{
    u8 unk00[0x48];
    u32 cell;
    u8 unk4c[8];
    const u16* limit;
} FieldCellTarget;

/** Partial target whose vector at offset 0x40 func_0028F710 sets. */
typedef struct FieldBlendTarget28F710
{
    u8 unk00[0x10];
    FieldClass150F90* unk10;
    u8 unk14[4];
    u8 unk18;
    u8 unk19[0x27];
    FieldVec4B unk40;
    s32 unk50;
} FieldBlendTarget28F710;

/**
 * 0x80-byte blend state an actor keeps at offset 0x584, whose mode and rates func_0028F8F0 sets. unk40[i] holds the
 * current coordinates (x, y) and the frames left (w); unk60[i] holds the per-frame rates (x, y) and the goals (z, w).
 */
typedef struct FieldState28F8F0
{
    FieldClass150EB0* actor;
    struct LibMorphTarget* morph;
    FieldCellTarget* cells;
    LibModel* model;
    FieldBlendTarget28F710* unk10;
    struct LibBlendSubTarget* unk14;
    struct LibBlendSubTarget* unk18;
    FieldCellTarget* child;
    u32 value;
    float unk24;
    float unk28;
    float unk2c;
    float unk30;
    u8 mode;
    u8 unk35[2];
    u8 unk37;
    u8 unk38[8];
    FieldVec4A unk40[2];
    FieldVec4A unk60[2];
} FieldState28F8F0;

/** Partial 0x70-byte look-at helper an actor keeps at offset 0x588. */
typedef struct FieldLookAt588
{
    u8 unk00[0x10];
    FieldVec4B unk10;
    FieldVec4B unk20;
    FieldVec4B unk30;
    FieldClass150F90* unk40;
    FieldClass150EB0* actor;
    class FieldClass15B270* head;
    class FieldClass15B270* spine;
    float unk50;
    s32 index;
    float unk58;
    float unk5c;
    float unk60;
    float unk64;
    float unk68;
    u8 mode;
    u8 flags;
    u8 unk6e_0 : 1;
    u8 unk6e_1 : 1;
    u8 unk6e_2 : 1;
    u8 unk6e_3_7 : 5;
    u8 unk6f;
} FieldLookAt588;

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Bind the look-at helper to an actor and find the actor's head and spine entries.
 * @param look Look-at helper.
 * @param actor Actor whose entries to find; falls back to the neck when there is no spine entry.
 */
void func_0028F690(FieldLookAt588* look, FieldClass150EB0* actor);

/**
 * @brief Construct the blend state for an actor.
 * @param blend Storage for the 0x80-byte state.
 * @param actor Owning actor.
 * @return The constructed state.
 */
FieldState28F8F0* func_0028FFD0(FieldState28F8F0* blend, FieldClass150EB0* actor);

/**
 * @brief Set the state's mode and rates.
 * @param blend State to update.
 * @param rate Rate, or zero for one.
 * @param target Target value.
 * @param mode New mode byte.
 */
void func_0028F8F0(FieldState28F8F0* blend, float rate, float target, s32 mode);

/**
 * @brief Apply a packed mode, flags, and three floats to the look-at helper.
 * @param look Look-at helper to update.
 * @param index Selected index, or -1.
 * @param mode Mode byte.
 * @param flags Flag byte.
 * @param x First float.
 * @param y Second float.
 * @param z Third float.
 */
void func_0028F5B0(FieldLookAt588* look, s32 index, u8 mode, u8 flags, float x, float y, float z);

/**
 * @brief Turn the actor's head (and spine) toward the look-at target, adding any nod or shake gesture.
 * @param look Look-at helper to update.
 */
void func_0028E890(FieldLookAt588* look);

/**
 * @brief Advance the blend state by a frame: move both coordinate pairs and apply them, pass the stored value to the
 * child, run the blink weight and pick the eye cell.
 * @param blend Blend state to update.
 */
void func_0028F970(FieldState28F8F0* blend);

/**
 * @brief Move both coordinate pairs toward new goals over a number of frames, or apply them at once.
 * @param blend Blend state to update.
 * @param second_x Second pair's x goal.
 * @param second_y Second pair's y goal.
 * @param first_x First pair's x goal.
 * @param first_y First pair's y goal.
 * @param frames Frames to take, or zero to apply the goals at once.
 */
void func_0028F710(FieldState28F8F0* blend, float second_x, float second_y, float first_x, float first_y, float frames);

/**
 * @brief Store the cell the face state's mode, row, expression and blink stage select into its target.
 * @param face Face state to update; does nothing without a target.
 */
void func_002900A0(struct FieldState5A0* face);

/**
 * @brief Return whether either of two nested state words is nonzero.
 * @param object Holder of the field context.
 * @return One if either word is nonzero, or zero if the nested state is absent or both words are zero.
 */
s32 func_00291080(const ResidentContextRef* object);

/**
 * @brief Compute a scaled value from the resident word, with a minimum of 0x400.
 * @param object Holder of the field context; unused.
 * @return Scaled value, or 0x400 when the calculation is smaller.
 */
s32 func_002910D0(const ResidentContextRef* object);

/**
 * @brief Return whether the current field context's nested word at offset 0x5D4 is nonzero.
 * @param object Receiver or first argument; unused.
 * @return One if the nested word is nonzero, otherwise zero.
 */
s32 func_00291110(void* object);

#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
#include "overlays/lib/widget_aggregate.h"
#include "overlays/1067-00/text_001DD3C0.h"
#include "overlays/1067-00/text_0022DC70.h"
#include "overlays/lib/animation_channels.h"

class FieldClass157180;
class FieldClass152F00;
class LibModel;
class LibTransform;
class LibClass173180;

/** Partial 0xB0-byte foot placement helper: an actor's foot, toe and step-marker transforms. */
class FieldFootPlacement
{
public:
    /**
     * @brief Find the actor's foot, toe and step-marker transforms and measure the foot's distance to the marker.
     * @param owner Actor whose transforms to find.
     * @param foot_name Foot transform's name.
     * @param toe_name Toe transform's name.
     * @param step_name Step marker's name.
     */
    FieldFootPlacement(FieldClass152F00* owner, const char* foot_name, const char* toe_name, const char* step_name);

    /**
     * @brief Track the foot against the ground and, while planted, hold the foot and toe where the step marker's
     * channel says.
     * @param planted Nonzero to probe the ground under the foot; zero to follow the step marker.
     * @return One when the foot was pulled up onto a slope, otherwise zero.
     */
    s32 update(s32 planted);

    /** @brief Move both targets back to the origin and clear the first flag. */
    void reset_targets()
    {
        unk00 = FieldVec4B(0.0f, 0.0f, 0.0f, 1.0f);
        unk10 = FieldVec4B(0.0f, 0.0f, 0.0f, 1.0f);
        unk30_0 = 0;
    }

    FieldVec4B unk00;
    FieldVec4B unk10;
    FieldVec4B unk20;
    u8 unk30_0 : 1;
    u8 unk30_1_7 : 7;
    u8 unk31[0xF];
    FieldClass152F00* actor;
    LibTransform* foot;
    LibTransform* toe;
    LibTransform* step;
    LibClass173180* channel;
    s32 channel_key;
    u8 unk58[8];
    FieldVec4B foot_position;
    FieldVec4B foot_target;
    FieldVec4B toe_target;
    float unk90;
    float ground_height;
    float step_distance;
    float unk9c;
    float unka0;
    float unka4;
    u32 unka8;
    u8 unkac_0 : 1;
    u8 unkac_1 : 1;
    u8 unkac_2 : 1;
    u8 unkac_3 : 1;
    u8 unkac_4 : 1;
    u8 unkac_5_7 : 3;
    u8 unkad[3];
};
struct LibBlendSubTarget;

/** Fade of a morph target's weight toward a goal over a number of frames, with vtable D_1570C0; the vtable follows the data. */
class FieldMorphFade
{
public:
    /** @brief Start with no target and a zero weight, not fading. */
    FieldMorphFade()
    {
        target = 0;
        weight = 0.0f;
        remaining = 0.0f;
    }

    LibMorphTarget* target;
    float weight;
    float goal;
    float rate;
    float remaining;

    /**
     * @brief Start fading toward a weight; does nothing while the game is paused.
     * @param goal_weight Weight to reach.
     * @param frames Frames to take, or zero to set the weight at once.
     */
    void begin_fade(float goal_weight, float frames)
    {
        if (g_frame_ticks != 0.0f)
        {
            goal = goal_weight;

            if (frames == 0.0f)
            {
                lib_morph_target_set_weight(target, goal_weight);
                weight = goal_weight;
                remaining = 0.0f;
            }
            else
            {
                remaining = frames;
                rate = (goal - weight) / remaining;
            }
        }
    }

    /** @brief Step the fade by a frame and apply the weight while it is positive. */
    void step_fade()
    {
        if (remaining > 0.0f)
        {
            remaining -= g_frame_ticks;

            if (remaining <= 0.0f)
            {
                weight = goal;
                lib_morph_target_set_weight(target, weight);
                remaining = 0.0f;
            }
            else
            {
                weight += rate * g_frame_ticks;
            }
        }

        if (weight > 0.0f)
        {
            lib_morph_target_set_weight(target, weight);
        }
    }

    /**
     * @brief Start fading toward a weight; does nothing while the game is paused.
     * @param goal_weight Weight to reach.
     * @param frames Frames to take, or zero to set the weight at once.
     */
    virtual void start(float goal_weight, float frames);

    /** @brief Step the fade by a frame and apply the weight while it is positive. */
    virtual void update();
};

/** Morph fade that latches once started and only restarts after the target's weight has dropped to zero, with vtable D_1570B0. */
class FieldLatchedMorphFade : public FieldMorphFade
{
public:
    /** @brief Start unlatched. */
    FieldLatchedMorphFade()
    {
        latched = 0;
    }

    /**
     * @brief Start fading toward a weight unless a fade is latched and the target's weight is still positive.
     * @param goal_weight Weight to reach.
     * @param frames Frames to take, or zero to set the weight at once.
     */
    virtual void start(float goal_weight, float frames);

    /** @brief Step the fade, then release the latch once the target's weight is zero or less. */
    virtual void update();

    u8 latched : 1;
    u8 unk18_1_7 : 7;
};

/** Map effect that pulses a model's colour and glow and scrolls its second texture coordinates, with vtable D_157080. */
class FieldColorPulseEffect : public FieldMapEffect
{
public:
    /** @brief Start with no scroll, no glow and the cycle at its start. */
    FieldColorPulseEffect()
    {
        scroll_y = 0.0f;
        scroll_w = 0.0f;
        timer = 0.0f;
    }

    /** @brief Scroll the coordinates, then pulse the colour over a 200-tick cycle and the glow if there is one. */
    virtual void update();

    float scroll_y;
    float scroll_w;
    LibModel* model;
    LibBlendSubTarget* glow;
    float timer;
};

/** Map effect that scrolls two pairs of targets in opposite directions, with vtable D_157090. */
class FieldScrollPairEffect : public FieldMapEffect
{
public:
    /** @brief Start with both offsets at zero. */
    FieldScrollPairEffect()
    {
        u = 0.0f;
        v = 0.0f;
    }

    /** @brief Scroll both offsets a 64-unit cycle per second and apply them to the targets. */
    virtual void update();

    float u;
    float v;
    LibBlendSubTarget* targets[4];
};

/** Map effect that scrolls one target's texture offset, with vtable D_1570A0. */
class FieldScrollEffect : public FieldMapEffect
{
public:
    /** @brief Start with the offset at zero. */
    FieldScrollEffect()
    {
        offset = 0.0f;
    }

    /** @brief Advance the offset, wrapping it at 128, and apply it to the target. */
    virtual void update();

    float speed;
    float offset;
    float cycle;
    LibBlendSubTarget* target;
};

/** Field list object that opens a FieldClass157180 list window, with vtable D_157160 in main data. */
class FieldClass157160 : public FieldListObject
{
public:
    /** @brief Start with no window or resource slot, then open the window. */
    FieldClass157160();

    /** @brief Release the window's resource slot and clear the context's reference. */
    virtual ~FieldClass157160();

    /**
     * @brief Report this object's default list kind.
     * @return Always 3.
     */
    virtual s32 get_default_list_kind();

    /** @brief Detach the object and queue it on the resident release queue. */
    virtual void func_001DD7B0();

    /** @brief Run the list window and release this object once it has closed. */
    virtual void update();

    FieldClass157180* window;
    s32 resource_slot;
    u8 unk1c;
};

/**
 * @brief Load the window's resource slot, then create and open the two-line list window, widening it to its text.
 * @param object Owner of the window.
 * @return One once the window exists, or zero when the resource or the window can't be created.
 */
extern "C" s32 func_00291450(FieldClass157160* object);

/** Field list window over LibClass174F70, with vtables D_157180, D_15719C and D_157210 in main data. */
class FieldClass157180 : public LibClass174F70
{
public:
    FieldClass157180()
    {
    }

    virtual ~FieldClass157180();

    /**
     * @brief Ignore the chosen item.
     * @param result Chosen item number; unused.
     */
    virtual void func_004662A0(s32 result);
};
#endif

#endif
