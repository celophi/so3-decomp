#include "overlays/3454-00/skills/nel.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_records.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_flight.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/characters/ally_plan.h"
#include "overlays/3454-00/characters/base_polygon.h"
#include "overlays/3454-00/characters/battle_field.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_element.h"
#include "overlays/3454-00/characters/character_element3.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/character_placement.h"
#include "overlays/3454-00/characters/player_actions.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/general_attack_object.h"
#include "overlays/3454-00/effects/general_flight_object.h"
#include "overlays/3454-00/effects/status_effect.h"
#include "overlays/3454-00/interface/effect_manager.h"
#include "overlays/3454-00/skills/fugasumi.h"
#include "overlays/3454-00/skills/fujin.h"
#include "overlays/3454-00/skills/kokuyousen.h"
#include "overlays/3454-00/skills/kyoumensatsu.h"
#include "overlays/3454-00/skills/raikouha.h"
#include "overlays/3454-00/skills/shadow_wave.h"
#include "overlays/3454-00/skills/shisentou.h"
#include "overlays/3454-00/skills/splitting_sky.h"
#include "overlays/3454-00/skills/touga.h"
#include "overlays/3454-00/skills/uraouka_sakkou.h"
#include "overlays/3454-00/system/battle_setup.h"

class Battle2B2050Object;
struct Battle2BF720Object2;
struct Battle2CBCA0Object;
class BattleActor;
struct BattleIndexedData;
class LibTransform;

struct BattleIndexedDataBlock;
struct BattlePartSet;
class BattlePlayerActor;

class Battle274A90Object3;
struct Battle275090Object4;
struct Battle290590Object3;
struct Battle2916B0Object4;
struct Battle2CDCA0Object2;
class Battle2CDCA0Object4;
struct Battle2CE840Object2;
struct Battle2CEFE0Object2;
class Battle2CFD50Object3;
class Battle2D07E0Object4;
class Battle2D0EB0Object7;
class Battle2D1E70Object6;
class Battle2D2B30Object5;
struct ObjAE500;

float func_004CCBE0(void* object0, void* object1);

/**
 * @brief Note that the attack has hit somebody, and whether it was the target.
 * @param self Nel.
 * @param target_actor Actor that was hit.
 * @param unused Unused here.
 * @param unused2 Unused here.
 * @param hp_damage HP damage.
 * @param mp_damage MP damage.
 * @param is_ignored Nonzero to ignore the hit.
 */
void record_nel_damage_dealt(BattleNelActor* self, void* target_actor, s32 unused, s32 unused2, s32 hp_damage, s32 mp_damage, s32 is_ignored)
{
    self->has_hit = 1;

    if ((s32)target_actor == (s32)self->target)
    {
        self->has_hit_target = 1;
    }

    record_failed_player_hit(self, (Battle286650Object*)target_actor, unused, unused2, hp_damage, mp_damage, is_ignored);
}

/** @brief Update the ability Nel is using, unless the player cancels it into another one. */
void BattleNelActor::update_ability()
{
    if (can_cancel == 0 || !check_ability_cancel((Battle278710Object4*)this, 0))
    {
        switch (ability)
        {
        case 0x3F:
            update_fugasumi_skill((Battle2CFD50Object3*)this);
            return;
        case 0x40:
            update_shisentou_skill((Battle2CD130Object3*)this);
            return;
        case 0x41:
            update_shadow_wave_skill(this);
            return;
        case 0x42:
            update_raikouha_skill((s32)this);
            return;
        case 0x43:
            update_fujin_skill((Battle2D07E0Object4*)this);
            return;
        case 0x44:
            update_touga_skill((Battle2D1E70Object6*)this);
            return;
        case 0x45:
            update_kokuyousen_skill((Battle2D2B30Object5*)this);
            return;
        case 70:
            update_kyoumensatsu_skill((Battle2CB4B0Object5*)this);
            return;
        case 0x47:
            update_splitting_sky_skill(this);
            return;
        case 0x48:
            update_uraouka_sakkou_skill((Battle2D0EB0Object7*)this);
            break;
        }
    }
}

struct Battle2CD5C0Object
{
    u8 unk00[0x1DD];
    s8 unk1dd;
    u8 unk1de[0xD5];
    s8 unk2b3;
};

struct Battle2CD5C0Object2
{
    u8 unk0[0xEB];
    s8 unkeb;
    u8 unkec[0x274];
    s32 unk360;
    u8 unk364[0x8];
    s8 unk36c;
    u8 unk36d[0x30];
    u8 unk39d;
    u8 unk39e[0xB];
    s8 unk3a9;
    u8 unk3aa[0xD6];
    u8 unk480;
    s8 unk481;
};

/**
 * @brief Stop what is left of Nel's earlier skills: the sounds, the lightning, the whirlwind and the flying blade.
 * @param self Nel.
 */
void stop_nel_skill_effects(BattleNelActor* self)
{
    self->ability_active = 0;
    self->unkcda = 0;
    void* sequencer = (void*)(s32)self->sequencer;

    if (sequencer != 0)
    {
        schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
        self->sequencer = 0;
    }

    Battle2CD5C0Object* raikouha = self->raikouha_effect;

    if (raikouha != 0)
    {
        bool is_raikouha_loaded = battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, self->raikouha_effect_pool, self->raikouha_effect_slot,
                                                          self->raikouha_effect_serial);

        if (is_raikouha_loaded != 0)
        {
            raikouha->unk2b3 = 0;
            raikouha->unk1dd = 1;
        }

        self->raikouha_effect = 0;
        self->raikouha_effect_pool = -1;
        self->raikouha_effect_slot = -1;
        self->raikouha_effect_serial = -1;
    }

    Battle2CD5C0Object2* fujin = self->fujin_effect;

    if (fujin != 0)
    {
        bool is_fujin_loaded =
            battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, self->fujin_effect_pool, self->fujin_effect_slot, self->fujin_effect_serial);

        if (is_fujin_loaded != 0)
        {
            fujin->unk3a9 = 1;
            fujin->unk360 = 0x3D124925;
            fujin->unk481 = 1;
        }

        self->fujin_effect = 0;
        self->fujin_effect_pool = -1;
        self->fujin_effect_slot = -1;
        self->fujin_effect_serial = -1;
    }

    Battle2BF720Object2* kokuyousen = (Battle2BF720Object2*)self->kokuyousen_effect;

    if (kokuyousen != 0)
    {
        bool is_kokuyousen_loaded = battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, self->kokuyousen_effect_pool,
                                                            self->kokuyousen_effect_slot, self->kokuyousen_effect_serial);

        if (is_kokuyousen_loaded != 0)
        {
            kokuyousen->unk3a9 = 1;
            kokuyousen->unk360 = 0x3D124925;
        }

        self->kokuyousen_effect = 0;
        self->kokuyousen_effect_pool = -1;
        self->kokuyousen_effect_slot = -1;
        self->kokuyousen_effect_serial = -1;
    }
}

