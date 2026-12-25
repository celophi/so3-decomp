#include "overlays/3454-00/enemies/iseria_queen.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/battle_laser.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_stage.h"
#include "overlays/3454-00/characters/base_polygon.h"
#include "overlays/3454-00/characters/battle_field.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_element.h"
#include "overlays/3454-00/characters/character_element2.h"
#include "overlays/3454-00/characters/character_element3.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/character_placement.h"
#include "overlays/3454-00/characters/character_voice.h"
#include "overlays/3454-00/characters/enemy_behavior.h"
#include "overlays/3454-00/characters/enemy_character.h"
#include "overlays/3454-00/characters/enemy_character_common.h"
#include "overlays/3454-00/characters/enemy_plan.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/base_polygon_object.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/effect_owner.h"
#include "overlays/3454-00/effects/general_attack_object.h"
#include "overlays/3454-00/effects/multi_wave_object.h"
#include "overlays/3454-00/interface/effect_manager.h"
#include "overlays/3454-00/interface/screen_mask.h"
#include "overlays/3454-00/system/battle_setup.h"

class BattleActor;
class BattleEffect;
class BattleGeneralAttack;
struct BattleIndexedData;
struct ResidentSoundEmitter;

class BattleEnemyActor;
struct BattlePartSet;
struct IndexedRecordTableOwnertext_003C1A40;
struct Obj27E060;

struct Battle24FFF0Object;
struct Battle270480Object4;
class Battle27E740Object2;
struct Battle290B90Object;
struct Battle2AAA10Object;
struct Battle31ADB0Object3;
class Battle31AFF0Object;
class Battle31AFF0Object3;
struct Battle31AFF0Object4;
struct Battle31AFF0Object5;
struct Battle31AFF0Object6;
struct Battle31B310Object3;
class Battle31B310Object5;
struct Battle31B310Object6;
struct Battle31B310Object7;
class Battle31B480Object3;
struct Battle31B480Object6;
struct Battle31B480Object7;
struct Battle31B480Object8;
struct Battle31B8F0Object;
class Battle31BBD0Object6;
class Battle31BBD0Object7;
struct Battle31BF90Object3;
class Battle31BF90Object4;
class Battle31BF90Object5;
struct Battle31C900Object5;
struct Battle31C900Object6;
struct Battle31C900Object8;
struct Battle31C900Object9;
class Battle31D710Object10;
class Battle31D710Object11;
struct Battle31D710Object6;
struct Battle31D710Object9;
struct Battle3B5EA0Object;
class Battle3C6D60Object5;

extern Battle31C900Object5* D_1B6180;
extern Battle31C900Object6* D_1B6184;
extern s32 D_3DDA40[];
extern u8 D_3E2EC0[];
extern u8 D_3E2ED0[];
extern u8 D_3E2EE0[];
extern u8 D_3E2EF0[];
extern u8 D_3E2F00[];
extern u8 D_3E2F10[];
extern u8 D_3E2F20[];
extern s32 D_3E2F30[];
extern u8 D_3E2F48[];
extern u8 D_3E3C18[];
extern u8 D_3E3C28[];

s32 func_004B46E0(s32 value0, s32 value1, s32 value2, float value3);

s32 func_004BDAA0(void* object0, void* object1, u8 value2, u8 value3);

float func_004CCBE0(void* object0, void* object1);

struct Battle31ADB0Object2
{
    u8 unk00[0x1AC];
    u8 unk1ac;
    u8 unk1ad[0xAB];
    s32 unk258;
    u8 unk25c[0x24];
    Battle31ADB0Object3* unk280;
    u8 unk284[0x4];
    s32 unk288;
    s32 unk28c;
};

struct Battle31ADB0Object3
{
    u8 unk00[0x3018];
    float unk3018[1];
};

struct Battle31ADB0Object
{
    u8 unk00[0x28C];
    s32 unk28c;
};

/**
 * @brief Update the laser once per frame. When it reaches a star it makes the star glow, hits what is near and goes on
 *        to the next star. After the fifth it ends with a larger hit.
 */
void BattleIseriaQueenLaser::update()
{
    Battle31ADB0Object2* self = (Battle31ADB0Object2*)this;
    u8 stage;
    s32 next_star;
    u8 old_stage = self->unk1ac;

    if (old_stage == 1 || old_stage == 2)
    {
        self->unk258 = 0x3C23D70A;
    }

    ((BattleGeneralLaser*)((Battle3C6D60Object5*)self))->BattleGeneralLaser::update();

    if (old_stage == 0 && ((stage = self->unk1ac, stage == 1) || stage == 2))
    {
        s32 bounces = self->unk28c;
        s32 star = self->unk288;

        if (bounces != 5)
        {
            next_star = star + D_3E2F30[bounces];

            if (bounces == 4)
            {
                next_star |= 0x100;
            }

            self->unk280->unk3018[star % 0xC] = 1.0f;
            Battle31ADB0Object* laser =
                (Battle31ADB0Object*)shoot_iseria_queen_laser((Battle31B480Object6*)self->unk280, self->unk288, next_star, (Battle31B480Object7*)D_3E2F48, 0);

            if (laser != 0)
            {
                self->unk28c++;
                laser->unk28c = self->unk28c;
            }

            hit_actors_near_star((Battle31AFF0Object4*)self->unk280, next_star, 1, 0x12, 250.0f);
            create_star_wave((Battle31B8F0Object*)self->unk280, 0, next_star, 0, 100.0f, 0.0f);
            return;
        }

        create_star_explosion((Battle31B310Object3*)self->unk280, star);
        create_star_wave((Battle31B8F0Object*)self->unk280, 0, star, 0, 300.0f, 0.0f);
    }
}

/**
 * @brief Start a skill. Binding Field is refused while the last field is still there.
 * @param self Enemy that acts.
 * @param action Action number of the skill.
 * @param target Target of the skill.
 * @param unused Not used.
 */
void start_iseria_queen_skill(BattleIseriaQueenActor* self, s32 action, s32 target, s32 unused)
{
    if (action == 0x13)
    {
        if (!(battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, self->binding_field_pool, self->binding_field_slot,
                                      self->binding_field_serial) &
              0xFF))
        {
            self->binding_field_slot = -1;
            self->binding_field_serial = -1;
            self->binding_field_pool = -1;
            self->binding_field = 0;
        }

        if (!(is_other_object(self->binding_field, 0) != 0))
        {
            goto block_5;
        }
    }
    else
    {
    block_5:
        start_enemy_skill((Battle27E740Object2*)self, action, (BattleActor*)target);
    }
}

struct Battle31AFF0Object7
{
    Battle31AFF0Object* unk00[12];
};

struct Battle31AFF0Object4
{
    u8 unk00[0x520];
    float unk520;
    u8 unk524[0xDC];
    s32 unk600[2670];
    Battle31AFF0Object7 unk2fb8[3];
    float unk3048[1];
};

class Battle31AFF0Object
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

    virtual float func_slot60();

    u8 unk04[0x5D];
    u8 unk61;
    u8 unk62[0x3A];
    float unk9c;
    u8 unka0[0xC];
    float unkac;
    u8 unkb0[0xC];
    float unkbc;
};

struct Battle31AFF0Object5
{
    u8 unk00[0x78];
    Battle31AFF0Object6* unk78[1];
};

struct Battle31AFF0Object6
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x21C];
    Battle31AFF0Object3* unk28c;
    u8 unk290[0x290];
    float unk520;
};

class Battle31AFF0Object3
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

float battle_apply_attack_hit(void* object0, void* object1, void* object2, s32 value3, s32 value4, void* object5, s32 value6, s32 value7, s32 value8);

