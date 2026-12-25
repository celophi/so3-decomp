#include "overlays/3454-00/enemies/machine07.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/battle_flight.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_element.h"
#include "overlays/3454-00/characters/character_element3.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/enemy_character.h"
#include "overlays/3454-00/characters/enemy_character_common.h"
#include "overlays/3454-00/characters/enemy_plan.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/general_attack_object.h"
#include "overlays/3454-00/effects/general_flight_object.h"
#include "overlays/3454-00/interface/effect_manager.h"
#include "overlays/3454-00/system/battle_setup.h"

class Battle349F70Object3
{
public:
    Battle349F70Object5* unk00;
    u8 unk04[0x3];
    u8 unk07;
    s32 unk08;
    s32 unk0c;
    s32 unk10;
    float unk14;
    float unk18;

    virtual s32 func_slot08(s32 value0);
};

struct Battle349F70Object5
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0c;
};

struct Battle349F70Object4
{
    FieldVec4A unk00;
};

class Battle349F70Object6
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

    virtual float func_slot38(void* object0, s32 value1);
};

struct Battle349F70Object2
{
    s32 unk00;
};

/**
 * @brief Make the second attack of a shot at the place it hit. This happens only once.
 * @param self Follow-up part of the shot.
 * @param position Place of the hit.
 */
void create_follow_up_attack(Battle349F70Object3* self, Battle349F70Object4* position)
{
    void* records;
    bool has_failed;

    if (self->unk07 == 0)
    {
        self->unk07 = 1;

        if (g_battle->status->phase <= 4)
        {
            BattleGeneralAttack* attack = (BattleGeneralAttack*)operator new(0x600, 0);

            if (attack != 0)
            {
                attack = (BattleGeneralAttack*)func_003C8680(attack);
            }

            if (attack != 0)
            {
                attack->emitter_count = self->unk00->unk0c;
                FieldVec4A ground_position = position->unk00;
                ground_position.y = ((Battle349F70Object6*)g_battle->app->stage_holder->stage)->func_slot38(&ground_position, 0);
                attack->position = ground_position;
                records = (void*)self->func_slot08((s32)attack);
                s32 shape_data = battle_get_indexed_entry((BattleIndexedData*)records, self->unk00->unk08);
                Battle349F70Object2* copied_shape_data = (Battle349F70Object2*)&self->unk00->unk08;
                copied_shape_data = (Battle349F70Object2*)battle_copy_aligned(
                    shape_data, battle_get_indexed_entry((BattleIndexedData*)records, copied_shape_data->unk00 + 1) - shape_data);
                attack->unk458[1] = 1;
                has_failed++;

                if (attack->load((void*)battle_get_indexed_entry((BattleIndexedData*)records, self->unk00->unk00),
                                 battle_get_indexed_entry((BattleIndexedData*)records, self->unk00->unk04), (s32)copied_shape_data, 1) &
                    0xFF)
                {
                    s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, attack, 1, 2);

                    if (slot >= 0)
                    {
                        attack->unk290 = 2;
                        attack->unk294 = slot;
                        has_failed = 0;
                        attack->hit_interval = 3.4028235e+38f;
                        add_attack_window((Battle3C8390Object2*)attack, 4, self->unk14, self->unk18);
                        s32 sound = self->unk08;

                        if (sound != -1)
                        {
                            resident_sound_play_at(g_sound, sound, attack->sound_emitter, 0, 0, self->unk0c, self->unk10);
                        }
                    }
                }

                if (has_failed)
                {
                    attack->destroy();
                    FlushCache(0);
                }
            }
        }
    }
}

struct Battle34A1A0Object5
{
    FieldVec4A unk00;
};

struct Battle34A1A0Object4
{
    u8 unk00[0x561];
    u8 unk561;
    u8 unk562[0x696];
    Battle34A1A0Object6* unkbf8[2319];
    float unk3034[1];
};

struct Battle34A1A0Object6
{
    u8 unk00[0x50];
    u16 unk50;
};

struct Battle34A1A0Object2
{
    u8 unk00[0x78];
    Battle34A1A0Object3* unk78[1];
};

struct Battle34A1A0Object3
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x4B0];
    float unk520;
    u8 unk524[0x174];
    float unk698;
};

float battle_apply_attack_hit(void* object0, void* object1, void* object2, s32 value3, s32 value4, void* object5, s32 value6, s32 value7, s32 value8);