struct Battle2CD730Object8
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x20];
    u8 unk90[352];
    u8 unk1f0[116];
    Battle2B2050Object* unk264;
    u8 unk268[0x2F0];
    u8 unk558;
    u8 unk559[8];
    u8 unk561;
    u8 unk562[0xE];
    u8 unk570;
    u8 unk571[0x617];
    BattleActor* unkb88;
    u8 unkb8c[0x144];
    u8 unkcd0;
};

struct Battle2CD730Object11
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0c;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1c;
    s32 unk20;
    Battle2CD730Object8* unk24;
    BattleActor* unk28;
    s32 unk2c;
    s32 unk30;
    float unk34;
    u8 unk38[0x10];
};

struct Battle2CD730Object12
{
    u8 unk00[0x10];
    float unk10;
    float unk14;
    float unk18;
    float unk1c;
};

class Battle2CD730Object6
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

    virtual u8 func_slot50(s32 value0, s32 value1, s32 value2);

    u8 unk04[0x5C];
    FieldVec4A unk60;
    u8 unk70[0x20];
    u8 unk90[64];
    s32 unkd0;
    s32 unkd4;
    s32 unkd8;
    float unkdc;
    u8 unke0[0x8];
    s32 unke8;
    u8 unkec[0x4];
    FieldVec4A unkf0;
    u8 unk100[0x74];
    BattleActor* unk174;
    Battle2CD730Object8* unk178;
    u8 unk17c[0x1C];
    s32 unk198;
    s32 unk19c;
    u8 unk1a0[0x3A];
    s8 unk1da;
    u8 unk1db[0x7];
    s8 unk1e2;
    u8 unk1e3[0x3D];
    FieldVec4A unk220;
    u8 unk230[0x78];
    float unk2a8;
    u8 unk2ac[0x9];
    s8 unk2b5;
    u8 unk2b6[0x3];
    s8 unk2b9;
    u8 unk2ba[0x6];
    s32 unk2c0;
};

struct Battle2CD730Object9
{
    u8 unk00[0xC];
};

struct Battle2CD730Object10
{
    u8 unk00[0x8];
};

static inline void set_origin(Battle2CD730Object6* object, s32 kind, s32 index)
{
    object->unk198 = kind;
    object->unk19c = index;
}

/**
 * @brief Update the attack in which Nel hits the ground around her and throws three objects in a fan.
 * @param self Nel.
 */
void update_nel_dagger_throw(Battle2CD730Object8* self)
{
    float angle;
    s32 shape_size;
    bool has_failed;
    float ground_height;
    Battle2CD730Object9 ground_attack_data;
    Battle2CD730Object10 dagger_data;
    Battle2CD730Object11 settings;
    FieldVec4A ground_position;
    FieldVec4A hand_position;
    Battle2CD730Object12 aim;
    FieldVec4A zero;
    FieldVec4A speed_settings;
    Battle2B17D0Object5 sine_cosine;
    FieldVec4A dagger_direction;
    FieldVec4A dagger_angles;
    FieldVec4A dagger_position;

    if (self->unkcd0 == 0 || !check_ability_cancel((Battle278710Object4*)self, 0))
    {
        switch (self->unk570)
        {
        case 0:
            if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < 96.0f))
            {
                self->unk570++;
                settings.unk20 = 0;
                settings.unk1c = 0;
                settings.unk14 = 0;
                settings.unk18 = 0;
                set_indexed_data((CachedDescriptorF2520*)&ground_attack_data, (BattleIndexedDataBlock*)((void*)g_battle->app->characters->files[self->unk558]));
                settings.unk00 = (s32)&ground_attack_data;
                settings.unk04 = 0x1F;
                settings.unk08 = 0x21;
                settings.unk0c = 0x20;
                BattleState* battle = g_battle;
                ground_position = self->unk60;
                battle_sample_ground_height(battle->app->stage_holder->stage, &ground_position, (Battle265660Object3*)&ground_height);
                settings.unk10 = (s32)&ground_position;
                settings.unk24 = self;
                settings.unk18 = (s32)self->unk90;
                ground_position.y = ground_height;
                settings.unk28 = self->unkb88;
                settings.unk2c = 1;
                settings.unk30 = self->unk561;
                settings.unk34 = 20.0f;
                void* ground_attack = (void*)create_attack_from_settings((Battle3AC5F0Object5*)&settings);

                if (ground_attack != 0)
                {
                    add_attack_window((Battle3C8390Object2*)ground_attack, (s8)4, (float)0.0f, (float)23.0f);
                }
            }

            break;
        case 1:
            if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < 99.0f))
            {
                self->unk570++;
                Battle2B2050Object* hand_node = self->unk264;

                if (hand_node->unk61 == 0)
                {
                    hand_node->func_slot60();
                }

                hand_position.x = hand_node->unk9c;
                hand_position.y = hand_node->unkac;
                hand_position.z = hand_node->unkbc;
                hand_position.w = 1.0f;
                BattleActor* target_actor = self->unkb88;
                Battle2B2050Object* target_node = (Battle2B2050Object*)target_actor->body_joint;

                if (target_node->unk61 == 0)
                {
                    target_node->func_slot60();
                }

                aim.unk10 = target_node->unk9c;
                aim.unk14 = target_node->unkac;
                aim.unk18 = target_node->unkbc;
                aim.unk1c = 1.0f;
                func_004CCBE0(self->unk90, &aim);
                clear_vector((LibVector4*)&zero);
                float yaw = battle_get_angle_between(&zero, (FieldVec4A*)&aim, (u8)0);
                float angle_step = 0.2617994f;
                angle = yaw - angle_step;
                speed_settings.x = 50.0f;
                speed_settings.y = -0.5f;
                speed_settings.z = 42.0f;
                speed_settings.w = 0.0f;
                set_indexed_data((CachedDescriptorF2520*)&dagger_data, (BattleIndexedDataBlock*)((void*)g_battle->app->characters->files[self->unk558]));
                s32 shape_source = battle_get_indexed_entry((BattleIndexedData*)&dagger_data, (s32)0x23);
                shape_size = battle_get_indexed_entry((BattleIndexedData*)&dagger_data, (s32)0x24) - shape_source;
                s32 index = 0;

                while (index < 3)
                {
                    Battle2CD730Object6* dagger = (Battle2CD730Object6*)new (0) BattleGeneralFlightModel;

                    if (dagger != 0)
                    {
                        dagger->unk174 = target_actor;
                        dagger->unk178 = self;
                        ((Battle2B2F50Object2*)&dagger->unkd0)->func_slot2C();
                        set_origin(dagger, 1, self->unk561);
                        set_flight_homing((Battle3C9A30Object*)&dagger->unk220, 0, 0, 0.0f);
                        dagger->unk2b5 = 1;
                        dagger->unkd8 = 1;
                        dagger->unkdc = 800.0f;
                        dagger->unk220 = speed_settings;
                        func_004CC2D0(angle, &sine_cosine);
                        clear_vector((LibVector4*)&dagger_direction);
                        dagger_direction.x = sine_cosine.unk08;
                        dagger_direction.z = sine_cosine.unk0c;
                        func_004CF5E0(&dagger_direction);
                        dagger_direction.y += 0.4f + 0.1f * index;
                        func_004CF5E0(&dagger_direction);
                        clear_vector((LibVector4*)&dagger_angles);
                        func_004CEE30(&dagger_angles, &dagger_direction, 0.0f);
                        func_004CE4C0(dagger->unk90, &dagger_angles);
                        dagger->unkf0 = dagger_direction;
                        dagger->unk1e2 = 0;
                        vu0_move_along_xyz(&dagger_position, &hand_position, &dagger_direction, 30.0f);
                        dagger->unk60 = dagger_position;
                        s32 shape_data = battle_copy_aligned(shape_source, shape_size);
                        has_failed = 1;

                        if (shape_data != 0 && dagger->func_slot50(battle_get_indexed_entry((BattleIndexedData*)&dagger_data, (s32)0x22), shape_data, 1) & 0xFF)
                        {
                            s32 effect_slot = battle_add_effect((Battle243E90Object3*)(g_battle->app->effects), dagger, (s32)1, (s32)2);

                            if (effect_slot >= 0)
                            {
                                dagger->unk2a8 = 20.0f;
                                dagger->unk2b9 = 1;
                                dagger->unk1da = 2;
                                has_failed = 0;
                                dagger->unkd0 = 2;
                                dagger->unkd4 = effect_slot;
                            }
                        }

                        if (has_failed)
                        {
                            dagger->func_slot10();
                            func_00121FE0(0);
                        }
                    }

                    index++;
                    angle += angle_step;
                }
            }

            break;
        }
    }
}

