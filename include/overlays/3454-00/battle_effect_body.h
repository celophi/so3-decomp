#ifndef SO3_OVERLAYS_3454_00_BATTLE_EFFECT_BODY_H
#define SO3_OVERLAYS_3454_00_BATTLE_EFFECT_BODY_H

#include "types.h"
#include "overlays/3454-00/battle_motion.h"
#include "overlays/3454-00/battle_object.h"

class BattleDiscModel;

class Battle29FD90Object2;
class Battle343750Object3;
class LibTransform;

/** What the upper byte of a BattleIndexedDataEntry::type says about the entry. */
enum BattlePackEntryKind
{
    PACK_ENTRY_COMPRESSED = 0x6800,
    PACK_ENTRY_KIND_MASK = 0xFF00
};

/** One entry of a loaded data block. */
struct BattleIndexedDataEntry
{
    s32 offset;
    s32 type;
};

/** Loaded data block that starts with the offsets of its entries. */
struct BattleIndexedDataBlock
{
    char magic[4];
    u16 version;
    u16 entry_count;
    BattleIndexedDataEntry entries[1];
};

/** Loaded data block together with its number of entries. */
struct BattleIndexedData
{
    BattleIndexedDataBlock* block;
    s32 count;
};

/** Animation frames between which one part of an action takes effect. */
struct BattleActionTiming
{
    u16 shape_mask;
    u16 start_frame;
    u16 end_frame;
    u16 unk06;
};

/** Data of one action an actor can take. */
struct BattleActionData
{
    s32 elements;
    s32 unk04;
    s32 unk08;
    u8 unk0c[0x3];
    u8 down_chance;
    u8 hit_limit;
    u8 unk11[0x3];
    u16 min_range;
    u16 max_range;
    u16 selection_range;
    u8 unk1a[0x2];
    s16 knockback_forward;
    s16 knockback_up;
    BattleActionTiming timings[3];
    u8 unk38[8];
    u8 unk40[0x10];
    u16 hit_interval;
    u16 hit_sound;
    u16 unk54;
    u8 unk56[0x14];
    u8 is_heavy;
};

/** Battle object built from an array of parts, with vtable D_15F9B0 in main data. */
class BattleEffectBody : public BattleModelObject
{
public:
    BattleEffectBody();

    /** @brief Delete the parts, then destroy the object. */
    virtual ~BattleEffectBody();

    /** @brief Advance the object. */
    virtual void update();

    /** @brief Look up the body's named node once the model has been created. */
    virtual void on_model_created();

    /**
     * @brief Start a motion, if another one runs and the motion is loaded.
     * @param motion Motion number.
     * @param blend_frames Frames to blend over.
     * @param loop Nonzero to repeat the motion.
     * @param keeps_time Nonzero to go on at the time of the old motion.
     */
    virtual void set_motion(s32 motion, float blend_frames, s32 loop, s32 keeps_time);

    /**
     * @brief Allocate the motion slots of a body.
     * @param count Number of slots, at most 48.
     * @return 1 if they were allocated, otherwise 0.
     */
    u8 allocate_motions(s32 count);

    /**
     * @brief Show or hide the model of a body.
     * @param is_visible 1 to show it, anything else to hide it.
     */
    void set_visible(u32 is_visible);

    /**
     * @brief Set one drawing flag on every part of a model, and count the models that have it.
     * @param is_enabled Whether to set the flag.
     * @param force Nonzero to apply it without a change and without counting.
     *
     * TODO: My guess is that the flag highlights an actor that uses a strong attack.
     */
    void func_002709E0(bool is_enabled, s32 force);

    /**
     * @brief Load the bunny at 1.15 times its size.
     * @param model_data Model file.
     * @param animation_data Animation file.
     * @param shape_data Hit shape file, or zero.
     * @param owns_shape_data Nonzero if the effect frees the hit shape.
     * @return One if the effect was loaded, zero otherwise.
     */
    s32 load_press_bunny(void* model_data, s32 animation_data, s32 shape_data, s32 owns_shape_data);

