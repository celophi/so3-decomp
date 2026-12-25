#include "overlays/3454-00/magic/thunder_flare_object.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/characters/base_polygon.h"
#include "overlays/3454-00/characters/character_element.h"
#include "overlays/3454-00/characters/character_element3.h"
#include "overlays/3454-00/effects/base_polygon_object.h"
#include "overlays/3454-00/effects/change_clut_object.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/faint_light_object.h"
#include "overlays/3454-00/effects/ring_object.h"
#include "overlays/3454-00/effects/spark_object.h"
#include "overlays/3454-00/effects/sphere_object.h"
#include "overlays/3454-00/effects/thunder_object.h"
#include "overlays/3454-00/interface/effect_manager.h"

/**
 * @brief Let the beam shrink away: a beam that still works skips to its end. Count the ticks since then.
 * @param self Effect to work on.
 */
void fade_out_thunder_flare(BattleThunderFlareEffect* self)
{
    if (self->fade_timer == 0.0f)
    {
        u8 state = self->state;

        if (state < 2)
        {
            self->state = 2;
            self->unk36d = 1;
        }
        else if (state < 4)
        {
            self->unk36d = 1;
        }
    }

    self->fade_timer += g_frame_ticks;
}

class Battle37E5E0Object3;
class BattleActor;

struct Battle270480Object4;
struct Battle270810Object6;
struct Battle272A10Object;
struct Battle37DC70Object5;
struct Battle37E2E0Object2;
class Battle37E5E0Object18;
class Battle37E5E0Object19;
class Battle37E5E0Object2;
class Battle37E5E0Object4;
class Battle37E5E0Object5;
class Battle37E5E0Object6;
class Battle37E5E0Object8;
struct Battle37E5E0Object9;
class Battle37F930Object;
class Battle37F930Object3;
struct Battle39C3A0Object;
struct Battle3AAC80Object2;
struct FieldArgumentStore12;

struct Battle37DC70Object5
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    FieldVec4A unk70;
    u8 unk80[0x250];
    u8 unk2d0[56];
    float unk308[11];
    BattleActor* unk334;
    void* unk338;
    u8 unk33c[0x14];
    float unk350;
    u8 unk354[0x4];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0x34];
    float unk394;
};

struct Battle37DC70Object2
{
    u8 unk00[0x78];
    s32 unk78[1];
};

struct Battle37DC70Object3
{
    BattleActor* unk00;
};

struct Battle37DC70Object6
{
    u8 unk00[0x30];
};

s32 find_attack_targets(Battle272A10Object* value, void* value2, void* value3, void* value4, s8 value5, u8 value6, s8 value7, void* value8, void* value9,
                        s32 value10, u8 value11, u8 value12);

float battle_apply_attack_hit(void* object0, void* object1, void* object2, s32 value3, s32 value4, void* object5, s32 value6, s32 value7, s32 value8);

/**
 * @brief Hit every living actor inside the ball of lightning whose hit timer is over.
 * @param self Effect to work on.
 * @param power Power of the hit, 256 is normal.
 */
void hit_actors_with_thunder_flare(Battle37DC70Object5* self, s32 power)
{
    Battle37DC70Object6 hits;
    FieldVec4A center;
    FieldVec4A size;
    FieldVec4A direction;
    FieldVec4A hit_position;

    if (g_battle->status->phase <= 5)
    {
        BattleActor* target_actor = self->unk334;
        Battle37DC70Object2* attacked_actor = (Battle37DC70Object2*)target_actor->owner;

        if (attacked_actor != 0)
        {
            s32 hit_count = find_attack_targets((Battle272A10Object*)attacked_actor, self->unk338, self->unk2d0, &hits, 4,
                                                (battle_get_side(target_actor, self->unk338) & 0xFF) + 1 & 0xFF, 0, 0, 0, 0, 0, 1);
            center = self->unk60;
            size = self->unk70;
            center.y -= 300.0f * size.x;
            vu0_load_vf2(&center);
            Battle37DC70Object3* hit = (Battle37DC70Object3*)&hits;
            s32 index = 0;

            while (index < hit_count)
            {
                BattleActor* actor = hit->unk00;
                bool can_hit = 0;
                s32 actor_index = 0;

                while (actor_index < 0xB)
                {
                    if (attacked_actor->unk78[actor_index] == (s32)actor)
                    {
                        if (self->unk308[actor_index] <= 0.0f && !battle_actor_is_down(actor) && !is_out_of_battle((const BattleObjectB84*)actor) &&
                            is_actor_invincible(actor) == 0)
                        {
                            can_hit = 1;
                            self->unk308[actor_index] = self->unk350;
                        }

                        break;
                    }

                    actor_index++;
                }

                if (can_hit)
                {
                    vu0_load_vf1(((u8*)&actor->position));
                    vu0_store_difference_vf1_vf2(&direction);
                    func_004CF5E0(&direction);
                    direction.w = 0.0f;
                    vu0_load_vf3(&direction);
                    vu0_store_moved_back_vf1_vf3(&hit_position);
                    hit_position.y += 0.0001f;
                    battle_apply_attack_hit(self->unk338, actor, &hit_position, self->unk358, self->unk35c, &center, (s32)(self->unk394 * power), 0, 0);
                }

                hit++;
                index++;
            }
        }
    }
}