class Battle2CDCA0Object6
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

    u8 unk04[0x54];
    Battle2CDCA0Object4* unk58;
    u8 unk5c[0x4];
    FieldVec4A unk60;
    u8 unk70[0x20];
    FieldVec4A unk90;
    u8 unka0[0x150];
    u8 unk1f0[816];
    float unk520;
    u8 unk524[0x3D];
    u8 unk561;
    u8 unk562[0xE];
    u8 unk570;
    u8 unk571;
    u8 unk572[0x1E6];
    s32 unk758;
    u8 unk75c[0x2D4];
    FieldVec4A unka30;
    u8 unka40[0x148];
    BattleActor* unkb88;
    u8 unkb8c[0x254];
    Battle2CDCA0Object2* unkde0;
    s16 unkde4;
    s16 unkde6;
    s32 unkde8;
    u8 unkdec[0x2154];
    float unk2f40;
    float unk2f44;
    float unk2f48;
    u8 unk2f4c[0x8];
    bool unk2f54;
    bool unk2f55;
};

struct Battle2CDCA0Object2
{
    u8 unk00[0x50];
    LibEntryManager* unk50;
    u8 unk54[0xC];
    FieldVec4A unk60;
    u8 unk70[0x20];
    u8 unk90[544];
    FieldVec4A unk2b0;
    u8 unk2c0[0xE2];
    s8 unk3a2;
    u8 unk3a3[0xBD];
    FieldVec4A unk460;
    u8 unk470[0x5];
    s8 unk475;
};

class Battle2CDCA0Object4
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(void* object0);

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

    u8 unk04[0x8C];
    u8 unk90[192];
    u8 unk150[190];
    union
    {
    u8 unk20e;
    Battle2B17D0Object3Bits546 unk20e_bits;
    };
};

static inline float divide(float value, float divisor)
{
    return divisor != 0.0f ? value / divisor : 0.0f;
}

static inline float radius_of(const BattleActor* target)
{
    return target->radius;
}

static inline float height_of(const BattleActor* target)
{
    return target->height;
}

static inline float ground_distance(const FieldVec4A& from, const FieldVec4A& to)
{
    float x = to.x - from.x;
    float z = to.z - from.z;
    float distance = x * x + z * z;
    distance = ee_sqrt(distance);
    return distance;
}

static inline bool is_same(u8 left, u8 right)
{
    return left == right;
}

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
/**
 * @brief Update the heavy attack: rush at the target in a straight line and jump back from the hit.
 *
 * If the button was pressed and the target was hit, Nel goes on with the nearest other opponent within 600 units.
 *
 * @param self Nel.
 */
