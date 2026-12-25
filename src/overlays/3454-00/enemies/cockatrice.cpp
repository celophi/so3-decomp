#include "overlays/3454-00/enemies/cockatrice.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/characters/base_polygon.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/enemy_character.h"
#include "overlays/3454-00/characters/enemy_character_common.h"
#include "overlays/3454-00/characters/enemy_plan.h"
#include "overlays/3454-00/effects/breath_object.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/effect_owner.h"
#include "overlays/3454-00/effects/general_flight_object.h"
#include "overlays/3454-00/effects/multi_wave_object.h"
#include "overlays/3454-00/effects/status_effect.h"
#include "overlays/3454-00/interface/camera_motion.h"
#include "overlays/3454-00/interface/effect_manager.h"
#include "overlays/3454-00/system/battle_setup.h"

/**
 * @brief Note that the rock has reached the ground.
 * @param self Rock.
 */
void land_rockfall(BattleCockatriceRockfall* self)
{
    self->has_landed = 1;
    self->has_ended = 1;
}

struct Battle32F3B0Object6
{
    u8 unk00[0x40];
    FieldVec4A unk40;
    u8 unk50[0x8];
    Battle32F3B0Object2* unk58;
    u8 unk5c[0x4];
    FieldVec4A unk60;
    u8 unk70[0x20];
    FieldVec4A unk90;
    u8 unka0[0x38];
    s32 unkd8;
    u8 unkdc[0x8];
    u8 unke4;
    u8 unke5[0xC3];
    float unk1a8;
    u8 unk1ac[0x31];
    u8 unk1dd;
    u8 unk1de[0x42];
    FieldVec4A unk220;
    u8 unk230[0x74];
    float unk2a4;
    u8 unk2a8[0xC];
    u8 unk2b4;
    u8 unk2b5[0x1B];
    u8 unk2d0;
    u8 unk2d1[0xF];
    FieldVec4A unk2e0;
};

struct Battle32F3B0Object2
{
    u8 unk00[0x9C];
    float unk9c;
    u8 unka0[0xC];
    float unkac;
    u8 unkb0[0xC];
    float unkbc;
};

struct Battle32F3B0Object5
{
    u8 unk00[0x938];
    s32 unk938;
};

void set_model_render_mode(Battle270480Object4* self, u8 value);

struct Battle32F3B0Layer
{
    FieldVec4A size;
    FieldVec4A end_size;
    u8 unk20[0x10];
    float unk30;
    float unk34;
    float unk38;
    s32 unk3c;
    u8 unk40[0x4];
    u32 color;
    u8 unk48[0x8];
};

struct Battle32F3B0Particles
{
    Battle32F3B0Layer layers[2];
    FieldVec4A position;
    s32 unkb0;
    s16 unkb4;
    s32 unkb8;
    s32 unkbc;
};

