#include "overlays/3253-00/enemies/iseria_queen.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/battle_laser.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_packets.h"
#include "overlays/3454-00/battle_stage.h"
#include "overlays/3454-00/battle_vectors.h"
#include "overlays/3253-00/enemies/enemy_helpers.h"
#include "overlays/3253-00/characters/base_polygon.h"
#include "overlays/3253-00/characters/battle_field.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_element.h"
#include "overlays/3253-00/characters/character_element2.h"
#include "overlays/3253-00/characters/character_element3.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/character_placement.h"
#include "overlays/3253-00/characters/character_voice.h"
#include "overlays/3253-00/characters/enemy_behavior.h"
#include "overlays/3253-00/characters/enemy_character.h"
#include "overlays/3253-00/characters/enemy_character_common.h"
#include "overlays/3253-00/characters/enemy_plan.h"
#include "overlays/3253-00/characters/vibration_sound_sequencer.h"
#include "overlays/3253-00/effects/base_polygon_object.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/effects/effect_owner.h"
#include "overlays/3253-00/effects/general_attack_object.h"
#include "overlays/3253-00/effects/multi_wave_object.h"
#include "overlays/3253-00/interface/effect_manager.h"
#include "overlays/3253-00/interface/screen_mask.h"
#include "overlays/3253-00/system/battle_setup.h"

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
class Battle31BF90Object5;
struct Battle31C900Object5;
struct Battle31C900Object6;
struct Battle31C900Object8;
struct Battle31D710Object6;
struct Battle3B5EA0Object;
class Battle3C6D60Object5;

extern Battle31C900Object5* D_1B6128;
extern Battle31C900Object6* D_1B612C;
extern s32 D_3DE060[];
extern u8 D_3E69A0[];
extern u8 D_3E69B0[];
extern u8 D_3E69C0[];
extern u8 D_3E69D0[];
extern u8 D_3E69E0[];
extern u8 D_3E69F0[];
extern u8 D_3E6A00[];
extern s32 D_3E6A10[];
extern u8 D_3E6A28[];
extern u8 D_3E72C0[];
extern u8 D_3E72C8[];

s32 func_00484680(s32 value0, s32 value1, s32 value2, float value3);

s32 func_0048DA90(void* object0, void* object1, u8 value2, u8 value3);

float func_004E7600(void* object0, void* object1);

struct Battle31ADB0Object2
{
    u8 unk00[0x1AC];
    u8 unk1ac;
    u8 unk1ad[0x9B];
    s32 unk248;
    u8 unk24c[0x24];
    Battle31ADB0Object3* unk280;
    u8 unk284[0x4];
    s32 unk288;
    s32 unk28c;
};

struct Battle31ADB0Object3
{
    u8 unk00[0x3028];
    float unk3018[1];
};