void update_nel_rush_attack(Battle2CDCA0Object6* self)
{
    s32 marker;
    FieldVec4A dash_position;
    FieldVec4A dash_direction;
    FieldVec4A direction;
    FieldVec4A own_position;
    FieldVec4A goal;
    FieldVec4A previous_position;
    FieldVec4A movement;
    FieldVec4A movement_angles;
    FieldVec4A saved_destination;
    FieldVec4A angles;
    FieldVec4A new_rotation;
    FieldVec4A search_center;
    FieldVec4A actor_position;
    FieldVec4A no_movement;

    if (self->unk571 == 0)
    {
        u8 step = self->unk570;

        if (step > 0 && step <= 3 && check_chain_input((BattlePlayerActor*)((void*)self), (s32)4, (s32)0, (s32)2) != 0)
        {
            self->unk571 = 1;
        }
    }

    switch (self->unk570)
    {
    case 0:
        if (get_motion_marker((BattlePartSet*)self->unk1f0, (float*)&marker))
        {
            set_motion_hold((BattlePartSet*)self->unk1f0, (u8)1);
            self->unk570++;
        }

        break;
    case 1:
        if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < 52.0f))
        {
            battle_actor_turn_to_actor((BattleActor*)self, self->unkb88, (float)0.2f);
            self->unk570++;
            return;
        }

        break;
    case 2:
        if (is_motion_held((BattlePartSet*)self->unk1f0) != 0)
        {
            if (g_battle->status->phase >= 5)
            {
                set_motion_hold((BattlePartSet*)self->unk1f0, (u8)0);
                resume_motion((BattlePartSet*)self->unk1f0);
                skip_motion_movement((BattlePartSet*)self->unk1f0);
                battle_set_part_frame((BattlePartSet*)self->unk1f0, (float)82.0f);
                self->unk570 = 100;
                return;
            }

            set_motion_hold((BattlePartSet*)self->unk1f0, (u8)0);
            resume_motion((BattlePartSet*)self->unk1f0);
            skip_motion_movement((BattlePartSet*)self->unk1f0);
            self->unk570++;
            self->unk2f54 = 0;
            self->unk2f55 = 0;

            s32 section;

            if (self->unk561 == 6)
            {
                self->unk2f40 = 16.0f;
                self->unk2f44 = 20.0f;
                self->unk2f48 = 35.0f;
                section = 0;
            }
            else
            {
                self->unk2f40 = 32.0f;
                self->unk2f44 = 30.0f;
                self->unk2f48 = 58.0f;
                section = 1;
            }

            loop_motion_section((BattleActor*)self, section, 2, 2, 0);
            create_dash_effect((Battle275090Object4*)self, 0);
            Battle2CDCA0Object2* dash_effect = self->unkde0;

            if (dash_effect != 0)
            {
                dash_position = dash_effect->unk60;
                dash_direction = dash_effect->unk2b0;
                dash_position.x += 30.0f * dash_direction.x;
                dash_position.z += 30.0f * dash_direction.z;
                dash_effect->unk60 = dash_position;
                dash_direction.x *= 50.0f;
                dash_direction.y *= 50.0f;
                dash_direction.z *= 50.0f;
                dash_effect->unk460 = dash_direction;
                dash_effect->unk475 = 1;
                lib_scene_set_hidden(dash_effect->unk50, true);
                return;
            }
        }

        break;
    case 3:
        Battle2CDCA0Object2* hidden_dash_effect = self->unkde0;

        if (hidden_dash_effect != 0)
        {
            lib_scene_set_hidden(hidden_dash_effect->unk50, false);
        }

        self->unk570++;
    case 4:
        BattleActor* target_actor = self->unkb88;
        func_004CCBE0(&self->unk90, &direction);
        own_position = self->unk60;
        goal = target_actor->position;
        float radius = target_actor->radius;
        float gap = self->unk520 + radius;
        goal.x -= direction.x * gap;
        float height = target_actor->height;
        goal.y -= 0.65f * height;
        goal.z -= direction.z * gap;
        turn_direction_by_yaw_pitch(&own_position, &goal, (Battle3AE190Object*)&direction, (float)0.034906585f, (float)0.0f);
        float portion = D_1B6688 / self->unk2f40;
        float distance = ground_distance(own_position, goal);
        float rate;
        float speed = distance * portion;
        speed = ee_max(speed, self->unk2f44 * D_1B6688);
        speed = ee_min(speed, self->unk2f48 * D_1B6688);
        rate = divide(1.0f, divide(distance, speed));
        rate = ee_min(rate, 0.5f);
        previous_position = own_position;
        own_position.x += direction.x * speed;
        own_position.y += rate * (goal.y - own_position.y);
        own_position.z += direction.z * speed;
        Battle2CDCA0Object2* moving_dash_effect = self->unkde0;

        if (moving_dash_effect != 0)
        {
            bool is_loaded = battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, (s32)self->unkde6, (s32)self->unkde4, self->unkde8);

            if (is_loaded)
            {
                vu0_subtract_xyz(&movement, &own_position, &previous_position);
                func_004CF5E0(&movement);
                clear_vector((LibVector4*)&movement_angles);
                func_004CEE30(&movement_angles, &movement, 0.0f);
                moving_dash_effect->unk2b0 = movement;
                moving_dash_effect->unk3a2 = 0;
                func_004CE4C0(moving_dash_effect->unk90, &movement_angles);
                movement.x *= 50.0f;
                movement.y *= 50.0f;
                movement.z *= 50.0f;
                moving_dash_effect->unk460 = movement;
                moving_dash_effect->unk475 = 1;
            }
        }

        self->unkb88 = 0;
        saved_destination = self->unka30;
        self->unka30 = own_position;
        self->unk758 = 0;
        u8 is_reachable = find_reachable_place((BattleActor*)self, &own_position, 1);
        self->unkb88 = target_actor;
        self->unka30 = saved_destination;

        if (is_reachable)
        {
            clear_vector((LibVector4*)&angles);
            func_004CEE30(&angles, &direction, 0.0f);
            func_004CE4C0(&new_rotation, &angles);
            self->unk60 = own_position;
            self->unk90 = new_rotation;
            Battle2CDCA0Object4* model = self->unk58;
            model->func_slot20(&own_position);
            model->func_slot60();
            model->unk20e_bits.bit0 = 1;
            model->unk20e_bits.bit1 = 0;
            ee_transpose_matrix(model->unk150, model->unk90);

            if (self->unk2f55)
            {
                direction.x *= -5.0f;
                direction.y = -2.5f;
                direction.z *= -5.0f;
                knock_back_actor((Battle2928D0Object2*)self, (Battle2928D0Object3*)&direction, (s32)0, (s32)1);
                stop_motion_section_loop((ObjAE500*)self);
                battle_set_part_frame((BattlePartSet*)self->unk1f0, (float)65.0f);
                release_dash_effect((BattlePlayerActor*)self);

                if (self->unk2f54)
                {
                    self->unk2f54 = 0;
                    self->unk570++;
                }
                else
                {
                    self->unk570 = 100;
                }

                self->unk2f55 = 0;
                return;
            }
        }
        else
        {
            direction.x *= -5.0f;
            direction.y = -2.5f;
            direction.z *= -5.0f;
            knock_back_actor((Battle2928D0Object2*)self, (Battle2928D0Object3*)&direction, (s32)0, (s32)1);
            stop_motion_section_loop((ObjAE500*)self);
            battle_set_part_frame((BattlePartSet*)self->unk1f0, (float)65.0f);
            release_dash_effect((BattlePlayerActor*)self);
            self->unk570 = 100;
            return;
        }

        self->unk2f40 -= D_1B6688;

        if (self->unk2f40 <= 0.0f)
        {
            stop_motion_section_loop((ObjAE500*)self);
            battle_set_part_frame((BattlePartSet*)self->unk1f0, (float)82.0f);
            release_dash_effect((BattlePlayerActor*)self);
            self->unk570 = 100;
            return;
        }

        break;
    case 5:
        if (self->unk571 != 0)
        {
            self->unk571 = 0;
            float nearest_distance;
            float own_radius = self->unk520;
            BattleActor* nearest = 0;
            nearest_distance = 500000.0f;
            search_center = self->unk60;
            BattleActor* old_target = self->unkb88;
            s32 side = battle_get_side(old_target, self) & 0xFF;
            BattleCharacterManager* characters = g_battle->app->characters;

            for (s32 index = 0; index < 0xB; index++)
            {
                BattleActor* actor = characters->actors[index];

                if (actor != 0 && (side & 0xFF) == battle_get_side(actor, self) && actor != old_target && !battle_actor_is_down(actor) &&
                    !is_out_of_battle((const BattleObjectB84*)actor))
                {
                    const FieldVec4A* position = &actor->position;
                    actor_position = *position;
                    float actor_distance = vector_distance(&search_center, &actor_position);
                    actor_distance -= (own_radius + actor->radius);

                    if (actor_distance < nearest_distance)
                    {
                        nearest_distance = actor_distance;
                        nearest = actor;
                    }
                }
            }

            if (nearest != 0 && nearest_distance <= 600.0f)
            {
                self->unk561 = 4;
                self->unkb88 = nearest;

                if (func_00277C90((Battle277C90Object4*)self, (Battle277C90Object5*)nearest, (s32)4) != 0)
                {
                    func_002709E0((BattleEffectBody*)self, (s32)0, (s32)0);
                    clear_vector((LibVector4*)&no_movement);
                    knock_back_actor((Battle2928D0Object2*)self, (Battle2928D0Object3*)&no_movement, (s32)0, (s32)1);
                    self->unk570 = 0;
                    float time = 0.033333335f * nearest_distance;
                    self->unk2f40 = ee_min(time, 30.0f);
                    self->unk2f44 = 25.0f;
                    self->unk2f48 = 35.0f;
                    return;
                }
            }
        }

        if (battle_part_is_finished((BattlePartSet*)self->unk1f0))
        {
            self->func_slot28();
            return;
        }

        break;
    default:
        if (battle_part_is_finished((BattlePartSet*)self->unk1f0))
        {
            self->func_slot28();
        }

        break;
    }
}
#pragma pop

