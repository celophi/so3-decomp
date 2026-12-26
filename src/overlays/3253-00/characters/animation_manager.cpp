#include "overlays/3253-00/characters/stack_guard.h"
#include "overlays/3253-00/characters/animation_manager.h"
#include "overlays/3253-00/characters/support_auto_complement.h"
#include "overlays/3253-00/characters/animation_kernel.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/1067-00/animation_channels.h"

struct BattlePartSet;

struct Battle2AEFA0Object;
struct Battle2AEFA0Object2;
struct Battle2AF0F0Object;
struct Battle2AF0F0Object9;
struct Battle2AF540Object;
struct Battle2AFB00Object10;
struct Battle2AFB00Object11;
struct Battle2AFB00Object12;

void free_channel_keys(LibTrackRoot* channel);

void func_0048DB40(void* value0, void* value1, void* object2);

void func_0048DCA0(void* value0, void* value1);

struct Battle2AEFA0Object
{
    FieldVec4A unk00;
};

struct Battle2AEFA0Object2
{
    FieldVec4A unk00;
};

/**
 * @brief Advance the current motion with the outputs and the speed stored for it.
 * @param self Motions to update.
 */
void advance_motion_now(BattlePartSet* self)
{
    void* part = (void*)(s32)self->parts[self->index];
    Battle2AEFA0Object* movement = (Battle2AEFA0Object*)self->movement;
    Battle2AEFA0Object2* turn = (Battle2AEFA0Object2*)self->turn;

    if (part == 0)
    {
        if (movement != 0)
        {
            clear_vector((LibVector4*)&movement->unk00);
            movement->unk00.w = 1.0f;
        }

        if (turn != 0)
        {
            clear_vector((LibVector4*)&turn->unk00);
            turn->unk00.w = 1.0f;
        }

        return;
    }

    update_battle_motion((Battle2AFB00Object10*)part, (Battle2AFB00Object11*)movement, (Battle2AFB00Object12*)turn, self->speed);
}

/**
 * @brief Advance the current motion with the stack in the scratchpad.
 * @param self Motions to update.
 */
void advance_motion_on_scratchpad(void* self)
{
    u32 stack;
    u64* guard = (u64*)SCRATCHPAD_STACK_GUARD_ADDRESS;
    u64 mark = SCRATCHPAD_STACK_GUARD;
    set_scratchpad_guard(guard, mark);
    stack = ee_use_scratchpad_stack();
    advance_motion_now((BattlePartSet*)self);
    ee_restore_stack(stack);
    check_scratchpad_guard(guard, mark, 269, D_3E1BE0, 2);
}

/**
 * @brief Advance the current motion and blend in the next one.
 * @param self Motions to update.
 * @param movement Receives the movement, or null.
 * @param turn Receives the rotation, or null.
 * @param speed Speed factor.
 */
void advance_motion(BattlePartSet* self, FieldVec4A* movement, FieldVec4A* turn, float speed)
{
    self->speed = speed;
    self->movement = movement;
    self->turn = turn;

    if (self->uses_scratchpad != 0)
    {
        if (g_battle->unk2c_bits.bit3 == 0)
        {
            g_battle->unk2c_bits.bit3 = 1;
            advance_motion_on_scratchpad(self);
            g_battle->unk2c_bits.bit3 = 0;
            return;
        }
    }

    advance_motion_now(self);
}

struct Battle2AF0F0Object9
{
    Battle2AF0F0Object* unk00[2];
    void* unk08;
    u8 unk0c[0x8];
    Battle2AF0F0Object* unk14;
    float unk18;
    u8 unk1c[0x4];
    u8 unk20;
    u8 unk21;
    u8 unk22[0x1];
    u8 unk23;
};

struct Battle2AF0F0Object
{
    void* unk00;
    u8 unk04[0x4];
    FieldMotionBlend* unk08;
    u8 unk0c[0x4];
    u8 unk10[64];
    u8 unk50[64];
    float unk90;
    float unk94;
    u8 unk98[0x18];
    u8 unkb0[106];
    s8 unk11a;
    u8 unk11b[0x5];
    u8 unk120[226];
    u8 unk202;
    u8 unk203[0x2];
    s8 unk205;
};

struct Battle2AF0F0Object2
{
    s32 unk00;
};

struct Battle2AF0F0Object3
{
    s32 unk00;
};

/**
 * @brief Start the stored motion.
 *
 * With blend frames the pose of the old motion is mixed in. Without them the old motion is released and the new one
 * starts at once.
 *
 * @param self Motions to change.
 */
