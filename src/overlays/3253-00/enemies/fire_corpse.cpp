#include "overlays/3253-00/enemies/fire_corpse.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/enemy_behavior.h"
#include "overlays/3253-00/characters/enemy_character.h"
#include "overlays/3253-00/characters/enemy_character_common.h"
#include "overlays/3253-00/characters/enemy_plan.h"
#include "overlays/3253-00/characters/support_auto_complement.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/effects/general_flight_object.h"
#include "overlays/3253-00/interface/effect_manager.h"
#include "overlays/3253-00/system/battle_setup.h"
#include "overlays/3253-00/enemies/flight_inlines.h"

struct ResidentSoundEmitter;
struct Battle34C0A0Object;
extern u8 D_3E5740[];

class Battle34C0A0Object4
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

    virtual void func_slot84(s32 value0);

    u8 unk04[0x170];
    s32 unk174;
    Battle34C0A0Object* unk178;
    u8 unk17c[0x55];
    u8 unk1dd;
};

struct Battle34C0A0Object
{
    u8 unk00[0x90];
    u8 unk90[0x4DA];
    u8 unk561;
    u8 unk562[0x2A35];
    s32 unk2f90;
};

struct Battle34C0A0Object5
{
    u8 unk00[0x10];
};

struct Battle34C0A0Object2
{
    Battle34C0A0Object5 unk00[1];
};

struct Battle34C0A0Object3
{
    u8 unk00[0x5C];
    ResidentSoundEmitter* unk58;
    u8 unk5c[0x2D4];
    s32 unk334;
};

/**
 * @brief Hit the ground: make an explosion there and end the missile.
 * @param self Missile that landed.
 * @param origin Unused.
 * @param position Place of the hit.
 */
void hit_ground_with_fire_corpse_missile(Battle34C0A0Object4* self, s32 origin, void* position)
{
    if (self->unk1dd == 0)
    {
        Battle34C0A0Object* owner;
        s32 opponent = self->unk174;
        owner = self->unk178;

        if (g_battle->status->phase <= 4)
        {
            s32 old_action = owner->unk561;
            owner->unk561 = 0x12;
            Battle34C0A0Object3* attack = (Battle34C0A0Object3*)battle_enemy_create_attack(
                (BattleEnemyActor*)owner, (Battle27BF90Object6*)((void*)((s32)((Battle34C0A0Object2*)D_3E5740) + owner->unk2f90 * 0x10)), 4,
                (Battle27BF90Object7*)position, (Battle27BF90Object8*)owner->unk90, 0, 0, 0.0f);

            if (attack != 0)
            {
                attack->unk334 = opponent;
                resident_sound_play_at(g_sound, 382, attack->unk58, 0, 0, 0x7F, 0);
            }

            owner->unk561 = old_action;
        }
    }

    end_model_flight_at((BattleGeneralFlightModel*)self, position);
}

class BattleActor;
struct BattleIndexedData;

class BattleEnemyActor;
class BattleFireCorpseActor;
struct BattlePartSet;

class Battle34C1A0Object4;
struct Battle34C1A0Object6;
struct Battle34C9E0Object2;

extern u8 D_3DDFF0[];
extern s8 D_3DDFF8[];
extern u8 D_3E56C0[];
extern u8 D_3E5710[];
extern FieldVec4A D_3E5790[];

class Battle34C1A0Object2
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

    virtual s32 func_slot50(s32 value0, s32 value1, s32 value2);

    u8 unk04[0x58];
    ResidentSoundEmitter* unk58;
    FieldVec4A unk60;
    u8 unk70[0x20];
    FieldVec4A unk90;
    u8 unka0[0x30];
    s32 unkd0;
    s32 unkd4;
    s32 unkd8;
    float unkdc;
    u8 unke0[0x8];
    s32 unke8;
    u8 unkec[0x88];
    s32 unk174;
    Battle34C1A0Object6* unk178;
    u8 unk17c[0x1C];
    s32 unk198;
    s32 unk19c;
    u8 unk1a0[0x2E];
    s8 unk1da;
    u8 unk1db[0x41];
    FieldVec4A unk220;
    u8 unk230[0x74];
    s32 unk2a4;
    u8 unk2a8[0xD];
    s8 unk2b5;
    u8 unk2b6[0xA];
    s32 unk2c0;
    u8 unk2c4[0xC];
    FieldVec4A unk2d0;
    FieldVec4A unk2e0;
    FieldVec4A unk2f0;
};