struct Battle2CE680Object5
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0c;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1c;
    s32 unk20;
    BattleNelActor* unk24;
    s32 unk28;
    s32 unk2c;
    s32 unk30;
    float unk34;
    u8 unk38[0x10];
};

struct Battle2CE680Object4
{
    u8 unk00[0x8];
};

/**
 * @brief Update the attack against a crowd: at frame 36 create an attack on the ground below Nel's hand.
 * @param self Nel.
 */
void update_nel_crowd_attack(BattleNelActor* self)
{
    Battle2CE680Object4 attack_data;
    Battle2CE680Object5 settings;
    FieldVec4A ground_position;
    s32 step = self->action_step;

    switch (step)
    {
    case 0:
        if (!(battle_get_part_frame((BattlePartSet*)self->part_set.parts) < 36.0f))
        {
            self->action_step++;
        }

        break;
    case 1:
        self->action_step = step + 1;
        settings.unk20 = 0;
        settings.unk1c = 0;
        settings.unk14 = 0;
        settings.unk18 = 0;
        set_indexed_data((CachedDescriptorF2520*)&attack_data, (BattleIndexedDataBlock*)g_battle->app->characters->files[self->battle_slot]);
        settings.unk00 = (s32)&attack_data;
        settings.unk04 = 0x24;
        settings.unk08 = 0x26;
        settings.unk0c = 0x25;
        LibTransform* hand_node = (LibTransform*)self->control_joint2;

        if (!hand_node->matrix_ready)
        {
            hand_node->update_transform_matrix();
        }

        ground_position.x = hand_node->transform.m[0][3];
        ground_position.y = hand_node->transform.m[1][3];
        ground_position.z = hand_node->transform.m[2][3];
        ground_position.w = 1.0f;
        ground_position.y = get_ground_height(&ground_position);
        settings.unk10 = (s32)&ground_position;
        settings.unk18 = (s32)&self->rotation;
        settings.unk24 = self;
        settings.unk28 = (s32)self->target;
        settings.unk2c = 1;
        settings.unk30 = self->action;
        settings.unk34 = 20.0f;
        void* attack = (void*)create_attack_from_settings((Battle3AC5F0Object5*)&settings);

        if (attack != 0)
        {
            add_attack_window((Battle3C8390Object2*)attack, 4, 2.0f, 14.0f);
            resident_sound_play_at(g_sound, 440, self->sound_emitter, 0, 0, 0x7F, 0);
        }

        break;
    }
}

struct Battle2CE840Object5
{
    u8 unk00[0x50];
    s32 unk50;
    u8 unk54[0x4];
    Battle2B6A60Object7* unk58;
    u8 unk5c[0x4];
    FieldVec4A unk60;
    u8 unk70[0x20];
    FieldVec4A unk90;
    u8 unka0[0x150];
    u8 unk1f0[816];
    float unk520;
    u8 unk524[0x34];
    u8 unk558;
    u8 unk559[0x17];
    u8 unk570;
    u8 unk571[0x1E7];
    float unk758;
    u8 unk75c[0x2D4];
    FieldVec4A unka30;
    u8 unka40[0x148];
    BattleActor* unkb88;
    u8 unkb8c[0x2388];
    Battle2CE840Object2* unk2f14;
    s16 unk2f18;
    s16 unk2f1a;
    s32 unk2f1c;
    u8 unk2f20[0x20];
    float unk2f40;
    float unk2f44;
    float unk2f48;
};

struct Battle2CE840Object7
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0c;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1c;
    Battle2CE840Object5* unk20;
    BattleActor* unk24;
    s16 unk28;
    s16 unk2a;
    s32 unk2c;
    s8 unk30;
    u8 unk31[0xF];
};

struct Battle2CE840Object2
{
    u8 unk00[0x1F0];
    u8 unk1f0[368];
    s32 unk360;
    u8 unk364[0x41];
    s8 unk3a5;
    s8 unk3a6;
    s8 unk3a7;
    u8 unk3a8[0x1];
    s8 unk3a9;
};

struct Battle2CE840Object6
{
    u8 unk00[0x8];
};

/**
 * @brief Update the attack in which Nel rises into the air and dives at the target. The dive ends with a hit, an obstacle or its time.
 * @param self Nel.
 */
