#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_effect_body.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/battle_stage.h"

struct Battle2AE610Object;
class Battle2AE820Object2;

/** @brief Look up the node named DIVIDE once the model has been created. */
void BattleEffectBody::on_model_created()
{
    void* value50 = model;

    if (value50 != 0)
    {
        divide_joint = (s32)lib_find_named_entry((LibEntryManager*)value50, g_divide_text);
    }
}

class Battle2AE430Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20();

    virtual void func_slot24();

    virtual void func_slot28();

    virtual void func_slot2C();

    virtual void func_slot30();

    virtual void func_slot34();

    virtual void func_slot38();

    virtual void func_slot3C();

    virtual void func_slot40();

    virtual void func_slot44();

    virtual void func_slot48();

    virtual void func_slot4C();

    virtual void func_slot50();

    virtual void func_slot54();

    virtual void func_slot58();

    virtual void func_slot5C();

    virtual void func_slot60();

    virtual void func_slot64();

    virtual void func_slot68();

    virtual void func_slot6C();

    virtual void func_slot70();

    virtual void func_slot74();

    virtual void func_slot78();

    virtual void func_slot7C();

    virtual void func_slot80();

    virtual void func_slot84();

    virtual void func_slot88();

    virtual void func_slot8C();

    virtual void func_slot90();

    virtual void func_slot94();

    virtual void func_slot98();

    virtual void func_slot9C();

    virtual void func_slotA0();

    virtual void func_slotA4();

    virtual void func_slotA8();

    virtual void func_slotAC();

    virtual s32 func_slotB0();
};

struct Battle2AE430Object2
{
    u8 unk00[0x8];
    Battle2AE430Object2* unk08;
    u8 unk0c[0x30];
    s32 unk3c;
    u8 unk40;
};

/**
 * @brief Find a part of an enemy's model by its two numbers.
 * @param group First number.
 * @param index Second number.
 * @return Part, or null.
 */
void* BattleEnemyActor::find_model_part(s32 group, s32 index)
{
    Battle2AE430Object* target3 = (Battle2AE430Object*)lib_find_renderable_entry(model, 0);

    if (target3 != 0)
    {
        do
        {
            Battle2AE430Object2* target = (Battle2AE430Object2*)target3->func_slotB0();
            Battle2AE430Object2* target2 = target;

            while (true)
            {
                target2 = target2->unk08;

                if (target == target2)
                {
                    break;
                }

                if (group == target2->unk3c && index == target2->unk40)
                {
                    return target2;
                }
            }

            target3 = (Battle2AE430Object*)lib_find_next_renderable_entry((LibEntryManager*)model, target3);
        } while (target3 != 0);
    }

    return 0;
}

/**
 * @brief Stop repeating sections of the motion.
 * @param body Body to change.
 */
void stop_motion_section_loop(ObjAE500* body)
{
    body->unkE8 = 0;
    body->unkE9 = 0;
    body->unkEC = 0;
}

/**
 * @brief Repeat some sections of the current motion.
 * @param count Times to repeat.
 * @param first Section to start at.
 * @param last Section to end at.
 * @param hold Nonzero to stop at the end.
 */
void BattleActor::loop_motion_section(s32 count, s32 first, s32 last, s32 hold)
{
    BattleMotionSection* first_section;
    BattleMotionSection* last_section;
    section_loop_count = count;
    BattleMotion* motion = motion_player.motions[motion_player.index];

    if (first >= motion->section_count || first < 0)
    {
        first_section = 0;
    }
    else
    {
        first_section = &motion->sections[first];
    }

    section_start = first_section->start;
    BattleMotion* motion2 = motion_player.motions[motion_player.index];

    if (last >= motion2->section_count || last < 0)
    {
        last_section = 0;
    }
    else
    {
        last_section = &motion2->sections[last];
    }

    section_end = last_section->end;
    is_section_looping = 1;
    is_section_loop_done = 0;
    holds_after_loop = hold;

    if (hold != 0 && count <= 0)
    {
        BattleMotion* motion3 = motion_player.motions[motion_player.index];

        if (motion3 != 0)
        {
            motion3->is_held = 0;
        }

        BattleMotion* motion4 = motion_player.motions[motion_player.index];

        if (motion4 != 0)
        {
            motion4->holds_at_section_end = 1;
        }
    }
}

