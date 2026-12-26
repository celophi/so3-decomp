#include "overlays/3253-00/enemies/huge_spider.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_element2.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/effects/general_attack_object.h"
#include "overlays/3253-00/effects/general_flight_object.h"
#include "overlays/3253-00/enemies/stag_beetle.h"
#include "overlays/3253-00/interface/effect_manager.h"
#include "overlays/3253-00/system/battle_setup.h"
#include "overlays/3253-00/enemies/flight_inlines.h"

struct ObjAAAA0;
struct Battle3C7E70Object3;
struct Battle3C8990Object;
struct Battle3C8990Object2;
struct Battle3C8A10Object6;

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
/**
 * @brief Slow down the actor the wave has hit.
 * @param self Wave.
 * @param origin Origin of the hit.
 * @param point Point of contact.
 * @param hit_actor Actor that was hit.
 */
void slow_actor_in_sticky_wave(void* self, void* origin, void* point, void* hit_actor)
{
    extend_slow_time((ObjAAAA0*)hit_actor, 600.0f + battle_random_below(300.0f));
    apply_attack_window_hit((Battle3C7E70Object3*)self, origin, point, hit_actor);
}
#pragma pop

struct Battle347D90Object
{
    u8 unk00[0x1F0];
    u8 unk1f0[0x260];
    FieldVec4A unk460;
    u8 unk470[0xA4];
    u8 unk514;
};

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
/**
 * @brief Slow down the actor the net has hit and stop the net.
 * @param self Net.
 * @param origin Origin of the hit.
 * @param point Point of contact.
 * @param hit_actor Actor that was hit.
 */
void catch_actor_in_net(Battle347D90Object* self, s32 origin, void* point, void* hit_actor)
{
    FieldVec4A no_velocity;
    float roll = battle_random_below(300.0f);
    extend_slow_time((ObjAAAA0*)hit_actor, 600.0f + roll);

    if (self->unk514 == 0)
    {
        set_motion_hold((BattlePartSet*)self->unk1f0, 0);
        resume_motion((BattlePartSet*)self->unk1f0);
        no_velocity.x = 0.0f;
        no_velocity.y = 0.0f;
        no_velocity.z = 0.0f;
        no_velocity.w = 1.0f;
        self->unk460 = no_velocity;
        self->unk514 = 1;
    }

    hit_actor_with_flight((Battle3C8990Object*)self, origin, (Battle3C8990Object2*)point, hit_actor);
}
#pragma pop

struct Battle347EC0Object
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x20];
    FieldVec4A unk90;
    u8 unka0[0x150];
    u8 unk1f0[192];
    FieldVec4A unk2b0;
    u8 unk2c0[0x190];
    float unk450;
    u8 unk454[0xAC];
    float unk510;
    u8 unk514;
};

/** @brief Let the net fall and turn it along its path. */
void BattleHugeSpiderNet::update()
{
    Battle347EC0Object* self = (Battle347EC0Object*)this;
    FieldVec4A vector;
    FieldVec4A new_rotation;
    s32 phase;
    func_003C40E0((Battle3C8B30Object4*)self);
    BattleStatus* status = g_battle->status;

    if (status->pause_flags != 0 || (phase = status->phase, phase >= 5))
    {
        return;
    }

    if (phase <= 8)
    {
        if (battle_part_is_finished((BattlePartSet*)self->unk1f0))
        {
            finish_flight((Battle3C8A10Object6*)self);
        }

        if (self->unk514 == 0)
        {
            vector = self->unk60;
            vector.y += self->unk510;
            self->unk510 += 0.98f;
            self->unk60 = vector;
        }

        vector = self->unk2b0;
        scale_vector(vector, self->unk450);
        vector.y += self->unk510;
        func_004EA000(&vector);
        func_004E7670(&new_rotation, &vector, 0.0f);
        self->unk90 = new_rotation;
    }
}

class BattleActor;
struct BattleIndexedData;
struct ResidentSoundEmitter;

class BattleEnemyActor;
struct BattlePartSet;
struct IndexedRecordTableOwnertext_003C1A40;

extern FieldVec4A D_3E58E0[];
extern const char D_3E7918[];

float func_004E7600(void* object0, void* object1);

class Battle347FE0Object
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

    u8 unk04[0x5C];
    FieldVec4A unk60;
    FieldVec4A unk70;
    u8 unk80[0x10];
    FieldVec4A unk90;
    u8 unka0[0x150];
    u8 unk1f0[160];
    s32 unk290;
    s32 unk294;
    u8 unk298[0x10];
    s32 unk2a8;
    u8 unk2ac[0x88];
    s32 unk334;
    BattleHugeSpiderActor* unk338;
    u8 unk33c[0x14];
    float unk350;
    u8 unk354[0x4];
    s32 unk358;
    s32 unk35c;
};

struct Battle347FE0Object2Base
{
    u8 unk00[0x18];
};

class Battle347FE0Object2 : public Battle347FE0Object2Base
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

void battle_set_part_frame(BattlePartSet* object, float value);