void update_nel_dive_attack(Battle2CE840Object5* self)
{
    s32 marker;
    s32 rise_marker;
    Battle2CE840Object6 effect_data;
    Battle2CE840Object7 settings;
    FieldVec4A rise_position;
    FieldVec4A rise_direction;
    FieldVec4A saved_destination;
    FieldVec4A dive_direction;
    FieldVec4A dive_position;
    FieldVec4A goal;
    FieldVec4A old_destination;
    FieldVec4A angles;
    FieldVec4A new_rotation;

    switch (self->unk570)
    {
    case 0:
        set_indexed_data((CachedDescriptorF2520*)&effect_data, (BattleIndexedDataBlock*)(void*)g_battle->app->characters->files[self->unk558]);
        settings.unk00 = (s32)&effect_data;
        settings.unk1c = 0;
        settings.unk04 = 0x1D;
        settings.unk18 = 0;
        settings.unk08 = 30;
        settings.unk10 = 0;
        settings.unk0c = (s32)&self->unk60;
        settings.unk30 = 0;
        settings.unk14 = (s32)&self->unk90;
        settings.unk18 = self->unk50;
        settings.unk20 = self;
        settings.unk24 = self->unkb88;
        Battle2CE840Object2* effect = (Battle2CE840Object2*)create_effect_from_settings((Battle3AC3F0Object5*)&settings);

        if (effect != 0)
        {
            set_motion_hold((BattlePartSet*)effect->unk1f0, 1);
            effect->unk3a5 = 1;
            effect->unk3a6 = 1;
            effect->unk3a7 = 0;
            self->unk2f1a = settings.unk2a;
            self->unk2f18 = settings.unk28;
            self->unk2f1c = settings.unk2c;
        }

        self->unk2f14 = effect;
        self->unk570++;
        break;
    case 1:
        if (get_motion_marker((BattlePartSet*)self->unk1f0, (float*)&marker))
        {
            battle_actor_turn_to_actor((BattleActor*)self, self->unkb88, 0.1f);
            self->unk570++;
        }

        break;
    case 2:
        rise_position = self->unk60;
        func_004CCBE0(&self->unk90, &rise_direction);
        rise_position.x -= rise_direction.x * D_1B6688;
        rise_position.y -= 15.0f * D_1B6688;
        rise_position.z -= rise_direction.z * D_1B6688;
        BattleActor* target_actor = self->unkb88;
        self->unkb88 = 0;
        saved_destination = self->unka30;
        self->unka30 = rise_position;
        self->unk758 = 0.0f;
        u8 can_rise = find_reachable_place((BattleActor*)self, &rise_position, 1);
        self->unkb88 = target_actor;
        self->unka30 = saved_destination;

        if (can_rise & 0xFF)
        {
            self->unk60 = rise_position;
            Battle2B6A60Object7* risen_model = self->unk58;
            risen_model->func_slot20((s32)&rise_position);
            risen_model->func_slot60();
            risen_model->unk20e_bits.bit0 = 1;
            risen_model->unk20e_bits.bit1 = 0;
            ee_transpose_matrix(risen_model->unk150, risen_model->unk90);

            if (get_motion_marker((BattlePartSet*)self->unk1f0, (float*)&rise_marker))
            {
                set_motion_repeat((BattlePartSet*)self->unk1f0, 1);
                self->unk570++;
                return;
            }
        }
        else
        {
            battle_set_part_frame((BattlePartSet*)self->unk1f0, 20.0f);
            set_motion_repeat((BattlePartSet*)self->unk1f0, 1);
            self->unk570++;
            return;
        }

        break;
    case 3:
        BattleActor* dive_target = self->unkb88;
        func_004CCBE0(&self->unk90, &dive_direction);
        dive_position = self->unk60;
        goal = dive_target->position;
        float target_radius = dive_target->radius;
        float gap = 25.0f + (self->unk520 + target_radius);
        goal.x -= dive_direction.x * gap;
        float height = dive_target->height;
        goal.y -= 0.1f * height;
        goal.z -= dive_direction.z * gap;
        turn_direction_by_yaw_pitch(&dive_position, &goal, (Battle3AE190Object*)&dive_direction, 0.03926991f, 0.0f);
        float rate = D_1B6688 / self->unk2f40;
        float offset_x = goal.x - dive_position.x;
        float offset_z = goal.z - dive_position.z;
        float distance = offset_x * offset_x + offset_z * offset_z;
        distance = ee_sqrt(distance);
        float height_rate;
        float step = distance * rate;
        step = ee_max(step, self->unk2f44);
        step = ee_min(step, self->unk2f48);
        step *= D_1B6688;
        height_rate = 1.0f / (distance / step);
        height_rate = ee_min(height_rate, 0.5f);
        dive_position.x += dive_direction.x * step;
        dive_position.y += height_rate * (goal.y - dive_position.y);
        dive_position.z += dive_direction.z * step;
        self->unkb88 = 0;
        old_destination = self->unka30;
        self->unka30 = dive_position;
        self->unk758 = 0.0f;
        u8 can_dive = find_reachable_place((BattleActor*)self, &dive_position, 1);
        self->unkb88 = dive_target;
        bool has_ended = 0;
        self->unka30 = old_destination;

        if (can_dive & 0xFF)
        {
            clear_vector((LibVector4*)&angles);
            func_004CEE30(&angles, &dive_direction, 0.0f);
            func_004CE4C0(&new_rotation, &angles);
            self->unk60 = dive_position;
            self->unk90 = new_rotation;
            Battle2B6A60Object7* dive_model = self->unk58;
            dive_model->func_slot20((s32)&dive_position);
            dive_model->func_slot60();
            dive_model->unk20e_bits.bit0 = 1;
            dive_model->unk20e_bits.bit1 = 0;
            ee_transpose_matrix(dive_model->unk150, dive_model->unk90);

            if (test_attack_hits((Battle2916B0Object4*)self))
            {
                has_ended = 1;
            }
        }
        else
        {
            has_ended = 1;
        }

        float time_left = self->unk2f40 - D_1B6688;
        self->unk2f40 = time_left;

        if (time_left <= 0.0f)
        {
            has_ended = 1;
        }

        if (has_ended)
        {
            stop_motion_section_loop((ObjAE500*)self);
            set_motion_repeat((BattlePartSet*)self->unk1f0, 0);
            battle_set_part_frame((BattlePartSet*)self->unk1f0, 29.0f);
            Battle2CE840Object2* attack_effect = self->unk2f14;

            if (attack_effect != 0)
            {
                bool is_loaded = battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, self->unk2f1a, self->unk2f18, self->unk2f1c);

                if (is_loaded)
                {
                    set_motion_hold((BattlePartSet*)attack_effect->unk1f0, 0);
                    resume_motion((BattlePartSet*)attack_effect->unk1f0);
                    attack_effect->unk3a9 = 1;
                    attack_effect->unk360 = 0x3D124925;
                }

                self->unk2f14 = 0;
                self->unk2f1a = -1;
                self->unk2f18 = -1;
                self->unk2f1c = -1;
            }

            self->unk570++;
        }

        break;
    }
}

/**
 * @brief Update the light attack from a distance: slide forward in a cloud of dust.
 * @param self Nel.
 */
void update_nel_long_light_attack(BattleNelActor* self)
{
    FieldVec4A movement;
    s32 marker;

    switch (self->action_step)
    {
    case 0:
        if (!get_motion_marker(&self->part_set, (float*)&marker))
        {
            return;
        }

        self->action_step++;
        func_004CCBE0(&self->rotation, &movement);
        movement.y = 0.0f;
        movement.x *= 40.0f;
        movement.z *= 40.0f;
        knock_back_actor((Battle2928D0Object2*)self, (Battle2928D0Object3*)&movement, 0, 1);
        battle_set_part_frame(&self->part_set, 26.0f);
        return;
    case 1:
        if (battle_get_part_frame(&self->part_set) <= 50.0f)
        {
            func_003BCBE0((Battle3BCBE0Object2*)g_battle->app->unkf0, (Battle3BCBE0Object3*)&self->position, 2, self->radius);
            return;
        }

        self->action_step++;
        break;
    }
}