/** @brief Keep the rotation of the rock, show dust when it lands and fade it out. */
void BattleCockatriceRockfall::update()
{
    Battle32F3B0Object6* self = (Battle32F3B0Object6*)this;

    if (has_missing_bits(g_battle->status->pause_flags, self->unke4) || g_battle->status->phase >= 9)
    {
        return;
    }

    func_003C9480((Battle3C9480Object4*)self);
    self->unk90 = self->unk2e0;

    if (self->unk1dd == 0)
    {
        FieldVec4A position;
        FieldVec4A movement;
        position = self->unk60;
        movement = self->unk220;
        vu0_step_point_xyz(&position, &movement, D_1B6688);

        if (!self->unk2b4)
        {
            if (self->unkd8 != 0)
            {
                // TODO: The branch only matches with a store in front of the return; this one is a guess.
                bool waiting = true;
                return;
            }

            if (self->unk2d0 != 0)
            {
                self->unk2b4 = 1;
                self->unk220.x = 0.001f;
                self->unk220.y = 0.001f;
                self->unk220.z = 0.001f;
                set_model_render_mode((Battle270480Object4*)self, 2);
                func_003BCBE0((Battle3BCBE0Object2*)(g_battle->app->unkf0), (Battle3BCBE0Object3*)&self->unk60, 0, 20.0f);
                Battle32F3B0Object2* emitter = self->unk58;
                FieldVec4A center;
                FieldVec4A size;
                FieldVec4A end_size;
                center.x = emitter->unk9c;
                center.y = emitter->unkac;
                center.z = emitter->unkbc;
                center.w = 1.0f;
                clear_vector((LibVector4*)&size);
                clear_vector((LibVector4*)&end_size);
                size.x = size.y = 500.0f;
                end_size.x = end_size.y = 1000.0f;
                Battle32F3B0Particles particles;
                Battle32F3B0Layer* layer = particles.layers;
                layer->unk30 = -400.0f;
                layer->unk34 = -250.0f;
                layer->unk38 = 50.0f;
                layer->unk3c = 0;
                layer->color = 0x6000A0FF;
                layer->size = size;
                layer->end_size = end_size;
                layer++;
                layer->unk30 = -400.0f;
                layer->unk34 = -250.0f;
                layer->unk38 = 0.0f;
                layer->unk3c = 0;
                layer->color = 0xA0FF;
                size.x = size.y = 500.0f;
                end_size.x = end_size.y = 1000.0f;
                layer->size = size;
                layer->end_size = end_size;
                particles.position = center;
                particles.position.y = -15.0f;
                particles.unkb0 = 0x24;
                particles.unkb4 = -1;
                particles.unkb8 = 0;
                particles.unkbc = 0;

                Battle32F3B0Object5* dust_wave = (Battle32F3B0Object5*)battle_create_multi_wave((Battle39FAD0Object6*)&particles, 1, 0);

                if (dust_wave != 0)
                {
                    dust_wave->unk938 = 1;
                }
            }
        }
        else
        {
            float ticks = self->unk1a8 + D_1B6688;
            float alpha = 1.0f - self->unk2a4 * ticks;

            if (alpha < 0.5f && alpha <= 0.0f)
            {
                alpha = 0.0f;
                finish_model_flight((Battle3C9360Object6*)self);
            }

            self->unk1a8 = ticks;
            FieldVec4A color;
            color = self->unk40;
            color.w = alpha;
            battle_effect_body_set_color((Battle270810Object6*)self, &color);
        }
    }
    else
    {
        finish_model_flight((Battle3C9360Object6*)self);
    }
}

class Battle32F6D0Object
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

    virtual s32 func_slot50(s32 value0, s32 value1, s32 value2);

    u8 unk04[0x5C];
    FieldVec4A unk60;
    u8 unk70[0x60];
    s32 unkd0;
    s32 unkd4;
    s32 unkd8;
    s32 unkdc;
    u8 unke0[0x10];
    FieldVec4A unkf0;
    u8 unk100[0x74];
    s32 unk174;
    Battle32F6D0Object5* unk178;
    u8 unk17c[0x1C];
    s32 unk198;
    s32 unk19c;
    u8 unk1a0[0x3A];
    s8 unk1da;
    u8 unk1db[0x7];
    s8 unk1e2;
    u8 unk1e3[0x3D];
    FieldVec4A unk220;
    u8 unk230[0x85];
    s8 unk2b5;
    u8 unk2b6[0xA];
    s32 unk2c0;
    u8 unk2c4[0xC];
    s8 unk2d0;
    u8 unk2d1[0xF];
    FieldVec4A unk2e0;
};

struct Battle32F6D0Object5
{
    u8 unk00[0x561];
    u8 unk561;
    u8 unk562[0x626];
    s32 unkb88;
    u8 unkb8c[0x134];
    u8 unkcc0[1];
};

class Battle32F6D0Object3
{
public:
    u8 unk00[0x18];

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
};

struct Battle32F6D0Object7
{
    FieldVec4A unk00;
};

struct Battle32F6D0Object8
{
    FieldVec4A unk00;
};

struct Battle32F6D0Object9
{
    FieldVec4A unk00;
};

struct Battle32F6D0Object6
{
    s32 unk00;
    s32 unk04;
};

s32 func_00100AC0(u32 value0, s32 value1);

float func_004CE4C0(void* object0, const void* object1);

/**
 * @brief Drop a rock.
 * @param self Enemy.
 * @param files Record numbers of the model and the shape.
 * @param position Start of the rock.
 * @param direction Direction of the fall.
 * @param velocity Velocity.
 */