struct Battle31ADB0Object
{
    u8 unk00[0x27C];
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
        self->unk248 = 0x3C23D70A;
    }

    ((BattleGeneralLaser*)((Battle3C6D60Object5*)self))->BattleGeneralLaser::update();

    if (old_stage == 0 && ((stage = self->unk1ac, stage == 1) || stage == 2))
    {
        s32 bounces = self->unk28c;
        s32 star = self->unk288;

        if (bounces != 5)
        {
            next_star = star + D_3E6A10[bounces];

            if (bounces == 4)
            {
                next_star |= 0x100;
            }

            self->unk280->unk3018[star % 0xC] = 1.0f;
            Battle31ADB0Object* laser =
                (Battle31ADB0Object*)shoot_iseria_queen_laser((Battle31B480Object6*)self->unk280, self->unk288, next_star, (Battle31B480Object7*)D_3E6A28, 0);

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
        if (!(is_other_object(self->binding_field.get(), 0) != 0))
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
    u8 unk524[0xE4];
    s32 unk600[2670];
    u8 unk2fc0_old[0x8];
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

        if (actor != 0 && ((BattleActor*)actor)->is_enemy == 0 && !battle_actor_is_down((BattleActor*)actor) &&
            !is_out_of_battle((const BattleObjectB84*)actor))
        {
            direction = actor->unk60;
            direction.y = 0.0f;
            subtract_xyz(&direction, &direction, &node_position);
            float distance = vector_length(&direction);
            distance -= radius + actor->unk520;

            if (distance < 0.0f)
            {
                func_004EA000(&direction);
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
    u8 unk00[0x2FF8];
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
    u8 unk00[0x5C];
    ResidentSoundEmitter* unk58;
    u8 unk5c[0x558];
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
    Battle31B310Object2* attack = (Battle31B310Object2*)battle_enemy_create_attack((BattleEnemyActor*)self, (Battle27BF90Object6*)D_3E69E0, 4,
                                                                                   (Battle27BF90Object7*)&ground_position, 0, 0, 0, 0.0f);

    if (attack != 0)
    {
        set_attack_windows_enabled((Battle3C8350Object*)attack, 0);
        attack->unk5f0 = 0;
        add_attack_window((Battle3C8390Object2*)attack, 4, 5.0f, 55.0f);
        set_attack_window_sound((IndexedRecordTableOwnertext_003C1A40*)attack, 0, 0x14D);
        resident_sound_play_at(g_sound, 0x183, attack->unk58, 0, 0, 0x7F, 0);
        resident_sound_play_at(g_sound, 0x1CC, attack->unk58, 0, 0, 0x7F, 0);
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
    u8 unk1a0[0x36];
    s8 unk1e2;
    s8 unk1e3;
    u8 unk1e4[0x70];
    float unk248;
    float unk24c;
    float unk250;
    float unk254;
    float unk258;
    float unk25c;
    s32 unk260;
    u8 unk264[0x2];
    s8 unk266;
    u8 unk267[0x1];
    s8 unk268;
    u8 unk269[0x7];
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
    u8 unk00[0x56A];
    u8 unk561;
    u8 unk562[0x61D];
    s32 unkb88;
    u8 unkb8c[0x144];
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

s32 func_00100E70(u32 size, s32 line, const char* file);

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
    Battle31B480Object* laser = (Battle31B480Object*)new (861, D_3E72B0) BattleIseriaQueenLaser;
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
        laser2->unk268 = 1;
        laser2->unk190 = 42.0f;
        laser2->unk25c = 30.0f;
        laser2->unk248 = laser_settings->unk00;
        laser2->unk260 = (s32)laser_settings->unk04;
        float max_length = laser_settings->unk08;
        laser2->unk266 = 1;
        laser2->unk254 = max_length;
        laser2->unk258 = 1.0f / max_length;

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
        laser2->unk24c = distance;
        laser2->unk250 = 0.2f * distance;
        func_004EA000(&direction);
        laser2->unkf0 = direction;
        laser2->unk1e2 = 0;
        func_004E7670(&facing, &direction, 0.0f);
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
            func_0013DAA0(0);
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

extern Battle31B8F0Shapes D_3DE0A0;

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
    u8 unk00[0x2FC8];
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
    Battle31B8F0Shapes shapes = D_3DE0A0;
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
                if (battle_random() % 100 < 76)
                {
                    binding_result = 1;
                    bound_actor = (BattleActor*)hit_actor;
                    return;
                }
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

extern Battle31BBD0Names D_3DE090;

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
            (BattleGeneralAttack*)battle_enemy_create_attack(this, (Battle27BF90Object6*)D_3E6A00, 4, (Battle27BF90Object7*)&position,
                                                             (Battle27BF90Object8*)&rotation, (s32)model, (Battle27BF90Object9*)&this->attack.slot, 0.0f);

        if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, this->attack.pool, this->attack.slot, this->attack.serial) == 0)
        {
            this->attack.slot = -1;
            this->attack.serial = -1;
            this->attack.pool = -1;
            this->attack.object = 0;
        }

        if (is_other_object(this->attack.object, 0) != 0)
        {
            Battle31BBD0Names node_names = D_3DE090;
            Battle31BBD0Slots* slots = (Battle31BBD0Slots*)this->attack.object->part_set.parts;
            s32 animation_file = slots->unk00[slots->unk23];

            for (s32 i = 0; i < 3; i++)
            {
                judgment_nodes[i] = (Battle31BBD0Object6*)func_004A0B70(this->attack.object->model, node_names.unk00[i]);

                if (judgment_nodes[i] != 0)
                {
                    judgment_animations[i] = (Battle31BBD0Object7*)func_0048DA90((void*)(animation_file + 0xB0), judgment_nodes[i], 10, 0);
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

s32 func_00100E70(u32 size, s32 line, const char* file);

void* func_00256FE0(Battle24FFF0Object* self);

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
    Battle31BF90Object8 fade_settings;
    FieldVec4A color;
    FieldVec4A destination;

    if (g_battle->status->phase >= 5)
    {
        binding_field.object = 0;
        attack.object = 0;
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        battle_enemy_play_voice(this, 0x1170);
        loop_motion_section(this, 0x3E7, 3, 3, 0);
        action_step++;
        action_counter2 = 0;
        break;
    case 1:
        get_motion_marker(&part_set, &marker);

        if (!(marker < 3.0f))
        {
            binding_field.object =
                (BattleGeneralAttack*)battle_enemy_create_attack(this, (Battle27BF90Object6*)D_3E69F0, 4, (Battle27BF90Object7*)&target->position, 0,
                                                                 (s32)model, (Battle27BF90Object9*)&binding_field.slot, 0.0f);
            BattleGeneralAttack* field = binding_field.get();

            if (is_other_object(field, 0) != 0)
            {
                cylinder_node = (LibTransform*)func_004A0B70(field->model, D_3E72C0);
                allocate_sound_slots((Battle3B5AC0Object2*)&static_cast<BattleEffectOwner&>(*binding_field.object), 2);
                s32 sound = resident_sound_play_at(g_sound, 0x1A, binding_field.object->sound_emitter, 0, 0, 40, 0);
                set_effect_sound(*binding_field.object, 0, sound);
                sound = resident_sound_play_at(g_sound, 0x1A, binding_field.object->sound_emitter, 0, 0, 40, -3000);
                set_effect_sound(*binding_field.object, 1, sound);
                BattleGeneralAttack* sounding_field = binding_field.object;
                sounding_field->sound_fade_time = 24;
            }
            else
            {
                cylinder_node = 0;
            }

            binding_result = 0;
            action_step++;
            action_timer = 120.0f;
        }

        break;
    case 2:
        if (binding_result != 0)
        {
            loop_motion_section(this, 0, 3, 3, 0);

            if (binding_result < 0)
            {
                BattleGeneralAttack* field = binding_field.get();

                if (is_other_object(field, 0) != 0)
                {
                    field->is_fading = 1;
                    field->fade_rate = 0.035714287f;
                    binding_field.object = 0;
                }

                cylinder_node = 0;
                action_step = 0x63;
            }
            else
            {
                BattleGeneralAttack* field = binding_field.get();

                if (is_other_object(field, 0) != 0)
                {
                    loop_motion_section((BattleActor*)field, 0x270F, 1, 1, 0);
                }

                action_step++;
                action_timer = 0.0f;
            }
        }
        else
        {
            action_timer -= D_1B66B4;

            if (action_timer < 0.0f)
            {
                binding_result = -1;
            }
        }

        break;
    case 3:
        action_timer += D_1B66B4;

        if (!(action_timer < 60.0f))
        {
            BattleScreenFade* white_fade = new (569, D_3E72B0) BattleScreenFade;

            if (white_fade != 0)
            {
                fade_settings.unk00 = 2;
                fade_settings.unk04 = 0xE0F0F0;
                fade_settings.unk08 = 0x60E0F0F0;
                fade_settings.unk10 = 10.0f;
                fade_settings.unk14 = 10.0f;
                fade_settings.unk18 = 10.0f;
                fade_settings.unk1c = 10.0f;
                bool is_added = 0;
                fade_settings.unk20 = 0;
                fade_settings.unk0c = 0;

                if (set_up_screen_fade((Battle24FE90Object*)white_fade, &fade_settings, 0xFFEE6B, 2) != 0)
                {
                    BattleEffectManager* effects = g_battle->app->effects;
                    effects->inserts_first = 1;
                    s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, white_fade, 0, 2);

                    if (slot >= 0)
                    {
                        screen_fade_slot = slot;
                        screen_fade_pool = 2;
                        is_added = 1;
                    }

                    g_battle->app->effects->inserts_first = 0;
                }

                if (!is_added)
                {
                    delete white_fade;
                    white_fade = 0;
                    func_0013DAA0(0);
                }
            }

            if (white_fade == 0)
            {
                battle_show_debug_text(new (599, D_3E72B0) BattleDebugText, D_3E7150);
            }

            screen_fade = white_fade;
            action_step++;
            action_timer = 0.0f;
        }

        break;
    case 4:
        action_timer += D_1B66B4;
        color = this->scale;

        if (!(action_timer < 20.0f))
        {
            Battle31BF90Object5* body_node = (Battle31BF90Object5*)bound_actor->body_joint;

            if (body_node->unk61 == 0)
            {
                body_node->func_slot60();
            }

            destination.x = body_node->unk90[0].w;
            destination.y = body_node->unk90[1].w;
            destination.z = body_node->unk90[2].w;
            destination.w = 1.0f;
            FieldVec4A direction(0.0f, 0.0f, -1.0f, 0.0f);
            vu0_dot_matrix_rows(body_node->unk90, &direction, &direction);
            battle_actor_turn_to(this, &direction, 0.0f);
            scale_vector(direction, 400.0f + (this->radius + this->target->radius));
            subtract_xyz(&this->destination, &destination, &direction);
            BattleActor* target_actor = this->target;
            this->target = 0;

            if (find_reachable_place(this, &destination, 1) != 0)
            {
                position = destination;
                this->target = target_actor;
            }
            else
            {
                this->target = target_actor;
                max_reach = 20.0f;

                if (find_reachable_place(this, &destination, 1) != 0)
                {
                    float x = destination.x;
                    direction.x = x - position.x;
                    direction.y = destination.y - position.y;
                    direction.z = destination.z - position.z;
                    direction.w = destination.w;
                    direction.y = 0.0f;
                    func_004EA000(&direction);
                    battle_actor_turn_to(this, &direction, 0.0f);
                    position = destination;
                }
            }

            color.w = 0.0f;
            action_step++;
            action_timer = 0.0f;
        }
        else
        {
            color.w = (20.0f - action_timer) / 20.0f;
        }

        battle_effect_body_set_color((Battle270810Object6*)this, &color);
        break;
    case 5:
        action_timer += D_1B66B4;
        FieldVec4A color2 = this->scale;

        if (!(action_timer < 20.0f))
        {
            set_model_render_mode((Battle270480Object4*)this, 0);
            color2.w = 1.0f;
            battle_actor_set_state((Battle2A0720Object4*)this, 0xFF);
            set_action(20);
            battle_actor_set_state((Battle2A0720Object4*)this, 0xC);
            begin_skill(1);
            BattleGeneralAttack* field = binding_field.get();

            if (is_other_object(field, 0) != 0)
            {
                loop_motion_section((BattleActor*)field, 3, 1, 1, 0);
            }
        }
        else
        {
            color2.w = 1.0f - (20.0f - action_timer) / 20.0f;
        }

        battle_effect_body_set_color((Battle270810Object6*)this, &color2);
        break;
    }

    if (action_step != 0x63)
    {
        if (action_step >= 3 && invincibility_timer < 10.0f)
        {
            invincibility_timer = 10.0f;
        }

        test_attack_hits((Battle2916B0Object4*)this);
        return;
    }

    battle_enemy_update_action(this);
}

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
    BattleActor* unk78[1];
};

struct Battle31C900Object12
{
    u8 unk00[0x27C];
    s32 unk28c;
};

void set_model_render_mode(Battle270480Object4* self, u8 value);

float battle_apply_attack_hit(void* object0, void* object1, void* object2, s32 value3, s32 value4, void* object5, s32 value6, s32 value7, s32 value8);

/**
 * @brief Measure the squared length of a vector.
 * @param vector Vector to measure.
 * @return Sum of the squares of x, y and z.
 */
static inline float get_length_squared(const FieldVec4A* vector)
{
    FieldVec4A squared;
    vu0_length_squared_xyz(vector, &squared);
    return squared.x;
}

/**
 * @brief Run Celestial Star: darken the field, move to the center, create the stars and shoot a laser at the next star
 *        every 30 ticks. She cannot be hit meanwhile.
 */
void BattleIseriaQueenActor::update_skill_1()
{
    FieldVec4A position;
    FieldVec4A color;
    FieldVec4A color2;

    if (g_battle->status->phase >= 5)
    {
        star_effect.object = 0;
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        skill_sequencer = (s32)start_actor_sequencer(this, (void*)battle_get_indexed_entry(&effect_records, 0x2C));
        loop_motion_section(this, 0x270F, 3, 3, 0);
        action_step++;
        break;
    case 1:
        BattleActionTiming* timing = &action_data[action]->timings[0];

        if (!(battle_get_part_frame(&part_set) < (float)(u32)timing->start_frame - 30.0f))
        {
            set_field_dimmed(g_battle->app->stage_holder->stage, 1);
            action_step++;
        }

        break;
    case 2:
        BattleActionTiming* timing2 = &action_data[action]->timings[0];

        if (!(battle_get_part_frame(&part_set) < (float)(u32)timing2->start_frame))
        {
            star_effect.object =
                (BattleEffect*)create_enemy_model_effect(this, (Battle27BD10Object3*)D_3E69D0, 0, 0, 0, (Battle27BD10Object6*)&star_effect.slot, 0.0f);

            if (is_other_object(star_effect.get(), 0) != 0)
            {
                for (s32 index = 0; index < 12; index++)
                {
                    D_1B6128->unk07 = index / 10 + '0';
                    D_1B6128->unk08 = index % 10 + '0';
                    D_1B612C->unk05 = index / 10 + '0';
                    D_1B612C->unk06 = index % 10 + '0';
                    star_nodes[0][index] = func_004A0B70(star_effect.object->model, D_1B6128);
                    star_nodes[1][index] = func_004A0B70(star_effect.object->model, D_1B612C);
                }

                BattleEffect* stars = star_effect.object;
                start_effect_sequencer((BattleGeneralAttack*)stars, (void*)battle_get_indexed_entry(&effect_records, 0x2D), 0);
            }

            set_model_render_mode((Battle270480Object4*)this, 2);
            Battle31C900Object8* characters = (Battle31C900Object8*)g_battle->app->characters;

            for (s32 index2 = 0; index2 < 11; index2++)
            {
                BattleActor* actor = characters->unk78[index2];

                if (actor != 0 && actor != this)
                {
                    position = actor->position;

                    if (get_length_squared(&position) < 10000.0f)
                    {
                        func_004EA000(&position);
                        position.x *= 50.0f;
                        position.y = 0.0f;
                        position.z *= 50.0f;
                        knock_back_actor((Battle2928D0Object2*)actor, (Battle2928D0Object3*)&position, 2, 1);
                    }
                }
            }

            clear_vector((LibVector4*)&position);
            create_star_wave((Battle31B8F0Object*)this, 0, -1, &position, 35.0f, 0.0f);
            action_step++;
            action_timer = 0.0f;
        }

        break;
    case 3:
        action_timer += D_1B66B4;
        color = scale;

        if (!(action_timer < 24.0f))
        {
            const FieldVec4A& origin = FieldVec4A(0.0f, 0.0f, 0.0f, 1.0f);
            this->position = origin;
            action_step++;
            action_timer = 0.0f;
        }
        else
        {
            color.w = (24.0f - action_timer) / 24.0f;
        }

        battle_effect_body_set_color((Battle270810Object6*)this, &color);
        break;
    case 4:
        action_timer += D_1B66B4;
        color2 = scale;

        if (!(action_timer < 15.0f))
        {
            set_model_render_mode((Battle270480Object4*)this, 0);
            action_step++;
        }
        else
        {
            color2.w = 1.0f - (15.0f - action_timer) / 15.0f;
        }

        battle_effect_body_set_color((Battle270810Object6*)this, &color2);
        break;
    case 5:
        BattleEffect* stars2 = star_effect.get();

        if (is_other_object(stars2, 0) != 0)
        {
            BattleActionTiming* timing3 = &action_data[action]->timings[1];

            if (!(battle_get_part_frame(&stars2->part_set) < (float)(u32)timing3->start_frame))
            {
                action_step++;
                action_counter2 = 0;
                action_timer = 0.0f;
            }
        }
        else
        {
            action_step++;
        }

        break;
    case 6:
        BattleEffect* stars3 = star_effect.get();

        if (is_other_object(stars3, 0) != 0)
        {
            BattleActionTiming* timing4 = &action_data[action]->timings[1];

            if (!(battle_get_part_frame(&stars3->part_set) < (float)(u32)timing4->end_frame))
            {
                action_step++;
            }
            else
            {
                action_timer += D_1B66B4;

                if (!(action_timer < 30.0f))
                {
                    Battle31C900Object12* laser = (Battle31C900Object12*)shoot_iseria_queen_laser(
                        (Battle31B480Object6*)this, -1, D_3DE060[action_counter2], (Battle31B480Object7*)D_3E6A28, 0);

                    if (laser != 0)
                    {
                        laser->unk28c = 0;
                    }

                    action_counter2++;
                    action_counter2 = action_counter2 % 12u;
                    action_timer = 0.0f;
                }
            }
        }
        else
        {
            action_step++;
        }

        break;
    case 7:
        if (is_equal((s32)star_effect.get(), 0))
        {
            set_field_dimmed(g_battle->app->stage_holder->stage, 0);
            loop_motion_section(this, 0, 3, 3, 0);
            action_step = 100;
        }

        break;
    }

    if (action_step >= 5 && action_step != 100 && invincibility_timer < 10.0f)
    {
        invincibility_timer = 10.0f;
    }

    battle_enemy_update_action(this);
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
            (BattleGeneralAttack*)battle_enemy_create_attack(this, (Battle27BF90Object6*)D_3E69C0, 4, (Battle27BF90Object7*)&position,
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
            settings = D_3E69A0;
        }
        else
        {
            settings = D_3E69B0;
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
                    resident_sound_play_at(g_sound, 0x193, attack2->sound_emitter, 0, 0, 0x7F, 0);
                    resident_sound_play_at(g_sound, 0x1CD, this->attack.object->sound_emitter, 0, 0, 90, 0);
                }

                action_step++;
            }
        }
        else
        {
            BattleActionTiming* timing2 = &action_data[action]->timings[0];

            if (!(battle_get_part_frame(&part_set) < (float)(u32)timing2->start_frame - 20.0f))
            {
                battle_actor_turn_to_actor(this, (BattleActor*)this->target, 0.2f);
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
            if (this->attack.get() != 0)
            {
                Battle31D310Object4* rotation = (Battle31D310Object4*)&this->rotation;
                func_004E7600(rotation, &direction);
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

float func_004E8EE0(void* object0, const void* object1);

/**
 * @brief Update her once per frame: let the stars glow and hit, turn the binding field and keep it on the caught
 *        character, and remove the white fade when it is over.
 */
void BattleIseriaQueenActor::update()
{
    float marker;

    if (flag546 != 0)
    {
        BattleStatus* status = g_battle->status;

        if (status->pause_flags == 0 && status->phase <= 8)
        {
            if (action == 0x12)
            {
                star_effect.get();

                if (is_other_object(star_effect.object, 0) != 0)
                {
                    Battle31BBD0Slots* slots = (Battle31BBD0Slots*)star_effect.object->part_set.parts;
                    s32 animation_file = slots->unk00[slots->unk23];

                    for (s32 index = 0; index < 12; index++)
                    {
                        if (star_glow_times[index] != 0.0f)
                        {
                            if (func_00484680(animation_file + 0xB0, star_nodes[0][index], 1, star_glow_times[index]) != 0)
                            {
                                star_glow_times[index] = 0.0f;
                            }
                            else
                            {
                                star_glow_times[index] += D_1B66B4;
                            }
                        }
                    }
                }

                for (s32 index2 = 0; index2 < 12; index2++)
                {
                    if (star_hit_times[index2] != 0.0f)
                    {
                        star_hit_times[index2] -= D_1B66B4;
                        star_hit_delays[index2] -= D_1B66B4;

                        if (star_hit_times[index2] < 0.0f)
                        {
                            star_hit_times[index2] = 0.0f;
                        }

                        if (star_hit_delays[index2] <= 0.0f)
                        {
                            hit_actors_near_star((Battle31AFF0Object4*)this, index2 | 0x100, 1, 0x12, 500.0f);
                        }
                    }
                }
            }

            if (is_other_object(binding_field.get(), 0) != 0)
            {
                FieldVec4A turn;
                func_004E8EE0(&turn, &FieldVec4A(0.0f, 0.034906585f, 0.0f, 1.0f));
                vu0_quaternion_multiply_assign((FieldVec4B*)&turn, (FieldVec4B*)&cylinder_node->orientation);
                func_004E82C0(&turn);
                cylinder_node->set_orientation((const LibVector4*)&turn);
            }
        }

        BattleGeneralAttack* field = binding_field.get();

        if (is_other_object(field, 0) != 0)
        {
            get_motion_marker(&field->part_set, &marker);

            if (marker < 2.0f)
            {
                if (bound_actor != 0 && battle_actor_is_down(bound_actor) == 0)
                {
                    binding_field.object->position = bound_actor->position;
                    func_002AFF00((Battle2AAA10Object*)bound_actor);
                }
            }
            else if (!(marker < 2.0f))
            {
                resident_sound_play_at(g_sound, 0x188, binding_field.object->sound_emitter, 0, 0, 0x7F, 0);
                resident_sound_play_at(g_sound, 0x1A8, binding_field.object->sound_emitter, 0, 0, 90, 0x1770);
                stop_effect_sounds((Battle3B5EA0Object*)&static_cast<BattleEffectOwner&>(*binding_field.object));
                binding_field.object = 0;
            }
        }

        if (screen_fade != 0 && ((Battle31D710Object6*)screen_fade)->unk126_bits.bit2 != 0)
        {
            battle_remove_effect((Battle2440D0Object3*)g_battle->app->effects, screen_fade_pool, screen_fade_slot);
            screen_fade = 0;
        }

        update_enemy_actor((Battle27F800Object4*)this);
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
