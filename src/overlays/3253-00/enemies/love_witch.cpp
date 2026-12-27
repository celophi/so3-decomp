#include "overlays/3253-00/enemies/love_witch.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_effect_body.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/battle_flight.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/enemy_character.h"
#include "overlays/3253-00/characters/enemy_character_common.h"
#include "overlays/3253-00/characters/enemy_plan.h"
#include "overlays/3253-00/characters/vibration_sound_sequencer.h"
#include "overlays/3253-00/effects/base_polygon_object.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/effects/general_flight_object.h"
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3253-00/system/battle_setup.h"
#include "overlays/3253-00/enemies/flight_inlines.h"
#include "overlays/lib/quaternion.h"

class Battle346700Object5;
extern u8 D_3E5910[];

struct Battle346690Object
{
    u8 unk00[0x298];
    s32 unk298;
    float unk29c;
    u8 unk2a0[0x1B0];
    FieldVec4A unk460;
    u8 unk470[0x88];
    s8 unk4f8;
    u8 unk4f9[0x3];
    s8 unk4fc;
    u8 unk4fd[0x33];
    s32 unk530;
    s32 unk534;
};

/**
 * @brief Stop the attack where it reaches the ground.
 * @param self Attack.
 */
void stop_love_witch_attack_on_ground(Battle346690Object* self)
{
    ((BattleActor*)self)->loop_motion_section(0, 1, 1, 0);
    self->unk298 = 2;
    self->unk29c = 10.0f;
    s32 zero = 0;
    s32 zero2 = 0;
    s32 zero3 = 0;
    s32 zero4 = 0;
    self->unk460 = zero;
    self->unk4f8 = 0;
    self->unk530 = 0;
    self->unk534 = 0;
}

class Battle346700Object5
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

    virtual float func_slot34(s32 value0);

    u8 unk04[0x2C];
    FieldVec4A unk30;
};

struct Battle346700Object4
{
    u8 unk00[0x10];
};

/** @brief Turn the star, keep its node free of the parent's rotation and let the attack fall. */
void BattleLoveWitchAttack::update()
{
    BattleLoveWitchAttack* self = (BattleLoveWitchAttack*)this;
    FieldVec4A facing_matrix[4];
    Battle346700Object4 rotation;
    FieldVec4A direction;
    void* parent_matrix;

    if (has_missing_bits(g_battle->status->pause_flags, self->effect_pause_mask) || g_battle->status->phase >= 9)
    {
        return;
    }

    ((BattleGeneralFlight*)self)->BattleGeneralFlight::update();
    LibTransform* facing_node = (LibTransform*)self->facing_node;

    if (facing_node != 0)
    {
        if (facing_node->matrix_ready == 0)
        {
            facing_node->update_transform_matrix();
        }

        LibTransform* facing_node2 = (LibTransform*)self->facing_node;
        LibTransform* parent = (LibTransform*)facing_node2->parent_transform;

        if (parent == 0)
        {
            parent_matrix = 0;
        }
        else
        {
            if (parent->matrix_ready == 0)
            {
                parent->update_transform_matrix();

                if (((LibTransform*)facing_node2->parent_transform)->unk51 != 0)
                {
                    facing_node2->transform_dirty = 1;
                }
            }

            parent_matrix = (u8*)&((LibTransform*)facing_node2->parent_transform)->base_transform;
        }

        vu0_start_microprogram_2d0_vf1_vf4(parent_matrix);
        vu0_wait_microprogram();
        vu0_store_vf1_vf4(facing_matrix);
        lib_matrix_to_quaternion((FieldVec4B*)&rotation, (LibMatrix44Value*)facing_matrix);
        ((LibTransform*)self->facing_node)->copy_orientation((const LibVector4*)((s32)&rotation));
        ((LibTransform*)self->facing_node)->update_transform_matrix();
    }

    if ((Battle346700Object5*)self->star_node != 0)
    {
        direction = ((Battle346700Object5*)self->star_node)->unk30;
        lib_quaternion_multiply_assign(*(FieldVec4B*)(&direction), *(const FieldVec4B*)(&self->spin_rotation));
        lib_normalize_quaternion((FieldVec4B*)&direction);
        ((Battle346700Object5*)self->star_node)->func_slot34((s32)&direction);
    }

    FieldVec4A position = self->position;
    position.y += self->vertical_speed;
    self->position = position;
    self->vertical_speed += self->vertical_acceleration * g_frame_ticks;
}