/**
 * @brief Hit every player character near a star, measured on the ground.
 * @param self Enemy that acts.
 * @param star Number of the star. The row is in the upper bits.
 * @param attack_kind Kind of the attack, 1 for actions and skills.
 * @param attack_index Action number of the attack.
 * @param range Distance added to her radius.
 */
void hit_actors_near_star(Battle31AFF0Object4* self, s32 star, s32 attack_kind, s32 attack_index, float range)
{
    float radius;
    s32 star_index;
    Battle31AFF0Object5* characters;
    s32 index;
    Battle31AFF0Object6* actor;
    FieldVec4A node_position;
    FieldVec4A direction;
    FieldVec4A node_position2;
    FieldVec4A direction2;
    s32 row = star >> 8;
    star_index = star & 0xFF;
    star_index = star_index % 0xC;
    Battle31AFF0Object* star_node = self->unk2fb8[row].unk00[star_index];

    if (star_node->unk61 == 0)
    {
        star_node->func_slot60();
    }

    index = 0;

    BattleState* battle = g_battle;

    Battle31AFF0Object* star_node2 = self->unk2fb8[row].unk00[star_index];
    node_position.x = star_node2->unk9c;
    node_position.y = star_node2->unkac;
    node_position.z = star_node2->unkbc;
    node_position.y = 0.0f;
    node_position.w = 1.0f;

    characters = (Battle31AFF0Object5*)battle->app->characters;

    radius = range + self->unk520;

    while (index < 0xB)
    {
        actor = characters->unk78[index];

        if (actor != 0 && battle_get_side((BattleActor*)actor, 0) == 0 && !battle_actor_is_down((BattleActor*)actor) &&
            !is_out_of_battle((const BattleObjectB84*)actor))
        {
            direction = actor->unk60;
            direction.y = 0.0f;
            subtract_xyz(&direction, &direction, &node_position);
            float distance = vector_length(&direction);
            distance -= radius + actor->unk520;

            if (distance < 0.0f)
            {
                func_004CF5E0(&direction);
                float radius2 = actor->unk520;
                direction.x *= radius2;
                direction.y *= radius2;
                direction.z *= radius2;
                direction.w *= radius2;
                direction2 = direction;
                Battle31AFF0Object3* body_node = actor->unk28c;

                if (body_node->unk61 == 0)
                {
                    body_node->func_slot60();
                }

                node_position2.x = body_node->unk9c;
                node_position2.y = body_node->unkac;
                node_position2.z = body_node->unkbc;
                node_position2.w = 1.0f;
                add_xyz(&direction, &direction, &node_position2);
                battle_apply_attack_hit(self, actor, &direction, attack_kind, attack_index, 0, 0x100, 0, 0);
                self->unk600[index]++;
                self->unk3048[star_index] = 30.0f;
            }
        }

        index++;
    }
}

struct Battle31B310Object3
{
    u8 unk00[0x2FE8];
    Battle31B310Object5* unk2fe8[1];
};

class Battle31B310Object5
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

    virtual void func_slot60(s32 value0);

    u8 unk04[0x5D];
    u8 unk61;
    u8 unk62[0x3A];
    float unk9c;
    u8 unka0[0xC];
    float unkac;
    u8 unkb0[0xC];
    float unkbc;
};

struct Battle31B310Object
{
    u8 unk00[0x18];
    Battle31B310Object6* unk18;
};

struct Battle31B310Object6
{
    u8 unk00[0x6C];
    Battle31B310Object7* unk6c;
};

struct Battle31B310Object7
{
    u8 unk00[0x78];
    void* unk78;
};

struct Battle31B310Object2
{
    u8 unk00[0x58];
    ResidentSoundEmitter* unk58;
    u8 unk5c[0x594];
    s32 unk5f0;
};

/**
 * @brief Create the attack on the ground below a star.
 * @param self Enemy that acts.
 * @param star Number of the star.
 */
void create_star_explosion(Battle31B310Object3* self, s32 star)
{
    FieldVec4A ground_position;
    s32 index = star & 0xFF;
    index = index % 12;
    Battle31B310Object5* part = self->unk2fe8[index];

    if (part->unk61 == 0)
    {
        part->func_slot60(index);
    }

    part = self->unk2fe8[index];
    ground_position.x = part->unk9c;
    ground_position.y = part->unkac;
    ground_position.z = part->unkbc;
    ground_position.w = 1.0f;
    battle_sample_ground_height((BattleStage*)(Battle265660Object2*)(((Battle31B310Object*)g_battle)->unk18->unk6c->unk78), &ground_position,
                                (Battle265660Object3*)&ground_position.y);
    ground_position.y -= 10.0f;
    Battle31B310Object2* attack = (Battle31B310Object2*)battle_enemy_create_attack((BattleEnemyActor*)self, (Battle27BF90Object6*)D_3E2F00, 4,
                                                                                   (Battle27BF90Object7*)&ground_position, 0, 0, 0, 0.0f);

    if (attack != 0)
    {
        set_attack_windows_enabled((Battle3C8350Object*)attack, 0);
        attack->unk5f0 = 0;
        add_attack_window((Battle3C8390Object2*)attack, 4, 5.0f, 55.0f);
        set_attack_window_sound((IndexedRecordTableOwnertext_003C1A40*)attack, 0, 0x187);
        resident_sound_play_at(g_sound, 0x1BD, attack->unk58, 0, 0, 0x7F, 0);
        resident_sound_play_at(g_sound, 0x206, attack->unk58, 0, 0, 0x7F, 0);
    }
}

class Battle31B480Object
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
    FieldVec4A unk90;
    u8 unka0[0x30];
    s32 unkd0;
    s32 unkd4;
    u8 unkd8[0x10];
    s32 unke8;
    u8 unkec[0x4];
    FieldVec4A unkf0;
    u8 unk100[0x74];
    s32 unk174;
    Battle31B480Object6* unk178;
    u8 unk17c[0x14];
    float unk190;
    u8 unk194[0x4];
    s32 unk198;
    s32 unk19c;
    u8 unk1a0[0x42];
    s8 unk1e2;
    s8 unk1e3;
    u8 unk1e4[0x74];
    float unk258;
    float unk25c;
    float unk260;
    float unk264;
    float unk268;
    float unk26c;
    s32 unk270;
    u8 unk274[0x2];
    s8 unk276;
    u8 unk277[0x1];
    s8 unk278;
    u8 unk279[0x7];
    Battle31B480Object6* unk280;
    s32 unk284;
    s32 unk288;
};

struct Battle31B480Object9
{
    Battle31B480Object3* unk00[12];
};

struct Battle31B480Object6
{
    u8 unk00[0x561];
    u8 unk561;
    u8 unk562[0x626];
    s32 unkb88;
    u8 unkb8c[0x134];
    u8 unkcc0[8952];
    Battle31B480Object9 unk2fb8[1];
};

class Battle31B480Object2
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

struct Battle31B480Object7
{
    float unk00;
    float unk04;
    float unk08;
};

class Battle31B480Object3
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

struct Battle31B480Object8
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    Battle31B480Object* unk0c;
};

s32 func_00100AC0(u32 value0, s32 value1);

/**
 * @brief Shoot a laser from one star to another.
 * @param self Enemy that acts.
 * @param from_star Star to start at. Below zero to start above the center of the field.
 * @param to_star Star to end at. The row is in the upper bits.
 * @param laser_settings Speed and lengths of the laser.
 * @param ref Receives the handle of the laser. May be null.
 * @return The laser, or 0 when it could not be created.
 */
