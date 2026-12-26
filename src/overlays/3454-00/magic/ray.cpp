#include "overlays/3454-00/magic/ray.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/effects/base_polygon_object.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/interface/effect_manager.h"
#include "overlays/3454-00/magic/magic_start_effect.h"
#include "overlays/3454-00/magic/ray_object.h"
#include "overlays/3454-00/system/battle_setup.h"

class BattleActor;
class BattleGeneralAttack;
struct BattleIndexedData;

struct Battle383700Object2;
class Battle383700Object3;

class Battle383520Object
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

    virtual u8 func_slot54(s32 value0, s32 value1, s32 value2, s32 value3);

    virtual void func_slot58();

    virtual void func_slot5C();

    virtual void func_slot60();

    u8 unk04[0x5C];
    FieldVec4A unk60;
    u8 unk70[0x20];
    FieldVec4A unk90;
    u8 unka0[0xC];
    float unkac;
    u8 unkb0[0xC];
    float unkbc;
    u8 unkc0[0x1D0];
    u8 unk290[24];
    s32 unk2a8;
    u8 unk2ac[0x88];
    BattleActorBody* unk334;
    BattleActor* unk338;
    u8 unk33c[0x1C];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0xC];
    s8 unk36c;
    u8 unk36d[0xF3];
    FieldVec4A unk460;
    s32 unk470;
    u8 unk474[0x4];
    s8 unk478;
};

struct Battle383520Object4
{
    u8 unk00[0x54];
    BattleActor* unk54;
    BattleActorBody* unk58;
    u8 unk5c[0x7C];
    u8 unkd8[16];
    Battle383520Object* unke8;
    s16 unkec;
    s16 unkee;
};

struct Battle383520Object3Base
{
    u8 unk00[0x18];
};

class Battle383520Object3 : public Battle383520Object3Base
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
};

/**
 * @brief Shoot the bullet from the hand of the caster to a place high above the first target.
 * @param self Spell script.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void create_ray_bullet(Battle383520Object4* self)
{
    FieldVec4A position;
    FieldVec4A goal;
    Battle383520Object* node = (Battle383520Object*)new (0) BattleRayBullet;
    Battle383520Object* bullet = node;

    if (bullet != 0)
    {
        BattleActorBody* target_actor = self->unk58;
        bullet->unk334 = target_actor;
        bullet->unk338 = self->unk54;
        ((Battle383520Object3*)bullet->unk290)->func_slot2C();
        bullet->unk358 = 0;
        bullet->unk35c = 0xB;
        node = (Battle383520Object*)self->unk54->control_joint2;

        if (*((u8*)node + 0x61) == 0)
        {
            node->func_slot60();
        }

        bool has_failed = 1;
        position.x = node->unk90.w;
        position.y = node->unkac;
        position.z = node->unkbc;
        position.w = 1.0f;
        bullet->unk60 = position;
        goal = target_actor->position;
        goal.y = -1200.0f;
        bullet->unk90 = self->unk54->rotation;
        bullet->unk460 = goal;

        if (bullet->func_slot54(battle_get_indexed_entry((BattleIndexedData*)self->unkd8, 5), battle_get_indexed_entry((BattleIndexedData*)self->unkd8, 6), 0,
                                0) &
            0xFF)
        {
            s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, bullet, 1, 2);

            if (slot >= 0)
            {
                self->unkec = slot;
                self->unkee = 2;
                has_failed = 0;
            }
        }

        if (has_failed)
        {
            bullet->func_slot10();
            bullet = 0;
            FlushCache(0);
        }
    }

    self->unke8 = bullet;
}

struct Battle383700Object9Bitsd6
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 1;
    u8 bit3 : 1;
    u8 bit4 : 1;
    u8 bit5 : 1;
    u8 bit6 : 1;
    u8 bit7 : 1;
};

struct Battle383700Slot
{
    Battle383700Object2* unk00;
    s16 unk04;
    s16 unk06;
};

struct Battle383700Object9
{
    u8 unk00[0x14];
    u8 unk14;
    u8 unk15[0x2];
    u8 unk17;
    float unk18;
    float unk1c;
    u8 unk20[0x30];
    s32 unk50;
    BattleActor* unk54;
    BattleActorBody* unk58;
    u8 unk5c[0x7A];
    union
    {
    u8 unkd6;
    Battle383700Object9Bitsd6 unkd6_bits;
    };
    u8 unkd7[0x1];
    u8 unkd8[8];
    Battle383700Object3* unke0;
    s16 unke4;
    s16 unke6;
    Battle383700Slot unke8;
};

struct Battle383700Object2
{
    u8 unk00[0x39D];
    u8 unk39d;
};

class Battle383700Object3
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

    virtual u8 func_slot54(s32 value0, s32 value1, s32 value2, s32 value3);

    u8 unk04[0x28C];
    u8 unk290[24];
    s32 unk2a8;
    u8 unk2ac[0x88];
    BattleActorBody* unk334;
    BattleActor* unk338;
    u8 unk33c[0x1C];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0xC];
    s8 unk36c;
    u8 unk36d[0x27];
    float unk394;
    u8 unk398[0x2];
    s8 unk39a;
    u8 unk39b[0xBD];
    s8 unk458;
    u8 unk459[0x7];
    s32 unk460;
    s32 unk464;
    s32 unk468;
    s32 unk46c;
};

class Battle383700Object4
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

struct Battle383700Object11
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0c;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1c;
    void* unk20;
    void* unk24;
    u8 unk28[0x8];
    s8 unk30;
    u8 unk31[0xF];
};

struct Battle383700Object5
{
    u8 unk00[0x298];
    s32 unk298;
    float unk29c;
};

struct Battle383700Object8
{
    u8 unk00[0x4];
    s16 unk04;
    s16 unk06;
};

/**
 * @brief Run the spell Ray: shoot the bullet, open the circle in the sky and the one on the ground when it has arrived, and end after them.
 * @param self Spell script.
 */