class Battle37DEE0Object2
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

    virtual s32 func_slot108();

    u8 unk04[0x81C];
    s32 unk820;
    s32 unk824;
    u8 unk828[0xE8];
    FieldVec4A unk910;
    u8 unk920[0x18];
    s32 unk938;
    u8 unk93c[0x30];
    s8 unk96c;
    u8 unk96d[0x3];
    FieldVec4A unk970;
    u8 unk980[0x30];
    FieldVec4A unk9b0;
};

struct Battle37DEE0Object3
{
    FieldVec4A size;
    u8 unk10[32];
    float unk30;
    float unk34;
};

static inline void set_area(Battle37DEE0Object3* area, const FieldVec4A& size, const FieldVec4A& offset, float start, float end)
{
    area->size = size;
    vu0_scale_xyz(area->unk10, &offset, 0.5f);
    area->unk30 = start;
    area->unk34 = end;
    area->unk34 *= 0.5f;
}

static inline void place(FieldVec4A* vector, float x, float y, float z)
{
    vector->x = x;
    vector->y = y;
    vector->z = z;
}

/**
 * @brief Send out two crossing shock waves from the ball of lightning.
 * @param self Effect to work on.
 * @param is_last Zero for the waves while the ball works, nonzero for the last ones.
 */
void create_thunder_flare_shock_waves(BattleThunderFlareEffect* self, u8 is_last)
{
    float inner_edge;
    float outer_edge;
    s32 index;
    Battle37DEE0Object2* wave;
    bool was_added;
    FieldVec4A position;
    FieldVec4A size;
    FieldVec4A wave_size;
    FieldVec4A wave_growth;
    FieldVec4A direction;

    if (g_battle->status->phase <= 5)
    {
        position = self->position;
        size = self->model_scale;
        clear_vector((LibVector4*)&wave_size);
        clear_vector((LibVector4*)&wave_growth);
        position.y -= 300.0f * size.x;

        if (is_last == 0)
        {
            wave_size.x = 2000.0f;
            wave_size.y = 2000.0f;
            wave_growth.x = -1500.0f;
            wave_growth.y = -1500.0f;
            inner_edge = -500.0f;
            outer_edge = -350.0f;
        }
        else
        {
            wave_size.x = 1250.0f;
            wave_size.y = 1250.0f;
            wave_growth.x = 1000.0f;
            wave_growth.y = 1000.0f;
            inner_edge = -300.0f;
            outer_edge = -200.0f;
        }

        direction.z = battle_random_fraction();
        direction.y = -0.5f;
        direction.x = battle_random_fraction();
        index = 0;

        while (index < 2)
        {
            Battle37DEE0Object2* made = (Battle37DEE0Object2*)func_00100AC0(0xAC0, 0);

            if (made != 0)
            {
                made = (Battle37DEE0Object2*)(s32)func_003977D0((Battle3977D0Object*)made);
            }

            wave = made;

            if (wave != 0)
            {
                wave->unk938 = 1;

                if (is_last == 0)
                {
                    wave->unk96c = 0x20;
                    set_ring_shape((Battle3AE210Object*)wave, 0x80FFE5A0, 0, 400.0f, 50.0f, 10.0f);
                }
                else
                {
                    set_shared_texture((Battle39B040Object2*)wave, 0x12, 3);
                    set_ring_shape((Battle3AE210Object*)wave, 0x60808080, 0x60808080, 400.0f, 50.0f, 10.0f);
                }

                wave->func_slot20(&position);
                Battle37DEE0Object3* area = (Battle37DEE0Object3*)&wave->unk970;
                wave->unk970 = wave_size;
                vu0_scale_xyz(area->unk10, &wave_growth, 0.5f);
                area->unk30 = inner_edge;
                area->unk34 = outer_edge;
                area->unk34 *= 0.5f;
                Battle37DEE0Object3* area2 = (Battle37DEE0Object3*)&wave->unk9b0;
                area2->size = wave_size;
                vu0_scale_xyz(area2->unk10, &wave_growth, 0.5f);
                area2->unk30 = inner_edge;
                area2->unk34 = outer_edge;
                area2->unk34 *= 0.5f;

                if (index > 0)
                {
                    float x = direction.x;
                    direction.x = -direction.z;
                    direction.z = x;
                }

                wave->unk910 = direction;
                was_added = 0;

                if (wave->func_slot108() != 0)
                {
                    s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, wave, 0, 2);

                    if (slot >= 0)
                    {
                        was_added = 1;
                        wave->unk820 = 2;
                        wave->unk824 = slot;
                    }
                }

                if (!was_added)
                {
                    wave->func_slot10();
                    func_00121FE0(0);
                }
            }

            index++;
        }
    }
}