/** @brief Run skill 2: attack. */
void BattleLoveWitchActor::update_skill_2()
{
    u8 next_step;

    if (g_battle->status->phase >= 5)
    {
        attack.object = 0;
        action_step = 100;
    }

    u8 step = action_step;

    switch (step)
    {
    case 0:
        attack.object = (BattleGeneralAttack*)enemy_create_attack((Battle27BF90Object6*)D_3E5910, 4, (Battle27BF90Object7*)&position, 0,
                                                                         (s32)model, (Battle27BF90Object9*)&attack.slot, 30.0f);

        void* effect = (void*)(s32)attack.get();

        if (is_other_object(effect, 0) != 0)
        {
            ((BattleGeneralAttack*)effect)->start_effect_sequencer((void*)battle_get_indexed_entry(&effect_records, 30), 0);
        }

        next_step = action_step + 1;
        action_step = next_step;
        break;
    case 1:
        BattleActionTiming* timing = &action_data[action]->timings[0];
        float frame = motion_player.get_frame();
        u16 start_frame = timing->start_frame;
        float hit_frame = (float)(u32)start_frame;

        if (!(frame <= hit_frame))
        {
            attack.object = 0;
            next_step = action_step + 1;
            action_step = next_step;
            break;
        }

        break;
    }

    enemy_update_action();
}

class BattleActor;
class BattleGeneralAttack;
struct BattleIndexedData;
class LibTransform;

class BattleEnemyActor;
struct BattleMotionPlayer;

class Battle346AD0Object3;
class Battle347410Object3;
extern s32 D_3E58F0[];
extern s32 D_3E58F4[];
extern s32 D_3E58F8[];
extern s32 D_3E5900[];
extern s32 D_3E5904[];
extern s32 D_3E5908[];
extern const char g_star00_text[];
extern const char g_star_text[];

struct Battle346AD0Ref
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    Battle346AD0Object3* unk0c;
};

struct Battle346AD0Object5
{
    u8 unk00[0x1F0];
    u8 unk1f0[120];
    LibTransform* unk268;
    u8 unk26c[0x2FE];
    u8 unk561;
    u8 unk562[0xE];
    u8 unk570;
    u8 unk571[0x106];
    float unk678;
    u8 unk67c[0x504];
    s32 unkb88;
    u8 unkb8c[0x6C];
    s32 unkbf8[50];
    u8 unkcc0_old[0x10];
    u8 unkcc0[8932];
    Battle346AD0Ref unk2fa4[4];
    s32 unk2fe4;
};

struct Battle346AD0Object2
{
    u8 unk00[0x2];
    u16 unk02;
};

class Battle346AD0Object3
{
public:
    virtual void func_slot08(s32 value0);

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

    virtual s32 func_slot54(s32 value0, s32 value1, s32 value2, s32 value3);

    u8 unk04[0x4C];
    void* unk50;
    u8 unk54[0xC];
    FieldVec4A unk60;
    u8 unk70[0x220];
    s32 unk290;
    s32 unk294;
    s32 unk298;
    s32 unk29c;
    u8 unk2a0[0x8];
    s32 unk2a8;
    u8 unk2ac[0x4];
    FieldVec4A unk2b0;
    u8 unk2c0[0x74];
    s32 unk334;
    Battle346AD0Object5* unk338;
    u8 unk33c[0x1C];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0x2E];
    s8 unk39a;
    u8 unk39b[0x7];
    s8 unk3a2;
    u8 unk3a3[0xB9];
    FieldVec4A unk460;
    u8 unk470[0x74];
    s32 unk4e4;
    u8 unk4e8[0xD];
    s8 unk4f5;
    u8 unk4f6[0x2];
    s8 unk4f8;
    u8 unk4f9[0x7];
    s32 unk500;
    u8 unk504[0xC];
    s32 unk510;
    s32 unk514;
    u8 unk518[0x8];
    FieldVec4A unk520;
    s32 unk530;
    s32 unk534;
};

