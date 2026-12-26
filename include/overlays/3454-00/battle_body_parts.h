#ifndef SO3_OVERLAYS_3454_00_BATTLE_BODY_PARTS_H
#define SO3_OVERLAYS_3454_00_BATTLE_BODY_PARTS_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"

class BattleDiscModel;
class BattleNoiseFilter;

class Battle29FD90Object2;
class Battle343750Object3;
class LibTransform;

/** One 0x220-byte part of a battle effect's body. */
class BattleBodyPart
{
public:
    /** @brief Release the part. */
    ~BattleBodyPart();

    /**
     * @brief Return a section of a motion.
     * @param index Section number.
     * @return Section, or 0 if there is none.
     */
    s32 get_motion_section(s32 index);

    /** @brief Read the start and end times of a motion's sections from its section track. */
    void load_motion_sections();

    /**
     * @brief Put a motion back to its start.
     * @param is_blending Nonzero to leave the pose to the blend.
     */
    void reset_battle_motion(s32 is_blending);

    void* unk00;
    s32 root_node;
    s32 blend_time;
    s32 sections;
    void* channel_nodes[16];
    void* channels[16];
    float frame;
    s32 wrapped_frame;
    float marker;
    s32 end_frame;
    u8 unka0[0x4];
    s32 section_count;
    u8 unka8[0x8];
    u8 unkb0[0x6A];
    s8 unk11a;
    u8 unk11b[0x5];
    u8 unk120[0xD0];
    FieldVec4A movement;
    u8 play_mode;
    u8 unk201;
    u8 is_looping;
    u8 is_finished;
    u8 is_held;
    u8 is_blending;
    u8 sets_height;
    u8 is_at_section_end;
    u8 repeats_section;
    u8 holds_at_section_end;
    u8 ignores_sections;
    u8 skips_movement;
    u8 has_sections;
    u8 is_loaded;
    u8 unk20e[0x2];
    void* unk210;
    u8 unk214[0xC];
};

/** One entry of a loaded data block. */
struct BattleIndexedDataEntry
{
    s32 offset;
    u8 unk04[0x4];
};

/** Loaded data block that starts with the offsets of its entries. */
struct BattleIndexedDataBlock
{
    u8 unk0[0x6];
    u16 unk6;
    BattleIndexedDataEntry entries[1];
};

/** Loaded data block together with its number of entries. */
struct BattleIndexedData
{
    BattleIndexedDataBlock* block;
    s32 count;
};

/** Parts of a body by number, with the one in use. */
struct BattlePartSet
{
    BattleBodyPart* parts[3];
    FieldVec4A* movement;
    FieldVec4A* turn;
    s32 next_motion;
    float blend_frames;
    float speed;
    u8 is_looping;
    u8 keeps_time;
    u8 uses_scratchpad;
    u8 index;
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
    s32 unk00;
    s32 unk04;
    s32 unk08;
    u8 unk0c;
    u8 unk0d;
    u8 unk0e[0x1];
    u8 down_chance;
    u8 hit_limit;
    u8 unk11;
    u8 unk12;
    u8 unk13;
    u16 min_range;
    u16 max_range;
    u16 unk18;
    u16 unk1a;
    s16 knockback_forward;
    s16 knockback_up;
    BattleActionTiming timings[3];
    u8 unk38[0x18];
    u16 hit_interval;
    u16 hit_sound;
    u16 unk54;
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

    virtual void set_motion(s32 value0, float value1, s32 value2, s32 value3);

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
     * @brief Turn the fog on a model on or off.
     * @param is_enabled Nonzero to turn it on.
     */
    void set_model_fog(s32 is_enabled);

    /**
     * @brief Set one drawing flag on every part of a model, and count the models that have it.
     * @param is_enabled Whether to set the flag.
     * @param force Nonzero to apply it without a change and without counting.
     *
     * TODO: My guess is that the flag highlights an actor that uses a strong attack.
     */
    void func_00278300(bool is_enabled, s32 force);

    BattleBodyPart* parts;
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
    u8 unkf8[0x8];
    s32 unk100;
    float unk104;
    s32 unk108;
    u8 unk10c[0x1];
    u8 unk10d;
    u8 unk10e[0x2];
    float unk110;
    u8 unk114[0x5];
    u8 unk119;
    u8 unk11a[0x6];
    u8 unk120;
    s8 unk121;
    u8 unk122[0x2];
    float unk124;
    float unk128;
    float unk12c;
    s32 unk130;
    BattleNoiseFilter* unk134;
    s32 unk138;
    u8 unk13c[0x38];
    s32 unk174;
    s32 unk178;
    s8 unk17c;
    s8 unk17d;
    u8 unk17e[0x1A];
    s32 unk198;
    s32 unk19c;
    float unk1a0;
#ifdef SO3_BATTLE_3253
    u8 unk1a4[0x2D];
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
    u8 unk1de[0xA];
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
    BattlePartSet part_set;
    void* look_joint;
    void* left_hand_joint;
    s32 right_hand_joint;
    void* left_finger_joint;
    u8 unk224[0x8];
    LibTransform* right_step_joint;
    s32 position_joint;
    u8 unk234;
    u8 unk235[0x3];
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
    float unk27c;
    u8 unk280[0xC];
    LibTransform* body_joint;
};

#endif