struct Battle37E2E0Parameters
{
    FieldVec4A position;
    u8 unk10[0x20];
    float unk30;
    float unk34;
    float unk38;
    u8 unk3c[0x14];
    float unk50;
    float unk54;
    u8 unk58[0x8];
    float unk60;
    float unk64;
    u8 unk68[0x8];
    float unk70;
    float unk74;
    u8 unk78[0x4];
    float unk7c;
    s32 unk80;
    u8 unk84[0x4];
    s32 unk88;
    float unk8c;
    u8 unk90[0x4];
    s32 unk94;
    u8 unk98[0x4];
    float unk9c;
    s32 unka0;
    u8 unka4[0x4];
    float unka8;
    u8 unkac[0x10];
    float unkbc;
    float unkc0;
    u8 unkc4[0xC];
    s32 unkd0;
    float unkd4;
    float unkd8;
    s32 unkdc;
    s32 unke0;
    u8 unke4[0x4C];
};

class Battle37E2E0Object
{
public:
    u8 unk00[0xC];

    virtual void func_slot08(s32 value0);

    virtual s32 func_slot0C(void* value0);

    virtual void func_slot10(void* value0);
};

struct Battle37E2E0Object2
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x410];
    Battle37E2E0Object* unk480;
    u8 unk484[0x11];
    s8 unk495;
};

/**
 * @brief Make the particles that fly around the ball of lightning.
 * @param self Effect to work on.
 */
void create_thunder_flare_sparks(Battle37E2E0Object2* self)
{
    Battle37E2E0Parameters settings;
    Battle37E2E0Object* emitter = (Battle37E2E0Object*)operator new(0x10, 0);

    if (emitter != 0)
    {
        emitter = (Battle37E2E0Object*)(s32)func_0039C290((FieldArgumentStore12*)emitter);
    }

    if (emitter != 0)
    {
        emitter->func_slot10(&settings);
        settings.position = self->unk60;
        settings.position.y -= 300.0f;
        settings.unk88 = 1;
        settings.unk8c = 8.0f;
        settings.unk94 = 3;
        settings.unk9c = 300.0f;
        settings.unk80 = get_effect_texture(g_battle->app->clut_changer);
        settings.unk30 = 200.0f;
        settings.unk34 = 200.0f;
        settings.unk38 = 200.0f;
        settings.unka0 = 4;
        settings.unka8 = 1.5f;
        settings.unkd8 = 200.0f;
        settings.unk50 = -1.5707964f;
        settings.unk54 = 3.7699115f;
        settings.unk60 = -0.47123894f;
        settings.unk64 = 0.94247788f;
        settings.unk70 = -1.5707964f;
        settings.unk74 = -3.7699115f;
        settings.unk7c = 1.0f;
        settings.unkbc = 4.5f;
        settings.unkc0 = 4.5f;
        settings.unkd0 = 3;
        settings.unkd4 = 0.5f;
        settings.unkdc = 24;
        settings.unke0 = 10;

        if (emitter->func_slot0C(&settings) != 0)
        {
            self->unk480 = emitter;
        }
        else
        {
            if (emitter != 0)
            {
                emitter->func_slot08(1);
            }

            FlushCache(0);
        }
    }

    self->unk495 = 0;
}

struct Battle37E480Parameters
{
    FieldVec4A position;
    u8 unk10[0x30];
    float unk40;
    float unk44;
    float unk48;
    float unk4c;
    s32 unk50;
    s32 unk54;
    s32 unk58;
    float unk5c;
    u8 unk60[0x4];
    float unk64;
    float unk68;
    float unk6c;
    u8 unk70[0x4];
    float unk74;
    float unk78;
    u8 unk7c[0x10];
    float unk8c;
    float unk90;
    float unk94;
    float unk98;
    float unk9c;
    u8 unka0[0x4];
    s32 unka4;
    s32 unka8;
    u8 unkac[0x4];
};

class Battle37E480Object
{
public:
    u8 unk00[0xC];

    virtual void func_slot08(s32 value0);

    virtual s32 func_slot0C(void* parameters);

    virtual void func_slot10(void* value0);
};

struct Battle37E480Object2
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x40C];
    Battle37E480Object* unk47c;
    u8 unk480[0x4];
    s32 unk484;
};

/**
 * @brief Make the lightning that strikes out of the ball.
 * @param self Effect to work on.
 * @param height Not used.
 */