s32 shoot_iseria_queen_laser(Battle31B480Object6* self, s32 from_star, s32 to_star, Battle31B480Object7* laser_settings, Battle31B480Object8* ref)
{
    FieldVec4A position2;
    FieldVec4A position;
    FieldVec4A direction;
    FieldVec4A facing;
    float inverse_length;
    Battle31B480Object* laser = (Battle31B480Object*)new (0) BattleIseriaQueenLaser;
    Battle31B480Object* laser2 = laser;
    s32 row = to_star >> 8;
    to_star &= 0xFF;
    to_star %= 12;
    s32 slot = -1;
    s32 serial = -1;

    if (laser2 != 0)
    {
        laser2->unk174 = self->unkb88;
        laser2->unk178 = self;
        ((Battle31B480Object2*)&laser2->unkd0)->func_slot2C();
        laser2->unk280 = self;
        s32 action = self->unk561;
        laser2->unk198 = 1;
        laser2->unk19c = action;
        set_hit_flash((Battle3B4160Object*)&laser2->unkd0, 0x21, 0);
        laser2->unk288 = to_star;
        laser2->unk278 = 1;
        laser2->unk190 = 42.0f;
        laser2->unk26c = 30.0f;
        laser2->unk258 = laser_settings->unk00;
        laser2->unk270 = (s32)laser_settings->unk04;
        float max_length = laser_settings->unk08;
        laser2->unk276 = 1;
        laser2->unk264 = max_length;

        if (max_length != 0.0f)
        {
            inverse_length = 1.0f / max_length;
        }
        else
        {
            inverse_length = 1.0f;
        }

        laser2->unk268 = inverse_length;

        if (from_star < 0)
        {
            clear_vector((LibVector4*)&position2);
            position2.y = -160.0f;
        }
        else
        {
            from_star &= 0xFF;
            from_star %= 12;
            Battle31B480Object3* from_node = self->unk2fb8[0].unk00[from_star];

            if (from_node->unk61 == 0)
            {
                from_node->func_slot60();
            }

            Battle31B480Object3* from_node2 = self->unk2fb8[0].unk00[from_star];
            position2.x = from_node2->unk9c;
            position2.y = from_node2->unkac;
            position2.z = from_node2->unkbc;
            position2.w = 1.0f;
        }

        Battle31B480Object3* to_node = self->unk2fb8[row].unk00[to_star];

        if (to_node->unk61 == 0)
        {
            to_node->func_slot60();
        }

        Battle31B480Object3* to_node2 = self->unk2fb8[row].unk00[to_star];
        position.x = to_node2->unk9c;
        position.y = to_node2->unkac;
        position.z = to_node2->unkbc;
        position.w = 1.0f;
        direction.x = position.x - position2.x;
        direction.y = position.y - position2.y;
        direction.z = position.z - position2.z;
        direction.w = position.w;
        float distance = vector_length(&direction);
        distance -= 80.0f;
        laser2->unk25c = distance;
        laser2->unk260 = 0.2f * distance;
        func_004CF5E0(&direction);
        laser2->unkf0 = direction;
        laser2->unk1e2 = 0;
        func_004CCC50(&facing, &direction, 0.0f);
        laser2->unk90 = facing;
        vu0_move_along_xyz(&position2, &position2, &direction, 80.0f);
        bool has_failed = 1;
        laser2->unk60 = position2;
        laser2->unk1e3 = 0;

        if (laser2->func_slot50(battle_get_indexed_entry((BattleIndexedData*)self->unkcc0, 30), 0, 0) & 0xFF)
        {
            void* effects = (void*)(s32)g_battle->app->effects;
            slot = battle_add_effect((Battle243E90Object3*)effects, laser2, 1, 2);

            if (slot >= 0)
            {
                laser2->unkd0 = 2;
                laser2->unkd4 = slot;
                serial = battle_get_effect_serial((Battle243E00Object2*)effects, 2, slot);
                has_failed = 0;
            }
        }

        if (has_failed)
        {
            laser2->func_slot10();
            laser2 = 0;
            func_00121FE0(0);
        }
    }

    if (ref != 0)
    {
        ref->unk00 = slot;
        ref->unk04 = serial;
        ref->unk08 = 2;
        ref->unk0c = laser2;
    }

    return (s32)laser2;
}

struct Battle31B8F0Layer
{
    FieldVec4A start_size;
    FieldVec4A end_size;
    u8 unk20[0x10];
    FieldVec4A offset;
    u8 unk40[0x4];
    u32 color;
    u8 unk48[0x8];
};

struct Battle31B8F0Particles
{
    Battle31B8F0Layer layers[2];
    FieldVec4A position;
    s32 unkb0;
    s16 unkb4;
    s32 unkb8;
    s32 unkbc;
};

struct Battle31B8F0Shape
{
    float unk00;
    float unk04;
    float unk08;
    float unk0c;
    float unk10;
    float unk14;
};

struct Battle31B8F0Shapes
{
    Battle31B8F0Shape entries[3];
};

extern Battle31B8F0Shapes D_3DDA80;

class Battle31B8F0Part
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

struct Battle31B8F0Row
{
    Battle31B8F0Part* parts[12];
};

struct Battle31B8F0Object
{
    u8 unk00[0x2FB8];
    Battle31B8F0Row unk2fb8[1];

    Battle31B8F0Row* get_rows()
    {
    return unk2fb8;
    }

    Battle31B8F0Row* get_row(s32 row)
    {
    return get_rows() + row;
    }
};

/**
 * @brief Show a wave of two rings at a star.
 * @param self Enemy that acts.
 * @param kind Entry of the table with the sizes.
 * @param star Number of the star. Below zero to use the position.
 * @param position Place of the wave when no star is given.
 * @param first_height Height of the first ring.
 * @param second_height Height of the second ring.
 */
void create_star_wave(Battle31B8F0Object* self, s32 kind, s32 star, FieldVec4A* position, float first_height, float second_height)
{
    Battle31B8F0Shapes shapes = D_3DDA80;
    Battle31B8F0Particles particles;
    Battle31B8F0Layer* layers = particles.layers;

    if (star < 0)
    {
        particles.position = *position;
        particles.position.y = -30.0f;
    }
    else
    {
        s32 row = star >> 8;
        star &= 0xFF;
        star %= 12;
        Battle31B8F0Part** slot = &self->get_row(row)->parts[star];
        Battle31B8F0Part* part = *slot;

        if (part->unk61 == 0)
        {
            part->func_slot60();
        }

        Battle31B8F0Part* part2 = *slot;
        particles.position.x = part2->unk9c;
        particles.position.y = part2->unkac;
        particles.position.z = part2->unkbc;
        particles.position.w = 1.0f;
    }

    Battle31B8F0Shape* shape = &shapes.entries[kind];
    layers[0].offset.x = shape->unk10;
    layers[0].offset.y = shape->unk14;
    layers[0].color = 0x70FFFFFF;
    layers[0].offset.w = 0.0f;
    layers[0].offset.z = first_height;
    float first_start = shape->unk00;
    layers[0].start_size.x = first_start;
    layers[0].start_size.y = first_start;
    layers[0].start_size.z = 0.0f;
    layers[0].start_size.w = 0.0f;
    float end = shape->unk04;
    layers[0].end_size.x = end;
    layers[0].end_size.y = end;
    layers[0].end_size.z = 0.0f;
    layers[0].end_size.w = 0.0f;
    layers[1].offset.x = shape->unk10;
    layers[1].offset.y = shape->unk14;
    layers[1].color = 0x10FFFFFF;
    layers[1].offset.w = 0.0f;
    layers[1].offset.z = second_height;
    float second_start = shape->unk08;
    layers[1].start_size.x = second_start;
    layers[1].start_size.y = second_start;
    layers[1].start_size.z = 0.0f;
    layers[1].start_size.w = 0.0f;
    float second_end = shape->unk0c;
    layers[1].end_size.x = second_end;
    layers[1].end_size.y = second_end;
    layers[1].end_size.z = 0.0f;
    layers[1].end_size.w = 0.0f;
    particles.unkb0 = 0x24;
    particles.unkb4 = -1;
    particles.unkb8 = 0;
    particles.unkbc = 0;
    battle_create_multi_wave((Battle39FAD0Object6*)&particles, 0, 0);
}