class Battle346AD0Object4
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

struct Battle346AD0Object6
{
    u8 unk00[0x4];
    u16 unk04;
};

/** @brief Run skill 1: let four stars circle the enemy, then send them at the opponents. */
void BattleLoveWitchActor::update_skill_1()
{
    Battle346AD0Object5* self = (Battle346AD0Object5*)this;
    FieldVec4A joint_position;
    FieldVec4A sine_cosine;
    FieldVec4A sine_cosine2;
    FieldVec4A angles3;

    if (g_battle->status->phase >= 5)
    {
        self->unk570 = 100;
    }

    switch (self->unk570)
    {
    case 0:
    {
        Battle346AD0Object2* timing = (Battle346AD0Object2*)(self->unkbf8[self->unk561] + 0x20);

        if (!(((BattleEffectBody*)self)->motion_player.get_frame() <= (float)(u32)timing->unk02))
        {
            void* names = self->unkcc0;

            for (s32 i = 0; i < 4; i++)
            {
                Battle346AD0Object3* effect = (Battle346AD0Object3*)new (256, g_love_witch_cpp_name) BattleLoveWitchAttack;
                s32 slot2 = -1;
                s32 serial = -1;

                if (effect != 0)
                {
                    effect->unk334 = self->unkb88;
                    effect->unk338 = self;
                    ((Battle346AD0Object4*)&effect->unk290)->func_slot2C();
                    s32 slot = self->unk561;
                    effect->unk358 = 1;
                    effect->unk35c = slot;
                    init_flight_homing((FlightHoming*)&effect->unk460, 0, 0, 0.0f);
                    effect->unk4f5 = 1;
                    effect->unk298 = 0;
                    effect->unk29c = 0;
                    LibTransform* bone = self->unk268;

                    if (bone == 0)
                    {
                        debug_report_error(269, g_love_witch_cpp_name, 0x18A89, 0, 0, 0, 0);
                    }

                    if (bone->matrix_ready == 0)
                    {
                        bone->update_transform_matrix();
                    }

                    joint_position.x = bone->transform.m[0][3];
                    joint_position.y = bone->transform.m[1][3];
                    joint_position.z = bone->transform.m[2][3];
                    joint_position.w = 1.0f;
                    lib_compute_sine_cosine_pair_degree9(0.017453292f * (90.0f * i), (LibVector4*)&sine_cosine);
                    sine_cosine.x = 50.0f * sine_cosine.w;
                    sine_cosine.y = 0.0f;
                    sine_cosine.z *= 50.0f;
                    sine_cosine.w = 0.0f;
                    joint_position.x += sine_cosine.x;
                    joint_position.y += sine_cosine.y;
                    joint_position.z += sine_cosine.z;
                    joint_position.w = sine_cosine.w;
                    effect->unk60 = joint_position;
                    set_vector((LibVector4*)&sine_cosine, 0.0f, 0.0f, 1.0f, 0.0f);
                    effect->unk2b0 = sine_cosine;
                    effect->unk3a2 = 0;
                    self->unk678 = 0.0f;
                    set_vector((LibVector4*)&angles3, 0.0f, 0.0f, 0.0f, 0.0f);
                    effect->unk460 = angles3;
                    s32 record_entry = battle_get_indexed_entry((BattleIndexedData*)names, D_3E5908[0]);
                    record_entry = battle_copy_aligned(record_entry, battle_get_indexed_entry((BattleIndexedData*)names, D_3E5908[0] + 1) - record_entry);
                    bool has_failed = 1;

                    if (record_entry != 0)
                    {
                        if (effect->func_slot54(battle_get_indexed_entry((BattleIndexedData*)names, D_3E5900[0]),
                                                battle_get_indexed_entry((BattleIndexedData*)names, D_3E5904[0]), record_entry, 1) != 0)
                        {
                            BattleEffectManager* pool = g_battle->app->effects;
                            slot2 = pool->add(effect, 1, 2);

                            if (slot2 >= 0)
                            {
                                serial = pool->get_serial(2, slot2);
                                effect->unk510 = (s32)lib_find_named_entry((const LibEntryManager*)effect->unk50, g_dummy_box00_text_2);
                                FieldVec4A angles;
                                angles.x = 0.0f;
                                angles.y = 0.05235988f;
                                angles.z = 0.0f;
                                angles.w = 1.0f;
                                lib_quaternion_from_euler((FieldVec4B*)&effect->unk520, (const float*)&angles);
                                effect->unk514 = (s32)lib_find_named_entry((const LibEntryManager*)effect->unk50, g_star00_text);
                                ((BattleActor*)effect)->loop_motion_section(0xFFFF, 1, 1, 0);
                                effect->unk39a = 1;
                                effect->unk290 = 2;
                                effect->unk294 = slot2;
                                effect->unk4f8 = 0;
                                effect->unk4e4 = 0x3D888889;
                                has_failed = 0;
                            }
                        }
                    }

                    if (has_failed)
                    {
                        if (effect != 0)
                        {
                            effect->func_slot08(1);
                        }

                        effect = 0;
                        FlushCache(0);
                    }

                    if (effect == 0)
                    {
                        battle_show_debug_text(new (317, g_love_witch_cpp_name) BattleDebugText, g_love_witch_special_attack_text);
                    }
                }

                self->unk2fa4[i].unk00 = slot2;
                self->unk2fa4[i].unk04 = serial;
                self->unk2fa4[i].unk08 = 2;
                self->unk2fa4[i].unk0c = effect;
                self->unk2fa4[i].unk0c = effect;
            }

            self->unk2fe4 = (s32)((BattleEnemyActor*)self)->start_actor_sequencer((void*)battle_get_indexed_entry((BattleIndexedData*)names, 0x1D));
            self->unk570++;
        }

        break;
    }
    case 1:
    {
        Battle346AD0Object6* timing2 = (Battle346AD0Object6*)(self->unkbf8[self->unk561] + 0x20);

        if (!(((BattleEffectBody*)self)->motion_player.get_frame() <= (float)(u32)timing2->unk04))
        {
            for (s32 i = 0; i < 4; i++)
            {
                if (g_battle->app->effects->is_loaded(self->unk2fa4[i].unk08, self->unk2fa4[i].unk00,
                                            self->unk2fa4[i].unk04) == 0)
                {
                    self->unk2fa4[i].unk00 = -1;
                    self->unk2fa4[i].unk04 = -1;
                    self->unk2fa4[i].unk08 = -1;
                    self->unk2fa4[i].unk0c = 0;
                }

                if (is_other_object(self->unk2fa4[i].unk0c, 0) != 0)
                {
                    FieldVec4A spin_velocity;
                    FieldVec4A angles2;
                    spin_velocity.x = 20.0f;
                    spin_velocity.y = 0.0f;
                    spin_velocity.z = 20.0f;
                    spin_velocity.w = 0.0f;
                    self->unk2fa4[i].unk0c->unk460 = spin_velocity;
                    self->unk2fa4[i].unk0c->unk4f8 = 1;
                    Battle346AD0Object3* star = self->unk2fa4[i].unk0c;
                    star->unk298 = 1;
                    star->unk29c = 0x44BB8000;
                    angles2.x = 0.17453292f;
                    angles2.y = -0.008726646f;
                    angles2.z = 0.05235988f;
                    angles2.w = 1.0f;
                    // TODO: My guess is that the turn speeds came from a call that returned a reference, a plain argument is read differently.
                    init_flight_homing((FlightHoming*)&self->unk2fa4[i].unk0c->unk460, 2, *(const FieldVec4A*)&angles2, 65535.0f);
                    self->unk2fa4[i].unk0c = 0;
                }
            }

            BattleSequencer* sequencer = (BattleSequencer*)self->unk2fe4;

            if (sequencer != 0)
            {
                g_battle->app->sequencers->schedule_release(sequencer, 60);
                self->unk2fe4 = 0;
            }

            self->unk570++;
        }
        else
        {
            LibTransform* bone2 = self->unk268;

            if (bone2 == 0)
            {
                debug_report_error(351, g_love_witch_cpp_name, 0x18A89, 0, 0, 0, 0);
            }

            if (bone2->matrix_ready == 0)
            {
                bone2->update_transform_matrix();
            }

            float angle;
            float x = bone2->transform.m[0][3];
            float y = bone2->transform.m[1][3];
            float z = bone2->transform.m[2][3];
            self->unk678 += 0.06981317f;
            angle = self->unk678;

            for (s32 i = 0; i < 4; i++)
            {
                if (g_battle->app->effects->is_loaded(self->unk2fa4[i].unk08, self->unk2fa4[i].unk00,
                                            self->unk2fa4[i].unk04) == 0)
                {
                    self->unk2fa4[i].unk00 = -1;
                    self->unk2fa4[i].unk04 = -1;
                    self->unk2fa4[i].unk08 = -1;
                    self->unk2fa4[i].unk0c = 0;
                }

                if (is_other_object(self->unk2fa4[i].unk0c, 0) != 0)
                {
                    lib_compute_sine_cosine_pair_degree9(angle, (LibVector4*)&sine_cosine2);
                    sine_cosine2.x = sine_cosine2.w;
                    sine_cosine2.y = 0.0f;
                    sine_cosine2.w = 0.0f;
                    Battle346AD0Object3* star2 = self->unk2fa4[i].unk0c;
                    star2->unk2b0 = sine_cosine2;
                    star2->unk3a2 = 0;
                    sine_cosine2.x *= 50.0f;
                    sine_cosine2.z *= 50.0f;
                    sine_cosine2.x += x;
                    sine_cosine2.y += y;
                    sine_cosine2.z += z;
                    sine_cosine2.w = 1.0f;
                    self->unk2fa4[i].unk0c->unk60 = sine_cosine2;
                }

                angle += 1.5707964f;
            }
        }

        break;
    }
    }

    ((BattleEnemyActor*)self)->enemy_update_action();
}