/**
 * @brief Hit every character within a radius of a point, each one again only after the hit interval.
 * @param machine Enemy that acts.
 * @param position Middle of the area.
 * @param radius Radius of the area.
 * TODO: My guess is that the point is the claw of the machine.
 */
void func_0034A1A0(void* machine, void* position, float radius)
{
    FieldVec4A center;
    FieldVec4A contact;
    FieldVec4A actor_center;
    Battle34A1A0Object4* self = (Battle34A1A0Object4*)machine;
    Battle34A1A0Object5* point = (Battle34A1A0Object5*)position;
    center = point->unk00;
    center.y -= 150.0f;
    float hit_interval = (float)(s32)self->unkbf8[self->unk561]->unk50;

    if (hit_interval == 0.0f)
    {
        hit_interval = 3.4028235e38f;
    }

    Battle34A1A0Object2* characters = (Battle34A1A0Object2*)g_battle->app->characters;
    s32 i = 0;

    while (i < 0xB)
    {
        Battle34A1A0Object3* actor = characters->unk78[i];

        if (actor != 0 && battle_get_side((BattleActor*)actor, 0) == 0 && !battle_actor_is_down((BattleActor*)actor) &&
            !is_out_of_battle((const BattleObjectB84*)actor))
        {
            float time_left = self->unk3034[i];

            if (time_left <= 0.0f)
            {
                if (battle_point_near_actor((Battle3ACC50Object*)&center, (Battle3ACC50Object2*)actor, radius))
                {
                    actor_center = actor->unk60;
                    float height = actor->unk698;
                    actor_center.y -= 0.5f * height;
                    contact = actor_center;
                    contact.x = center.x - contact.x;
                    contact.y = center.y - contact.y;
                    contact.z = center.z - contact.z;
                    contact.w = center.w;
                    func_004CF5E0(&contact);
                    vu0_scale_and_add_xyz(&contact, &contact, &actor_center, actor->unk520);
                    battle_apply_attack_hit(self, actor, &contact, 1, self->unk561, 0, 0x100, 0, 0);
                    self->unk3034[i] = hit_interval;
                }
            }
            else
            {
                self->unk3034[i] = time_left - D_1B6688;
            }
        }

        i++;
    }
}

struct Battle34A3D0Object10
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x1A4];
    Battle34A3D0Object* unk214[211];
    u8 unk560[0x1];
    u8 unk561;
    u8 unk562[0x626];
    BattleActor* unkb88;
    u8 unkb8c[0x134];
    u8 unkcc0[8980];
    s32 unk2fd4;
    s32 unk2fd8;
    s32 unk2fdc;
    Battle320AB0Object3* unk2fe0;
};

class Battle34A3D0Object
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

    virtual s32 func_slot64();

    u8 unk04[0x5D];
    u8 unk61;
    u8 unk62[0x2E];
    u8 unk90[1];
};

struct Battle34A3D0Object2Base
{
    s32 unk00;
    s8 unk04;
    s8 unk05;
    s8 unk06;
    s8 unk07;
    s32 unk08;
    s32 unk0c;
    s32 unk10;
    s32 unk14;
    float unk18;
    s32 unk1c;
};

struct Battle34A3D0Object2Base20
{
    s32 unk20;
    u8 unk24[0x5C];
    FieldVec4A unk80;
    u8 unk90[0x20];
    FieldVec4A unkb0;
    u8 unkc0[0x1F0];
    s32 unk2b0;
    s32 unk2b4;
    s32 unk2b8;
    float unk2bc;
    u8 unk2c0[0x8];
    s32 unk2c8;
    u8 unk2cc[0x88];
    BattleActor* unk354;
    Battle34A3D0Object10* unk358;
    u8 unk35c[0x1C];
    s32 unk378;
    s32 unk37c;
    u8 unk380[0x3A];
    s8 unk3ba;
    u8 unk3bb[0xBD];
    s8 unk478;
    s8 unk479;
    u8 unk47a[0x6];
    FieldVec4A unk480;
    u8 unk490[0x58];
    Battle320AB0Object3* unk4e8;
    s32 unk4ec;
    float unk4f0;
    u8 unk4f4[0x21];
    s8 unk515;
    u8 unk516[0xA];
    s32 unk520;
};

struct Battle34A3D0Object2 : public Battle34A3D0Object2Base, public Battle34A3D0Object2Base20
{
};