/**
 * @brief Remember what Binding Field did. A character that can still act and did not guard is caught, and three of
 *        four times True Judgment may follow.
 * @param hit_actor Actor that was hit.
 * @param attack_kind Kind of the attack, 1 for actions and skills.
 * @param attack_index Action number of the attack.
 * @param damage HP damage.
 * @param mp_damage MP damage.
 * @param is_guarded Whether the actor guarded.
 */
void BattleIseriaQueenActor::record_damage_dealt(void* hit_actor, s32 attack_kind, s32 attack_index, s32 damage, s32 mp_damage, u8 is_guarded)
{
    if (attack_kind == 1 && attack_index == 0x13)
    {
        if (get_actor_disable_flags((BattleActor*)(Battle290B90Object*)hit_actor) == 0)
        {
            if (is_guarded == 0)
            {
                if ((battle_random() & 0xFF) <= 0xC0)
                {
                    binding_result = 1;
                }
                else
                {
                    binding_result = 2;
                }

                bound_actor = (BattleActor*)hit_actor;
                return;
            }
        }

        binding_result = -1;
    }
}

struct Battle31BBD0Slots
{
    s32 unk00[8];
    u8 unk20[0x3];
    u8 unk23;
};

struct Battle31BBD0Names
{
    void* unk00[3];
};

extern Battle31BBD0Names D_3DDA70;

class Battle31BBD0Object6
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

    virtual float func_slot60();

    u8 unk04[0x5D];
    u8 unk61;
    u8 unk62[0x3A];
    float unk9c;
    u8 unka0[0xC];
    float unkac;
    u8 unkb0[0xC];
    float unkbc;
};

class Battle31BBD0Object7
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

    virtual float func_slot50(s32 value0, float value1);
};

/** @brief Run True Judgment: create the attack and send waves out from its three nodes while they move. */
void BattleIseriaQueenActor::update_skill_3()
{
    FieldVec4A node_position;

    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        this->attack.object =
            (BattleGeneralAttack*)battle_enemy_create_attack(this, (Battle27BF90Object6*)D_3E2F20, 4, (Battle27BF90Object7*)&position,
                                                             (Battle27BF90Object8*)&rotation, (s32)model, (Battle27BF90Object9*)&this->attack.slot, 0.0f);

        if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, this->attack.pool, this->attack.slot, this->attack.serial) == 0)
        {
            this->attack.slot = -1;
            this->attack.serial = -1;
            this->attack.pool = -1;
            this->attack.object = 0;
        }

        BattleGeneralAttack* attack = this->attack.object;

        if (is_other_object(attack, 0) != 0)
        {
            attack->shape_follows_node = 1;
            attack->shape_node = (void*)func_00473390(attack->model, D_3E3860);
            Battle31BBD0Names node_names = D_3DDA70;
            Battle31BBD0Slots* slots = (Battle31BBD0Slots*)this->attack.object->part_set.parts;
            s32 animation_file = slots->unk00[slots->unk23];

            for (s32 i = 0; i < 3; i++)
            {
                judgment_nodes[i] = (Battle31BBD0Object6*)func_00473390(this->attack.object->model, node_names.unk00[i]);

                if (judgment_nodes[i] != 0)
                {
                    judgment_animations[i] = (Battle31BBD0Object7*)func_004BDAA0((void*)(animation_file + 0xB0), judgment_nodes[i], 10, 0);
                }

                judgment_times[i] = 0.0f;
                judgment_key_times[i] = 0.0f;
            }

            skill_sequencer = (s32)start_actor_sequencer(this, (void*)battle_get_indexed_entry(&effect_records, 0x2E));
        }
        else
        {
            judgment_animations[0] = 0;
            judgment_animations[1] = 0;
            judgment_animations[2] = 0;
        }

        action_step++;
        break;
    }

    battle_enemy_update_action(this);

    if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, this->attack.pool, this->attack.slot, this->attack.serial) == 0)
    {
        this->attack.slot = -1;
        this->attack.serial = -1;
        this->attack.pool = -1;
        this->attack.object = 0;
    }

    if (is_other_object(this->attack.object, 0) != 0)
    {
        for (s32 i = 0; i < 3; i++)
        {
            if (judgment_animations[i] != 0)
            {
                ((Battle31BBD0Object7*)judgment_animations[i])
                    ->func_slot50((s32)&judgment_times[i], battle_get_part_frame((BattlePartSet*)this->attack.object->part_set.parts));
                judgment_times[i] += 0.5f;

                if ((s32)judgment_times[i] > (s32)judgment_key_times[i])
                {
                    if (((Battle31BBD0Object6*)judgment_nodes[i])->unk61 == 0)
                    {
                        ((Battle31BBD0Object6*)judgment_nodes[i])->func_slot60();
                    }

                    Battle31BBD0Object6* part = (Battle31BBD0Object6*)judgment_nodes[i];
                    node_position.x = part->unk9c;
                    node_position.y = part->unkac;
                    node_position.z = part->unkbc;
                    node_position.w = 1.0f;

                    switch (i)
                    {
                    case 0:
                        create_star_wave((Battle31B8F0Object*)this, 1, -1, &node_position, 10.0f, 0.0f);
                        break;
                    case 1:
                        create_star_wave((Battle31B8F0Object*)this, 1, -1, &node_position, 150.0f, 0.0f);
                        break;
                    case 2:
                        create_star_wave((Battle31B8F0Object*)this, 2, -1, &node_position, 200.0f, 100.0f);
                        break;
                    }

                    judgment_key_times[i] = judgment_times[i];
                }
            }
        }
    }
}

struct Battle31BF90Object2
{
    u8 unk00[0x50];
    void* unk50;
    u8 unk54[0x4];
    ResidentSoundEmitter* unk58;
    u8 unk5c[0x234];
    u8 unk290[180];
    Battle31BF90Object3* unk344;
    u8 unk348[0x4];
    s32 unk34c;
    u8 unk350[0x10];
    s32 unk360;
    u8 unk364[0x45];
    s8 unk3a9;
};

struct Battle31BF90Object3
{
    s32 unk00;
    s32 unk04;
};

class Battle31BF90Object4
{
public:
    virtual void func_slot08(s32 value0);
};

struct Battle31BF90Object8
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s8 unk0c;
    u8 unk0d[0x3];
    float unk10;
    float unk14;
    float unk18;
    float unk1c;
    s32 unk20;
    u8 unk24[0xC];
};

class Battle31BF90Object5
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
    u8 unk62[0x2E];
    FieldVec4A unk90[3];
    FieldVec4A unkc0;

    FieldVec4A* get_row(s32 index)
    {
    return &unk90[index];
    }

    FieldVec4A& row(s32 index)
    {
    return unk90[index];
    }
};

s32 func_00100AC0(u32 value0, s32 value1);

void* func_0024FFF0(Battle24FFF0Object* self);

void set_model_render_mode(Battle270480Object4* self, u8 value);

/**
 * @brief Subtract one position from another; w stays the one of the first.
 */
static inline void subtract_position(FieldVec4A* out, const FieldVec4A* a, const FieldVec4A* b)
{
    float x = a->x;
    out->x = x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
    out->w = a->w;
}

/**
 * @brief Run Binding Field: put the field on the target and wait up to 120 ticks for a catch. When it can go on,
 *        vanish in a white fade, appear in front of the caught character and start True Judgment.
 */