/** @brief Destroy the object. */
BattleLoveWitchAttack::~BattleLoveWitchAttack()
{
}

class Battle347410Object3
{
public:
    virtual void func_slot08(s32 value0);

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

    virtual s32 func_slot54(s32 value0, s32 value1, s32 value2, s32 value3);

    u8 unk04[0x4C];
    void* unk50;
    u8 unk54[0x8];
    LibTransform* unk58;
    FieldVec4A unk60;
    u8 unk70[0x220];
    s32 unk290;
    s32 unk294;
    s32 unk298;
    s32 unk29c;
    u8 unk2a0[0x8];
    s32 unk2a8;
    u8 unk2ac[0x4];
    FieldVec4A unk2b0;
    u8 unk2c0[0x74];
    BattleActor* unk334;
    BattleLoveWitchActor* unk338;
    u8 unk33c[0x1C];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0x2E];
    s8 unk39a;
    u8 unk39b[0x7];
    s8 unk3a2;
    u8 unk3a3[0xB9];
    FieldVec4A unk460;
    u8 unk470[0x74];
    float unk4e4;
    u8 unk4e8[0xD];
    s8 unk4f5;
    u8 unk4f6[0x2];
    s8 unk4f8;
    u8 unk4f9[0x7];
    s32 unk500;
    u8 unk504[0xC];
    s32 unk510;
    s32 unk514;
    u8 unk518[0x8];
    FieldVec4A unk520;
    float unk530;
    s32 unk534;
};