void drop_cockatrice_rock(Battle32F6D0Object5* self, Battle32F6D0Object6* files, Battle32F6D0Object7* position, Battle32F6D0Object8* direction,
                          Battle32F6D0Object9* velocity)
{
    FieldVec4A rotation;
    Battle32F6D0Object* rock = (Battle32F6D0Object*)new (0) BattleCockatriceRockfall;

    if (rock != 0)
    {
        rock->unk174 = self->unkb88;
        rock->unk178 = self;
        ((Battle32F6D0Object3*)&rock->unkd0)->func_slot2C();
        u8 part = self->unk561;
        rock->unk198 = 1;
        rock->unk19c = part;
        rock->unk2b5 = 1;
        rock->unk1da = 1;
        set_flight_homing((Battle3C9A30Object*)&rock->unk220, 0, 0, 0.0f);
        rock->unk60 = position->unk00;
        rock->unkf0 = direction->unk00;
        rock->unk1e2 = 0;
        rock->unk220 = velocity->unk00;
        rock->unkd8 = 0;
        rock->unkdc = 0;
        set_hit_flash((Battle3B4160Object*)&rock->unkd0, 0x12, 0);
        func_004CE4C0(&rotation,
                      &FieldVec4A(6.2831855f * battle_random_fraction(), 6.2831855f * battle_random_fraction(), 6.2831855f * battle_random_fraction(), 1.0f));
        void* records = self->unkcc0;
        rock->unk2e0 = rotation;
        s32 record_entry = battle_get_indexed_entry((BattleIndexedData*)records, files->unk04);
        s32 record_entry2 = battle_copy_aligned(record_entry, battle_get_indexed_entry((BattleIndexedData*)records, files->unk04 + 1) - record_entry);
        bool has_failed = 1;

        if (record_entry2 != 0 && rock->func_slot50(battle_get_indexed_entry((BattleIndexedData*)records, files->unk00), record_entry2, 1) != 0)
        {
            s32 slot = battle_add_effect((Battle243E90Object3*)(g_battle->app->effects), rock, 1, 2);

            if (slot >= 0)
            {
                has_failed = 0;
                rock->unkd0 = 2;
                rock->unkd4 = slot;
            }
        }

        if (has_failed)
        {
            rock->func_slot10();
            func_00121FE0(0);
        }
    }
}

struct Battle32FA80Object3
{
    u8 unk00[0xB8];
    s32 unkb8;
    u8 unkbc[0x68];
    BattleCockatriceActor* unk124;
    s32 unk128;
    s32 unk12c;
    u8 unk130[0x38];
};

// TODO: this one only matches with copy propagation off; I haven't worked out what the original did.
#pragma push
#pragma opt_propagation off
/** @brief Run skill 2: breathe for a random time. */
void BattleCockatriceActor::update_skill_2()
{
    float marker;
    Battle32FA80Object3 settings;
    BattleBreathObject* breath;

    if (g_battle->status->phase >= 5)
    {
        BattleBreathObject* breath2 = this->breath;

        if (breath2 != 0)
        {
            breath2->stop();
            this->breath = 0;
        }

        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        get_motion_marker(&part_set, &marker);

        if (!(marker < 3.0f))
        {
            set_motion_repeat(&part_set, 1);
            breath_time = 60.0f + 60.0f * battle_random_fraction();
            s32 joint = (s32)control_joint3;

            if (joint != 0)
            {
                breath = (BattleBreathObject*)&effect_records;
                memcpy(&settings, (void*)battle_get_indexed_entry((BattleIndexedData*)breath, 0x17), 0x160);
                settings.unkb8 = battle_get_indexed_entry((BattleIndexedData*)breath, 0x16);
                settings.unk12c = 0x13;
                settings.unk128 = 1;
                settings.unk124 = this;
                this->breath = battle_create_breath(this, &settings, joint, 1, 1, 300.0f);

                if (this->breath != 0)
                {
                    start_breath_sequencer((Battle3B6630Object*)this->breath, (void*)battle_get_indexed_entry((BattleIndexedData*)breath, 0x1A));
                }
            }

            action_step++;
        }

        break;
    case 1:
        float ticks = action_timer + g_frame_ticks;
        action_timer = ticks;

        if (!(ticks < breath_time))
        {
            set_motion_repeat(&part_set, 0);
            breath = this->breath;

            if (breath != 0)
            {
                breath->stop();
                this->breath = 0;
            }

            action_step++;
        }

        break;
    }

    battle_enemy_update_action(this);
}
#pragma pop

struct Battle32FCC0Object5
{
    u8 unk00[0x90];
    u8 unk90[352];
    u8 unk1f0[124];
    Battle32FCC0Object3* unk26c;
    u8 unk270[0x2F1];
    u8 unk561;
    u8 unk562[0xE];
    u8 unk570;
    u8 unk571[0x687];
    Battle32FCC0Object2* unkbf8[1];
};