void create_thunder_flare_bolts(Battle37E480Object2* self, float height)
{
    Battle37E480Parameters settings;
    Battle37E480Object* bolts = (Battle37E480Object*)operator new(0x10, 0);

    if (bolts != 0)
    {
        bolts = (Battle37E480Object*)(s32)func_00398230((FieldArgumentStore12*)bolts);
    }

    if (bolts != 0)
    {
        bolts->func_slot10(&settings);
        settings.position = self->unk60;
        settings.position.y -= 300.0f;
        settings.unk58 = 1;
        settings.unk5c = 50.0f;
        settings.unk64 = 300.0f;
        settings.unk50 = self->unk484;
        settings.unk54 = 1;
        settings.unk68 = 300.0f;
        settings.unk6c = 2000.0f;
        settings.unk74 = -100.0f;
        settings.unk78 = -200.0f;
        settings.unk40 = 128.0f;
        settings.unk44 = 92.0f;
        settings.unk48 = 255.0f;
        settings.unk4c = 128.0f;
        settings.unk8c = 15.0f;
        settings.unk90 = 5.0f;
        settings.unk94 = 5.0f;
        settings.unk98 = 20.0f;
        settings.unk9c = 5.0f;
        settings.unka4 = 6;
        settings.unka8 = 300;

        if (bolts->func_slot0C(&settings) != 0)
        {
            self->unk47c = bolts;
            return;
        }

        if (bolts != 0)
        {
            bolts->func_slot08(1);
        }

        FlushCache(0);
    }
}

struct Battle37E5E0Object12
{
    u8 unk00[0x40];
    FieldVec4A unk40;
    u8 unk50[0x10];
    FieldVec4A unk60;
    FieldVec4A unk70;
    u8 unk80[0x224];
    u8 unk2a4;
    u8 unk2a5[0x63];
    s32 unk308[11];
    BattleActor* unk334;
    u8 unk338[0x30];
    float unk368;
    u8 unk36c;
    u8 unk36d;
    u8 unk36e;
    u8 unk36f[0x2E];
    s8 unk39d;
    u8 unk39e[0xC2];
    FieldVec4A unk460;
    Battle37E5E0Object2* unk470;
    Battle37E5E0Object3* unk474;
    Battle37E5E0Object4* unk478;
    Battle37E5E0Object6* unk47c;
    Battle37E5E0Object5* unk480;
    s32 unk484;
    u8 unk488[0xC];
    u8 unk494;
    u8 unk495;
};

class Battle37E5E0Object2
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(void* value0);

    u8 unk04[0x81C];
    u8 unk820[1];
};

class Battle37E5E0Object3
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual float func_slot20(void* value0);

    u8 unk04[0x228];
    float unk22c;
    u8 unk230[0x38];
    float unk268;
    u8 unk26c[0x10];
    float unk27c;
    float unk280;
    u8 unk284[0x7];
    u8 unk28b;
};

class Battle37E5E0Object4
{
public:
    Battle37E5E0Object18* unk00;
    u8 unk04[0x8];

    virtual void func_slot08(s32 value0);
};

class Battle37E5E0Object18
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
};

class Battle37E5E0Object5
{
public:
    Battle37E5E0Object8* unk00;
    u8 unk04[0x8];

    virtual void func_slot08(s32 value0);

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual u8 func_slot18();
};

class Battle37E5E0Object8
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

    virtual float func_slotFC();

    u8 unk04[0xA7C];
    Battle37E5E0Object9* unka80;
    u8 unka84[0x114];
    s32 unkb98;
};

class Battle37E5E0Object6
{
public:
    Battle37E5E0Object19* unk00;
    u8 unk04[0x8];

    virtual void func_slot08(s32 value0);

    virtual s32 func_slot0C(void* value0);

    virtual void func_slot10(void* value0);

    virtual void func_slot14();

    virtual u8 func_slot18();
};

class Battle37E5E0Object19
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

    virtual float func_slotFC();
};

struct Battle37E5E0Object13
{
    float unk00;
    float unk04;
    float unk08;
    u8 unk0c[0x4];
};

struct Battle37E5E0Object9
{
    u8 unk00[0x80];
    float unk80;
    float unk84;
    float unk88;
};

class Battle37E5E0Object11
{
public:
    u8 unk00[0x18];

    virtual void func_slot08();

    virtual void func_slot0C();
};

struct Battle37E5E0Parameters
{
    FieldVec4A position;
    u8 unk10[0x30];
    float unk40;
    float unk44;
    float unk48;
    float unk4c;
    s32 unk50;
    s32 unk54;
    s32 unk58;
    float unk5c;
    u8 unk60[0x4];
    float unk64;
    float unk68;
    float unk6c;
    u8 unk70[0x4];
    float unk74;
    float unk78;
    u8 unk7c[0x4];
    float unk80;
    u8 unk84[0x8];
    float unk8c;
    float unk90;
    float unk94;
    float unk98;
    float unk9c;
    float unka0;
    s32 unka4;
    s32 unka8;
    u8 unkac[0x4];
};

static inline void set_all(FieldVec4A* vector, float value)
{
    vector->x = value;
    vector->y = value;
    vector->z = value;
    vector->w = value;
}

