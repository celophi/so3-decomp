#include "overlays/3253-00/characters/animation_kernel.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_body_parts.h"

class Battle2AF950Object;
struct Battle2AF950Object2;
class Battle2AFB00Object14;
class Battle2AFB00Object2;
class Battle2AFB00Object4;
struct Battle2AFB00Object5;
class Battle2AFB00Object7;
class Battle2AFB00Object8;
class Battle2AFB00Object9;

s32 func_0048FFF0(void* object0, void* object1);

extern u8 D_15A370[];
extern u8 D_15B038[];

s32 func_00484360(void* value0, s32 value1, float value2);

s32 func_004844F0(void* value0, s32 value1, float value2);

void func_004905A0(void* object0, s16 value1);

void func_004906D0(void* object0);

void func_00493060(void* object0);

void func_004931F0(void* object0);

struct Battle2AF950Object3
{
    u8 unk00[0xC];
    Battle2AF950Object2* unk0c;
    u8 unk10[0x48];
    Battle2AF950Object* unk58;
    u8 unk5c[0x48];
    s32 unka4;
    u8 unka8[0x164];
    s8 unk20c;
};

class Battle2AF950Object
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

    virtual s32 func_slot30(s32 value0, void* value1, void* value2, s32 value3, s32 value4);

    virtual void func_slot34();

    virtual void func_slot38();

    virtual void func_slot3C();

    virtual void func_slot40();

    virtual void func_slot44();

    virtual void func_slot48();

    virtual void func_slot4C();

    virtual void func_slot50();

    virtual s32 func_slot54();
};

struct Battle2AF950Object2
{
    float unk00;
    float unk04;
};

/**
 * @brief Read the start and end times of a motion's sections from its section track.
 * @param self Motion to set up.
 */
void load_motion_sections(Battle2AF950Object3* self)
{
    float time;
    float value;
    Battle2AF950Object* track = self->unk58;

    if (track != 0)
    {
        s32 key_count;
        Battle2AF950Object2* section;
        s32 key_index;
        s32 section_count;
        key_count = (s16)track->func_slot54();
        section_count = key_count / 2;

        self->unk0c = (Battle2AF950Object2*)operator new[](section_count * 8, 553, D_3E1C20);
        section = self->unk0c;

        if (key_count & 1)
        {
            func_115C20(559, D_3E1C20, 0x186CE, 0, 0, 0, 0);
            func_001158F0(g_display);
        }

        for (key_index = 0; key_index < key_count; key_index++)
        {
            if (track->func_slot30(key_index, &time, &value, 0, 0) != 0)
            {
                if (key_index & 1)
                {
                    section->unk04 = time;
                    section++;
                }
                else
                {
                    section->unk00 = time;
                }

                if (key_index / 2 != (s32)value)
                {
                    func_115C20(576, D_3E1C20, 0x186CE, 0, 0, 0, 0);
                    func_001158F0(g_display);
                }
            }
        }

        self->unka4 = section_count;
    }

    self->unk20c = 1;
}

/**
 * @brief Put a motion back to its start.
 * @param self Motion to reset.
 * @param is_blending Nonzero to leave the pose to the blend.
 */
void reset_battle_motion(BattleBodyPart* self, s32 is_blending)
{
    self->frame = 0.0f;
    self->wrapped_frame = 0;
    self->marker = 0.0f;
    clear_vector((LibVector4*)&self->movement);
    self->is_looping = 1;
    self->is_finished = 0;
    self->holds_at_section_end = 0;
    self->unk201 = 1;
    self->sets_height = 0;
    self->repeats_section = 0;
    self->holds_at_section_end = 0;
    self->skips_movement = 0;
    self->is_at_section_end = 0;
    self->is_at_section_end = 0;
    self->is_held = 0;
    self->play_mode = 2;

    if (self->has_sections == 0)
    {
        load_motion_sections((Battle2AF950Object3*)self);
    }

    if (is_blending == 0)
    {
        lib_animation_apply((LibAnimation*)self->unkb0, 0, 0.0f);
    }
}

struct Battle2AFB00Object11
{
    FieldVec4A unk00;
};

struct Battle2AFB00Object12
{
    FieldVec4A unk00;
};