struct Battle32FCC0Object2
{
    u8 unk00[0x20];
    Battle328270Entry unk20[1];
};

class Battle32FCC0Object3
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

    u8 unk04[0x5D];
    u8 unk61;
    u8 unk62[0x3A];
    float unk9c;
    u8 unka0[0xC];
    float unkac;
    u8 unkb0[0xC];
    float unkbc;
};

struct Battle32FCC0Object4
{
    u8 unk00[0x50];
    void* unk50;
    u8 unk54[0x2E8];
    s32 unk33c;
    u8 unk340[0x6A];
    s8 unk3aa;
};

/**
 * @brief Look up one of the attack's six timing entries.
 * @param data Attack data.
 * @param index Entry to look up.
 * @return The entry, or null for an index out of range.
 */
static inline Battle328270Entry* get_entry(Battle32FCC0Object2* timing, s32 index)
{
    if (index < 0 || index >= 6)
    {
        return 0;
    }

    return &timing->unk20[index];
}

/** @brief Run skill 1: three attacks from a joint. */
void BattleCockatriceActor::update_skill_1()
{
    FieldVec4A joint_position;
    Battle32FCC0Object5* self = (Battle32FCC0Object5*)this;

    if (g_battle->status->phase >= 5)
    {
        self->unk570 = 100;
    }

    u8 step = self->unk570;

    switch (step)
    {
    case 0:
    case 1:
    case 2:
        Battle328270Entry* timing = get_entry(self->unkbf8[self->unk561], step + 1);

        if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < (float)(u32)timing->unk02))
        {
            Battle32FCC0Object3* control_joint4 = self->unk26c;

            if (control_joint4->unk61 == 0)
            {
                control_joint4->func_slot60();
            }

            joint_position.x = control_joint4->unk9c;
            joint_position.y = control_joint4->unkac;
            joint_position.z = control_joint4->unkbc;
            joint_position.w = 1.0f;
            Battle32FCC0Object4* attack =
                (Battle32FCC0Object4*)battle_enemy_create_attack((BattleEnemyActor*)self, (Battle27BF90Object6*)D_3E2600, 4,
                                                                 (Battle27BF90Object7*)&joint_position, (Battle27BF90Object8*)self->unk90, 0, 0, 20.0f);

            if (attack != 0)
            {
                attack->unk3aa = 1;
                attack->unk33c = func_00473390(attack->unk50, D_3E3870);
            }

            self->unk570++;
        }

        break;
    }

    battle_enemy_update_action((BattleEnemyActor*)self);
}

struct Battle32FE70Object3
{
    u8 unk00[0x9C];
    float unk9c;
    u8 unka0[0xC];
    float unkac;
    u8 unkb0[0xC];
    float unkbc;
};

struct Battle32FE70Layer
{
    FieldVec4A size;
    FieldVec4A end_size;
    u8 unk20[0x10];
    float unk30;
    float unk34;
    float unk38;
    s32 unk3c;
    u8 unk40[0x4];
    u32 color;
    u8 unk48[0x8];
};

struct Battle32FE70Particles
{
    Battle32FE70Layer layers[2];
    FieldVec4A position;
    s32 unkb0;
    s16 unkb4;
    s32 unkb8;
    s32 unkbc;
};

/**
 * @brief Measure how far the attack's object is from another one.
 * @param self The attack.
 * @param target Object to measure to.
 * @return Horizontal and vertical distance between the two positions.
 */
static inline float get_target_distance(BattleCockatriceActor* self, BattleActor* opponent)
{
    FieldVec4A out;
    vu0_link_distance(&self->position, &opponent->position, &out);
    return out.x;
}

/**
 * @brief Pick a random number between two limits.
 * @param low Lower limit.
 * @param high Upper limit.
 * @return A number between the two.
 */
static inline float random_between(float low, float high)
{
    return low + ee_abs(high - low) * func_0010C8E0();
}