void update_ray_spell(Battle383700Object9* self)
{
    bool was_added;
    Battle383700Object3* sky_circle;
    s32 state;
    bool has_failed;
    s32 shape_entry;
    s32 shape_data;
    BattleActorBody* target_actor;
    Battle383700Object8* target7;
    Battle383700Object11 settings;
    FieldVec4A ground_position;

    if (g_battle->status->pause_flags == 0)
    {
        switch (self->unk14)
        {
        case 0:
            if (self->unkd6_bits.bit3 == 0)
            {
                create_magic_start_rings((BattleMagicScript*)self, 0, 4.0f);
            }

            create_ray_bullet((Battle383520Object4*)self);
            self->unk14 = 1;
            self->unk17 = self->unk54->get_chain_bonus();
            break;
        case 1:
            u8 is_bullet_gone = 0;
            Battle383700Slot* slot = &self->unke8;

            if (slot->unk00 != 0)
            {
                if (slot->unk00->unk39d != 0)
                {
                    battle_remove_effect((Battle2440D0Object3*)(g_battle->app->effects), slot->unk06, slot->unk04);
                    slot->unk00 = 0;

                    if (g_battle->status->phase <= 4)
                    {
                        is_bullet_gone = true;
                    }
                    else
                    {
                        self->unk14 = 3;
                    }
                }
            }
            else
            {
                is_bullet_gone = 1;
            }

            if (is_bullet_gone)
            {
                self->unk14 = 2;
                was_added = 0;
                Battle383700Object3* made = (Battle383700Object3*)new (0) BattleRaySkyCircle;
                sky_circle = made;

                if (sky_circle != 0)
                {
                    sky_circle->unk334 = self->unk58;
                    sky_circle->unk338 = self->unk54;
                    ((Battle383700Object4*)sky_circle->unk290)->func_slot2C();
                    sky_circle->unk358 = 0;
                    sky_circle->unk35c = 0xB;
                    void* file_index = self->unkd8;
                    sky_circle->unk458 = 0;
                    sky_circle->unk460 = (s32)file_index;
                    sky_circle->unk46c = battle_get_indexed_entry((BattleIndexedData*)file_index, (s32)9);
                    shape_entry = battle_get_indexed_entry((BattleIndexedData*)self->unkd8, (s32)1);
                    shape_data = battle_copy_aligned(shape_entry, battle_get_indexed_entry((BattleIndexedData*)self->unkd8, (s32)2) - shape_entry);
                    has_failed = 1;

                    if (sky_circle->func_slot54(battle_get_indexed_entry((BattleIndexedData*)self->unkd8, (s32)0),
                                                battle_get_indexed_entry((BattleIndexedData*)self->unkd8, (s32)2), shape_data, 1) &
                        0xFF)
                    {
                        s32 slot_index = battle_add_effect((Battle243E90Object3*)(g_battle->app->effects), sky_circle, 1, 2);

                        if (slot_index >= 0)
                        {
                            if (self->unkd6_bits.bit6 != 0)
                            {
                                sky_circle->unk394 = from_sixteenths(self->unk17);
                            }

                            sky_circle->unk39a = 2;
                            self->unke4 = slot_index;
                            self->unke6 = 2;
                            has_failed = 0;
                            was_added = 1;
                            ((BattleGeneralAttack*)sky_circle)->start_effect_sequencer((void*)battle_get_indexed_entry((BattleIndexedData*)self->unkd8, (s32)10),
                                                   0);
                        }
                    }

                    if (has_failed)
                    {
                        sky_circle->func_slot10();
                        sky_circle = 0;
                        func_00121FE0(0);
                    }
                }

                self->unke0 = sky_circle;

                if (was_added)
                {
                    settings.unk1c = 0;
                    settings.unk18 = 0;
                    settings.unk10 = 0;
                    settings.unk14 = 0;
                    settings.unk30 = 0;
                    settings.unk00 = (s32)self->unkd8;
                    settings.unk04 = 3;
                    settings.unk08 = 4;
                    target_actor = self->unk58;
                    ground_position = target_actor->position;
                    ground_position.y = get_ground_height(&ground_position) - 35.0f;
                    settings.unk0c = (s32)&ground_position;
                    settings.unk20 = self->unk54;
                    settings.unk24 = target_actor;
                    Battle383700Object5* ground_circle = (Battle383700Object5*)create_effect_from_settings((Battle3AC3F0Object5*)&settings);

                    if (ground_circle != 0)
                    {
                        ground_circle->unk298 = 3;
                        ground_circle->unk29c = 5.0f;
                        ((BattleGeneralAttack*)ground_circle)->start_effect_sequencer((void*)battle_get_indexed_entry((BattleIndexedData*)self->unkd8, (s32)0xB),
                                               0);
                    }
                }
            }

            break;
        case 2:
        {
            Battle383700Slot* slot = (Battle383700Slot*)&self->unke0;

            if (slot->unk00 != 0)
            {
                if (slot->unk00->unk39d != 0)
                {
                    battle_remove_effect((Battle2440D0Object3*)(g_battle->app->effects), slot->unk06, slot->unk04);
                    slot->unk00 = 0;
                    self->unk14 = 3;
                }
            }
            else
            {
                self->unk14 = 3;
            }

            break;
        }

        case 3:
            if (self->unkd6_bits.bit1 != 0)
            {
                float delay = self->unk1c + D_1B6688;
                self->unk1c = delay;

                if (!(delay < 45.0f))
                {
                    self->unkd6_bits.bit4 = 1;
                    self->unk50 = 0;
                    self->unkd6_bits.bit0 = 0;
                }
            }

            break;
        default:
            self->unk14 = 3;
            break;
        }

        if (self->unkd6_bits.bit1 == 0 && self->unk14 >= 2)
        {
            float time = self->unk18;
            time += D_1B6688;
            float new_time = time;

            if (!(new_time < 240.0f))
            {
                self->unkd6_bits.bit1 = 1;
            }

            self->unk18 = new_time;
        }
    }
}