class Battle347410Object4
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

struct Battle347410Object9
{
    u8 unk00[0x4];
    s32 unk04;
    u8 unk08[0x8];
};

/** @brief Run the attacks: drop a star. */
void BattleLoveWitchActor::update_attack()
{
    BattleLoveWitchActor* self = (BattleLoveWitchActor*)this;

    FieldVec4A joint_position;
    FieldVec4A forward;
    Battle347410Object9 direction;
    FieldVec4A angles2;
    FieldVec4A angles;
    FieldVec4A spin_velocity;

    if (g_battle->status->phase >= 5)
    {
        self->action_step = 100;
    }

    u8 action = self->action;

    if (action == 0)
    {
        switch (self->action_step)
        {
        case 0:
            BattleActionTiming* target5 = (BattleActionTiming*)((int)self->action_data[action] + 0x20);

            if (!(self->motion_player.get_frame() <= (float)(u32)target5->start_frame))
            {
                Battle347410Object3* rotation2 = (Battle347410Object3*)new (127, g_love_witch_cpp_name) BattleLoveWitchAttack;
                s32 slot2 = -1;
                s32 serial = -1;

                if (rotation2 != 0)
                {
                    rotation2->unk334 = self->target;
                    rotation2->unk338 = self;
                    ((Battle347410Object4*)&rotation2->unk290)->func_slot2C();
                    s32 slot = self->action;
                    rotation2->unk358 = 1;
                    rotation2->unk35c = slot;
                    init_flight_homing((FlightHoming*)&rotation2->unk460, 0, 0, 0.0f);
                    rotation2->unk4f5 = 1;
                    rotation2->unk298 = 0;
                    rotation2->unk29c = 0;
                    LibTransform* joint = self->control_joint3;

                    if (joint == 0)
                    {
                        debug_report_error(140, g_love_witch_cpp_name, 0x18A89, 0, 0, 0, 0);
                    }

                    if (joint->matrix_ready == 0)
                    {
                        joint->update_transform_matrix();
                    }

                    joint_position.x = joint->transform.m[0][3];
                    joint_position.y = joint->transform.m[1][3];
                    joint_position.z = joint->transform.m[2][3];
                    joint_position.w = 1.0f;
                    rotation2->unk60 = joint_position;
                    set_vector((LibVector4*)&forward, 0.0f, -1.0f, 0.0f, 0.0f);
                    vu0_dot_matrix_rows(&joint->transform, &forward, &forward);
                    lib_normalize_vector3((float*)&forward);
                    void* records = (u8*)&self->effect_records;
                    rotation2->unk2b0 = forward;
                    rotation2->unk3a2 = 0;
                    set_vector((LibVector4*)&angles2, 0.0f, 0.0f, 0.0f, 0.0f);
                    const FieldVec4A* start_spin = &angles2;
                    rotation2->unk460 = *start_spin;
                    s32 record_entry = battle_get_indexed_entry((BattleIndexedData*)records, D_3E58F8[0]);
                    record_entry = battle_copy_aligned(record_entry, battle_get_indexed_entry((BattleIndexedData*)records, D_3E58F8[0] + 1) - record_entry);
                    bool has_failed = 1;

                    if (record_entry != 0)
                    {
                        if (rotation2->func_slot54(battle_get_indexed_entry((BattleIndexedData*)records, D_3E58F0[0]),
                                                   battle_get_indexed_entry((BattleIndexedData*)records, D_3E58F4[0]), record_entry, 1) != 0)
                        {
                            BattleEffectManager* effects = g_battle->app->effects;
                            slot2 = effects->add(rotation2, 1, 2);

                            if (slot2 >= 0)
                            {
                                serial = effects->get_serial(2, slot2);
                                rotation2->unk510 = (s32)lib_find_named_entry((const LibEntryManager*)rotation2->unk50, g_dummy_box00_text_2);
                                angles.x = 0.05235988f;
                                angles.y = 0.0f;
                                angles.z = 0.0f;
                                angles.w = 1.0f;
                                const FieldVec4A* rotation = &angles;
                                lib_quaternion_from_euler((FieldVec4B*)&rotation2->unk520, (const float*)rotation);
                                rotation2->unk514 = (s32)lib_find_named_entry((const LibEntryManager*)rotation2->unk50, g_star_text);
                                ((BattleActor*)rotation2)->loop_motion_section(0xFFFF, 1, 1, 0);
                                rotation2->unk39a = 1;
                                rotation2->unk290 = 2;
                                rotation2->unk294 = slot2;
                                rotation2->unk4f8 = 0;
                                rotation2->unk4e4 = 1.0e39f;
                                has_failed = 0;
                            }
                        }
                    }

                    if (has_failed)
                    {
                        if (rotation2 != 0)
                        {
                            rotation2->func_slot08(1);
                        }

                        rotation2 = 0;
                        FlushCache(0);
                    }

                    if (rotation2 == 0)
                    {
                        battle_show_debug_text(new (184, g_love_witch_cpp_name) BattleDebugText, g_love_witch_low_attack_text);
                    }
                }

                self->stars[0].slot = slot2;
                self->stars[0].serial = serial;
                self->stars[0].pool = 2;
                self->stars[0].object = (BattleGeneralAttack*)rotation2;
                self->stars[0].object = (BattleGeneralAttack*)rotation2;
                self->action_step++;
            }

            break;
        case 1:
            BattleActionTiming* timing2 = (BattleActionTiming*)((int)self->action_data[action] + 0x20);

            if (!(self->motion_player.get_frame() <= (float)(u32)timing2->end_frame))
            {
                if (g_battle->app->effects->is_loaded(self->stars[0].pool, self->stars[0].slot, self->stars[0].serial) == 0)
                {
                    self->stars[0].slot = -1;
                    self->stars[0].serial = -1;
                    self->stars[0].pool = -1;
                    self->stars[0].object = 0;
                }

                Battle347410Object3* star = (Battle347410Object3*)self->stars[0].object;

                if (is_other_object(star, 0) != 0)
                {
                    resident_sound_play_at(g_sound, 0x18C, star->unk58, 0, 0, 0x7F, 0);
                    spin_velocity.x = 17.0f;
                    spin_velocity.y = 0.0f;
                    spin_velocity.z = 17.0f;
                    spin_velocity.w = 0.0f;
                    const FieldVec4A* spin = &spin_velocity;
                    ((Battle347410Object3*)self->stars[0].object)->unk460 = *spin;
                    Battle347410Object3* star2 = (Battle347410Object3*)self->stars[0].object;
                    star2->unk530 = -2.0f;
                    star2->unk534 = 0x3ECCCCCD;
                    Battle347410Object3* started = (Battle347410Object3*)self->stars[0].object;
                    started->unk4f8 = 1;
                    self->stars[0].object = 0;
                }

                self->action_step++;
            }

            break;
        }
    }
    else
    {
        switch (self->action_step)
        {
        case 0:
            BattleActionTiming* timing = (BattleActionTiming*)((int)self->action_data[action] + 0x20);

            if (!(self->motion_player.get_frame() <= (float)(u32)timing->start_frame - 15.0f))
            {
                get_direction_between_nodes(self, self->sound_emitter, (LibTransform*)self->target->sound_emitter, (FieldVec4A*)&direction);
                direction.unk04 = 0;
                ((BattleActor*)self)->turn_to(&direction, 0.25f);
                self->action_step++;
            }

            break;
        }
    }

    ((BattleEnemyActor*)self)->enemy_update_action();
}