struct Battle34C1A0Object6
{
    u8 unk00[0x90];
    FieldVec4A unk90;
    u8 unka0[0x1C8];
    Battle34C1A0Object4* unk268;
    u8 unk26c[0x91C];
    s32 unkb88;
    u8 unkb8c[0x144];
    u8 unkcc0[8912];
    s32 unk2f90;
};

class Battle34C1A0Object3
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

class Battle34C1A0Object4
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

    virtual bool func_slot50();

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

struct Battle34C1A0Object5
{
    s32 unk00;
    s32 unk04;
};

/**
 * @brief Launch a missile from the mouth of the corpse. It starts up or down and bends to one side.
 * @param self Enemy that acts.
 * @param curve 0 to fly straight, 1 and 2 to bend to a side.
 */
void launch_fire_corpse_missile(Battle34C1A0Object6* self, s32 curve)
{
    Battle34C1A0Object2* missile;
    Battle34C1A0Object5* record;
    void* records;
    bool has_failed;
    FieldVec4A start;

    if (g_battle->status->phase <= 4)
    {
        missile = (Battle34C1A0Object2*)new (334, D_3E7990) BattleFireCorpseMissile;

        if (missile != 0)
        {
            missile->unk174 = self->unkb88;
            missile->unk178 = self;
            ((Battle34C1A0Object3*)&missile->unkd0)->func_slot2C();
            missile->unk220 = D_3E5790[0];
            missile->unk198 = 1;
            missile->unk19c = 0x12;
            init_flight_homing((FlightHoming*)&missile->unk220, 0, 0, 0.0f);
            missile->unk2b5 = 1;
            missile->unkd8 = 1;
            missile->unkdc = 400.0f;
            missile->unk2a4 = 0x3D088889;
            Battle34C1A0Object4* node = self->unk268;

            if (node == 0)
            {
                func_115C20(348, D_3E7990, 0x18A89, 0, 0, 0, 0);
            }

            if (node->unk61 == 0)
            {
                node->func_slot60();
            }

            start.x = node->unk9c;
            start.y = node->unkac;
            start.z = node->unkbc;
            start.w = 1.0f;
            missile->unk60 = start;
            missile->unk90 = self->unk90;
            missile->unk2d0 = self->unk90;
            clear_vector((LibVector4*)&missile->unk2e0);
            clear_vector((LibVector4*)&missile->unk2f0);

            switch (curve)
            {
            case 1:
                missile->unk2e0.y = 0.5235988f;
                missile->unk2f0.y = -0.06981317f;
                break;
            case 2:
                missile->unk2e0.y = -0.5235988f;
                missile->unk2f0.y = 0.06981317f;
                break;
            }

            missile->unk2e0.x = -0.17453292f - 0.34906584f * func_0010D3B0();
            records = self->unkcc0;
            record = (Battle34C1A0Object5*)((s32)D_3E5710 + self->unk2f90 * 8);
            s32 shape_data = battle_get_indexed_entry((BattleIndexedData*)records, record->unk04);
            s32 copied_shape_data = battle_copy_aligned(shape_data, battle_get_indexed_entry((BattleIndexedData*)records, record->unk04 + 1) - shape_data);
            has_failed = 1;

            if (copied_shape_data != 0 && missile->func_slot50(battle_get_indexed_entry((BattleIndexedData*)records, record->unk00), copied_shape_data, 1) != 0)
            {
                s32 slot = battle_add_effect((Battle243E90Object3*)(g_battle->app->effects), missile, 1, 2);

                if (slot >= 0)
                {
                    missile->unk1da = 1;
                    missile->unkd0 = 2;
                    missile->unkd4 = slot;
                    resident_sound_play_at(g_sound, 0x19F, missile->unk58, 0, 0, 0x7F, 0);
                    has_failed = 0;
                }
            }

            if (has_failed)
            {
                if (missile != 0)
                {
                    missile->func_slot08(1);
                }

                missile = 0;
                func_0013DAA0(0);
            }

            if (missile == 0)
            {
                battle_show_debug_text(new (400, D_3E7990) BattleDebugText, D_3E79A0);
            }
        }
    }
}

