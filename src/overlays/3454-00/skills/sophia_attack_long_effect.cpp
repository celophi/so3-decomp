#include "overlays/3454-00/skills/sophia_attack_long_effect.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_records.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/effect_owner.h"
#include "overlays/3454-00/effects/general_flight_object.h"
#include "overlays/3454-00/effects/ring_object.h"
#include "overlays/3454-00/effects/sphere_object.h"
#include "overlays/3454-00/interface/effect_manager.h"
#include "overlays/3454-00/system/battle_setup.h"

class Battle2B2050Object;
struct BattleIndexedData;
struct ResidentSoundEmitter;

struct BattleIndexedDataBlock;
struct BattlePartSet;

struct Battle2EA5D0Object5;
struct Battle2EA5D0Object7;
struct Battle3ADD30Object;

extern u8 D_3E0EF8[];

class Battle2EA2E0Object2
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

    virtual void func_slotB0();

    virtual void func_slotB4();

    virtual void func_slotB8();

    virtual void func_slotBC();

    virtual void func_slotC0();

    virtual void func_slotC4();

    virtual void func_slotC8();

    virtual void func_slotCC();

    virtual void func_slotD0();

    virtual void func_slotD4();

    virtual void func_slotD8();

    virtual void func_slotDC();

    virtual void func_slotE0();

    virtual void func_slotE4();

    virtual void func_slotE8();

    virtual void func_slotEC();

    virtual void func_slotF0();

    virtual void func_slotF4();

    virtual void func_slotF8();

    virtual void func_slotFC();

    virtual void func_slot100();

    virtual void func_slot104();

    virtual s32 func_slot108(void* value0, void* value1);

    u8 unk04[0x81C];
    s32 unk820;
    s32 unk824;
    s32 unk828;
    s32 unk82c;
    u8 unk830[0xE0];
    FieldVec4A unk910;
    u8 unk920[0x50];
    FieldVec4A unk970;
    u8 unk980[0x30];
    FieldVec4A unk9b0;
};

/** @brief Update the shot's flight. One kind of shot leaves a ring behind every ten ticks. */
void BattleSophiaPachinkoShot::update()
{
    FieldVec4A position;
    FieldVec4A start_size;
    FieldVec4A end_size;

    if (!has_missing_bits(g_battle->status->pause_flags, unk2a4))
    {
        func_003C8B30((Battle3C8B30Object4*)this);

        if (leaves_rings != 0)
        {
            float ring_time = ring_timer + D_1B6688;
            ring_timer = ring_time;

            if (!(ring_time < 10.0f))
            {
                ring_timer = ring_time - 10.0f;
                void* ring_memory = (void*)func_00100AC0(0xAC0, 0);

                if (ring_memory != 0)
                {
                    ring_memory = func_003977D0((Battle3977D0Object*)ring_memory);
                }

                Battle2EA2E0Object2* ring = (Battle2EA2E0Object2*)ring_memory;

                if (ring != 0)
                {
                    set_shared_texture((Battle39B040Object2*)ring, 0x1B, 10);
                    ring->unk910 = direction;
                    position = this->position;
                    ring->func_slot20(&position);
                    set_ring_shape((Battle3AE210Object*)ring, 0x80808080, 0x80808080, 15.0f, 25.0f, 18.0f);
                    ring->unk828 = 0;
                    ring->unk82c = 0;
                    clear_vector((LibVector4*)&start_size);
                    Battle2D5D20Object7* first_growth = (Battle2D5D20Object7*)&ring->unk970;
                    start_size.y = 200.0f;
                    start_size.x = 200.0f;
                    clear_vector((LibVector4*)&end_size);
                    end_size.y = -50.0f;
                    end_size.x = -50.0f;
                    ring->unk970 = start_size;
                    vu0_scale_xyz(first_growth->unk10, &end_size, 0.5f);
                    first_growth->unk30 = -400.0f;
                    first_growth->unk34 = -250.0f;
                    first_growth->unk34 *= 0.5f;

                    Battle2B8E30Object3* second_growth = (Battle2B8E30Object3*)&ring->unk9b0;
                    second_growth->unk00 = start_size;
                    vu0_scale_xyz(second_growth->unk10, &end_size, 0.5f);
                    second_growth->unk30 = -400.0f;
                    second_growth->unk34 = -250.0f;
                    second_growth->unk34 *= 0.5f;
                    bool is_added = 0;

                    if (ring->func_slot108(second_growth, first_growth) != 0)
                    {
                        s32 slot = battle_add_effect((Battle243E90Object3*)(g_battle->app->effects), ring, 0, 2);

                        if (slot >= 0)
                        {
                            is_added = 1;
                            ring->unk820 = 2;
                            ring->unk824 = slot;
                        }
                    }

                    if (!is_added)
                    {
                        ring->func_slot10();
                        func_00121FE0(0);
                    }
                }
            }
        }
    }
}