/**
 * @brief Fade out the stars and the attack.
 * @param new_state State that starts.
 * @param previous_state State that ended.
 */
void BattleLoveWitchActor::on_state_change(u8 new_state, u8 previous_state)
{
    for (s32 i = 0; i < 4; i++)
    {
        BattleGeneralAttack* attack = stars[i].get();

        if (is_other_object(attack, 0) != 0)
        {
            attack->release();
            stars[i].object = 0;
        }
    }

    BattleGeneralAttack* attack2 = this->attack.get();

    if (is_other_object(attack2, 0) != 0)
    {
        attack2->release();
        this->attack.object = 0;
    }

    if (skill_sequencer != 0)
    {
        release_skill_sequencer(0);
    }

    ((BattleEnemyActor*)this)->reset_enemy_plan_on_state_change(new_state, previous_state);
}

/** @brief Pick the variant from the character number and clear the stars. */
void BattleLoveWitchActor::on_model_created()
{
    switch (record->character_id)
    {
    case 0x2D:
        variant = 0;
        break;
    case 0x132:
        variant = 1;
        break;
    case 0x133:
        variant = 2;
        break;
    case 0x134:
        variant = 3;
        break;
    case 0x135:
        variant = 4;
        break;
    }

    find_model_joints((Battle2A1390Object4*)this);
}