struct Battle34A3D0Object6
{
    u8 unk00[0x78];
    BattleActor* unk78[1];
};

class Battle34A3D0Object7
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

class Battle34A3D0Object8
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

    virtual s32 func_slot54(s32 value0, s32 value1, s32 value2, s32 value3);
};

struct Battle34A3D0Object11
{
    u8 unk00[0x10];
};

s32 func_00100AC0(u32 value0, s32 value1);

/**
 * @brief Launch one homing missile from a launcher of the machine.
 * @param self Enemy that acts.
 * @param offset Place inside the launcher's node.
 * @param joint Joint of the launcher, 0x15 or 0x16.
 */
void launch_machine07_missile(Battle34A3D0Object10* self, void* offset, s32 joint)
{
    FieldVec4A start;
    FieldVec4A rotation;
    FieldVec4A spread;
    Battle34A3D0Object11 offset_rotation;
    FieldVec4A own_position;
    FieldVec4A actor_position;
    FieldVec4A homing;
    s32 roll;
    s32 joint_index = joint;

    if (joint_index != 0x15 && joint_index != 0x16)
    {
        joint_index = 0x15;
    }

    Battle34A3D0Object* node = self->unk214[joint_index];

    if (node->unk61 == 0)
    {
        node->func_slot60();
    }

    vu0_dot_matrix_rows((void*)node->func_slot64(), offset, &start);
    func_004CBAC0(&rotation, node->unk90);
    float spread_x = 0.12f * func_0010C8E0();
    spread.x = -0.06f + spread_x;
    spread.y = 1.0f;
    spread.z = -0.06f + 0.12f * func_0010C8E0();
    spread.w = 0.0f;
    vu0_quaternion_multiply_assign_first_in_vf1((FieldVec4B*)&rotation, (FieldVec4B*)&spread);
    func_004CCC50(&offset_rotation, offset, 0.0f);
    func_004CD3A0(&rotation, &rotation, &offset_rotation, 0.5f);
    Battle34A3D0Object2* missile = (Battle34A3D0Object2*)new (0) BattleFollowUpFlight;

    if (missile != 0)
    {
        missile->unk00 = (s32)D_3E1D40;
        missile->unk06 = 1;
        missile->unk08 = 0x1BB;
        missile->unk0c = 0x7F;
        missile->unk10 = 0;
        missile->unk14 = 0;
        missile->unk18 = 38.0f;
        BattleActor* opponent = self->unkb88;

        if (func_0010C8E0() <= 0.75f)
        {
            own_position = self->unk60;
            own_position.y = 0.0f;
            BattleState* world = g_battle;
            Battle34A3D0Object6* characters = (Battle34A3D0Object6*)world->app->characters;
            s32 lowest_roll = 0x3E8;
            s32 own_side = battle_get_side((BattleActor*)self, self) & 0xFF;
            s32 i = 0;

            while (i < 0xB)
            {
                BattleActor* actor = characters->unk78[i];

                if (actor != 0 && (own_side & 0xFF) != (battle_get_side(actor, self) & 0xFF) && !battle_actor_is_down(actor) &&
                    !is_out_of_battle((const BattleObjectB84*)actor))
                {
                    const FieldVec4A* actor_place = &actor->position;
                    actor_position = *actor_place;
                    actor_position.y = 0.0f;

                    if (vector_distance(&own_position, &actor_position) <= 1500.0f &&
                        ((roll = battle_random() & 0xFF, lowest_roll > 0xFF) || roll < lowest_roll))
                    {
                        opponent = actor;
                        lowest_roll = roll;
                    }
                }

                i++;
            }
        }

        missile->unk354 = opponent;
        missile->unk358 = self;
        ((Battle34A3D0Object7*)&missile->unk2b0)->func_slot2C();
        s32 slot = self->unk561;
        missile->unk378 = 1;
        missile->unk37c = slot;
        missile->unk515 = 1;
        missile->unk3ba = 1;
        homing.x = 0.09599311f + 0.061086524f * func_0010C8E0();
        homing.y = -0.0006981317f;
        homing.z = 0.0f;
        homing.w = 0.0f;
        set_flight_homing((Battle3C9A30Object*)&missile->unk480, 2, (Battle3C9A30Object2*)&homing, 90.0f);
        void* records = self->unkcc0;
        missile->unk478 = 1;
        missile->unk80 = start;
        missile->unkb0 = rotation;
        missile->unk480 = D_3E1DB0[0];
        missile->unk2b8 = 1;
        missile->unk2bc = 2000.0f;
        s32 shape_data = battle_get_indexed_entry((BattleIndexedData*)records, D_3E1D28[0]);
        shape_data = battle_copy_aligned(shape_data, battle_get_indexed_entry((BattleIndexedData*)records, D_3E1D28[0] + 1) - shape_data);
        missile->unk479 = 1;
        bool has_failed = 1;

        if (((Battle34A3D0Object8*)&missile->unk20)
                ->func_slot54(battle_get_indexed_entry((BattleIndexedData*)records, D_3E1D20[0]),
                              battle_get_indexed_entry((BattleIndexedData*)records, D_3E1D24[0]), shape_data, 1) != 0)
        {
            void* effects = g_battle->app->effects;
            s32 result3 = battle_add_effect((Battle243E90Object3*)effects, (Battle34A3D0Object2Base20*)missile, 1, 2);

            if (result3 >= 0)
            {
                has_failed = 0;
                missile->unk2b0 = 2;
                missile->unk2b4 = result3;
            }
        }

        if (has_failed)
        {
            ((Battle34A3D0Object8*)&missile->unk20)->func_slot10();
            missile = 0;
            func_00121FE0(0);
        }
    }

    if (missile != 0)
    {
        if (battle_is_effect_loaded((Battle243D50Object*)(g_battle->app->effects), self->unk2fdc, self->unk2fd4, self->unk2fd8) == 0)
        {
            self->unk2fd4 = -1;
            self->unk2fd8 = -1;
            self->unk2fdc = -1;
            self->unk2fe0 = 0;
        }

        Battle320AB0Object3* smoke = self->unk2fe0;

        if (smoke == 0)
        {
            smoke = (Battle320AB0Object3*)(s32)create_unplaced_enemy_effect(self, 0x15);

            if (smoke != 0)
            {
                s32 smoke_slot = smoke->unkd4;
                s32 smoke_pool = smoke->unkd0;
                s32 smoke_serial = battle_get_effect_serial((Battle243E00Object2*)(g_battle->app->effects), smoke_pool, smoke_slot);
                self->unk2fd4 = smoke_slot;
                self->unk2fd8 = smoke_serial;
                self->unk2fdc = smoke_pool;
                self->unk2fe0 = smoke;
            }
        }

        if (smoke != 0)
        {
            missile->unk4e8 = smoke;
            missile->unk4ec = 1;
            missile->unk4f0 = 1.0f;
            smoke->unk22c++;
            smoke->unk1dd = 1;
        }
    }
}