struct Battle2AFB00Object10
{
    s32 unk00;
    Battle2AFB00Object14* unk04;
    FieldMotionBlend* unk08;
    Battle2AFB00Object5* unk0c;
    u8 unk10[0x40];
    Battle2AFB00Object8* unk50;
    Battle2AFB00Object9* unk54;
    Battle2AFB00Object4* unk58;
    Battle2AFB00Object2* unk5c;
    u8 unk60[0x30];
    float unk90;
    float unk94;
    float unk98;
    float unk9c;
    u8 unka0[0x4];
    s32 unka4;
    u8 unka8[0x8];
    u8 unkb0[72];
    Battle2AFB00Object7* unkf8;
    u8 unkfc[0x24];
    u8 unk120[32];
    FieldVec4A unk140;
    FieldVec4A unk150;
    u8 unk160[32];
    FieldVec4A unk180;
    u8 unk190[0x60];
    FieldVec4A unk1f0;
    u8 unk200;
    u8 unk201[0x1];
    u8 unk202;
    u8 unk203;
    u8 unk204;
    u8 unk205;
    s8 unk206;
    s8 unk207;
    u8 unk208;
    u8 unk209;
    u8 unk20a;
    u8 unk20b;
};

class Battle2AFB00Object2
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

    virtual void func_slot50(void* value0, float value1);
};

class Battle2AFB00Object4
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

    virtual void func_slot50(float value3, void* value0, s32 value1, s32 value2);
};

struct Battle2AFB00Object5
{
    float unk00;
    float unk04;
};

struct Battle2AFB00Object16
{
    float unk00;
};

struct Battle2AFB00Object6
{
    float unk00;
    Battle2AFB00Object16 unk04[1];
};

class Battle2AFB00Object7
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

    virtual float func_slot44(float value0);
};

class Battle2AFB00Object14
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(void* value0);

    virtual void func_slot24();

    virtual void func_slot28();

    virtual void func_slot2C();

    virtual void func_slot30();

    virtual void func_slot34(void* value0);

    virtual void func_slot38();

    virtual void func_slot3C();

    virtual void func_slot40();

    virtual float func_slot44(void* value0);
};

class Battle2AFB00Object8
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

    virtual void func_slot50(float value1, void* value0);
};

class Battle2AFB00Object9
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

    virtual float func_slot50(float value1, void* value0);
};

/**
 * @brief Read a curve at a time.
 * @param curve Curve to read, or null.
 * @param time Time.
 * @return Value of the curve, or the time without one.
 */
static inline float evaluated(Battle2AFB00Object7* curve, float time)
{
    if (curve == 0)
    {
        return time;
    }

    return curve->func_slot44(time);
}

/**
 * @brief Advance a motion by one frame and read how it moves the actor.
 *
 * Sections can stop or repeat. A looping motion wraps to its start, any other one is marked as finished at its end.
 *
 * @param self Motion to update.
 * @param movement_out Receives the movement, or null.
 * @param turn_out Receives the rotation, or null.
 * @param speed Speed factor.
 */