/** @brief Destroy the object. */
BattleFireCorpseMissile::~BattleFireCorpseMissile()
{
}

struct FloatField2F94_00340310
{
    u8 pad[0x2FA4];
    float value;
};

/**
 * @brief Start a skill, unless the enemy is dissolving.
 * @param value Action of the skill.
 * @param value2 Target, or null to pick one.
 */
void BattleFireCorpseActor::start_skill(s32 value, s32 value2)
{
    if (((FloatField2F94_00340310*)this)->value == 0.0f)
    {
        start_enemy_skill((Battle27E740Object2*)this, value, (BattleActor*)value2);
    }
}

struct Battle34C620Object6
{
    u8 unk00[0x10];
};

struct Battle34C620Object2
{
    Battle34C620Object6 unk00[1];
};

void battle_set_part_frame(BattlePartSet* object, float value);

/** @brief Run skill 2: blow up with an explosion, then jump to a late part of the defeated motion. */
void BattleFireCorpseActor::update_skill_2()
{
    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        BattleActionTiming* timing = &action_data[19]->timings[1];

        if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < (float)(u32)timing->start_frame))
        {
            battle_enemy_create_attack(this, (Battle27BF90Object6*)((void*)((s32)((Battle34C620Object2*)D_3E56C0) + variant * 0x10)), 4,
                                       (Battle27BF90Object7*)&position, (Battle27BF90Object8*)&rotation, (s32)model, 0, 65535.0f);
            dissolve_time = 1.0f;
            action_step++;
        }

        break;
    case 1:
        BattleActionTiming* timing2 = &action_data[19]->timings[0];

        if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < (float)(u32)timing2->start_frame))
        {
            resident_sound_play_at(g_sound, 0x180, sound_emitter, 0, 0, 0x7F, 0x1770);
            action_step++;
        }

        break;
    case 2:
        if ((battle_part_is_finished((BattlePartSet*)part_set.parts) & 0xFF) == 1)
        {
            set_motion(8, 0.0f, 0, 0);
            BattlePartSet* motion = (BattlePartSet*)part_set.parts;
            motion = (BattlePartSet*)((s32)motion + part_set.index * 4);
            motion = (BattlePartSet*)((u8*)motion + 0);
            battle_set_part_frame((BattlePartSet*)part_set.parts, *(float*)((u8*)get_motion_section((BattleBodyPart*)((void*)*(s32*)((u8*)motion)), 6)));
            action_step++;
        }

        break;
    }

    battle_enemy_update_action(this);
}

float func_004E8EE0(void* object0, const void* object1);

/** @brief Run skill 1: fire a missile every eighth update while turning to the target, up to 48 updates. */
void BattleFireCorpseActor::update_skill_1()
{
    FieldVec4A own_position;
    FieldVec4A target_position;
    FieldVec4A new_angles;
    FieldVec4A rotation;
    FieldVec4A angles_copy;
    FieldVec4A angles;

    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        BattleActionTiming* timing = (BattleActionTiming*)((s32)action_data[18] + 40);

        if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < (float)(u32)timing->start_frame))
        {
            u8 shot_count = action_counter2;

            if (!(shot_count & 7))
            {
                launch_fire_corpse_missile((Battle34C1A0Object6*)this, shot_count % 3);
            }

            if (action_counter2 >= 0x30)
            {
                action_step++;
            }

            action_counter2++;
        }

        BattleActor* opponent = this->target;
        own_position = position;
        target_position = opponent->position;
        func_004CDA40(&angles, &this->rotation);
        angles_copy = new_angles = angles;
        new_angles.y = 1.5707964f - func_00133158(target_position.z - own_position.z, target_position.x - own_position.x);
        func_004E8EE0(&rotation, (const void*)&new_angles);
        this->rotation = rotation;
        break;
    }

    battle_enemy_update_action(this);
}