struct Battle34AAB0Object4
{
    u8 unk00[0x214];
    s32 unk214[2940];
    u8 unk3004[1];
};

struct Battle34AAB0Object
{
    u8 unk00;
    u8 unk01;
    u8 unk02;
    u8 unk03[0x1];
    float unk04;
    float unk08;
};

struct Battle34AAB0Object2
{
    u8 unk00;
};

struct Battle34AAB0Object3
{
    float unk00;
    float unk04;
    float unk08;
};

extern Battle34AAB0Object3 D_3E1D50[];

/**
 * @brief Count down the four missile salvos and launch the missiles that are due. Each launcher plays its sound once a frame at most.
 * @param self Enemy that acts.
 */
void update_machine07_missile_salvos(Battle34AAB0Object4* self)
{
    s32 used_count;
    Battle34AAB0Object* salvo;
    s32 salvo_index;
    u8 joint;
    Battle34AAB0Object2* next_used;
    u8 used[4];
    FieldVec4A offset;
    s32 i;
    used_count = 0;
    salvo = (Battle34AAB0Object*)self->unk3004;
    salvo_index = 0;
    next_used = (Battle34AAB0Object2*)used;

    do
    {
        if (salvo->unk00 != 0)
        {
            float time_left = salvo->unk04 - D_1B6688;
            salvo->unk04 = time_left;

            if (time_left <= 0.0f)
            {
                Battle34AAB0Object3* launch_offset = &D_3E1D50[4 - salvo->unk00 + salvo->unk02 * 4];
                float x;
                float y;
                float z = launch_offset->unk08;
                y = launch_offset->unk04;
                x = launch_offset->unk00;
                offset.x = x;
                offset.y = y;
                offset.z = z;
                offset.w = 1.0f;
                joint = salvo->unk01;
                launch_machine07_missile((Battle34A3D0Object10*)self, &offset, (s32)((void*)joint));

                for (i = 0; i < (used_count & 0xFF); i++)
                {
                    if ((joint & 0xFF) == used[0])
                    {
                        break;
                    }
                }

                if (i == (used_count & 0xFF))
                {
                    resident_sound_play_at(g_sound, 0x20B, (ResidentSoundEmitter*)self->unk214[joint], 0, 0, 0x7F, 0);
                    next_used->unk00 = salvo->unk01;
                    next_used++;
                    used_count = (used_count + 1) & 0xFF;
                }

                salvo->unk04 += salvo->unk08;
                salvo->unk00--;
                salvo--;
            }
        }

        salvo_index++;
        salvo++;
    } while (salvo_index < 4);
}