void BattleIseriaQueenActor::update_skill_2()
{
    float marker;
    FieldVec4A position;
    Battle31BF90Object8 fade_settings;
    FieldVec4A color;
    FieldVec4A destination;
    FieldVec4A direction;
    FieldVec4A color2;
    FieldVec4A back_offset;

    if (g_battle->status->phase >= 5)
    {
        this->binding_field = 0;
        attack.object = 0;
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        battle_enemy_play_voice(this, 0x1613);
        loop_motion_section(this, (s32)0x3E7, (s32)3, (s32)3, (s32)0);
        action_step++;
        action_counter2 = 0;
        break;
    case 1:
        get_motion_marker((BattlePartSet*)part_set.parts, &marker);

        if (!(marker < 3.0f))
        {
            this->binding_field = (Battle31BF90Object2*)(s32)battle_enemy_create_attack(this, (Battle27BF90Object6*)D_3E2F10, (s32)4,
                                                                                        (Battle27BF90Object7*)&this->target->position, (Battle27BF90Object8*)0,
                                                                                        (s32)model, (Battle27BF90Object9*)&binding_field_slot, (float)0.0f);

            if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, binding_field_pool, binding_field_slot, binding_field_serial) == 0)
            {
                binding_field_slot = -1;
                binding_field_serial = -1;
                binding_field_pool = -1;
                this->binding_field = 0;
            }

            Battle31BF90Object2* binding_field = this->binding_field;

            if (is_other_object(binding_field, 0) != 0)
            {
                cylinder_node = (void*)func_00473390(binding_field->unk50, D_3E3C18);
                wave_node = (void*)func_00473390((this->binding_field)->unk50, D_3E3C28);
                allocate_sound_slots((Battle3B5AC0Object2*)(this->binding_field)->unk290, 2);
                s32 sound = resident_sound_play_at(g_sound, 0x1A, (this->binding_field)->unk58, 0, 0, 40, 0);
                Battle31BF90Object3* sounds = (this->binding_field)->unk344;

                if (sounds != 0)
                {
                    sounds->unk00 = sound;
                }

                s32 sound2 = resident_sound_play_at(g_sound, 0x1A, (this->binding_field)->unk58, 0, 0, 40, -0xBB8);
                Battle31BF90Object3* sounds2 = (this->binding_field)->unk344;

                if (sounds2 != 0)
                {
                    sounds2->unk04 = sound2;
                }

                Battle31BF90Object2* effect = this->binding_field;
                effect->unk34c = 0x18;
            }
            else
            {
                cylinder_node = 0;
                wave_node = 0;
            }

            binding_result = 0;
            action_step++;
            action_timer = 120.0f;
        }

        break;
    case 2:
        if (binding_result != 0)
        {
            loop_motion_section(this, (s32)0, (s32)3, (s32)3, (s32)0);

            if (binding_result == 1)
            {
                position = this->position;

                if (!(vector_distance(&position, (u8*)&bound_actor->position) < 400.0f))
                {
                    binding_result = 2;
                }
            }

            if (binding_result < 0)
            {
                if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, binding_field_pool, binding_field_slot, binding_field_serial) == 0)
                {
                    binding_field_slot = -1;
                    binding_field_serial = -1;
                    binding_field_pool = -1;
                    this->binding_field = 0;
                }

                Battle31BF90Object2* binding_field2 = this->binding_field;

                if (is_other_object(binding_field2, 0) != 0)
                {
                    binding_field2->unk3a9 = 1;
                    binding_field2->unk360 = 0x3D124925;
                    this->binding_field = 0;
                }

                cylinder_node = 0;
                wave_node = 0;
                action_step = 0x63;
            }
            else
            {
                if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, binding_field_pool, binding_field_slot, binding_field_serial) == 0)
                {
                    binding_field_slot = -1;
                    binding_field_serial = -1;
                    binding_field_pool = -1;
                    this->binding_field = 0;
                }

                Battle31BF90Object2* binding_field3 = this->binding_field;

                if (is_other_object(binding_field3, 0) != 0)
                {
                    loop_motion_section((BattleActor*)binding_field3, (s32)3, (s32)1, (s32)1, (s32)0);
                }

                if (binding_result == 1)
                {
                    action_step++;
                    action_timer = 0.0f;
                }
                else
                {
                    action_step = 0x63;
                }
            }
        }
        else
        {
            float time = action_timer - D_1B6688;
            action_timer = time;

            if (time < 0.0f)
            {
                binding_result = -1;
            }
        }

        break;
    case 3:
        float time2 = action_timer + D_1B6688;
        action_timer = time2;

        if (!(time2 < 60.0f))
        {
            Battle31BF90Object4* white_fade = (Battle31BF90Object4*)func_00100AC0(0x130, 0);

            if (white_fade != 0)
            {
                white_fade = (Battle31BF90Object4*)(s32)func_0024FFF0((Battle24FFF0Object*)white_fade);
            }

            Battle31BF90Object4* white_fade2 = white_fade;

            if (white_fade2 != 0)
            {
                fade_settings.unk00 = 2;
                fade_settings.unk04 = 0xE0F0F0;
                fade_settings.unk10 = 10.0f;
                fade_settings.unk14 = 10.0f;
                fade_settings.unk18 = 10.0f;
                fade_settings.unk1c = 10.0f;
                fade_settings.unk08 = 0x60E0F0F0;
                fade_settings.unk20 = 0;
                fade_settings.unk0c = 0;
                bool is_added = 0;

                if (set_up_screen_fade((Battle24FE90Object*)white_fade2, &fade_settings, 0xFFEE6B, 3) != 0)
                {
                    BattleEffectManager* effects = g_battle->app->effects;
                    effects->inserts_first = 1;
                    s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, white_fade2, (s32)0, (s32)2);

                    if (slot >= 0)
                    {
                        screen_fade_slot = slot;
                        is_added = 1;
                        screen_fade_pool = 2;
                    }

                    g_battle->app->effects->inserts_first = 0;
                }

                if (!is_added)
                {
                    if (white_fade2 != 0)
                    {
                        white_fade2->func_slot08(1);
                    }

                    white_fade2 = 0;
                    func_00121FE0(0);
                }
            }

            screen_fade = white_fade2;
            action_step++;
            action_timer = 0.0f;
        }

        break;
    case 4:
        action_timer += D_1B6688;
        color = this->scale;
        float timer = action_timer;

        if (!(timer < 20.0f))
        {
            Battle31BF90Object5* body_node = (Battle31BF90Object5*)bound_actor->body_joint;

            if (body_node->unk61 == 0)
            {
                body_node->func_slot60();
            }

            destination.x = body_node->row(0).w;
            destination.y = body_node->row(1).w;
            destination.z = body_node->row(2).w;
            destination.w = 1.0f;
            direction.x = -1.0f;
            const void* local_direction = &direction;
            vu0_dot_matrix_rows(body_node->unk90, local_direction, &direction);
            battle_actor_turn_to(this, &direction, 0.0f);
            float radius = 400.0f + (this->radius + this->target->radius);
            direction.x *= radius;
            direction.y *= radius;
            direction.z *= radius;
            direction.w *= radius;
            back_offset = direction;
            this->destination.x = destination.x - direction.x;
            this->destination.y = destination.y - direction.y;
            this->destination.z = destination.z - direction.z;
            this->destination.w = destination.w;
            BattleActor* target_actor = this->target;
            this->target = 0;

            if (find_reachable_place(this, &destination, 1) != 0)
            {
                this->position = destination;
                this->target = target_actor;
            }
            else
            {
                this->target = target_actor;
                max_reach = 20.0f;

                if (find_reachable_place(this, &destination, 1) != 0)
                {
                    subtract_position(&direction, (const FieldVec4A*)&destination, (const FieldVec4A*)&this->position);
                    direction.y = 0.0f;
                    func_004CF5E0(&direction);
                    battle_actor_turn_to(this, &direction, 0.0f);
                    this->position = destination;
                }
            }

            color.w = 0.0f;
            action_step++;
            action_timer = 0.0f;
        }
        else
        {
            float fade = 0.05f * timer;
            color.w = 1.0f - fade;
        }

        battle_effect_body_set_color((Battle270810Object6*)this, &color);
        break;
    case 5:
        action_timer += D_1B6688;
        color2 = this->scale;
        float timer2 = action_timer;

        if (!(timer2 < 20.0f))
        {
            set_model_render_mode((Battle270480Object4*)this, (bool)0);
            color2.w = 1.0f;
            battle_actor_set_state((Battle2A0720Object4*)this, 0xFF);
            set_action(20);
            battle_actor_set_state((Battle2A0720Object4*)this, 0xC);
            begin_skill(1);
        }
        else
        {
            float fade = 0.05f * timer2;
            color2.w = 1.0f - (1.0f - fade);
        }

        battle_effect_body_set_color((Battle270810Object6*)this, &color2);
        break;
    }

    u8 step = action_step;

    if (step != 0x63)
    {
        if (step >= 3 && invincibility_timer < 10.0f)
        {
            invincibility_timer = 10.0f;
        }

        test_attack_hits((Battle2916B0Object4*)this);
        return;
    }

    battle_enemy_update_action(this);
}