static inline void set_radius(Battle37E5E0Object3* light, float radius)
{
    light->unk268 = radius;

    switch (light->unk28b)
    {
    case 0:
    case 1:
        light->unk280 = light->unk268 / light->unk27c;
        break;
    case 2:
        float value268 = light->unk268;
        float value27c = light->unk27c;
        light->unk280 = value268 * value268 / (value27c * value27c);
        break;
    }
}

static inline float decay(float value, s32 steps, float fraction)
{
    for (s32 i = 0; i < steps; i++)
    {
        value *= 0.96f;
    }

    if (!(fraction <= 0.0f))
    {
        value -= 0.04f * value * fraction;
    }

    return value;
}

/**
 * @brief Update the ball of lightning. It grows, flashes and hits three times, shrinks, bursts in a last flash and fades out.
 */
void BattleThunderFlareEffect::update()
{
    Battle37E5E0Object12* self = (Battle37E5E0Object12*)this;

    if (has_missing_bits(g_battle->status->pause_flags, self->unk2a4) || g_battle->status->phase >= 9)
    {
        return;
    }

    func_003B2750((Battle3B2750Object11*)self);
    float time = self->unk368;

    switch (self->unk36c)
    {
    case 0:
    {
        FieldVec4A size;
        FieldVec4A position;
        size = self->unk70;
        float scale = size.x;
        scale += 0.033333335f * D_1B6688;
        scale = ee_min(scale, 1.0f);
        set_all(&size, scale);
        self->unk70 = size;
        float shown = 0.75f * scale;
        set_all(&size, shown);
        battle_effect_body_set_color((Battle270810Object6*)self, (const FieldVec4A*)&size);
        position = self->unk334->position;
        float half = 0.5f * (float)self->unk334->height;
        position.y += 300.0f - half;
        float ground = get_ground_height(&position);
        float height = position.y;

        if (!(scale < 1.0f))
        {
            self->unk36c = 1;
            create_thunder_flare_bolts((Battle37E480Object2*)self, ground < height ? height - ground : 0.0f);
            time = 45.0f;
            create_thunder_flare_sparks((Battle37E2E0Object2*)self);
        }

        height = ee_min(height, ground);
        position.y = height;
        self->unk60 = position;
        position.y -= 300.0f * scale;

        if (self->unk470 != 0)
        {
            self->unk470->func_slot20(&position);
            set_faint_light_radius((u8*)self->unk470, 430.0f * scale);
            u8 alpha = (u32)(80.0f * scale);
            set_faint_light_color((u8*)self->unk470, alpha << 24, 0x81);
        }

        if (self->unk474 != 0)
        {
            self->unk474->func_slot20(&position);
            self->unk474->unk22c = scale;
        }

        break;
    }
    case 1:
    {
        FieldVec4A flicker;
        FieldVec4A size;

        if (self->unk478 != 0 && self->unk36d <= 2)
        {
            self->unk478->unk00->func_slotFC();
        }

        float flash = 0.95f + 0.099999964f * battle_random_fraction();
        set_all(&flicker, flash);
        self->unk70 = flicker;
        size = self->unk40;

        if (!(size.x <= 0.75f))
        {
            float scale = size.x - 0.033333335f;
            scale = ee_max(scale, 0.75f);
            set_all(&size, scale);
            battle_effect_body_set_color((Battle270810Object6*)self, (const FieldVec4A*)&size);

            if (self->unk470 != 0)
            {
                float fade = (float)(u32)get_faint_light_color((u8*)self->unk470, 0x81);
                fade -= 3.5555556f;
                fade = ee_max(fade, 80.0f);
                u8 alpha = (u32)fade;
                set_faint_light_color((u8*)self->unk470, alpha << 24, 0x81);
            }

            if (self->unk474 != 0)
            {
                float bright = self->unk474->unk22c;
                bright -= 0.044444446f;
                bright = ee_max(bright, 1.0f);
                self->unk474->unk22c = bright;
                set_radius(self->unk474, 400.0f * bright);
            }
        }

        if (self->unk495 != 0)
        {
            self->unk495 = 0;

            if (self->unk480 != 0)
            {
                self->unk480->unk00->func_slotFC();
            }
        }

        if (!(time < 45.0f))
        {
            if (self->unk36d <= 2)
            {
                if (self->unk36e == 0)
                {
                    if (self->unk47c == 0 || !(self->unk47c->func_slot18() & 0xFF))
                    {
                        FieldVec4A normal;
                        FieldVec4A large;
                        FieldVec4A burst;
                        set_all(&normal, 1.0f);
                        self->unk70 = normal;
                        set_all(&large, 1.5f);
                        battle_effect_body_set_color((Battle270810Object6*)self, (const FieldVec4A*)&large);

                        if (self->unk470 != 0)
                        {
                            float fade = 160.0f;
                            fade = ee_min(fade, 255.0f);
                            u8 alpha = (u32)fade;
                            set_faint_light_color((u8*)self->unk470, alpha << 24, 0x81);
                        }

                        if (self->unk474 != 0)
                        {
                            self->unk474->unk22c = 2.0f;
                            set_radius(self->unk474, 800.0f);
                        }

                        if (self->unk47c != 0 && g_battle->status->phase <= 5)
                        {
                            self->unk47c->unk00->func_slotFC();
                        }

                        create_thunder_flare_shock_waves((BattleThunderFlareEffect*)self, 0);
                        self->unk495 = 1;
                        set_all(&burst, 1.2f);
                        self->unk70 = burst;
                        self->unk36e = 1;
                    }
                }
                else
                {
                    for (s32 i = 0; i < 11; i++)
                    {
                        self->unk308[i] = 0;
                    }

                    hit_actors_with_thunder_flare((Battle37DC70Object5*)self, 0x100);
                    self->unk36e = 0;
                    time = 0.0f;
                    self->unk36d++;
                }
            }
            else
            {
                FieldVec4A normal;
                self->unk36c = 2;
                self->unk36d = 0;
                set_all(&normal, 1.0f);
                self->unk70 = normal;
            }
        }
        else
        {
            hit_actors_with_thunder_flare((Battle37DC70Object5*)self, 0x1A);
        }

        break;
    }
    case 2:
        self->unk36c = 3;

        if (self->unk480 != 0)
        {
            Battle37E5E0Object13 near_offset;
            Battle37E5E0Object13 far_offset;
            Battle37E5E0Object8* trail = self->unk480->unk00;
            trail->unkb98 = 0x3F99999A;
            near_offset.unk00 = -500.0f;
            near_offset.unk04 = -500.0f;
            near_offset.unk08 = -500.0f;
            far_offset.unk00 = -300.0f;
            far_offset.unk04 = -300.0f;
            far_offset.unk08 = -300.0f;
            set_spark_velocity((Battle39C3A0Object*)trail, (FieldVec4A*)&near_offset, &far_offset, 1);
            Battle37E5E0Object9* shape = trail->unka80;
            shape->unk80 = -200.0f;
            shape->unk84 = -150.0f;
            shape->unk88 = -1.0f;
        }
    case 3:
    {
        FieldVec4A size;
        FieldVec4A position;
        bool last = self->unk36d != 0;
        float rate;

        if (!last)
        {
            rate = 0.05f;
        }
        else
        {
            rate = 0.035714287f;
        }

        size = self->unk70;
        float scale = size.x;
        scale -= D_1B6688 * rate;
        scale += 0.1f - 0.2f * battle_random_fraction();

        if (!last)
        {
            scale = ee_max(scale, 0.15f);
        }
        else
        {
            scale = ee_max(scale, 0.0f);
        }

        set_all(&size, scale);
        self->unk70 = size;

        if (last)
        {
            battle_effect_body_set_color((Battle270810Object6*)self, (const FieldVec4A*)&size);
        }

        position = self->unk60;
        position.y -= 300.0f * scale;

        if (self->unk470 != 0)
        {
            self->unk470->func_slot20(&position);
            set_faint_light_radius((u8*)self->unk470, 430.0f * scale);

            if (last)
            {
                u8 alpha = (u32)scale;
                set_faint_light_color((u8*)self->unk470, alpha << 24, 0x81);
            }
        }

        if (self->unk474 != 0)
        {
            self->unk474->func_slot20(&position);
            self->unk474->unk22c = scale;
        }

        if (self->unk480 != 0 && !(self->unk480->func_slot18() & 0xFF))
        {
            if (self->unk480 != 0)
            {
                self->unk480->func_slot08(1);
            }

            self->unk480 = 0;
            func_00121FE0(0);
        }

        if ((!last && scale <= 0.2f) || (last && scale <= 0.0f))
        {
            if (self->unk478 != 0)
            {
                if (self->unk478 != 0)
                {
                    self->unk478->func_slot08(1);
                }

                self->unk478 = 0;
            }

            if (self->unk47c != 0)
            {
                if (self->unk47c != 0)
                {
                    self->unk47c->func_slot08(1);
                }

                self->unk47c = 0;
            }

            func_00121FE0(0);

            if (!last)
            {
                self->unk36c = 4;
            }
            else
            {
                FieldVec4A none;
                self->unk36c = 5;
                clear_vector((LibVector4*)&none);
                battle_effect_body_set_color((Battle270810Object6*)self, (const FieldVec4A*)&none);
            }

            time = 0.0f;
            self->unk460 = self->unk60;
        }

        break;
    }
    case 4:
        if (!(time < 6.0f))
        {
            FieldVec4A size;
            size = self->unk70;
            float scale = size.x;

            if (scale < 1.7f || self->unk494 == 0)
            {
                FieldVec4A position;
                scale += 0.068f * D_1B6688;
                scale = ee_min(scale, 1.7f);
                set_all(&size, scale);
                self->unk70 = size;
                position = self->unk460;
                position.y += 300.0f * scale;
                self->unk60 = position;

                if (self->unk494 == 0 && !(scale < 1.0f))
                {
                    if (self->unk36e == 0)
                    {
                        create_thunder_flare_shock_waves((BattleThunderFlareEffect*)self, 1);
                        self->unk36e = 1;
                    }
                    else
                    {
                        for (s32 i = 0; i < 11; i++)
                        {
                            self->unk308[i] = 0;
                        }

                        hit_actors_with_thunder_flare((Battle37DC70Object5*)self, 0x180);
                        self->unk494 = 1;
                    }
                }

                if (self->unk474 != 0 && self->unk474->unk22c < 2.0f)
                {
                    float bright = 2.0f * (0.2f * (time - 6.0f));
                    bright = ee_min(bright, 2.0f);
                    self->unk474->unk22c = bright;
                    set_radius(self->unk474, 600.0f * bright);
                }
            }
            else
            {
                FieldVec4A shrunk;
                shrunk = self->unk40;
                s32 steps = D_1B6688;
                float fraction = D_1B6688 - (float)steps;
                float width = decay(shrunk.x, steps, fraction);
                set_all(&shrunk, width);
                battle_effect_body_set_color((Battle270810Object6*)self, (const FieldVec4A*)&shrunk);

                if (width < 0.05f)
                {
                    self->unk36c = 5;
                    time = 0.0f;
                }

                if (self->unk474 != 0)
                {
                    float bright = decay(self->unk474->unk22c, steps, fraction);
                    self->unk474->unk22c = bright;
                    set_radius(self->unk474, 600.0f * bright);
                }

                if (self->unk470 != 0)
                {
                    float fade = decay((float)(u32)get_faint_light_color((u8*)self->unk470, 0x81), steps, fraction);
                    u8 alpha = (u32)fade;
                    set_faint_light_color((u8*)self->unk470, alpha << 24, 0x81);
                }
            }

            if (self->unk47c == 0 && g_battle->status->phase <= 5)
            {
                Battle37E5E0Parameters data;
                Battle37E5E0Object6* made = (Battle37E5E0Object6*)func_00100AC0(0x10, 0);

                if (made != 0)
                {
                    made = (Battle37E5E0Object6*)(s32)func_00398230((FieldArgumentStore12*)made);
                }

                Battle37E5E0Object6* target = made;

                if (target != 0)
                {
                    target->func_slot10(&data);
                    data.position = self->unk60;
                    data.unk58 = 1;
                    data.unk5c = 30.0f;
                    data.unk64 = 50.0f;
                    data.unk50 = self->unk484;
                    data.unk54 = 1;
                    data.unk68 = 600.0f;
                    data.unk6c = 800.0f;
                    data.unk74 = -30.0f;
                    data.unk78 = -350.0f;
                    data.unk40 = 128.0f;
                    data.unk44 = 92.0f;
                    data.unk48 = 255.0f;
                    data.unk4c = 128.0f;
                    data.unk80 = 48.0f;
                    data.unk8c = 30.0f;
                    data.unk90 = 0.0f;
                    data.unk94 = 10.0f;
                    data.unk98 = 30.0f;
                    data.unk9c = 10.0f;
                    data.unka0 = 4.0f;
                    data.unka4 = 10;
                    data.unka8 = 300;

                    if (target->func_slot0C(&data) != 0)
                    {
                        self->unk47c = target;
                        target->unk00->func_slotFC();
                    }
                    else
                    {
                        if (target != 0)
                        {
                            target->func_slot08(1);
                        }

                        func_00121FE0(0);
                    }
                }
            }
        }
        else
        {
            FieldVec4A size;
            FieldVec4A position;
            size = self->unk70;
            position = self->unk460;
            position.y += 300.0f * size.x;
            self->unk60 = position;
        }

        break;
    case 5:
        if (!(time < 30.0f))
        {
            self->unk39d = 1;

            if (self->unk470 != 0)
            {
                ((Battle37E5E0Object11*)self->unk470->unk820)->func_slot0C();
                self->unk470 = 0;
            }

            if (self->unk478 != 0)
            {
                self->unk478->func_slot08(1);
            }

            self->unk478 = 0;

            if (self->unk47c != 0)
            {
                self->unk47c->func_slot08(1);
            }

            self->unk47c = 0;

            if (self->unk480 != 0)
            {
                self->unk480->func_slot08(1);
            }

            self->unk480 = 0;

            if (self->unk474 != 0)
            {
                self->unk474->func_slot10();
                self->unk474 = 0;
            }

            func_00121FE0(0);
        }

        break;
    }

    time += D_1B6688;
    self->unk368 = time;
}