struct Battle34AC70Object7
{
    u8 unk00[0x58];
    ResidentSoundEmitter* unk58;
    u8 unk5c[0x4];
    u8 unk60[48];
    u8 unk90[1233];
    u8 unk561;
    u8 unk562[0xE];
    u8 unk570;
    u8 unk571[0x687];
    Battle34AC70Object10* unkbf8[2291];
    s32 unk2fc4;
    s32 unk2fc8;
    s32 unk2fcc;
    BattleGeneralAttack* unk2fd0;
    u8 unk2fd4[0x10];
    Battle34AC70Object3* unk2fe4;
    Battle34AC70Object4* unk2fe8[2];
    float unk2ff0;
    float unk2ff4;
    s32 unk2ff8;
};

struct Battle34AC70Object10
{
    u8 unk00[0x2A];
    u8 unk2a;
};

struct Battle34AC70Object3
{
    u8 unk00[0x7D4];
    float unk7d4;
};

class Battle34AC70Object4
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

struct Battle34AC70Object5
{
    u8 unk00[0x8];
    Battle34AC70Object6* unk08;
};

struct Battle34AC70Object6
{
    u8 unk00[0x8];
    Battle34AC70Object6* unk08;
    u8 unk0c[0x30];
    s32 unk3c;
    u8 unk40;
    u8 unk41[0x2AF];
    s32 unk2f0;
    s32 unk2f4;
};

s32 func_00473940(void* object0, const char* name);

/**
 * @brief Set the row and the column of a texture animation.
 * @param node Node to change.
 * @param row Row to show.
 * @param column Column to show.
 */
static inline void set_frame(Battle34AC70Object6* node, s32 row, s32 column)
{
    node->unk2f0 = row;
    node->unk2f4 = column;
}

/**
 * @brief Store a row and a column.
 * @param out Receives the two numbers.
 * @param row Row.
 * @param column Column.
 */
static inline void put(s32* out, const s32& row, s32 column)
{
    out[0] = row;
    out[1] = column;
}

/**
 * @brief Return whether a node is the head of its list, which ends the walk.
 * @param list Head of the list.
 * @param node Node to test.
 * @return True at the end of the list.
 */
static inline bool is_list_end(const void* list, const void* node)
{
    if (list == node)
    {
        return true;
    }

    return false;
}