/** @brief Run the attacks. The long one drops 12 to 15 rocks around the enemy, one of them on a near target. */
void BattleCockatriceActor::update_attack()
{
    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    s32 action = this->action;

    if (action == 6)
    {
        switch (action_step)
        {
        case 0:
            BattleActionTiming* timing = (BattleActionTiming*)((s32)action_data[action] + 0x28);

            if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < (float)(u32)timing->start_frame))
            {
                start_battle_camera_shake_at(g_battle->app->camera, D_3E2630, (Battle249560Object*)sound_emitter, 30.0f, 0.0f);
                Battle32FE70Object3* emitter = (Battle32FE70Object3*)sound_emitter;
                FieldVec4A center;
                FieldVec4A size;
                FieldVec4A end_size;
                center.x = emitter->unk9c;
                center.y = emitter->unkac;
                center.z = emitter->unkbc;
                center.w = 1.0f;
                clear_vector((LibVector4*)&size);
                clear_vector((LibVector4*)&end_size);
                size.x = size.y = 500.0f;
                end_size.x = end_size.y = 1000.0f;
                Battle32FE70Particles particles;
                Battle32FE70Layer* layer = particles.layers;
                layer->unk30 = -400.0f;
                layer->unk34 = -250.0f;
                layer->unk38 = 200.0f;
                layer->unk3c = 0;
                layer->color = 0x80808080;
                layer->size = size;
                layer->end_size = end_size;
                layer++;
                layer->unk30 = -400.0f;
                layer->unk34 = -250.0f;
                layer->unk38 = 0.0f;
                layer->unk3c = 0;
                layer->color = 0;
                size.x = size.y = 500.0f;
                end_size.x = end_size.y = 1000.0f;
                layer->size = size;
                layer->end_size = end_size;
                particles.position = center;
                particles.position.y = -15.0f;
                particles.unkb0 = 0x24;
                particles.unkb4 = -1;
                particles.unkb8 = 0;
                particles.unkbc = 0;
                (s32) battle_create_multi_wave((Battle39FAD0Object6*)&particles, 1, 0);
                FieldVec4A sine_cosine;
                FieldVec4A angles;
                clear_vector((LibVector4*)&angles);
                angles.y = 1.0f;
                const FieldVec4A* origin = &this->position;
                s32 rock_count = func_0010CAA0(4) + 0xC;

                for (s32 i = 0; i < rock_count; i++)
                {
                    func_004CC2D0(6.2831855f * func_0010C8E0(), &sine_cosine);

                    if (i != rock_count - 1 || this->target == 0 || !(get_target_distance(this, this->target) <= 600.0f))
                    {
                        float roll = random_between(200.0f, 600.0f);
                        sine_cosine.y = 0.0f;
                        sine_cosine.x = roll * sine_cosine.w;
                        sine_cosine.z *= roll;
                        sine_cosine.x += origin->x;
                        sine_cosine.y += origin->y;
                        sine_cosine.z += origin->z;
                        sine_cosine.w = origin->w;
                    }
                    else
                    {
                        sine_cosine = this->target->position;
                    }

                    float height = random_between(800.0f, 1200.0f);
                    sine_cosine.y -= height;
                    sine_cosine.w = 1.0f;
                    drop_cockatrice_rock((Battle32F6D0Object5*)this, (Battle32F6D0Object6*)D_3E2610, (Battle32F6D0Object7*)&sine_cosine,
                                         (Battle32F6D0Object8*)&angles, (Battle32F6D0Object9*)D_3E2620);
                }

                action_step++;
            }

            break;
        }
    }

    battle_enemy_update_action(this);
}

struct WordSetterOwnertext_00330240
{
    u8 unk00[0x2FDC];
    u32 unk2fdc;
};

/**
 * @brief End the breath.
 * @param new_state State that starts.
 * @param previous_state State that ended.
 */
void BattleCockatriceActor::on_state_change(u8 new_state, u8 previous_state)
{
    if ((previous_state & 0xFF) == 0xC)
    {
        BattleBreathObject* breath = this->breath;

        if (breath != 0)
        {
            breath->stop();
            this->breath = 0;
        }
    }

    reset_enemy_plan_on_state_change((BattleEnemyActor*)(Obj27E060*)this, new_state, previous_state);
}

/** @brief Pick the variant from the character number. */
void BattleCockatriceActor::on_model_created()
{
    switch (record->character_id)
    {
    case 0x53:
        variant = 0;
        break;
    case 470:
        variant = 1;
        break;
    case 0x1D7:
        variant = 2;
        break;
    case 0x1D8:
        variant = 3;
        break;
    case 0x1D9:
        variant = 4;
        break;
    }

    find_model_joints((Battle2A1390Object4*)this);
}