struct Battle2AE610Object3
{
    u8 unk00[0x50];
    s32 unk50;
    u8 unk54[0x4];
    LibTransform* unk58;
    u8 unk5c[0x4];
    u8 unk60[16];
    u8 unk70[32];
    u8 unk90[76];
    s32 unkdc;
    float unke0;
    float unke4;
    u8 unke8;
    s8 unke9;
    u8 unkea;
    u8 unkeb;
    u8 unkec;
    u8 unked[0x103];
    Battle2AE610Object* unk1f0[8];
    u8 unk210[0x3];
    u8 unk213;
};

struct Battle2AE610Object
{
    u8 unk00[0x90];
    float unk90;
    u8 unk94[0x170];
    s8 unk204;
    u8 unk205[0x4];
    s8 unk209;
};

/**
 * @brief Set the frame of a motion.
 * @param target Motion to change, or null.
 * @param time Frame to go to.
 */
static inline void set_time(Battle2AE610Object* target, float time)
{
    if (target != 0)
    {
        target->unk90 = time;
    }
}

/** @brief Advance the repeated sections of the motion and place the model. */
void BattleEffectBody::update()
{
    Battle2AE610Object3* self = (Battle2AE610Object3*)this;
    float scale;

    if (self->unkeb != 0)
    {
        ((BattleEffectBody*)self)->motion_player.advance(0, 0, 1.0f);
    }

    if (self->unke8 != 0)
    {
        Battle2AE610Object* motion = self->unk1f0[self->unk213];

        if (motion == 0)
        {
            scale = 0.0f;
        }
        else
        {
            scale = motion->unk90;
        }

        if (!(scale < self->unke4))
        {
            if (self->unkdc <= 0)
            {
                self->unke8 = 0;
                self->unke9 = 1;
            }
            else
            {
                set_time(motion, self->unke0);

                if (self->unkec == 0)
                {
                    self->unkdc--;
                }

                if (self->unkea != 0 && self->unkdc <= 0)
                {
                    Battle2AE610Object* motion2 = self->unk1f0[self->unk213];

                    if (motion2 != 0)
                    {
                        motion2->unk204 = 0;
                    }

                    Battle2AE610Object* motion3 = self->unk1f0[self->unk213];

                    if (motion3 != 0)
                    {
                        motion3->unk209 = 1;
                    }
                }
            }
        }
    }

    if (self->unk50 != 0)
    {
        LibTransform* target = self->unk58;

        if (target != 0)
        {
            target->set_orientation((const LibVector4*)((s32)self->unk90));
            self->unk58->set_scale_vector((const LibVector4*)((s32)self->unk70));
            self->unk58->set_translation_vector((const LibVector4*)((s32)self->unk60));
        }
    }
}

/**
 * @brief Advance the motion of a body.
 * @param body Body to update.
 * @param movement Receives the movement, or 0.
 * @param turn Receives the rotation, or 0.
 * @param speed Speed factor.
 */
void advance_body_motion(void* body, s32 movement, s32 turn, float speed)
{
    ((BattleEffectBody*)body)->motion_player.advance((FieldVec4A*)movement, (FieldVec4A*)turn, speed);
}

/**
 * @brief Start a motion of a body, if another one runs and the motion is loaded.
 * @param motion Motion number.
 * @param blend_frames Frames to blend over.
 * @param loop True to repeat the motion.
 * @param keeps_time Nonzero to go on at the time of the old motion.
 */
void BattleEffectBody::set_body_motion(s32 motion, float blend_frames, bool loop, s32 keeps_time)
{
    if (part_index != motion)
    {
        s8 slot = motion_slots[motion];

        if (slot >= 0)
        {
            motion_player.start_motion(&parts[slot], loop, keeps_time, blend_frames);
            is_section_looping = 0;
            is_section_loop_done = 0;
            loops_endlessly = 0;
        }
    }

    part_index = motion;
}

/**
 * @brief Choose the hit shape that the motions of a body may change.
 * @param shape Hit shape.
 */
void BattleEffectBody::set_motion_shape(FieldShapeResource* shape)
{
    motion_player.shape = shape;
}

struct Battle2AE820Object
{
    s32 unk00;
    s32 unk04;
    Battle2AE820Object2* unk08;
    u8 unk0c[0x4];
    u8 unk10[140];
    float unk9c;
    u8 unka0[0x10];
    u8 unkb0[48];
    void* unke0;
    u8 unke4[0xC];
    void* unkf0;
    u8 unkf4[0x20];
    float unk114;
    u8 unk118;
    u8 unk119[0x5];
    s8 unk11e;
    u8 unk11f[0xEE];
    u8 unk20d;
};