struct Battle37F930Object5
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    FieldVec4A unk70;
    u8 unk80[0x2D0];
    float unk350;
    u8 unk354[0x46];
    s8 unk39a;
    u8 unk39b[0xD5];
    Battle37F930Object* unk470;
    Battle37F930Object3* unk474;
};

class Battle37F930Object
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

    virtual s32 func_slot108();

    u8 unk04[0x81C];
    s32 unk820;
    s32 unk824;
    u8 unk828[0x110];
    s32 unk938;
    u8 unk93c[0x14];
    float unk950;
    s32 unk954;
    s32 unk958;
};

class Battle37F930Object3
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(void* value0);

    u8 unk04[0x21C];
    s32 unk220;
    float unk224;
    float unk228;
    s32 unk22c;
    u8 unk230[16];
    u8 unk240[16];
    u8 unk250[16];
    float unk260;
    s32 unk264;
    float unk268;
    u8 unk26c[0x8];
    s32 unk274;
    float unk278;
    float unk27c;
    float unk280;
    u8 unk284[0x4];
    s8 unk288;
    s8 unk289;
    s8 unk28a;
    u8 unk28b;
    s8 unk28c;
    s8 unk28d;
    s8 unk28e;
    s8 unk28f;
    s8 unk290;
    s8 unk291;
    u8 unk292[0x2];
    s32 unk294;
    s32 unk298;
};