/**
 * @brief Drop a sticky wave next to the spider and let it hit during the attack window.
 * @param self Enemy that acts.
 * @param offset Offset from the spider.
 */
void create_huge_spider_sticky_wave(BattleHugeSpiderActor* self, FieldVec4A* offset)
{
    FieldVec4A position;
    FieldVec4A angles;
    FieldVec4A rotation;
    FieldVec4A scale;
    Battle347FE0Object* wave = (Battle347FE0Object*)new (255, D_3E78E8) BattleHugeSpiderStickyWave;

    if (wave != 0)
    {
        wave->unk334 = (s32)self->target;
        wave->unk338 = self;
        ((Battle347FE0Object2*)&wave->unk290)->func_slot2C();
        wave->unk358 = 1;
        wave->unk35c = 0x12;
        position = self->position;
        position.x += offset->x;
        position.y += offset->y;
        position.z += offset->z;
        position.w = offset->w;
        wave->unk60 = position;
        clear_vector((LibVector4*)&angles);
        angles.y = -1.0f;
        func_004E7670(&rotation, &angles, 0.0f);
        wave->unk90 = rotation;
        scale.x = 0.5f;
        scale.y = 0.5f;
        scale.z = 0.5f;
        wave->unk70 = scale;
        battle_set_part_frame((BattlePartSet*)wave->unk1f0, 10.0f);
        BattleIndexedData* records = &self->effect_records;
        s32 shape_data = battle_get_indexed_entry(records, 0xF);
        s32 copied_shape_data = battle_copy_aligned(shape_data, battle_get_indexed_entry(records, 0x10) - shape_data);
        bool has_failed = 1;

        if (copied_shape_data != 0)
        {
            if (wave->func_slot54(battle_get_indexed_entry(records, 0xD), battle_get_indexed_entry(records, 0xE), copied_shape_data, 1) != 0)
            {
                s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, wave, 1, 2);

                if (slot >= 0)
                {
                    has_failed = 0;
                    wave->unk290 = 2;
                    wave->unk294 = slot;
                    BattleActionData* action_data = self->action_data[self->action];
                    BattleActionTiming* timing = &action_data->timings[0];
                    wave->unk350 = (float)(s32)action_data->hit_interval;
                    set_attack_window_sound((IndexedRecordTableOwnertext_003C1A40*)wave,
                                            add_attack_window((Battle3C8390Object2*)wave, 8, (float)(u32)timing->start_frame, (float)(u32)timing->end_frame),
                                            action_data->hit_sound);
                }
            }

            if (has_failed)
            {
                wave->func_slot10();
                wave = 0;
                FlushCache(0);
            }

            if (wave == 0)
            {
                battle_show_debug_text(new (312, D_3E78E8) BattleDebugText, D_3E7900);
            }
        }
    }
}

/**
 * @brief Drop sticky waves in random places 1.5 to 2.5 meters around the spider.
 * @param self Enemy that acts.
 * @param count Number of waves.
 * @param only_behind Zero for all directions, anything else for one half circle.
 */
void scatter_huge_spider_sticky_waves(BattleHugeSpiderActor* self, s32 count, s32 only_behind)
{
    FieldVec4A offset;
    FieldVec4A angles;
    float distance;
    float angle;
    ((LibVector4*)&angles)->func_004CDA40((LibVector4*)&self->rotation);

    float facing = angles.y;

    for (s32 i = 0; i < count; i++)
    {
        distance = 150.0f + battle_random_below(100.0f);

        if (only_behind == 0)
        {
            angle = battle_random_below(6.2831855f);
        }
        else
        {
            angle = 1.5707964f + battle_random_below(3.1415927f);
        }

        angle += facing;
        func_004E6CF0(angle, &offset);
        offset.x = distance * offset.w;
        offset.y = -10.0f;
        offset.z *= distance;
        offset.w = 1.0f;
        create_huge_spider_sticky_wave(self, &offset);
    }
}

class Battle348510Object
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

    virtual u8 func_slot54(s32 value0, s32 value1, s32 value2, s32 value3);

    u8 unk04[0x5C];
    FieldVec4A unk60;
    u8 unk70[0x180];
    u8 unk1f0[160];
    s32 unk290;
    s32 unk294;
    u8 unk298[0x10];
    s32 unk2a8;
    u8 unk2ac[0x4];
    FieldVec4A unk2b0;
    u8 unk2c0[0x74];
    BattleActor* unk334;
    BattleHugeSpiderActor* unk338;
    u8 unk33c[0x1C];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0x2E];
    s8 unk39a;
    u8 unk39b[0x7];
    s8 unk3a2;
    u8 unk3a3[0xB9];
    FieldVec4A unk460;
    u8 unk470[0x85];
    s8 unk4f5;
    s8 unk4f6;
    u8 unk4f7[0x9];
    s32 unk500;
    u8 unk504[0xC];
    float unk510;
    s8 unk514;
};

class Battle348510Object2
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

class Battle348510Object3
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