class Battle2AE820Object2
{
public:
    u8 unk00[0xC];

    virtual void func_slot08(s32 value0);
};

struct Battle2AE820Object3
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0c;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1c;
};

struct Battle2AE820Object4
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0c;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1c;
};

extern Battle2AE820Object4 D_3DCA90[];

/**
 * @brief Bind a motion to a model and find the node that moves it.
 * @param part Motion to bind.
 * @param model Model it moves.
 * @return Nonzero if it was bound.
 */
static inline s32 set_part_model(Battle2AE820Object* part, void* model)
{
    if (model == 0)
    {
        return 0;
    }

    if (part == 0)
    {
        return 0;
    }

    if (part->unk20d != 0)
    {
        Battle2AE820Object2* blend = part->unk08;

        if (blend != 0)
        {
            blend->func_slot08(1);
        }

        part->unk08 = 0;
        ((LibAnimation*)part->unkb0)->lib_animation_clear_targets();
    }

    u8 is_bound = lib_animation_bind_targets(part->unkb0, model);
    part->unk00 = (s32)model;
    part->unk04 = (s32)lib_find_named_entry((const LibEntryManager*)model, g_bip01_text);
    part->unk20d = 1;
    return is_bound;
}

/**
 * @brief Load a motion into a slot of a body.
 * @param data Motion data, or 0.
 * @param slot Slot to fill.
 * @param motion Motion number for the slot.
 * @param uses_in_place Nonzero to use the data where it is instead of loading it.
 * @return Nonzero if it was loaded.
 */
u8 BattleEffectBody::load_motion(s32 data, u32 slot, u8 motion, s32 uses_in_place)
{
    u8 state3;
    s32 valued0 = (s32)parts;

    if (valued0 == 0)
    {
        return 0;
    }

    Battle2AE820Object* target3 = (Battle2AE820Object*)(valued0 + slot * 0x220);

    if (target3 == 0)
    {
        return 0;
    }

    void* value50 = (void*)(s32)model;

    if (data == 0)
    {
        state3 = 0;
    }
    else
    {
        if (uses_in_place != 0)
        {
            if (target3->unkf0 != 0)
            {
                lib_animation_release_channels((LibAnimation*)target3->unkb0);
                operator delete[](target3->unkf0);
            }

            target3->unk11e = 0;

            if (target3->unk118 == 0)
            {
                operator delete(target3->unke0);
            }

            target3->unk118 = 1;
            target3->unke0 = (void*)data;
        }
        else
        {
            ((LibAnimation*)target3->unkb0)->lib_animation_load_resource((ResidentResourceHeader*)data);
        }

        s32 state4 = set_part_model(target3, value50);

        if (state4 != 0)
        {
            target3->unk9c = target3->unk114;
        }

        state3 = state4;
    }

    if (!state3)
    {
        return state3;
    }

    Battle2AE820Object3* target4 = (Battle2AE820Object3*)target3->unk10;
    s32 state2 = 0;
    Battle2AE820Object4* target = D_3DCA90;

    do
    {
        state2 += 8;
        target4->unk00 = *(s32*)((u8*)this + target->unk00 * 4 + 0x214);
        target4->unk04 = *(s32*)((u8*)this + target->unk04 * 4 + 0x214);
        target4->unk08 = *(s32*)((u8*)this + target->unk08 * 4 + 0x214);
        target4->unk0c = *(s32*)((u8*)this + target->unk0c * 4 + 0x214);
        target4->unk10 = *(s32*)((u8*)this + target->unk10 * 4 + 0x214);
        target4->unk14 = *(s32*)((u8*)this + target->unk14 * 4 + 0x214);
        target4->unk18 = *(s32*)((u8*)this + target->unk18 * 4 + 0x214);
        s32 state = target->unk1c * 4;
        target++;
        target4->unk1c = *(s32*)((u8*)this + state + 0x214);
        target4++;
    } while (state2 < 0x10);

    motion_slots[motion] = slot;
    return state3;
}

struct BattleMotionPlayer;

/**
 * @brief Allocate the motion slots of a body.
 * @param count Number of slots, at most 48.
 * @return 1 if they were allocated, otherwise 0.
 */
u8 BattleEffectBody::allocate_motions(s32 count)
{
    if (count > 0x30)
    {
        return 0;
    }

    parts = new (0) BattleMotion[count];

    if (parts == 0)
    {
        return 0;
    }

    part_count = count;
    return 1;
}