void update_battle_motion(Battle2AFB00Object10* self, Battle2AFB00Object11* movement_out, Battle2AFB00Object12* turn_out, float speed)
{
    float rate;
    float marker_value;
    float moves_ground;
    float moves_height;
    FieldVec4A translation;
    s32 is_applied;

    if (movement_out != 0)
    {
        clear_vector((LibVector4*)&movement_out->unk00);
        movement_out->unk00.w = 1.0f;
    }

    if (turn_out != 0)
    {
        clear_vector((LibVector4*)&turn_out->unk00);
        turn_out->unk00.w = 1.0f;
    }

    if (g_battle->status->pause_flags & 0x2B || (self->unk203 != 0 && self->unk202 == 0) || self->unk204 != 0)
    {
        return;
    }

    float old_frame = self->unk90;
    Battle2AFB00Object2* rate_track = self->unk5c;
    float frame = old_frame + speed * g_battle->frame_step;

    if (rate_track != 0)
    {
        rate = 1.0f;
        rate_track->func_slot50(&rate, frame);

        if (rate < 0.1f)
        {
            rate = 0.1f;
        }
    }

    if (!(frame <= 2073600.0f))
    {
        frame = 0.0f;
    }

    FieldMotionBlend* blend = self->unk08;

    if (blend != 0 && !(frame < 0.0f))
    {
        if (blend != 0)
        {
            blend->restore_saved_entries(blend->animation);
            delete self->unk08;
            self->unk08 = 0;
        }
    }

    if (self->unk20a == 0)
    {
        self->unk207 = 0;
        Battle2AFB00Object4* section_track = self->unk58;

        if (section_track != 0)
        {
            float end_frame = self->unk9c;

            if (!(frame < end_frame))
            {
                frame = end_frame;
            }

            s32 section_index = 0;
            s32 section_count = 0;

            if (0 < self->unka4)
            {
                Battle2AFB00Object5* section_entry = self->unk0c;

                do
                {
                    if (!(section_entry->unk04 <= old_frame))
                    {
                        break;
                    }

                    section_count++;
                    section_index++;
                    section_entry++;
                } while (section_count < self->unka4);
            }

            Battle2AFB00Object6* section = (Battle2AFB00Object6*)(section_index * 8);
            float section_end = *(float*)((u8*)section + (s32)self->unk0c + 4);
            section_track->func_slot50(frame, &marker_value, section_count, section_index);

            if (!(marker_value < 0.1f))
            {
                marker_value += 0.1f;
            }

            self->unk98 = marker_value;

            if (!(frame < section_end))
            {
                self->unk207 = 1;

                if (self->unk208 != 0)
                {
                    section = (Battle2AFB00Object6*)((s32)self->unk0c + (s32)section);
                    frame = section->unk00;
                }
                else if (self->unk209 != 0)
                {
                    self->unk204 = 1;
                    frame = section_end;
                }
            }
        }
    }

    if (self->unk20a != 0)
    {
        func_004844F0(self->unkb0, 0, frame);
    }
    else
    {
        if (self->unk205 != 0)
        {
            is_applied = func_004844F0(self->unkb0, self->unk200, frame);
        }
        else
        {
            is_applied = func_00484360(self->unkb0, self->unk200, frame);
        }

        if (is_applied > 0 && frame < self->unk9c)
        {
            self->unk200 = 0;
        }

        if (!(frame < self->unk9c))
        {
            self->unk203 = 1;
            float wrapped = evaluated(self->unkf8, frame);
            self->unk94 = wrapped;

            if (self->unk202 != 0)
            {
                frame = wrapped;
                func_00484360(self->unkb0, 2, wrapped);
                func_00493060(self->unk120);
                self->unk98 = 0.0f;
            }
        }
    }

    if (self->unk00 == 0)
    {
        self->unk90 = frame;
        return;
    }

    Battle2AFB00Object14* node = self->unk04;

    if (node != 0)
    {
        node->func_slot44(self->unk160);

        if (!(frame <= 0.0f))
        {
            self->unk1f0 = self->unk180;
        }

        moves_ground = 0.0f;
        moves_height = 0.0f;
        Battle2AFB00Object8* ground_track = self->unk50;

        if (ground_track != 0)
        {
            ground_track->func_slot50(frame, &moves_ground);
        }
        else
        {
            moves_ground = 0.0f;
        }

        Battle2AFB00Object9* height_track = self->unk54;

        if (height_track != 0)
        {
            height_track->func_slot50(frame, &moves_height);
        }
        else
        {
            moves_height = 0.0f;
        }

        if (!(moves_ground <= 0.0f))
        {
            translation = self->unk140;

            if (moves_height <= 0.0f)
            {
                translation.z = 0.0f;
                translation.x = 0.0f;
                node->func_slot20(&translation);
                self->unk206 = 0;
            }
            else
            {
                if (self->unk20b != 0)
                {
                    self->unk1f0.y = 0.0f;
                }

                self->unk206 = 1;
            }

            if (self->unk20b != 0)
            {
                self->unk1f0.x = 0.0f;
                self->unk1f0.z = 0.0f;
                self->unk20b = 0;
            }

            FieldVec4A* direction = &self->unk150;
            node->func_slot34(direction);

            if (movement_out != 0)
            {
                movement_out->unk00 = self->unk1f0;
            }

            if (turn_out != 0)
            {
                turn_out->unk00 = *direction;
            }
        }
        else
        {
            node->func_slot20(&self->unk140);
            node->func_slot34(&self->unk150);
        }
    }

    self->unk90 = frame;
}

struct Battle2B0020Object2
{
    void* unk00;
    void* unk04;
    FieldMotionBlend* unk08;
    void* unk0c;
    u8 unk10[0xA0];
    u8 unkb0[112];
    s32 unk120;
    u8 unk124[0xE9];
    u8 unk20d;
    u8 unk20e[0x2];
    s32 unk210;
};

/**
 * @brief Let a motion animate a model.
 * @param self Motion to bind; a transition that is still running ends.
 * @param model Model to animate.
 * @return Nonzero if the motion was bound.
 */
u8 bind_motion_model(Battle2B0020Object2* self, void* model)
{
    if (model == 0)
    {
        return 0;
    }

    if (self == 0)
    {
        return 0;
    }

    if (self->unk20d != 0)
    {
        if (self->unk08 != 0)
        {
            self->unk08->restore_saved_entries(self->unk08->animation);
            delete self->unk08;
            self->unk08 = 0;
        }

        func_0048DBF0((s32)&self->unkb0);
    }

    u8 is_bound = func_0048FFF0(self->unkb0, model);
    self->unk00 = model;
    self->unk04 = lib_find_named_entry((LibEntryManager*)model, (const char*)D_3E1BF8);
    self->unk20d = 1;
    return is_bound;
}