struct Battle31C900Object13
{
    u8 unk00[0x40];
    FieldVec4A unk40;
    u8 unk50[0x10];
    FieldVec4A unk60;
    u8 unk70[0x180];
    u8 unk1f0[849];
    union
    {
    u8 unk541;
    BattleFlagBits unk541_bits;
    };
    u8 unk542[0x1F];
    u8 unk561;
    u8 unk562[0xE];
    u8 unk570;
    u8 unk571;
    u8 unk572[0x106];
    float unk678;
    u8 unk67c[0x3C];
    float unk6b8;
    u8 unk6bc[0x78];
    float unk734;
    float unk738;
    u8 unk73c[0x4BC];
    s32 unkbf8[50];
    u8 unkcc0[8932];
    s32 unk2fa4;
    s32 unk2fa8;
    s32 unk2fac;
    BattleEffectBody* unk2fb0;
    s32 unk2fb4;
    s32 unk2fb8[12];
    s32 unk2fe8[12];
};

struct Battle31C900Object2
{
    u8 unk00[0x2];
    u16 unk02;
};

struct Battle31C900Object3
{
    u8 unk00[0x2];
    u16 unk02;
};

struct Battle31C900Object5
{
    u8 unk00[0x7];
    s8 unk07;
    s8 unk08;
};

struct Battle31C900Object6
{
    u8 unk00[0x5];
    s8 unk05;
    s8 unk06;
};

struct Battle31C900Object8
{
    u8 unk00[0x78];
    Battle31C900Object9* unk78[1];
};

struct Battle31C900Object9
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x628];
    float unk698;
};

struct Battle31C900Object10
{
    u8 unk00[0x2];
    u16 unk02;
};

struct Battle31C900Object11
{
    u8 unk00[0x4];
    u16 unk04;
};

struct Battle31C900Object12
{
    u8 unk00[0x28C];
    s32 unk28c;
};

void set_model_render_mode(Battle270480Object4* self, u8 value);

float battle_apply_attack_hit(void* object0, void* object1, void* object2, s32 value3, s32 value4, void* object5, s32 value6, s32 value7, s32 value8);

/**
 * @brief Run Celestial Star: darken the field, move to the center, create the stars and shoot a laser at the next star
 *        every 30 ticks. She cannot be hit meanwhile.
 */
void BattleIseriaQueenActor::update_skill_1()
{
    Battle31C900Object13* self = (Battle31C900Object13*)this;
    FieldVec4A position;
    FieldVec4A hit_position;
    FieldVec4A color;
    FieldVec4A origin;
    FieldVec4A color2;
    FieldVec4A length_squared;

    if (g_battle->status->phase >= 5)
    {
        self->unk2fb0 = 0;
        self->unk570 = 100;
    }

    switch (self->unk570)
    {
    case 0:
        self->unk2fb4 = (s32)start_actor_sequencer((BattleEnemyActor*)self, (void*)battle_get_indexed_entry((BattleIndexedData*)self->unkcc0, 0x2C));
        loop_motion_section((BattleActor*)self, 0x270F, 3, 3, 0);
        self->unk570++;
        break;
    case 1:
        Battle31C900Object2* timing = (Battle31C900Object2*)(self->unkbf8[self->unk561] + 0x20);

        if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < (float)(u32)timing->unk02 - 30.0f))
        {
            set_field_dimmed((g_battle->app->stage_holder->stage), 1);
            self->unk570++;
        }

        break;
    case 2:
        Battle31C900Object3* timing2 = (Battle31C900Object3*)(self->unkbf8[self->unk561] + 0x20);

        if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < (float)(u32)timing2->unk02))
        {
            self->unk2fb0 = (BattleEffectBody*)create_enemy_model_effect((BattleEnemyActor*)self, (Battle27BD10Object3*)D_3E2EF0, 0, 0, 0,
                                                                         (Battle27BD10Object6*)&self->unk2fa4, 0.0f);

            if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, self->unk2fac, self->unk2fa4, self->unk2fa8) == 0)
            {
                self->unk2fa4 = -1;
                self->unk2fa8 = -1;
                self->unk2fac = -1;
                self->unk2fb0 = 0;
            }

            if (is_other_object(self->unk2fb0, 0) != 0)
            {
                for (s32 index = 0; index < 12; index++)
                {
                    D_1B6180->unk07 = index / 10 + 0x30;
                    D_1B6180->unk08 = index % 10 + 0x30;
                    D_1B6184->unk05 = index / 10 + 0x30;
                    D_1B6184->unk06 = index % 10 + 0x30;
                    self->unk2fb8[index] = func_00473390(self->unk2fb0->model, D_1B6180);
                    self->unk2fe8[index] = func_00473390(self->unk2fb0->model, D_1B6184);
                }

                BattleEffectBody* star_effect = self->unk2fb0;
                start_effect_sequencer((BattleGeneralAttack*)star_effect, (void*)battle_get_indexed_entry((BattleIndexedData*)self->unkcc0, 0x2D), 0);
            }

            set_model_render_mode((Battle270480Object4*)self, 2);
            Battle31C900Object8* characters = (Battle31C900Object8*)g_battle->app->characters;
            s32 index2 = 0;

            while (index2 < 0xB)
            {
                Battle31C900Object9* actor = characters->unk78[index2];

                if (actor != 0 && (void*)actor != (void*)self && !is_out_of_battle((const BattleObjectB84*)actor) && !battle_actor_is_down((BattleActor*)actor))
                {
                    position = actor->unk60;
                    vu0_length_squared_xyz(&position, &length_squared);

                    if (length_squared.x < 10000.0f)
                    {
                        hit_position = position;
                        float height = actor->unk698;
                        hit_position.y -= 0.6f * height;
                        self->unk541_bits.touches_ground = 1;
                        self->unk734 = 120.0f;
                        self->unk738 = 45.0f;
                        battle_apply_attack_hit(self, actor, &hit_position, 1, 0x12, 0, 0x100, 0, 0);
                        self->unk541_bits.touches_ground = 0;
                    }
                }

                index2++;
            }

            clear_vector((LibVector4*)&position);
            create_star_wave((Battle31B8F0Object*)self, 0, -1, &position, 35.0f, 0.0f);
            self->unk570++;
            self->unk678 = 0.0f;
        }

        break;
    case 3:
        self->unk678 += D_1B6688;
        color = self->unk40;
        float timer = self->unk678;

        if (!(timer < 24.0f))
        {
            clear_vector((LibVector4*)&origin);
            origin.w = 1.0f;
            self->unk60 = origin;
            self->unk570++;
            self->unk678 = 0.0f;
        }
        else
        {
            float fade = 0.041666668f * timer;
            color.w = 1.0f - fade;
        }

        battle_effect_body_set_color((Battle270810Object6*)self, &color);
        break;
    case 4:
        self->unk678 += D_1B6688;
        color2 = self->unk40;
        float timer2 = self->unk678;

        if (!(timer2 < 15.0f))
        {
            set_model_render_mode((Battle270480Object4*)self, 0);
            self->unk570++;
        }
        else
        {
            float fade = 0.06666667f * timer2;
            color2.w = 1.0f - (1.0f - fade);
        }

        battle_effect_body_set_color((Battle270810Object6*)self, &color2);
        break;
    case 5:
        if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, self->unk2fac, self->unk2fa4, self->unk2fa8) == 0)
        {
            self->unk2fa4 = -1;
            self->unk2fa8 = -1;
            self->unk2fac = -1;
            self->unk2fb0 = 0;
        }

        BattleEffectBody* star_effect2 = self->unk2fb0;

        if (is_other_object(star_effect2, 0) != 0)
        {
            Battle31C900Object10* timing3 = (Battle31C900Object10*)(self->unkbf8[self->unk561] + 40);

            if (!(battle_get_part_frame(&star_effect2->part_set) < (float)(u32)timing3->unk02))
            {
                self->unk570++;
                self->unk571 = 0;
                self->unk678 = 0.0f;
            }
        }
        else
        {
            self->unk570++;
        }

        break;
    case 6:
        if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, self->unk2fac, self->unk2fa4, self->unk2fa8) == 0)
        {
            self->unk2fa4 = -1;
            self->unk2fa8 = -1;
            self->unk2fac = -1;
            self->unk2fb0 = 0;
        }

        BattleEffectBody* star_effect3 = self->unk2fb0;

        if (is_other_object(star_effect3, 0) != 0)
        {
            Battle31C900Object11* timing4 = (Battle31C900Object11*)(self->unkbf8[self->unk561] + 40);

            if (!(battle_get_part_frame(&star_effect3->part_set) < (float)(u32)timing4->unk04))
            {
                self->unk570++;
            }
            else
            {
                float time = self->unk678 + D_1B6688;
                self->unk678 = time;

                if (!(time < 30.0f))
                {
                    Battle31C900Object12* laser = (Battle31C900Object12*)shoot_iseria_queen_laser((Battle31B480Object6*)self, -1, D_3DDA40[self->unk571],
                                                                                                  (Battle31B480Object7*)D_3E2F48, 0);

                    if (laser != 0)
                    {
                        laser->unk28c = 0;
                    }

                    self->unk571++;
                    self->unk571 = self->unk571 % 0xCu;
                    self->unk678 = 0.0f;
                }
            }
        }
        else
        {
            self->unk570++;
        }

        break;
    case 7:
        if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, self->unk2fac, self->unk2fa4, self->unk2fa8) == 0)
        {
            self->unk2fa4 = -1;
            self->unk2fa8 = -1;
            self->unk2fac = -1;
            self->unk2fb0 = 0;
        }

        if (is_equal((s32)self->unk2fb0, 0))
        {
            set_field_dimmed((g_battle->app->stage_holder->stage), 0);
            loop_motion_section((BattleActor*)self, 0, 3, 3, 0);
            self->unk570 = 100;
        }

        break;
    }

    u8 step = self->unk570;

    if (step >= 5 && step != 100 && self->unk6b8 < 10.0f)
    {
        self->unk6b8 = 10.0f;
    }

    battle_enemy_update_action((BattleEnemyActor*)self);
}