/**
 * @brief Handle a state change with the steps all enemies share.
 * @param new_state State it enters.
 * @param previous_state State it leaves.
 */
void BattleFireCorpseActor::on_state_change(u8 new_state, u8 previous_state)
{
    reset_enemy_plan_on_state_change(this, new_state, previous_state);
}

/** Model part that can be hidden. */
struct Battle34C9E0Part
{
    u8 unk00[0x798];
    u8 is_shown : 1;
    u8 unk798_1 : 7;

    /**
     * @brief Show or hide the part.
     * @param shown Nonzero to show it.
     */
    void set_shown(u8 shown)
    {
        is_shown = shown;
    }
};

struct Battle34C9E0Object
{
    u8 unk00[0x3EC];
    s32 unk3ec;
};

struct Battle34C9E0Object2
{
    u8 unk00[0x7D0];
    float unk7d0;
};

struct Battle34C9E0Name
{
    const char* text;
    s32 unk04;
};

extern Battle34C9E0Name D_1B6118;

s32 func_004A1120(void* object0, const char* name);

/**
 * @brief Update the corpse. After the explosion its body dissolves for 30 ticks and five model parts are hidden.
 */
void BattleFireCorpseActor::update()
{
    float dissolve_rate;

    if (flag546 != 0)
    {
        BattleStatus* status = g_battle->status;

        if (status->pause_flags == 0 && status->phase <= 8)
        {
            float time = dissolve_time;

            if (!(time <= 0.0f))
            {
                if (time <= 30.0f)
                {
                    Battle34C9E0Name name = D_1B6118;
                    ((Battle34C9E0Part*)func_004A1120(model, name.text))->set_shown(0);
                    dissolve_rate = 0.033333335f * dissolve_time;

                    if (!(dissolve_rate <= 1.0f))
                    {
                        dissolve_rate = 1.0f;
                    }

                    dissolve_time += g_frame_ticks;
                }
                else if (time < 10000.0f)
                {
                    void* model = this->model;

                    for (s32 part_number = 0; part_number < 5; part_number++)
                    {
                        D_3DDFF8[0] = part_number + 0x30;
                        Battle34C9E0Object* part = (Battle34C9E0Object*)((LibScene*)model)->func_00473040((char*)D_3DDFF0);

                        if (part != 0)
                        {
                            part->unk3ec = 0;
                        }
                    }

                    unkf13 = 0;
                    dissolve_time = 10000.0f;
                    dissolve_rate = 1.0f;
                }
                else
                {
                    dissolve_rate = 1.0f;
                }

                for (s32 i = 0; i < 2; i++)
                {
                    Battle34C9E0Object2* material_part = dissolve_parts[i];

                    if (material_part != 0)
                    {
                        material_part->unk7d0 = -0.5f * dissolve_rate;
                    }
                }
            }
        }

        update_enemy_actor((Battle27F800Object4*)this);
    }
}

struct Battle34CB90Object : public BattleEnemyActor
{
    s32 unk2f90;
    s32 unk2f94;
    u8 unk2f98[0x8];
    s32 unk2fa0[1];
};

struct Names
{
    void* unk00[2];
};

extern Names D_1B6110;

s32 func_004A1120(void* object0, const char* name);

/** @brief Pick the variant from the character id, then look up the two dissolving parts and the joints. */
void BattleFireCorpseActor::on_model_created()
{
    Battle34CB90Object* self = (Battle34CB90Object*)this;
    s16 state2 = self->record->character_id;
    self->unk2f94 = 0;

    switch (state2)
    {
    case 0x35:
        self->unk2f90 = 0;
        break;
    case 350:
        self->unk2f90 = 1;
        break;
    case 0x15F:
        self->unk2f90 = 2;
        break;
    case 0x160:
        self->unk2f90 = 3;
        break;
    case 0x161:
        self->unk2f90 = 4;
        break;
    }

    Names data = D_1B6110;
    void* value50 = self->model;

    for (s32 i = 0; i < 2; i++)
    {
        self->unk2fa0[i] = func_004A1120(value50, (const char*)data.unk00[i]);
    }

    find_model_joints((Battle2A1390Object4*)self);
}