/** @brief Construct a body with its motions. */
BattleEffectBody::BattleEffectBody()
{
    parts = 0;
    part_index = -1;
    is_section_looping = 0;
    is_section_loop_done = 0;
    loops_endlessly = 0;
    advances_motion = 0;

    void** node = &look_joint;

    for (s32 j = 0; j < 0x1F; j++)
    {
        *node = 0;
        node++;
    }

    s8* slot = motion_slots;

    for (s32 i = 0; i < 0x100; i++)
    {
        *slot = -1;
        slot++;
    }
}

/** @brief Let a held motion go on. */
void BattleMotionPlayer::resume()
{
    BattleMotion* motion = motions[index];

    if (motion)
    {
        motion->is_held = 0;
    }
}

/**
 * @brief Return whether the current motion waits at the end of its section.
 * @return Nonzero if it does.
 */
s32 BattleMotionPlayer::is_held()
{
    BattleMotion* motion = motions[index];

    if (motion == 0)
    {
        return 0;
    }

    return motion->is_held;
}

/**
 * @brief Set whether the motion stops at the end of its section.
 * @param hold Nonzero to stop there.
 */
void BattleMotionPlayer::set_hold(u8 hold)
{
    BattleMotion* motion = motions[index];

    if (motion)
    {
        motion->holds_at_section_end = hold;
    }
}

/**
 * @brief Leave out the movement of the current motion for the next step.
 *
 * This is used when the motion jumps to another frame, so that the actor does not jump with it.
 *
 */
void BattleMotionPlayer::skip_movement()
{
    BattleMotion* motion = motions[index];

    if (motion)
    {
        motion->skips_movement = 1;
    }
}

/**
 * @brief Read a track of the current motion.
 * @param track Track, 0 to 15.
 * @return Value, or zero without the track.
 */
float BattleMotionPlayer::get_track_value(s32 track)
{
    BattleMotion* motion = motions[index];

    if (motion == 0)
    {
        return 0.0f;
    }

    float result = 0.0f;

    if (track < BATTLE_MOTION_TRACK_COUNT && track >= 0)
    {
        LibTrackRoot* channel = motion->channels[track];

        if (channel != 0)
        {
            channel->evaluate(motion->frame, &result);
        }
    }

    return result;
}

/**
 * @brief Return the animation of the current motion.
 * @return Animation, or null without a motion.
 */
LibAnimation* BattleMotionPlayer::get_animation()
{
    BattleMotion* motion = motions[index];

    if (motion == 0)
    {
        return 0;
    }

    return &motion->animation;
}

/**
 * @brief Set whether the motion repeats its section.
 * @param repeat Nonzero to repeat it.
 */
void BattleMotionPlayer::set_repeat(u8 repeat)
{
    BattleMotion* motion = motions[index];

    if (motion)
    {
        motion->repeats_section = repeat;
    }
}

/**
 * @brief Read the marker of the current motion.
 * @param marker Receives the marker.
 * @return Nonzero at the end of a section.
 */
u8 BattleMotionPlayer::get_marker(float* marker)
{
    BattleMotion* motion = motions[index];

    if (motion == 0)
    {
        return 0;
    }

    *marker = motion->marker;
    return motion->is_at_section_end;
}

/**
 * @brief Return whether the current motion moves the actor up and down itself.
 * @return Nonzero if it does.
 */
s32 BattleMotionPlayer::sets_height()
{
    BattleMotion* motion = motions[index];

    if (motion == 0)
    {
        return 0;
    }

    return motion->sets_height;
}

/**
 * @brief Return whether the current motion is over.
 * @return Nonzero if it is, or without a motion.
 */
u8 BattleMotionPlayer::is_finished()
{
    BattleMotion* part = motions[index];

    if (part == 0)
    {
        return 1;
    }

    return part->is_finished;
}

/**
 * @brief Return the frame of the current motion.
 * @return Frame, or zero without a motion.
 */
float BattleMotionPlayer::get_frame()
{
    BattleMotion* part = motions[index];

    if (part == 0)
    {
        return 0.0f;
    }

    return part->frame;
}

/**
 * @brief Set the frame of the current motion.
 * @param frame Frame to go to.
 */
void BattleMotionPlayer::set_frame(float frame)
{
    BattleMotion* motion = motions[index];

    if (motion)
    {
        motion->frame = frame;
    }
}