/** @brief Run the special attack: create the attack and start its sequence. */
void BattleIseriaQueenActor::update_special_attack_1()
{
    if (g_battle->status->phase >= 5)
    {
        this->attack.object = 0;
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        this->attack.object =
            (BattleGeneralAttack*)battle_enemy_create_attack(this, (Battle27BF90Object6*)D_3E2EE0, 4, (Battle27BF90Object7*)&position,
                                                             (Battle27BF90Object8*)&rotation, (s32)model, (Battle27BF90Object9*)&this->attack.slot, 0.0f);

        void* attack = (void*)(s32)this->attack.get();

        if (is_other_object(attack, 0) != 0)
        {
            start_effect_sequencer((BattleGeneralAttack*)(Battle3B3060Object3*)attack, (void*)battle_get_indexed_entry(&effect_records, 0x2B), 0);
        }

        action_step++;
        break;
    }

    battle_enemy_update_action(this);
}

struct Battle31D310Object4
{
    FieldVec4A unk00;
};

/**
 * @brief Run the current attack: create it with the files of the light or the heavy attack. The heavy one turns to the
 *        target before it hits.
 */
void BattleIseriaQueenActor::update_attack()
{
    FieldVec4A direction;
    void* settings;

    if (g_battle->status->phase >= 5)
    {
        this->attack.object = 0;
        action_step = 100;
    }

    u8 step = action_step;

    switch (step)
    {
    case 0:
        if (this->action == 0)
        {
            settings = D_3E2EC0;
        }
        else
        {
            settings = D_3E2ED0;
        }

        this->attack.object =
            (BattleGeneralAttack*)battle_enemy_create_attack(this, (Battle27BF90Object6*)settings, 4, (Battle27BF90Object7*)&position,
                                                             (Battle27BF90Object8*)&this->rotation, 0, (Battle27BF90Object9*)&this->attack.slot, 0.0f);

        BattleGeneralAttack* attack = this->attack.get();

        if (is_other_object(attack, 0) != 0 && this->action == 6)
        {
            start_effect_sequencer((BattleGeneralAttack*)(Battle3B3060Object3*)attack, (void*)battle_get_indexed_entry(&effect_records, 0x2A), 0);
        }

        action_step++;
        break;
    case 1:
        u8 action = this->action;

        if (action == 0)
        {
            BattleActionTiming* timing = &action_data[action]->timings[0];

            if (!(battle_get_part_frame(&part_set) < (float)(u32)timing->start_frame))
            {
                BattleGeneralAttack* attack2 = this->attack.get();

                if (is_other_object(attack2, 0) != 0)
                {
                    resident_sound_play_at(g_sound, 0x1CD, attack2->sound_emitter, 0, 0, 0x7F, 0);
                    resident_sound_play_at(g_sound, 0x207, this->attack.object->sound_emitter, 0, 0, 90, 0);
                }

                action_step++;
            }
        }
        else
        {
            BattleActionTiming* timing2 = &action_data[action]->timings[0];

            if (!(battle_get_part_frame(&part_set) < (float)(u32)timing2->start_frame - 20.0f))
            {
                battle_actor_turn_to_actor((BattleActor*)(Battle2A23E0Object*)this, (BattleActor*)(Battle2A23E0Object2*)this->target, 0.2f);
                action_step++;
            }
        }

        break;
    case 2:
        if (this->action == 0)
        {
            action_step = step + 1;
        }
        else
        {
            if (is_other_object(this->attack.get(), 0) != 0)
            {
                Battle31D310Object4* rotation = (Battle31D310Object4*)&this->rotation;
                func_004CCBE0(rotation, &direction);
                this->attack.object->rotation = rotation->unk00;
                BattleGeneralAttack* attack3 = this->attack.object;
                attack3->direction = direction;
                attack3->takes_rotation_direction = 0;
            }

            BattleActionTiming* timing3 = &action_data[this->action]->timings[0];

            if (!(battle_get_part_frame(&part_set) < (float)(u32)timing3->start_frame))
            {
                action_step++;
            }
        }

        break;
    }

    battle_enemy_update_action(this);
}