struct Battle2CEFE0Object2
{
    u8 unk00[0x78];
    void* unk78[11];

    void* get(s32 index)
    {
    return unk78[index];
    }

    void** list()
    {
    return unk78;
    }
};

/**
 * @brief Change to the attack against a crowd when three or more opponents are within 350 units.
 * @param self Nel.
 * @return 1 if the attack was started.
 */
s32 start_nel_crowd_attack(BattleNelActor* self)
{
    FieldVec4A center = self->position;
    s32 side = battle_get_side(self->target, self) & 0xFF;
    s32 near_count = 0;
    s32 i;
    Battle2CEFE0Object2* characters = (Battle2CEFE0Object2*)g_battle->app->characters;

    for (i = 0; i < 11; i++)
    {
        void* actor = characters->unk78[i];

        if (actor != 0 && side == (battle_get_side((BattleActor*)actor, self) & 0xFF) && !battle_actor_is_down((BattleActor*)actor) &&
            !is_out_of_battle((const BattleObjectB84*)actor) && is_actor_in_range(&center, (BattleActor*)actor, 350.0f))
        {
            near_count++;
        }
    }

    if (near_count >= 3)
    {
        self->action = 5;
        func_00277C90((Battle277C90Object4*)self, (Battle277C90Object5*)self->target, 5);
        return 1;
    }

    return 0;
}

struct Battle2CF100Object2
{
    u8 unk00;
};

/**
 * @brief Update the light attack at close range. The second blow pushes more, and after a hit the button starts a rush at the nearest other opponent.
 * @param self Nel.
 *
 * TODO: My guess is that the byte set before the second blow is the chance to knock the target down.
 */
void update_nel_short_light_attack(BattleNelActor* self)
{
    FieldVec4A own_position;
    FieldVec4A actor_position;

    switch (self->action_step)
    {
    case 0:
        if (start_nel_crowd_attack(self) == 0)
        {
            self->has_hit_target = 0;
            self->has_hit = 0;
            BattleActionData* attack_data = self->action_data[self->action];
            attack_data->down_chance = 0;
            attack_data->knockback_forward = 0xC;
            attack_data->knockback_up = 0x23;
            self->action_step++;
        }

        break;
    case 1:
        if (self->action_counter2 == 0 && check_chain_input(self, 6, 0, 2) != 0)
        {
            self->action_counter2 = 1;
        }

        if (!(battle_get_part_frame((BattlePartSet*)self->part_set.parts) < 30.0f))
        {
            BattleActionData* second_attack_data = self->action_data[self->action];
            Battle2CF100Object2* down_chance = (Battle2CF100Object2*)&second_attack_data->down_chance;
            down_chance->unk00 = 0xFF;
            second_attack_data->knockback_forward = 50;
            second_attack_data->knockback_up = 20;
            self->action_step++;
            return;
        }

        break;
    default:
        if (self->action_counter2 == 0 && check_chain_input(self, 6, 0, 2) != 0)
        {
            self->action_counter2 = 1;
        }

        if (!(battle_get_part_frame((BattlePartSet*)self->part_set.parts) < 50.0f))
        {
            self->action_step++;

            if (self->has_hit_target != 0 && self->action_counter2 != 0)
            {
                BattleActor* nearest = 0;
                float nearest_distance = 500000.0f;
                float own_radius = self->radius;
                own_position = self->position;
                BattleActor* old_target = self->target;
                s32 side = battle_get_side(old_target, self) & 0xFF;
                BattleCharacterManager* characters = g_battle->app->characters;
                s32 index = 0;

                while (index < 0xB)
                {
                    BattleActor* actor = characters->actors[index];

                    if (actor != 0 && (side & 0xFF) == (battle_get_side(actor, self) & 0xFF) && actor != old_target && !battle_actor_is_down(actor) &&
                        !is_out_of_battle((const BattleObjectB84*)actor))
                    {
                        actor_position = actor->position;
                        float distance = vector_distance(&own_position, &actor_position);
                        distance -= own_radius + actor->radius;

                        if (distance < nearest_distance)
                        {
                            nearest_distance = distance;
                            nearest = actor;
                        }
                    }

                    index++;
                }

                if (nearest_distance <= 600.0f &&
                    can_pay_attack_fury((Battle290590Object3*)self, 6, 0, 0, roll_attack_effects((Battle274A90Object3*)self, 6, 0)) != 0)
                {
                    self->action = 6;
                    self->target = nearest;
                    self->begin_attack();
                    skip_motion_movement((BattlePartSet*)self->part_set.parts);
                    battle_set_part_frame((BattlePartSet*)self->part_set.parts, 31.0f);
                    func_002709E0(self, 1, 0);
                    self->has_hit_target = 0;
                    self->has_hit = 0;
                    set_motion_hold((BattlePartSet*)self->part_set.parts, 1);
                    self->action_step = 1;
                    self->action_counter2 = 0;
                    self->unk2f40 = 16.0f;
                    self->unk2f44 = 20.0f;
                    self->unk2f48 = 35.0f;
                }
            }
        }

        break;
    }
}

/** @brief Update the attack Nel is using, unless the player cancels it into an ability. */
void BattleNelActor::update_attack()
{
    BattleNelActor* self = this;
    u8 action = self->action;

    if (0 <= action && action <= 5 && check_ability_cancel((Battle278710Object4*)self, 4) != 0)
    {
        self->can_cancel = 1;
        return;
    }

    switch (self->action)
    {
    case 0xC:
        update_dash_attack(self, 28.0f);
        break;
    case 0:
        update_nel_short_light_attack(self);
        break;
    case 1:
        if (self->action_step == 0 && start_nel_crowd_attack(self) == 0)
        {
            self->action_step++;
        }

        break;
    case 0xD:
        update_nel_dagger_throw((Battle2CD730Object8*)self);
        break;
    case 5:
        update_nel_crowd_attack(self);
        break;
    case 2:
        update_nel_long_light_attack(self);
        break;
    case 4:
        update_nel_dive_attack((Battle2CE840Object5*)self);
        break;
    case 6:
    case 8:
        update_nel_rush_attack((Battle2CDCA0Object6*)self);
        return;
    }

    self->BattlePlayerActor::update_attack();
}

struct N57Owner600text_002CF600
{
    u8 unk00[0x50];
    u32 unk50;
    u8 unk54[0x5AC];
    u32 unk600;
};

