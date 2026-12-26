#ifndef SO3_OVERLAYS_3454_00_BATTLE_BODY_PARTS_H
#define SO3_OVERLAYS_3454_00_BATTLE_BODY_PARTS_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"

class Battle29FD90Object2;
class Battle343750Object3;
class LibTransform;
struct ResidentSoundEmitter;

/** One 0x220-byte part of a battle effect's body. */
class BattleBodyPart
{
public:
    /** @brief Release the part. */
    ~BattleBodyPart();

    u8 unk00[0x4];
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
    u8 unkb0[0x70];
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
    u8 unk00[0xF];
    u8 down_chance;
    u8 hit_limit;
    u8 unk11[0x3];
    u16 min_range;
    u16 max_range;
    u8 unk18[0x4];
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
    u8 unkf8[0xA8];
    s32 unk1a0;
#ifdef SO3_BATTLE_3253
    u8 unk1a4[0x2D];
#else
    u8 unk1a4[0x39];
#endif
    s8 unk1dd;
#ifdef SO3_BATTLE_3253
    u8 unk1de[0xA];
#else
    u8 unk1de[0xB];
#endif
    s8 unk1e9;
#ifdef SO3_BATTLE_3253
    u8 unk1ea[0x13];
#else
    u8 unk1ea[0x6];
#endif
    BattlePartSet part_set;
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
    u8 unk244[0x4];
    s32 weapon_joint3;
    u8 unk24c[0x18];
    void* control_joint2;
    ResidentSoundEmitter* control_joint3;
    LibTransform* control_joint4;
    void* control_joint5;
    void* head_joint;
    Battle29FD90Object2* neck_joint;
    u8 unk27c[0x10];
    ResidentSoundEmitter* body_joint;
};

#endif