struct Battle31D710Object7
{
    u8 unk00[0x544];
    union
    {
    u8 unk544;
    BattleFlagBits unk544_bits;
    };
    u8 unk545[0x1C];
    u8 unk561;
    u8 unk562[0x2A42];
    s32 unk2fa4;
    s32 unk2fa8;
    s32 unk2fac;
    Battle31D710Object9* unk2fb0;
    u8 unk2fb4[0x4];
    s32 unk2fb8[24];
    float unk3018[12];
    float unk3048[12];
    float unk3078[12];
    s32 unk30a8;
    s32 unk30ac;
    s32 unk30b0;
    BattleGeneralAttack* unk30b4;
    Battle31D710Object10* unk30b8;
    Battle31D710Object11* unk30bc;
    u8 unk30c0[0x4];
    Battle31D710Object6* unk30c4;
    s16 unk30c8;
    s16 unk30ca;
    BattleActor* unk30cc;
};

struct Battle31D710Object9
{
    u8 unk00[0x1F0];
    s32 unk1f0[8];
    u8 unk210[3];
    u8 unk213;
};

class Battle31D710Object10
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

    virtual void func_slot34(s32 value0);

    u8 unk04[0x2C];
    u8 unk30[1];
};

class Battle31D710Object11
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

    virtual void func_slot34(s32 value0);
};

struct Battle31D710Object6Bits126
{
    u8 bit0 : 2;
    u8 bit2 : 1;
    u8 bit3 : 5;
};

struct Battle31D710Object6
{
    u8 unk00[0x126];
    union
    {
    u8 unk126;
    Battle31D710Object6Bits126 unk126_bits;
    };
};

float func_004CE4C0(void* object0, const void* object1);

/**
 * @brief Update her once per frame: let the stars glow and hit, turn the binding field and keep it on the caught
 *        character, and remove the white fade when it is over.
 */
void BattleIseriaQueenActor::update()
{
    Battle31D710Object7* self = (Battle31D710Object7*)this;
    float marker;
    FieldVec4A turn;

    if (self->unk544_bits.is_countered != 0)
    {
        BattleStatus* status = g_battle->status;

        if (status->pause_flags == 0 && status->phase <= 8)
        {
            if (self->unk561 == 0x12)
            {
                if (battle_is_effect_loaded((Battle243D50Object*)(g_battle->app->effects), self->unk2fac, self->unk2fa4, self->unk2fa8) == 0)
                {
                    self->unk2fa4 = -1;
                    self->unk2fa8 = -1;
                    self->unk2fac = -1;
                    self->unk2fb0 = 0;
                }

                if (is_other_object(self->unk2fb0, 0) != 0)
                {
                    s32* slots = self->unk2fb0->unk1f0;
                    s32 animation_file = slots[self->unk2fb0->unk213];
                    s32 index = 0;

                    while (index < 0xC)
                    {
                        float star_glow_time = self->unk3018[index];

                        if (star_glow_time != 0.0f)
                        {
                            if (func_004B46E0(animation_file + 0xB0, self->unk2fb8[index], 1, star_glow_time) != 0)
                            {
                                self->unk3018[index] = 0.0f;
                            }
                            else
                            {
                                self->unk3018[index] += D_1B6688;
                            }
                        }

                        index++;
                    }
                }

                s32 index2 = 0;

                while (index2 < 0xC)
                {
                    float star_hit_time = self->unk3078[index2];

                    if (star_hit_time != 0.0f)
                    {
                        self->unk3078[index2] = star_hit_time - D_1B6688;
                        self->unk3048[index2] -= D_1B6688;

                        if (self->unk3078[index2] < 0.0f)
                        {
                            self->unk3078[index2] = 0.0f;
                        }

                        if (self->unk3048[index2] <= 0.0f)
                        {
                            hit_actors_near_star((Battle31AFF0Object4*)self, index2 | 0x100, 1, 0x12, 500.0f);
                        }
                    }

                    index2++;
                }
            }

            if (battle_is_effect_loaded((Battle243D50Object*)(g_battle->app->effects), self->unk30b0, self->unk30a8, self->unk30ac) == 0)
            {
                self->unk30a8 = -1;
                self->unk30ac = -1;
                self->unk30b0 = -1;
                self->unk30b4 = 0;
            }

            if (is_other_object(self->unk30b4, 0) != 0)
            {
                func_004CE4C0(&turn, &FieldVec4A(0.0f, 0.034906585f, 0.0f, 1.0f));
                vu0_quaternion_multiply_assign((FieldVec4B*)&turn, (FieldVec4B*)self->unk30b8->unk30);
                func_004CD8A0(&turn);
                self->unk30b8->func_slot34((s32)&turn);
                self->unk30bc->func_slot34((s32)&turn);
            }
        }

        if (battle_is_effect_loaded((Battle243D50Object*)(g_battle->app->effects), self->unk30b0, self->unk30a8, self->unk30ac) == 0)
        {
            self->unk30a8 = -1;
            self->unk30ac = -1;
            self->unk30b0 = -1;
            self->unk30b4 = 0;
        }

        BattleGeneralAttack* binding_field = self->unk30b4;

        if (is_other_object(binding_field, 0) != 0)
        {
            get_motion_marker((BattlePartSet*)&binding_field->part_set, &marker);

            if (marker < 2.0f)
            {
                BattleActor* bound_actor = self->unk30cc;

                if (bound_actor != 0 && battle_actor_is_down(bound_actor) == 0)
                {
                    self->unk30b4->position = self->unk30cc->position;
                    func_002AAA10((Battle2AAA10Object*)self->unk30cc);
                }
            }
            else
            {
                resident_sound_play_at(g_sound, 450, self->unk30b4->sound_emitter, 0, 0, 0x7F, 0);
                resident_sound_play_at(g_sound, 0x1E2, self->unk30b4->sound_emitter, 0, 0, 90, 0x1770);
                stop_effect_sounds((Battle3B5EA0Object*)&self->unk30b4->unk290);
                self->unk30b4 = 0;
            }
        }

        Battle31D710Object6* screen_fade = self->unk30c4;

        if (screen_fade != 0 && screen_fade->unk126_bits.bit2 != 0)
        {
            battle_remove_effect((Battle2440D0Object3*)(g_battle->app->effects), self->unk30ca, self->unk30c8);
            self->unk30c4 = 0;
        }

        update_enemy_actor((Battle27F800Object4*)self);
    }
}

void set_model_render_mode(Battle270480Object4* self, u8 value);

/**
 * @brief Bring the field and her model back after a skill and end the attack, the stars and the sequence when the
 *        state changes.
 * @param new_state State the enemy enters.
 * @param previous_state State the enemy leaves.
 */
void BattleIseriaQueenActor::on_state_change(u8 new_state, u8 previous_state)
{
    FieldVec4A color;

    if (previous_state == 0xC)
    {
        set_field_dimmed(g_battle->app->stage_holder->stage, 0);
        set_model_render_mode((Battle270480Object4*)this, 0);
        color.x = 1.0f;
        color.y = 1.0f;
        color.z = 1.0f;
        color.w = 1.0f;
        battle_effect_body_set_color((Battle270810Object6*)this, &color);
    }

    BattleGeneralAttack* attack = this->attack.get();

    if (is_other_object(attack, 0) != 0)
    {
        attack->is_fading = 1;
        attack->fade_rate = 0.035714287f;
        this->attack.object = 0;
    }

    BattleEffect* star_effect = this->star_effect.get();

    if (is_other_object(star_effect, 0) != 0)
    {
        star_effect->is_fading = 1;
        star_effect->fade_rate = 0.035714287f;
        this->star_effect.object = 0;
    }

    void* skill_sequencer = (void*)this->skill_sequencer;

    if (skill_sequencer != 0 && skill_sequencer != 0)
    {
        schedule_sequencer_release(g_battle->app->sequencers, skill_sequencer, 0);
        this->skill_sequencer = 0;
    }

    reset_enemy_plan_on_state_change((BattleEnemyActor*)(Obj27E060*)this, new_state, previous_state);
}