/**
 * @brief Stop the running ability when Nel is hurt, pushed or disabled or its button is used to cancel, and end the effect of an attack.
 * @param self Nel.
 * @param state New state.
 * @param previous_state State she leaves.
 */
void change_nel_state(BattleNelActor* self, u8 state, s32 previous_state)
{
    if (self->ability_active != 0)
    {
        u32 new_state = state & 0xFF;

        if (new_state - 6 > 1 && new_state != 0x10)
        {
            if (self->cancel_buttons != 0 && new_state == 0xFF)
            {
                goto block_6;
            }
        }
        else
        {
        block_6:
            u8 ability = self->ability;

            switch (ability)
            {
            case 0x3F:
                stop_fugasumi(self);
                break;
            case 0x40:
                stop_shisentou(self);
                break;
            case 0x42:
                cancel_raikouha(self);
                break;
            case 0x43:
                if (g_battle->status->phase <= 5)
                {
                    Battle2CD5C0Object2* fujin = self->fujin_effect;

                    if (fujin != 0 && fujin->unk480 == 0)
                    {
                        fujin->unk36c = 2;
                        fujin->unkeb = 0;
                    }
                }

                break;
            case 0x47:
                stop_splitting_sky(self);
                break;
            case 0x48:
                stop_uraouka_sakkou(self);
                break;
            default:
                self->ability_active = 0;
                void* sequencer = (void*)(s32)self->sequencer;

                if (sequencer != 0)
                {
                    schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
                    self->sequencer = 0;
                }

                if (g_battle->status->phase <= 5)
                {
                    Battle2BF720Object2* effect = (Battle2BF720Object2*)self->ability_effect.object;

                    if (effect != 0)
                    {
                        bool is_loaded = self->ability_effect.is_registered();

                        if (is_loaded != 0)
                        {
                            effect->unk3a9 = 1;
                            effect->unk360 = 0x3D124925;
                        }

                        self->ability_effect.object = 0;
                        self->ability_effect.pool = -1;
                        self->ability_effect.slot = -1;
                        self->ability_effect.serial = -1;
                    }
                }
                else
                {
                    self->ability_effect.object = 0;
                }

                break;
            }
        }
    }

    if ((previous_state & 0xFF) == 5)
    {
        Battle2CBCA0Object* attack_effect = self->attack_effect;

        if (attack_effect != 0)
        {
            bool is_attack_effect_loaded = battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, self->attack_effect_pool,
                                                                   self->attack_effect_slot, self->attack_effect_serial);

            if (is_attack_effect_loaded != 0)
            {
                set_motion_hold((BattlePartSet*)attack_effect->unk1f0, 0);
                resume_motion((BattlePartSet*)attack_effect->unk1f0);
                attack_effect->unk3a9 = 1;
                attack_effect->unk360 = 0x3D124925;
            }

            self->attack_effect = 0;
            self->attack_effect_pool = -1;
            self->attack_effect_slot = -1;
            self->attack_effect_serial = -1;
        }
    }

    update_player_on_state_change((Battle276C80Actor*)self, state, previous_state);
}

class Battle2C5D70Object4;
struct Battle2CD5C0Object2;
class BattleActor;
class BattleEffect;
struct BattleIndexedData;

struct BattlePartSet;
class BattlePlayerActor;

class Battle2CFD50Object;
struct Battle2CFD50Object4;
class Battle2D01A0Object;
struct Battle3B5870Object;

extern u8 D_1607B0[];
extern float D_3E0478[];
extern u8 D_3E0B18[];
extern u8 D_3E0B20[];
extern u8 D_3E0B28[];
extern u8 D_3E0B38[];

/**
 * @brief Update Nel, and end the abilities that go on by themselves: the whirlwind, the lightning and the flying blade.
 */
void BattleNelActor::update()
{
    bool has_ended;

    if (unk544_bits.is_countered != 0 && (this->BattlePlayerActor::update(), (g_battle->status->pause_flags & 0x13) == 0) && ability_active != 0)
    {
        switch (ability)
        {
        case 0x43:
            update_active_fujin(this);
            return;
        case 0x42:
            float elapsed = unk2f40;

            if (!(elapsed < 0.0f))
            {
                float time = elapsed;
                time += g_frame_ticks;

                if (!(time < raikouha_duration))
                {
                    ability_active = 0;
                    unkcda = 0;
                }

                unk2f40 = time;
                return;
            }

            break;
        case 0x45:
            BattleEffect* kokuyousen = (BattleEffect*)kokuyousen_effect;
            has_ended = 1;

            if (kokuyousen != 0)
            {
                bool is_loaded = battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, kokuyousen_effect_pool, kokuyousen_effect_slot,
                                                         kokuyousen_effect_serial);

                if (is_loaded && kokuyousen->is_finished == 0)
                {
                    has_ended = 0;
                }
            }

            if (has_ended)
            {
                ability_active = 0;
                unkcda = 0;
            }

            break;
        }
    }
}

struct Battle2CF9D0Object
{
    s32 unk00;
    u8 unk04[0x2EBC];
    s32 unk2ec0;
    s16 unk2ec4;
    s16 unk2ec6;
    s32 unk2ec8;
    s32 unk2ecc;
    s16 unk2ed0;
    s16 unk2ed2;
    s32 unk2ed4;
    s32 unk2ed8;
    s16 unk2edc;
    s16 unk2ede;
    s32 unk2ee0;
    s32 unk2ee4;
    s16 unk2ee8;
    s16 unk2eea;
    s32 unk2eec;
    s32 unk2ef0;
    u8 unk2ef4[0x8];
    s32 unk2efc;
    u8 unk2f00[0x8];
    s32 unk2f08;
    u8 unk2f0c[0x8];
    s32 unk2f14;
};

/**
 * @brief Construct Nel without any skill effects.
 * @param self Memory of the actor.
 * @return The actor.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_002CF9D0(Battle2CF9D0Object* self)
{
    func_0027AE10((Battle27AE10Object2*)self);
    self->unk00 = (s32)D_1607B0;
    self->unk2ec0 = 0;
    self->unk2ec4 = -1;
    self->unk2ec6 = -1;
    self->unk2ec8 = -1;
    self->unk2ecc = 0;
    self->unk2ed0 = -1;
    self->unk2ed2 = -1;
    self->unk2ed4 = -1;
    self->unk2ed8 = 0;
    self->unk2edc = -1;
    self->unk2ede = -1;
    self->unk2ee0 = -1;
    self->unk2ee4 = 0;
    self->unk2ee8 = -1;
    self->unk2eea = -1;
    self->unk2eec = -1;
    self->unk2ef0 = 0;
    self->unk2efc = 0;
    self->unk2f08 = 0;
    self->unk2f14 = 0;
    return self;
}