/** @brief Run skill 1: make the large attack effect, loop the motion, and animate the textures of the effect. */
void BattleMachine07Actor::update_skill_1()
{
    Battle34AC70Object7* self = (Battle34AC70Object7*)this;

    if (g_battle->status->phase >= 5)
    {
        self->unk570 = 100;
    }

    switch (self->unk570)
    {
    case 0:
        self->unk2fd0 =
            (BattleGeneralAttack*)(s32)battle_enemy_create_attack((BattleEnemyActor*)self, (Battle27BF90Object6*)D_3E1D10, 4, (Battle27BF90Object7*)self->unk60,
                                                                  (Battle27BF90Object8*)self->unk90, 0, (Battle27BF90Object9*)&self->unk2fc4, 20.0f);
        u8 last_section = self->unkbf8[self->unk561]->unk2a;

        if (battle_is_effect_loaded((Battle243D50Object*)(g_battle->app->effects), self->unk2fcc, self->unk2fc4, self->unk2fc8) == 0)
        {
            self->unk2fc4 = -1;
            self->unk2fc8 = -1;
            self->unk2fcc = -1;
            self->unk2fd0 = 0;
        }

        BattleGeneralAttack* attack = self->unk2fd0;

        if (is_other_object(attack, 0) != 0)
        {
            void* model = (void*)(s32)attack->model;
            self->unk2fe4 = (Battle34AC70Object3*)func_00473940(model, (const char*)D_3E3E40);
            self->unk2fe8[0] = (Battle34AC70Object4*)func_00473940(model, (const char*)D_3E3B38);
            self->unk2fe8[1] = (Battle34AC70Object4*)func_00473940(model, (const char*)D_3E3E48);
            loop_motion_section((BattleActor*)self->unk2fd0, last_section & 0xFF, 1, 1, 0);
        }

        loop_motion_section((BattleActor*)self, last_section & 0xFF, 1, 1, 0);
        self->unk2ff0 = 0.0f;
        self->unk2ff4 = 0.0f;
        self->unk2ff8 = resident_sound_play_at(g_sound, 0x1EC, self->unk58, 0, 0, 100, -0xBB8);
        self->unk570++;
    case 1:
        if (battle_is_effect_loaded((Battle243D50Object*)(g_battle->app->effects), self->unk2fcc, self->unk2fc4, self->unk2fc8) == 0)
        {
            self->unk2fc4 = -1;
            self->unk2fc8 = -1;
            self->unk2fcc = -1;
            self->unk2fd0 = 0;
        }

        if (is_equal((s32)self->unk2fd0, 0))
        {
            self->unk2fe4 = 0;
            self->unk2fe8[0] = 0;
            self->unk2fe8[1] = 0;
            self->unk570++;
        }

        if (self->unk2fe4 != 0)
        {
            float progress = self->unk2ff0;
            progress += 0.033333335f;
            float next_progress = progress;

            if (!(next_progress < 1.0f))
            {
                next_progress -= 1.0f;
            }

            self->unk2ff0 = next_progress;
            self->unk2fe4->unk7d4 = next_progress;
        }

        float texture_frame = self->unk2ff4;
        texture_frame += 3.047619f;
        float next_texture_frame = texture_frame;

        if (!(next_texture_frame < 128.0f))
        {
            next_texture_frame -= 128.0f;
        }

        self->unk2ff4 = next_texture_frame;

        for (s32 i = 0; i < 2; i++)
        {
            Battle34AC70Object4* renderable = self->unk2fe8[i];

            if (renderable != 0)
            {
                Battle34AC70Object5* node_list = (Battle34AC70Object5*)renderable->func_slotB0();

                if (node_list != 0)
                {
                    Battle34AC70Object6* node = node_list->unk08;

                    while (!is_list_end(node_list, node))
                    {
                        if (node->unk40 == 0 && node->unk3c == 0x100)
                        {
                            put(&node->unk2f0, node->unk2f0, (s32)(0.5f + next_texture_frame));
                            break;
                        }

                        node = node->unk08;
                    }
                }
            }
        }

        break;
    }

    battle_enemy_update_action((BattleEnemyActor*)self);
}

struct Battle34AFC0Pool
{
    u8 unk00[0xB4];
    void* unkb4;
};

struct Battle34AFC0Status
{
    u8 unk00[0x1];
    u8 unk01;
};

struct Battle34AFC0World
{
    u8 unk00[0x18];
    Battle34AFC0Pool* unk18;
    u8 unk1c[0x4C];
    Battle34AFC0Status* unk68;
};

struct Battle34AFC0Timing
{
    u16 unk00;
    u16 unk02;
    u16 unk04;
    u16 unk06;
};

struct Battle34AFC0Action
{
    u8 unk00[0x20];
    Battle34AFC0Timing unk20;
    Battle34AFC0Timing unk28;
};

class Battle34AFC0Bone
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
};

struct Battle34AFC0Model
{
    u8 unk00[0x90];
    u8 unk90[0x178];
    Battle34AFC0Bone* unk208;
};

struct Battle34AFC0Effect
{
    u8 unk00[0x58];
    Battle34AFC0Model* unk58;
    u8 unk5c[0x304];
    s32 unk360;
    u8 unk364[0x45];
    s8 unk3a9;
};

struct Battle34AFC0Slot
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    Battle34AFC0Effect* unk0c;
};

struct Battle34AFC0Cue
{
    u8 unk00;
    u8 unk01;
    u8 unk02;
    float unk04;
    float unk08;
};

struct Battle34AFC0Names
{
    void* unk00[3];
};

extern const Battle34AFC0Names D_3DD9E0;