void start_blended_motion_now(Battle2AF0F0Object9* self)
{
    s32 current_index = self->unk23;
    float blend_frames = self->unk18;
    Battle2AF0F0Object* motion = self->unk14;
    s32 loop = self->unk20;
    s32 keeps_time = self->unk21;
    Battle2AF0F0Object* old_motion = self->unk00[current_index];

    if (old_motion == 0)
    {
        void* first_data = motion->unk00;
        void* first_animation = motion->unkb0;
        self->unk23 = current_index ^ 1;
        self->unk00[self->unk23] = motion;
        motion->unk11a = 0;
        lib_animation_bind_channels((LibAnimation*)first_animation, first_data, self->unk08);
        func_0048DB40(first_animation, motion->unk120, D_3E1BF8);
        lib_animation_read_channel_pose((LibAnimation*)first_animation, (LibAnimationTarget*)motion->unk120);
        Battle2AF0F0Object2* first_node = (Battle2AF0F0Object2*)motion->unk10;
        Battle2AF0F0Object3* first_channel = (Battle2AF0F0Object3*)motion->unk50;
        s32 first_index = 0;

        do
        {
            void* first_node_id = (void*)first_node->unk00;

            if (first_node_id != 0)
            {
                first_channel->unk00 = (s32)lib_animation_find_channel((LibAnimation*)motion->unkb0, first_node_id, 10, 0);
            }
            else
            {
                first_channel->unk00 = 0;
            }

            first_index++;
            first_channel++;
            first_node++;
        } while (first_index < 0x10);

        reset_battle_motion((BattleBodyPart*)motion, 0);
        motion->unk205 = 0;
        motion->unk202 = loop;
        return;
    }

    void* old_animation = old_motion->unkb0;
    float ticks = g_battle->frame_step;
    self->unk23 = current_index ^ 1;
    self->unk00[self->unk23] = motion;
    motion->unk11a = 0;

    if (!(blend_frames <= 0.0f))
    {
        void* blend_data = motion->unk00;
        void* blend_animation = motion->unkb0;
        lib_animation_bind_channels((LibAnimation*)blend_animation, blend_data, self->unk08);
        func_0048DB40(blend_animation, motion->unk120, D_3E1BF8);
        lib_animation_read_channel_pose((LibAnimation*)blend_animation, (LibAnimationTarget*)motion->unk120);
        motion->unk08 = new (181, D_3E1BE0) FieldMotionBlend((LibAnimation*)blend_animation, blend_frames, blend_data);
        float start_frame = lib_animation_prepare_transition((LibAnimation*)blend_animation, blend_data, (LibAnimation*)old_animation, blend_frames);

        FieldMotionBlend* ended_blend = old_motion->unk08;

        if (ended_blend != 0)
        {
            ended_blend->restore_saved_entries(ended_blend->animation);
            delete ended_blend;
            old_motion->unk08 = 0;
        }

        func_0048DD00(old_animation);
        func_0048DCA0(old_animation, old_motion->unk120);
        Battle2AF0F0Object2* blend_node = (Battle2AF0F0Object2*)motion->unk10;
        Battle2AF0F0Object3* blend_channel = (Battle2AF0F0Object3*)motion->unk50;
        s32 blend_index = 0;

        do
        {
            void* blend_node_id = (void*)blend_node->unk00;

            if (blend_node_id != 0)
            {
                blend_channel->unk00 = (s32)lib_animation_find_channel((LibAnimation*)motion->unkb0, blend_node_id, 10, 0);
            }
            else
            {
                blend_channel->unk00 = 0;
            }

            blend_index++;
            blend_channel++;
            blend_node++;
        } while (blend_index < 0x10);

        reset_battle_motion((BattleBodyPart*)motion, 1);
        motion->unk205 = 1;
        motion->unk202 = loop;
        motion->unk90 = start_frame;
        return;
    }

    void* data = motion->unk00;
    void* animation = motion->unkb0;
    FieldMotionBlend* old_blend = old_motion->unk08;

    if (old_blend != 0)
    {
        old_blend->restore_saved_entries(old_blend->animation);
        delete old_blend;
        old_motion->unk08 = 0;
    }

    func_0048DD00(old_animation);
    func_0048DCA0(old_animation, old_motion->unk120);
    lib_animation_bind_channels((LibAnimation*)animation, data, self->unk08);
    func_0048DB40(animation, motion->unk120, D_3E1BF8);
    lib_animation_read_channel_pose((LibAnimation*)animation, (LibAnimationTarget*)motion->unk120);
    Battle2AF0F0Object2* node = (Battle2AF0F0Object2*)motion->unk10;
    Battle2AF0F0Object3* channel = (Battle2AF0F0Object3*)motion->unk50;
    s32 index = 0;

    do
    {
        void* node_id = (void*)node->unk00;

        if (node_id != 0)
        {
            channel->unk00 = (s32)lib_animation_find_channel((LibAnimation*)motion->unkb0, node_id, 10, 0);
        }
        else
        {
            channel->unk00 = 0;
        }

        index++;
        channel++;
        node++;
    } while (index < 0x10);

    reset_battle_motion((BattleBodyPart*)motion, 0);
    motion->unk205 = 0;
    motion->unk202 = loop;

    if (keeps_time != 0)
    {
        motion->unk90 = ticks * old_motion->unk94;
    }
}