/**
 * @brief Load the shot and set the time until its first ring.
 * @param self Effect to work on.
 * @param model_data Model file.
 * @param animation_data Animation file, or zero.
 * @param shape_data Hit shape file, or zero.
 * @param owns_shape_data Nonzero to free the shape file with the effect.
 * @return Whether loading worked.
 */
s32 load_pachinko_shot(BattleSophiaPachinkoShot* self, void* model_data, s32 animation_data, s32 shape_data, s32 owns_shape_data)
{
    if (!(func_003C90A0(self, model_data, animation_data, shape_data, owns_shape_data) & 0xFF))
    {
        return 0;
    }

    self->ring_timer = 5.0f;
    return 1;
}

struct Battle2EA5D0Object4
{
    u8 unk00[0x1F0];
    u8 unk1f0[160];
    u8 unk290[20];
    u8 unk2a4;
    u8 unk2a5[0xB];
    FieldVec4A unk2b0;
    u8 unk2c0[0x74];
    Battle2EA5D0Object5* unk334;
    Battle2EA5D0Object7* unk338;
    u8 unk33c[0x1C];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0xC];
    u8 unk36c;
    u8 unk36d[0x3C];
    u8 unk3a9;
    u8 unk3aa[0xB6];
    s32 unk460;
    s32 unk464;
    s32 unk468;
    s32 unk46c;
    u8 unk470;
};

struct Battle2EA5D0Object7
{
    u8 unk00[0x50];
    void* unk50;
    u8 unk54[0x4];
    ResidentSoundEmitter* unk58;
    u8 unk5c[0x4];
    FieldVec4A unk60;
    u8 unk70[0x4E8];
    u8 unk558;
};

class Battle2EA5D0Object2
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

    u8 unk04[0x5C];
    FieldVec4A unk60;
    u8 unk70[0x220];
    s32 unk290;
    s32 unk294;
    s32 unk298;
    float unk29c;
    u8 unk2a0[0x8];
    s32 unk2a8;
    u8 unk2ac[0x4];
    FieldVec4A unk2b0;
    u8 unk2c0[0x74];
    Battle2EA5D0Object5* unk334;
    Battle2EA5D0Object7* unk338;
    u8 unk33c[0x14];
    float unk350;
    u8 unk354[0x4];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0x3A];
    s8 unk39a;
    u8 unk39b[0x7];
    s8 unk3a2;
    u8 unk3a3[0xBD];
    FieldVec4A unk460;
    u8 unk470[0x54];
    s32 unk4c4;
    u8 unk4c8[0x20];
    float unk4e8;
    u8 unk4ec[0x4];
    s8 unk4f0;
    u8 unk4f1[0x4];
    s8 unk4f5;
    u8 unk4f6[0x3];
    s8 unk4f9;
    u8 unk4fa[0x3];
    s8 unk4fd;
    u8 unk4fe[0x2];
    s32 unk500;
    u8 unk504[0x10];
    s8 unk514;
};

struct Battle2EA5D0Object9
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0c;
    u8 unk10[0x8];
};

struct Battle2EA5D0Object5
{
    u8 unk00[0x28C];
    Battle2B2050Object* unk28c;
};

struct Battle2EA5D0Object8
{
    u8 unk00[0x8];
};