    /**
     * @brief Start a motion of a body, if another one runs and the motion is loaded.
     * @param motion Motion number.
     * @param blend_frames Frames to blend over.
     * @param loop True to repeat the motion.
     * @param keeps_time Nonzero to go on at the time of the old motion.
     */
    void set_body_motion(s32 motion, float blend_frames, bool loop, s32 keeps_time);

    /**
     * @brief Choose the hit shape that the motions of a body may change.
     * @param shape Hit shape.
     */
    void set_motion_shape(FieldShapeResource* shape);

    /**
     * @brief Load a motion into a slot of a body.
     * @param data Motion data, or 0.
     * @param slot Slot to fill.
     * @param motion Motion number for the slot.
     * @param uses_in_place Nonzero to use the data where it is instead of loading it.
     * @return Nonzero if it was loaded.
     */
    u8 load_motion(s32 data, u32 slot, u8 motion, s32 uses_in_place);

    /**
     * @brief Set one drawing flag on every part of a model, and count the models that have it.
     * @param is_enabled Whether to set the flag.
     * @param force Nonzero to apply it without a change and without counting.
     *
     * TODO: My guess is that the flag highlights an actor that uses a strong attack.
     */
    void func_00278300(bool is_enabled, s32 force);

    BattleMotion* parts;
    s32 part_index;
    s32 part_count;
    s32 section_loop_count;
    float section_start;
    float section_end;
    u8 is_section_looping;
    u8 is_section_loop_done;
    u8 holds_after_loop;
    u8 advances_motion;
    u8 loops_endlessly;
    s8 motion_slots[10];
    s8 unkf7;
    u8 unkf8[0x7C];
    s32 unk174;
    u8 unk178[0x28];
    float unk1a0;
#ifdef SO3_BATTLE_3253
    u8 unk1a4[0x29];
    u8 unk1cd;
    u8 unk1ce[0x3];
#else
    u8 unk1a4[0x8];
    s8 unk1ac;
    u8 unk1ad[0x27];
    float unk1d4;
    u8 unk1d8[0x1];
    u8 unk1d9;
    s8 unk1da;
    u8 unk1db[0x2];
#endif
    s8 unk1dd;
#ifdef SO3_BATTLE_3253
    u8 unk1de[0x1];
    s8 unk1df;
    u8 unk1e0;
    u8 unk1e1[0x1];
    u8 unk1e2;
    u8 unk1e3;
    s8 unk1e4;
    u8 unk1e5[0x3];
#else
    u8 unk1de[0x1];
    s8 unk1df;
    void* unk1e0;
    s8 unk1e4;
    u8 unk1e5[0x4];
#endif
    s8 unk1e9;
#ifdef SO3_BATTLE_3253
    u8 unk1ea[0x13];
#else
    u8 unk1ea[0x2];
    float unk1ec;
#endif
    BattleMotionPlayer motion_player;
    void* look_joint;
    void* left_hand_joint;
    s32 right_hand_joint;
    void* left_finger_joint;
    u8 unk224[0x8];
    LibTransform* right_step_joint;
    s32 position_joint;
    u8 unk234[0x4];
    s32 divide_joint;
    u8 unk23c[0x4];
    Battle343750Object3* weapon_joint;
    BattleDiscModel* unk244;
    s32 weapon_joint3;
    s32 unk24c;
    s32 unk250;
    s32 unk254;
    float unk258;
    float unk25c;
    float unk260;
    void* control_joint2;
    LibTransform* control_joint3;
    LibTransform* control_joint4;
    void* control_joint5;
    void* head_joint;
    Battle29FD90Object2* neck_joint;
    u8 unk27c[0x4];
    void* unk280;
    u8 unk284[0x8];
    LibTransform* body_joint;
};

#endif