/**
 * @brief Destroy a motion.
 * @param self Motion to destroy.
 * @param flags Positive to free the memory.
 * @return The motion.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* destroy_motion(Battle2B0020Object2* self, s16 flags)
{
    if (self != 0)
    {
        self->unk210 = (s32)D_15B038;
        operator delete(self->unk0c);
        self->unk0c = 0;

        if (self->unk20d != 0)
        {
            FieldMotionBlend* blend = self->unk08;

            if (blend != 0)
            {
                blend->restore_saved_entries(blend->animation);
                delete self->unk08;
                self->unk08 = 0;
            }

            func_0048DD00(self->unkb0);
        }

        void* state = &self->unk120;

        if (state != 0)
        {
            self->unk120 = (s32)D_15A370;

            if (state != 0)
            {
                self->unk120 = (s32)D_157430;

                if (state != 0)
                {
                    self->unk120 = (s32)D_157400;

                    if (state != 0)
                    {
                        self->unk120 = (s32)D_157610;
                        lib_object_detach_owner(state);
                        s32 state2 = (s32)&self->unk120;

                        if (state2 != 0)
                        {
                            self->unk120 = (s32)D_157600;

                            if (state2 != 0)
                            {
                                self->unk120 = (s32)D_1575F0;
                            }
                        }
                    }
                }
            }
        }

        func_004905A0(self->unkb0, -1);

        if (flags > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

struct Battle2B0140Object3
{
    u8 unk00[0x4];
    s32 unk04;
    s32 unk08;
    s32 unk0c;
    u8 unk10[64];
    u8 unk50[64];
    s32 unk90;
    s32 unk94;
    s32 unk98;
    s32 unk9c;
    u8 unka0[0x4];
    s32 unka4;
    u8 unka8[0x8];
    u8 unkb0[112];
    u8 unk120[208];
    FieldVec4A unk1f0;
    u8 unk200[0x1];
    s8 unk201;
    s8 unk202;
    s8 unk203;
    s8 unk204;
    s8 unk205;
    s8 unk206;
    s8 unk207;
    s8 unk208;
    s8 unk209;
    s8 unk20a;
    s8 unk20b;
    s8 unk20c;
    s8 unk20d;
    u8 unk20e[0x2];
    s32 unk210;
};

struct Battle2B0140Object
{
    s32 unk00;
};

struct Battle2B0140Object2
{
    s32 unk00;
};

/**
 * @brief Construct a motion.
 * @param self Motion to construct.
 * @return The motion.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* construct_motion(Battle2B0140Object3* self)
{
    self->unk210 = (s32)D_15B038;
    func_004906D0(self->unkb0);
    func_004931F0(self->unk120);
    self->unk90 = 0;
    Battle2B0140Object* target2 = (Battle2B0140Object*)self->unk10;
    self->unk94 = 0;
    Battle2B0140Object2* target = (Battle2B0140Object2*)self->unk50;
    self->unk98 = 0;
    self->unk9c = 0;
    self->unka4 = 0;
    clear_vector((LibVector4*)&self->unk1f0);

    for (s32 i = 0; i < 0x10; i++)
    {
        target->unk00 = 0;
        target2->unk00 = 0;
        target++;
        target2++;
    }

    self->unk04 = 0;
    self->unk08 = 0;
    self->unk0c = 0;
    self->unk202 = 1;
    self->unk203 = 0;
    self->unk204 = 0;
    self->unk201 = 1;
    self->unk205 = 0;
    self->unk206 = 0;
    self->unk207 = 0;
    self->unk208 = 0;
    self->unk209 = 0;
    self->unk20a = 0;
    self->unk20b = 0;
    self->unk20c = 0;
    self->unk20d = 0;
    self->unk207 = 0;
    return self;
}

struct Battle2B0240Object
{
    s32 unk00;
};

/**
 * @brief Destroy a list object that has nothing of its own to free.
 * @param self Object to destroy.
 * @param free_memory Positive to free the memory.
 * @return The object.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_002B5380(Battle2B0240Object* self, s16 free_memory)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_15A370;

        if (self != 0)
        {
            self->unk00 = (s32)D_157430;

            if (self != 0)
            {
                self->unk00 = (s32)D_157400;

                if (self != 0)
                {
                    self->unk00 = (s32)D_157610;
                    lib_object_detach_owner(self);

                    if (self != 0)
                    {
                        self->unk00 = (s32)D_157600;

                        if (self != 0)
                        {
                            self->unk00 = (s32)D_1575F0;
                        }
                    }
                }
            }
        }

        if (free_memory > 0)
        {
            operator delete(self);
        }
    }

    return self;
}