void set_model_render_mode(Battle270480Object4* self, u8 value);

/**
 * @brief Load the ball of lightning and make its glow and its light.
 * @param self Effect to work on.
 * @param model_data Model file.
 * @param animation_data Animation file.
 * @param shape_data Hit shape file, or zero.
 * @param owns_shape_data Nonzero if the effect frees the hit shape.
 * @return One if the effect was loaded, zero otherwise.
 */
s32 load_thunder_flare(Battle37F930Object5* self, void* model_data, s32 animation_data, s32 shape_data, s32 owns_shape_data)
{
    FieldVec4A color;
    FieldVec4A position;
    bool was_added;

    if (load_effect((Battle3B31B0Object2*)self, model_data, animation_data, shape_data, owns_shape_data) == 0)
    {
        return 0;
    }

    clear_vector((LibVector4*)&color);
    self->unk70 = color;
    set_model_render_mode((Battle270480Object4*)self, 2);
    battle_effect_body_set_color((Battle270810Object6*)self, &color);
    Battle37F930Object* glow = (Battle37F930Object*)func_00100AC0(0x960, 0);

    if (glow != 0)
    {
        glow = (Battle37F930Object*)func_003AAC80((Battle3AAC80Object2*)glow);
    }

    if (glow != 0 && glow != 0)
    {
        position = self->unk60;
        position.y -= 300.0f;
        glow->func_slot20(&position);
        glow->unk950 = 430.0f;
        glow->unk954 = 0xE6FF80;
        glow->unk958 = 0;
        glow->unk938 = 1;
        was_added = 0;

        if (glow->func_slot108() != 0)
        {
            s32 slot = battle_add_effect((Battle243E90Object3*)(g_battle->app->effects), glow, 0, 2);

            if (slot >= 0)
            {
                was_added = 1;
                glow->unk820 = 2;
                glow->unk824 = slot;
                self->unk470 = glow;
            }
        }

        if (!was_added)
        {
            glow->func_slot10();
            func_00121FE0(0);
        }
    }

    Battle37F930Object3* light = (Battle37F930Object3*)new (0) LibLight;

    if (light != 0)
    {
        self->unk474 = light;
        light->func_slot20(&self->unk60);
        light->unk294 = 5;
        light->unk28b = 2;

        switch (light->unk28b)
        {
        case 0:
        case 1:
            light->unk280 = light->unk268 / light->unk27c;
            break;
        case 2:
            float value27c = light->unk27c;
            float value268 = light->unk268;
            light->unk280 = value268 * value268 / (value27c * value27c);
            break;
        }

        light->unk220 = 0;
        light->unk224 = 0.75f;
        light->unk228 = 1.0f;
        light->unk22c = 0;
        light->unk268 = 400.0f;

        switch (light->unk28b)
        {
        case 0:
        case 1:
            light->unk280 = light->unk268 / light->unk27c;
            break;
        case 2:
            float value27c2 = light->unk27c;
            float value2682 = light->unk268;
            light->unk280 = value2682 * value2682 / (value27c2 * value27c2);
            break;
        }

        light->unk298 = 3;
        light->unk289 = 1;
        light->unk288 = 1;
        light->unk28e = 1;
        light->unk28d = 1;
        light->unk27c = 1000.0f;

        switch (light->unk28b)
        {
        case 0:
        case 1:
            light->unk280 = light->unk268 / light->unk27c;
            break;
        case 2:
            float value27c3 = light->unk27c;
            float value2683 = light->unk268;
            light->unk280 = value2683 * value2683 / (value27c3 * value27c3);
            break;
        }

        g_light_list->append_node(light, -1);
    }

    self->unk39a = 2;
    self->unk350 = 14.0f;
    return 1;
}