/**
 * @brief Shoot a net at the target from the spider's body.
 * @param self Enemy that acts.
 * @param plays_sound Nonzero to play the sound of the shot.
 */
void shoot_huge_spider_net(BattleHugeSpiderActor* self, s32 plays_sound)
{
    FieldVec4A start;
    FieldVec4A goal;
    FieldVec4A direction;
    Battle348510Object* net;
    Battle348510Object3* node;
    void* records;
    bool has_failed;
    s32 shape_data;
    net = (Battle348510Object*)new (130, D_3E78E8) BattleHugeSpiderNet;

    if (net != 0)
    {
        net->unk334 = self->target;
        net->unk338 = self;
        ((Battle348510Object2*)&net->unk290)->func_slot2C();
        s32 action = self->action;
        net->unk358 = 1;
        net->unk35c = action;
        net->unk4f5 = 1;
        init_flight_homing((FlightHoming*)&net->unk460, 0, 0, 0.0f);
        node = (Battle348510Object3*)lib_find_named_entry((LibEntryManager*)self->model, (char*)D_3E7918);

        if (node == 0)
        {
            func_115C20(151, D_3E78E8, 0x18A9A, 0, 0, 0, 0);
        }

        if (node->unk61 == 0)
        {
            node->func_slot60();
        }

        start.x = node->unk9c;
        start.y = node->unkac;
        start.z = node->unkbc;
        start.w = 1.0f;
        net->unk60 = start;
        BattleActor* opponent = self->target;
        goal = opponent->position;
        goal.y -= 0.5f * opponent->height;
        func_004E7600((void*)((s32)self->sound_emitter + 0x30), &direction);
        turn_direction_by_yaw_pitch(&start, &goal, (Battle3AE190Object*)&direction, 30.0f, 30.0f);
        records = &((BattleEnemyActor*)self)->effect_records;
        net->unk2b0 = direction;
        net->unk3a2 = 0;
        net->unk460 = D_3E58E0[0];
        shape_data = battle_get_indexed_entry((BattleIndexedData*)records, 0xF);
        shape_data = battle_copy_aligned(shape_data, battle_get_indexed_entry((BattleIndexedData*)records, 0x10) - shape_data);

        has_failed = 1;

        if (shape_data != 0)
        {
            if (net->func_slot54(battle_get_indexed_entry((BattleIndexedData*)records, 0xD), battle_get_indexed_entry((BattleIndexedData*)records, 0xE),
                                 shape_data, 1) &
                0xFF)
            {
                s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, net, 1, 2);

                if (slot >= 0)
                {
                    net->unk290 = 2;
                    net->unk294 = slot;
                    net->unk39a = 1;
                    set_motion_hold((BattlePartSet*)net->unk1f0, 1);
                    net->unk4f6 = 0;

                    if (plays_sound != 0)
                    {
                        resident_sound_play_at(g_sound, 472, (ResidentSoundEmitter*)node, 0, 0, 100, 0x1388);
                    }

                    has_failed = 0;
                }
            }

            if (has_failed)
            {
                if (net != 0)
                {
                    net->func_slot08(1);
                }

                net = 0;
                FlushCache(0);
            }
        }

        if (net == 0)
        {
            battle_show_debug_text(new (213, D_3E78E8) BattleDebugText, D_3E7920);
        }
    }
}

/** @brief Destroy the object. */
BattleHugeSpiderNet::~BattleHugeSpiderNet()
{
}

/** @brief Run skill 1: drop seven sticky waves all around once the hit window opens. */
void BattleHugeSpiderActor::update_skill_1()
{
    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        BattleActionTiming* timing = &action_data[action]->timings[0];

        if (!(battle_get_part_frame(&part_set) < (float)(u32)timing->start_frame))
        {
            scatter_huge_spider_sticky_waves(this, 7, 0);
            action_step++;
        }

        break;
    }

    this->BattleEnemyActor::update_skill_1();
}

/** @brief Run the special attack: drop three sticky waves on one side once the hit window opens. */
void BattleHugeSpiderActor::update_special_attack_1()
{
    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        BattleActionTiming* timing = &action_data[action]->timings[0];

        if (!(battle_get_part_frame(&part_set) < (float)(u32)timing->start_frame))
        {
            scatter_huge_spider_sticky_waves(this, 3, 1);
            action_step++;
        }

        break;
    }

    this->BattleEnemyActor::update_special_attack_1();
}

/** @brief Run a normal attack. Attack 6 shoots the net when its hit window opens. */
void BattleHugeSpiderActor::update_attack()
{
    u8 action = this->action;

    if (action == 6)
    {
        switch (action_step)
        {
        case 0:
            BattleActionTiming* timing = &action_data[action]->timings[0];
            float frame = battle_get_part_frame(&part_set);
            u16 start_frame = timing->start_frame;
            float start_time = (float)(u32)start_frame;

            if (!(frame < start_time))
            {
                shoot_huge_spider_net(this, 1);
                action_step++;
            }

            break;
        }
    }

    this->BattleEnemyActor::update_attack();
}