struct Battle34AFC0Object
{
    u8 unk00[0x50];
    void* unk50;
    u8 unk54[0x4];
    Battle34AFC0Model* unk58;
    u8 unk5c[0x4];
    FieldVec4A unk60;
    u8 unk70[0x180];
    u8 unk1f0[0x371];
    u8 unk561;
    u8 unk562[0xE];
    u8 unk570;
    u8 unk571[0x687];
    Battle34AFC0Action* unkbf8[2279];
    Battle34AFC0Slot unk2f94[3];
    u8 unk2fc4[0x34];
    s32 unk2ff8[3];
    Battle34AFC0Cue unk3004[4];
    u8 unk3034[0x2C];
};

/**
 * @brief Queue a salvo of four missiles in the first free slot.
 * @param cue Four salvo slots.
 * @param id Joint of the launcher.
 * @param row Row in the table of launch offsets.
 */
static inline void add_cue(Battle34AFC0Cue* cue, u8 id, u8 row)
{
    for (s32 i = 0; i < 4; i++, cue++)
    {
        if (cue->unk00 == 0)
        {
            cue->unk00 = 4;
            cue->unk01 = id;
            cue->unk02 = row;
            cue->unk04 = 0.0f;
            cue->unk08 = 0.0f;
            break;
        }
    }
}

/**
 * @brief Get the reference to one of the three effects.
 * @param self Enemy that acts.
 * @param index Effect from 0 to 2.
 * @return Reference to it.
 */
static inline Battle34AFC0Slot* get_slot(Battle34AFC0Object* self, s32 index)
{
    return &self->unk2f94[index];
}

/**
 * @brief Empty one salvo slot.
 * @param self Enemy that acts.
 * @param index Slot from 0 to 3.
 */
static inline void clear_cue(Battle34AFC0Object* self, s32 index)
{
    self->unk3004[index].unk00 = 0;
}

/**
 * @brief Run a normal attack. Attack 0 hits everyone in front of the machine while three effects run, attack 6 launches four salvos of missiles.
 */
void BattleMachine07Actor::update_attack()
{
    Battle34AFC0Object* self = (Battle34AFC0Object*)this;
    Battle34AFC0Bone* bone;
    s32 i;

    if (g_battle->status->phase >= 5)
    {
        self->unk570 = 100;
    }

    if (self->unk561 == 0)
    {
        switch (self->unk570)
        {
        case 0:
        {
            Battle34AFC0Timing* timing = &self->unkbf8[self->unk561]->unk20;

            if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < (float)(u32)timing->unk02))
            {
                self->unk570++;
                Battle34AFC0Names names = D_3DD9E0;

                for (i = 0; i < 3; i++)
                {
                    bone = (Battle34AFC0Bone*)func_00473390(self->unk50, names.unk00[i]);

                    if (bone->unk61 == 0)
                    {
                        bone->func_slot60();
                    }

                    float rate = -1.0f;
                    Battle34AFC0Effect* effect = (Battle34AFC0Effect*)(s32)create_enemy_model_effect((BattleEnemyActor*)self, (Battle27BD10Object3*)D_3E1D00, 0,
                                                                                                     0, 0, (Battle27BD10Object6*)(get_slot(self, i)), rate);

                    if (effect != 0)
                    {
                        effect->unk58->unk208 = bone;
                    }

                    get_slot(self, i)->unk0c = effect;
                    self->unk2ff8[i] = resident_sound_play_at(g_sound, 0x1AA, (ResidentSoundEmitter*)bone, 0, 0, 30, 0);
                }

                func_0013A678(self->unk3034, 0, 0x2C);
            }

            break;
        }
        case 1:
        {
            Battle34AFC0Timing* timing = &self->unkbf8[self->unk561]->unk20;

            if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < (float)(u32)timing->unk04))
            {
                self->unk570++;

                for (s32 i = 0; i < 3; i++)
                {
                    if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, self->unk2f94[i].unk08, self->unk2f94[i].unk00,
                                                self->unk2f94[i].unk04) == 0)
                    {
                        self->unk2f94[i].unk00 = -1;
                        self->unk2f94[i].unk04 = -1;
                        self->unk2f94[i].unk08 = -1;
                        self->unk2f94[i].unk0c = 0;
                    }

                    Battle34AFC0Effect* effect = self->unk2f94[i].unk0c;

                    if (is_other_object(effect, 0) != 0)
                    {
                        effect->unk3a9 = 1;
                        effect->unk360 = 0x3D124925;
                        self->unk2f94[i].unk0c = 0;
                    }

                    if (self->unk2ff8[i] >= 0)
                    {
                        func_00110920(D_1B65F8, self->unk2ff8[i], 0);
                        self->unk2ff8[i] = -1;
                    }
                }
            }
            else
            {
                FieldVec4A position;
                FieldVec4A direction;
                FieldVec4A rotation;
                position = self->unk60;
                func_004CBAC0(&rotation, self->unk58->unk90);
                func_004CCBE0(&rotation, &direction);
                vu0_move_along_xyz(&position, &position, &direction, 450.0f);
                func_0034A1A0(self, &position, 500.0f);
            }

            break;
        }
        }
    }

    if (self->unk561 == 6)
    {
        switch (self->unk570)
        {
        case 0:
            self->unk570++;

            for (s32 i = 0; i < 4; i++)
            {
                Battle34AFC0Cue* cue = self->unk3004 + i;
                cue->unk00 = 0;
            }
        case 1:
        {
            Battle34AFC0Timing* timing = &self->unkbf8[self->unk561]->unk20;

            if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < (float)(u32)timing->unk02))
            {
                self->unk570++;
                add_cue(self->unk3004, 0x15, 0);
                add_cue(self->unk3004, 0x16, 0);
            }

            break;
        }
        case 2:
        {
            Battle34AFC0Timing* timing = &self->unkbf8[self->unk561]->unk28;

            if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < (float)(u32)timing->unk02))
            {
                self->unk570++;
                add_cue(self->unk3004, 0x15, 1);
                add_cue(self->unk3004, 0x16, 1);
            }

            break;
        }
        }

        update_machine07_missile_salvos((Battle34AAB0Object4*)self);
    }

    battle_enemy_update_action((BattleEnemyActor*)self);
}

