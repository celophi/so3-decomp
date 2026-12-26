#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/battle_stage.h"
#include "overlays/3454-00/characters/animation_kernel.h"
#include "overlays/3454-00/characters/animation_manager.h"

/** @brief Look up the node named DIVIDE once the model has been created. */
void BattleEffectBody::on_model_created()
{
    void* value50 = model;

    if (value50 != 0)
    {
        divide_joint = (s32)lib_find_named_entry((LibEntryManager*)value50, (char*)D_3E00B8);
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

s32 func_00473940(void* object0, const char* name);

/**
 * @brief Find a part of an enemy's model by its two numbers.
 * @param self Enemy to search.
 * @param group First number.
 * @param index Second number.
 * @return Part, or null.
 */
void* find_model_part(BattleEnemyActor* self, s32 group, s32 index)
{
    Battle2AE430Object* target3 = (Battle2AE430Object*)func_00473940(self->model, 0);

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

            target3 = (Battle2AE430Object*)lib_find_next_renderable_entry((LibEntryManager*)self->model, target3);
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

struct Battle2AE510Object2
{
    float unk00;
};

struct Battle2AE510Object3
{
    u8 unk00[0x4];
    float unk04;
};

/**
 * @brief Repeat some sections of the current motion.
 * @param self Actor to change.
 * @param count Times to repeat.
 * @param first Section to start at.
 * @param last Section to end at.
 * @param hold Nonzero to stop at the end.
 */
void loop_motion_section(BattleActor* self, s32 count, s32 first, s32 last, s32 hold)
{
    Battle2AE510Object2* target;
    Battle2AE510Object3* target6;
    self->section_loop_count = count;
    BattleBodyPart* motion = self->part_set.parts[self->part_set.index];

    if (first >= motion->section_count || first < 0)
    {
        target = 0;
    }
    else
    {
        target = (Battle2AE510Object2*)(motion->sections + first * 8);
    }

    self->section_start = target->unk00;
    BattleBodyPart* motion2 = self->part_set.parts[self->part_set.index];

    if (last >= motion2->section_count || last < 0)
    {
        target6 = 0;
    }
    else
    {
        target6 = (Battle2AE510Object3*)(motion2->sections + last * 8);
    }

    self->section_end = target6->unk04;
    self->is_section_looping = 1;
    self->is_section_loop_done = 0;
    self->holds_after_loop = hold;

    if (hold != 0 && count <= 0)
    {
        BattleBodyPart* motion3 = self->part_set.parts[self->part_set.index];

        if (motion3 != 0)
        {
            motion3->is_held = 0;
        }

        BattleBodyPart* motion4 = self->part_set.parts[self->part_set.index];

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
    Battle2AE610Object2* unk58;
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

class Battle2AE610Object2
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(s32 value0);

    virtual void func_slot24();

    virtual void func_slot28();

    virtual void func_slot2C();

    virtual void func_slot30();

    virtual void func_slot34(s32 value0);

    virtual void func_slot38();

    virtual void func_slot3C();

    virtual void func_slot40();

    virtual void func_slot44(s32 value0);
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
        advance_motion((BattlePartSet*)self->unk1f0, 0, 0, 1.0f);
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
        Battle2AE610Object2* target = self->unk58;

        if (target != 0)
        {
            target->func_slot34((s32)self->unk90);
            self->unk58->func_slot44((s32)self->unk70);
            self->unk58->func_slot20((s32)self->unk60);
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
    advance_motion((BattlePartSet*)((u8*)body + 0x1F0), (FieldVec4A*)movement, (FieldVec4A*)turn, speed);
}

struct Battle2AE7A0Object3
{
    u8 unk00[0x220];
};

struct Battle2AE7A0Object2
{
    Battle2AE7A0Object3 unk00[1];
};

/**
 * @brief Start a motion of a body, if another one runs and the motion is loaded.
 * @param self Body to change.
 * @param motion Motion number.
 * @param blend_frames Frames to blend over.
 * @param loop True to repeat the motion.
 * @param keeps_time Nonzero to go on at the time of the old motion.
 */
void set_body_motion(BattleEffectBody* self, s32 motion, float blend_frames, bool loop, s32 keeps_time)
{
    if (self->part_index != motion)
    {
        s8 slot = self->motion_slots[motion];

        if (slot >= 0)
        {
            start_blended_motion(&self->part_set, &((Battle2AE7A0Object2*)self->parts)->unk00[slot], loop, keeps_time, blend_frames);
            self->is_section_looping = 0;
            self->is_section_loop_done = 0;
            self->loops_endlessly = 0;
        }
    }

    self->part_index = motion;
}

/**
 * @brief Store one value of an effect body that its loaded data brings along.
 * @param body Body to change.
 * @param new_value Value to store.
 */
void func_002AE810(ObjAE810* body, void* new_value)
{
    body->unk1F8 = new_value;
}

struct Battle2AE820Object6
{
    s32 unk00;
};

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
        func_004BDC00((s32)part->unkb0);
    }

    u8 is_bound = func_004BFE10(part->unkb0, model);
    part->unk00 = (s32)model;
    part->unk04 = func_00473390(model, D_3DFE60);
    part->unk20d = 1;
    return is_bound;
}

/**
 * @brief Load a motion into a slot of a body.
 * @param self Body to change.
 * @param data Motion data, or 0.
 * @param slot Slot to fill.
 * @param motion Motion number for the slot.
 * @param replace Nonzero to free the old motion first.
 * @return Nonzero if it was loaded.
 */
u8 load_motion(BattleGeneralAttack* self, s32 data, u32 slot, u8 motion, s32 replace)
{
    u8 state3;
    s32 valued0 = (s32)self->parts;

    if (valued0 == 0)
    {
        return 0;
    }

    Battle2AE820Object* target3 = (Battle2AE820Object*)(valued0 + slot * 0x220);

    if (target3 == 0)
    {
        return 0;
    }

    void* value50 = (void*)(s32)self->model;

    if (data == 0)
    {
        state3 = 0;
    }
    else
    {
        if (replace != 0)
        {
            if (target3->unkf0 != 0)
            {
                func_004BDD10(target3->unkb0);
                func_00100BE0(target3->unkf0);
            }

            target3->unk11e = 0;

            if (target3->unk118 == 0)
            {
                func_00100B40(target3->unke0);
            }

            target3->unk118 = 1;
            target3->unke0 = (void*)data;
        }
        else
        {
            func_004C02C0((s32)target3->unkb0, data);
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
        target4->unk00 = *(s32*)((u8*)self + target->unk00 * 4 + 0x214);
        target4->unk04 = *(s32*)((u8*)self + target->unk04 * 4 + 0x214);
        target4->unk08 = *(s32*)((u8*)self + target->unk08 * 4 + 0x214);
        target4->unk0c = *(s32*)((u8*)self + target->unk0c * 4 + 0x214);
        target4->unk10 = *(s32*)((u8*)self + target->unk10 * 4 + 0x214);
        target4->unk14 = *(s32*)((u8*)self + target->unk14 * 4 + 0x214);
        target4->unk18 = *(s32*)((u8*)self + target->unk18 * 4 + 0x214);
        s32 state = target->unk1c * 4;
        target++;
        target4->unk1c = *(s32*)((u8*)self + state + 0x214);
        target4++;
    } while (state2 < 0x10);

    self->motion_slots[motion] = slot;
    return state3;
}

struct BattlePartSet;

class Battle2AEDC0Object2;

/**
 * @brief Allocate the motion slots of a body.
 * @param self Body to set up.
 * @param count Number of slots, at most 48.
 * @return 1 if they were allocated, otherwise 0.
 */
u8 allocate_motions(BattleEffectBody* self, s32 count)
{
    if (count > 0x30)
    {
        return 0;
    }

    self->parts = (BattleBodyPart*)func_00142F10((s32) operator new[](count * 0x220 + 0x10, 0), (void*)construct_motion, (void*)destroy_motion, 0x220, count);

    if (self->parts == 0)
    {
        return 0;
    }

    self->part_count = count;
    return 1;
}

struct Battle2AEC20Object3
{
    s32 unk00;
    u8 unk04[0xCC];
    s32 unkd0;
    s32 unkd4;
    u8 unkd8[0x10];
    s8 unke8;
    s8 unke9;
    u8 unkea[0x1];
    s8 unkeb;
    s8 unkec;
    u8 unked[259];
    s32 unk1f0;
    s32 unk1f4;
    u8 unk1f8[0x1A];
    s8 unk212;
    s8 unk213;
    u8 unk214[1];
};

struct Battle2AEC20Object
{
    s32 unk00;
};

struct Battle2AEC20Object2
{
    s8 unk00;
};

/** @brief Construct a body with its motions. */
BattleEffectBody::BattleEffectBody()
{
    part_set.uses_scratchpad = 1;
    part_set.index = 0;
    part_set.parts[0] = 0;
    part_set.parts[1] = 0;
    release_motion_set(&part_set);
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

/**
 * @brief Let a held motion go on.
 * @param motions Motions to change.
 */
void resume_motion(BattlePartSet* motions)
{
    BattleBodyPart* motion = motions->parts[motions->index];

    if (motion)
    {
        motion->is_held = 0;
    }
}

/**
 * @brief Return whether the current motion waits at the end of its section.
 * @param motions Motions to read.
 * @return Nonzero if it does.
 */
s32 is_motion_held(BattlePartSet* motions)
{
    BattleBodyPart* motion = motions->parts[motions->index];

    if (motion == 0)
    {
        return 0;
    }

    return motion->is_held;
}

/**
 * @brief Set whether the motion stops at the end of its section.
 * @param motions Motions to change.
 * @param hold Nonzero to stop there.
 */
void set_motion_hold(BattlePartSet* motions, u8 hold)
{
    BattleBodyPart* motion = motions->parts[motions->index];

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
 * @param motions Motions to change.
 */
void skip_motion_movement(BattlePartSet* motions)
{
    BattleBodyPart* motion = motions->parts[motions->index];

    if (motion)
    {
        motion->skips_movement = 1;
    }
}

class Battle2AEDC0Object2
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

    virtual void func_slot50(void* object0, float value1);
};

/**
 * @brief Read a channel of the current motion.
 * @param self Motions to read.
 * @param channel Channel, 0 to 15.
 * @return Value, or zero without the channel.
 */
float get_motion_channel(BattlePartSet* self, s32 channel)
{
    BattleBodyPart* part = self->parts[self->index];

    if (part == 0)
    {
        return 0.0f;
    }

    float result = 0.0f;

    if (channel < 0x10 && channel >= 0)
    {
        Battle2AEDC0Object2* track = (Battle2AEDC0Object2*)part->channels[channel];

        if (track != 0)
        {
            track->func_slot50(&result, part->frame);
        }
    }

    return result;
}

/**
 * @brief Return the animation of the current motion.
 * @param self Motions to read.
 * @return Animation, or 0 without a motion.
 */
s32 get_motion_animation(BattlePartSet* self)
{
    s32 part = (s32)self->parts[self->index];

    if (part == 0)
    {
        return 0;
    }

    return part + 0xB0;
}

/**
 * @brief Set whether the motion repeats its section.
 * @param motions Motions to change.
 * @param repeat Nonzero to repeat it.
 */
void set_motion_repeat(BattlePartSet* motions, u8 repeat)
{
    BattleBodyPart* motion = motions->parts[motions->index];

    if (motion)
    {
        motion->repeats_section = repeat;
    }
}

/**
 * @brief Read the marker of the current motion.
 * @param self Motions to read.
 * @param marker Receives the marker.
 * @return Nonzero at the end of a section.
 */
u8 get_motion_marker(BattlePartSet* self, float* marker)
{
    BattleBodyPart* motion = self->parts[self->index];

    if (motion == 0)
    {
        return 0;
    }

    *marker = motion->marker;
    return motion->is_at_section_end;
}

/**
 * @brief Return whether the current motion moves the actor up and down itself.
 * @param motions Motions to read.
 * @return Nonzero if it does.
 */
s32 does_motion_set_height(BattlePartSet* motions)
{
    BattleBodyPart* motion = motions->parts[motions->index];

    if (motion == 0)
    {
        return 0;
    }

    return motion->sets_height;
}

/**
 * @brief Return whether the current motion is over.
 * @param self Motions to read.
 * @return Nonzero if it is, or without a motion.
 */
u8 battle_part_is_finished(BattlePartSet* self)
{
    BattleBodyPart* part = self->parts[self->index];

    if (part == 0)
    {
        return 1;
    }

    return part->is_finished;
}

/**
 * @brief Return the frame of the current motion.
 * @param self Motions to read.
 * @return Frame, or zero without a motion.
 */
float battle_get_part_frame(BattlePartSet* self)
{
    BattleBodyPart* part = self->parts[self->index];

    if (part == 0)
    {
        return 0.0f;
    }

    return part->frame;
}

/**
 * @brief Set the frame of the current motion.
 * @param motions Motions to change.
 * @param frame Frame to go to.
 */
void battle_set_part_frame(BattlePartSet* motions, float frame)
{
    BattleBodyPart* motion = motions->parts[motions->index];

    if (motion)
    {
        motion->frame = frame;
    }
}