/** @brief Update the charge and fire the shot at the right frame. The kind of shot sets its range and homing. */
void BattleSophiaPachinkoCharge::update()
{
    Battle2EA5D0Object4* self = (Battle2EA5D0Object4*)this;
    float range;
    float turn_limit;
    u8 leaves_rings;
    bool is_dash_shot;
    void* shot_data;
    s32 model_data;
    Battle2EA5D0Object5* shot_target;
    Battle2B2050Object* target_node;
    s32 shape_start;
    s32 shape_data;
    Battle2EA5D0Object7* owner;
    Battle2EA5D0Object8 resource;
    Battle2EA5D0Object9 homing;
    Battle2C6CB0Object6 dash_homing;
    FieldVec4A position;
    FieldVec4A direction;
    FieldVec4A target_position;
    FieldVec4A velocity;
    float fire_frame;

    if (!has_missing_bits(g_battle->status->pause_flags, self->unk2a4) && (func_003B2750((Battle3B2750Object11*)self), self->unk3a9 == 0))
    {
        switch (self->unk36c)
        {
        case 0:
            if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < 50.0f))
            {
                resident_sound_play_at(g_sound, 0x15B, self->unk338->unk58, 0, 0, 0x7F, 0);
                self->unk36c++;
                return;
            }

            break;
        case 1:
            float frame = battle_get_part_frame((BattlePartSet*)self->unk1f0);
            u8 shot_kind = self->unk470;
            is_dash_shot = 0;
            leaves_rings = 0;

            if (shot_kind == 0)
            {
                fire_frame = 82.0f;
                range = 750.0f;
            }
            else if (shot_kind == 1)
            {
                leaves_rings = 1;
                fire_frame = 102.0f;
                range = 1000.0f;
            }
            else
            {
                is_dash_shot = 1;
                fire_frame = 50.0f;
            }

            if (!(frame < fire_frame))
            {
                self->unk36c++;
                Battle2EA5D0Object2* shot = (Battle2EA5D0Object2*)new (0) BattleSophiaPachinkoShot;

                if (shot != 0)
                {
                    shot_target = self->unk334;
                    owner = self->unk338;
                    shot->unk334 = shot_target;
                    shot->unk338 = owner;
                    ((Battle2B2F50Object2*)&shot->unk290)->func_slot2C();
                    s32 kind;
                    s32 attack_index = self->unk35c;
                    kind = self->unk358;
                    shot->unk358 = kind;
                    shot->unk35c = attack_index;
                    shot->unk4f5 = 1;
                    set_hit_flash((Battle3B4160Object*)&shot->unk290, 0x16, 0);

                    if (!is_dash_shot)
                    {
                        turn_limit = 0.13962634f;
                        homing.unk00 = 0;
                        homing.unk0c = 0;
                        homing.unk04 = 0x3A89421E;
                        homing.unk08 = 0x3CD67750;
                        set_flight_homing((Battle3C9A30Object*)&shot->unk460, 2, (Battle3C9A30Object2*)&homing, 50.0f);
                        shot->unk298 = 1;
                        shot->unk29c = range;
                        shot->unk39a = 1;
                    }
                    else
                    {
                        turn_limit = 0.0f;
                        dash_homing.unk00 = 0x3CD67750;
                        dash_homing.unk04 = 0x3BC82B17;
                        dash_homing.unk0c = 0;
                        dash_homing.unk08 = 0x3EB2B8C2;
                        set_flight_homing((Battle3C9A30Object*)&shot->unk460, 2, (Battle3C9A30Object2*)&dash_homing, 30.0f);
                        shot->unk298 = 1;
                        shot->unk29c = 850.0f;
                        s32 animation_data = func_00473390(owner->unk50, D_3E0EF8);

                        if (animation_data != 0)
                        {
                            shot->unk4c4 = animation_data;
                        }

                        shot->unk4fd = 1;
                        shot->unk4f0 = 3;
                        shot->unk39a = 2;
                        shot->unk350 = 12.0f;
                    }

                    if (get_emitter_position((Battle3B5BE0Object3*)self->unk290, &position, 2) == 0)
                    {
                        position = owner->unk60;

                        if (!is_dash_shot)
                        {
                            position.y -= 175.0f;
                        }
                        else
                        {
                            position.y -= 50.0f;
                        }
                    }

                    shot->unk60 = position;
                    direction = self->unk2b0;
                    target_node = shot_target->unk28c;

                    if (target_node->unk61 == 0)
                    {
                        target_node->func_slot60();
                    }

                    target_position.x = target_node->unk9c;
                    target_position.y = target_node->unkac;
                    target_position.z = target_node->unkbc;
                    target_position.w = 1.0f;
                    turn_direction_toward(&position, &target_position, (Battle3ADD30Object*)&direction, turn_limit, 0);
                    shot->unk2b0 = direction;
                    shot->unk3a2 = 0;
                    clear_vector((LibVector4*)&velocity);
                    velocity.x = 36.0f;
                    velocity.z = 36.0f;
                    shot->unk460 = velocity;
                    shot_data = (void*)self->unk460;

                    if (shot_data == 0)
                    {
                        set_indexed_data((CachedDescriptorF2520*)&resource, (BattleIndexedDataBlock*)((void*)g_battle->app->characters->files[owner->unk558]));
                        shot_data = &resource;
                    }

                    shape_start = battle_get_indexed_entry((BattleIndexedData*)shot_data, self->unk46c);
                    shape_data = battle_copy_aligned(shape_start, battle_get_indexed_entry((BattleIndexedData*)shot_data, self->unk46c + 1) - shape_start);
                    model_data = battle_get_indexed_entry((BattleIndexedData*)shot_data, self->unk464);

                    s32 animation_data = battle_get_indexed_entry((BattleIndexedData*)shot_data, self->unk468);
                    bool has_failed = 1;

                    if (shot->func_slot54(model_data, animation_data, shape_data, 1) & 0xFF)
                    {
                        s32 slot = battle_add_effect((Battle243E90Object3*)(g_battle->app->effects), shot, 1, 2);

                        if (slot >= 0)
                        {
                            shot->unk514 = leaves_rings;
                            shot->unk4e8 = 10.0f;
                            shot->unk4f9 = 1;
                            shot->unk290 = 2;
                            has_failed = 0;
                            shot->unk294 = slot;
                        }
                    }

                    if (has_failed)
                    {
                        shot->func_slot10();
                        func_00121FE0(0);
                    }
                }

                resident_sound_play_at(g_sound, 0x15C, self->unk338->unk58, 0, 0, 0x7F, 0);
            }

            break;
        }
    }
}