/**
 * @brief Handle a state change: let the effects fade, stop the sounds and cancel the missile salvos.
 * @param new_state State it enters.
 * @param previous_state State it leaves.
 */
void BattleMachine07Actor::on_state_change(u8 new_state, u8 previous_state)
{
    s32 old_state = previous_state;

    if (old_state == 5)
    {
        s32 i = 0;
        BattleMachine07Actor* effect_owner = this;
        BattleMachine07Actor* sound_owner = this;

        do
        {
            BattleEffect* effect = effect_owner->effects[0].get();

            if (is_other_object(effect, 0) != 0)
            {
                effect->is_fading = 1;
                effect->fade_rate = 0.035714287f;
                effect_owner->effects[0].object = 0;
            }

            s32 sound = sound_owner->sounds[0];

            if (sound >= 0)
            {
                resident_sound_stop(g_sound, sound, 0);
                sound_owner->sounds[0] = -1;
            }

            i++;
            effect_owner = (BattleMachine07Actor*)((u8*)effect_owner + 0x10);
            sound_owner = (BattleMachine07Actor*)((u8*)sound_owner + 4);
        } while (i < 3);
    }
    else if (old_state == 0xC)
    {
        BattleGeneralAttack* attack = this->attack.get();

        if (is_other_object(attack, 0) != 0)
        {
            attack->is_fading = 1;
            attack->fade_rate = 0.035714287f;
            this->attack.object = 0;
            unk2fe4 = 0;
            unk2fe8 = 0;
            unk2fec = 0;
        }

        s32 skill_sound = sounds[0];

        if (skill_sound >= 0)
        {
            resident_sound_stop(g_sound, skill_sound, 0);
            sounds[0] = -1;
        }
    }

    unk3004 = 0;
    unk3010 = 0;
    unk301c = 0;
    unk3028 = 0;
    reset_enemy_plan_on_state_change(this, new_state, previous_state);
}

/** @brief Pick the variant from the character id, then look up the joints. */
void BattleMachine07Actor::on_model_created()
{
    switch (record->character_id)
    {
    case 0x4B:
        variant = 0;
        break;
    case 0x1B6:
        variant = 1;
        break;
    case 0x1B7:
        variant = 2;
        break;
    case 440:
        variant = 3;
        break;
    case 0x1B9:
        variant = 4;
        break;
    case 0x25E:
    case 0x263:
        variant = 5;
        break;
    }

    find_model_joints((Battle2A1390Object4*)this);
}