struct ObjectPointer04
{
    u32 unk00;
    void* unk04;
};

struct ConstantByteSetterOwnertext_002AF470
{
    u8 unk00[0x4];
    u8 unk04;
    u8 unk05[0x5B];
    u8 unk60;
    u8 unk61[0xA0];
    u8 unk10d;
    u8 unk10e[0x391];
    u8 unk4a3;
};

struct HalfwordGetterOwnertext_002AF470
{
    u8 unk00[0x18];
    s16 unk18;
};

/**
 * @brief Start the stored motion with the stack in the scratchpad.
 * @param self Motions to change.
 */
void start_blended_motion_on_scratchpad(void* self)
{
    u32 stack;
    u64* guard = (u64*)SCRATCHPAD_STACK_GUARD_ADDRESS;
    u64 mark = SCRATCHPAD_STACK_GUARD;
    set_scratchpad_guard(guard, mark);
    stack = ee_use_scratchpad_stack();
    start_blended_motion_now((Battle2AF0F0Object9*)self);
    ee_restore_stack(stack);
    check_scratchpad_guard(guard, mark, 131, D_3E1BE0, 1);
}

/**
 * @brief Start a motion and blend it with the current one.
 * @param self Motions to change.
 * @param motion Motion to start.
 * @param is_looping True to repeat it.
 * @param keeps_time Nonzero to go on at the frame the old motion had reached.
 * @param blend_frames Frames to blend over.
 */
void start_blended_motion(BattlePartSet* self, void* motion, bool is_looping, s32 keeps_time, float blend_frames)
{
    self->next_motion = (s32)motion;
    self->blend_frames = blend_frames;
    self->is_looping = is_looping;
    self->keeps_time = keeps_time;

    if (self->uses_scratchpad != 0)
    {
        if (g_battle->unk2c_bits.bit3 == 0)
        {
            g_battle->unk2c_bits.bit3 = 1;
            start_blended_motion_on_scratchpad(self);
            g_battle->unk2c_bits.bit3 = 0;
            return;
        }
    }

    start_blended_motion_now((Battle2AF0F0Object9*)self);
}

struct Battle2AF540Object3
{
    Battle2AF540Object* unk00[1];
    s32 unk04;
    s32 unk08;
    u8 unk0c[0x17];
    u8 unk23;
};

struct Battle2AF540Object
{
    u8 unk00[0x8];
    FieldMotionBlend* unk08;
    u8 unk0c[0xA4];
    u8 unkb0[112];
    u8 unk120[1];
};

/**
 * @brief Release the current motion and clear both slots.
 * @param self Motions to clear.
 */
void release_motion_set(Battle2AF540Object3* self)
{
    Battle2AF540Object* target2 = (Battle2AF540Object*)*(s32*)((u8*)self + self->unk23 * 4);

    if (target2 != 0)
    {
        FieldMotionBlend* blend = target2->unk08;

        if (blend != 0)
        {
            blend->restore_saved_entries(blend->animation);
            delete blend;
            target2->unk08 = 0;
        }

        void* state = target2->unkb0;
        func_0048DD00(state);
        func_0048DCA0(state, target2->unk120);
    }

    *(s32*)((u8*)self) = 0;
    self->unk04 = 0;
    self->unk08 = 0;
    self->unk23 = 0;
}

/**
 * @brief Put the saved entries back into the blend's animation, or release the saved channels when another animation
 * is being released, then delete the saved entry array.
 * @param animation Animation being released.
 */
void FieldMotionBlend::restore_saved_entries(LibAnimation* animation)
{
    FieldSavedChannelEntry* entry = saved_entries;

    if (entry)
    {
        if (animation == this->animation)
        {
            for (s32 i = 0; i < saved_count; i++, entry++)
            {
                LibTrackRoot* channel = lib_animation_channel_at(this->animation, entry->index, 0);

                if (channel)
                {
                    free_channel_keys(channel);
                    channel->release();
                }

                lib_animation_set_entry_channel(this->animation, entry->index, entry->channel, entry->kind, entry->type, entry->flags);
            }
        }
        else
        {
            for (s32 i = 0; i < saved_count; i++, entry++)
            {
                LibTrackRoot* channel = entry->channel;
                free_channel_keys(channel);
                channel->release();
            }
        }

        delete[] saved_entries;
        saved_entries = 0;
    }
}

/** @brief Destroy the object; the owner restores the saved entries first. */
FieldMotionBlend::~FieldMotionBlend()
{
}
