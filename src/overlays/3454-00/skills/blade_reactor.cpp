#include "overlays/3454-00/skills/blade_reactor.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/player_actions.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/general_attack_object.h"
#include "overlays/3454-00/skills/fate_enchant_weapon.h"
#include "overlays/3454-00/skills/fayt.h"
#include "overlays/3454-00/system/battle_setup.h"

class BattleActor;
class BattleGeneralAttack;
struct BattleIndexedData;

struct BattlePartSet;
class BattlePlayerActor;

class Battle278C40Object2;
class Battle2A0720Object4;
struct Battle2B17D0Object2;
struct Battle2B2C30Object;
struct Battle3AC5F0Object5;
class Battle3B2750Object11;
class Battle3B31B0Object2;
struct Battle3C8390Object2;
struct IndexedRecordTableOwnertext_003C1A40;

extern float D_3E0590[];
extern u8 D_3E05E0[];

u32 func_0010CF80();

float func_004CCBE0(void* object0, void* object1);

struct N57Owner2F0C
{
    u8 unk00[0x50];
    u32 unk50;
    u8 unk54[0x2EB8];
    u32 unk2f0c;
};

struct N57Owner2F24
{
    u8 unk00[0x50];
    u32 unk50;
    u8 unk54[0x2ED0];
    u32 unk2f24;
};

extern u8 D_15BE40[];

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
#pragma inline_bottom_up on

#pragma pop

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
#pragma inline_bottom_up on

#pragma pop

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
#pragma inline_bottom_up on

#pragma pop

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
#pragma inline_bottom_up on

#pragma pop

// TODO: this one only matches with these pragmas; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
#pragma inline_bottom_up on

#pragma pop

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
#pragma inline_bottom_up on

#pragma pop

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
#pragma inline_bottom_up on

#pragma pop

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
#pragma inline_bottom_up on

#pragma pop

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
#pragma inline_bottom_up on

#pragma pop

/** @brief Destroy the object. */
BattleDivineWeaponAngel::~BattleDivineWeaponAngel()
{
}

/**
 * @brief Stop the side step attack: end its sounds and fade its hit effect out if it has not hit yet.
 * @param self Fayt.
 */
void stop_sidestep_attack(BattleFaytActor* self)
{
    self->ability_active = 0;
    void* sequencer = (void*)(s32)self->sequencer;

    if (sequencer != 0)
    {
        schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
        self->sequencer = 0;
    }

    if (g_battle->status->phase <= 5)
    {
        BattleGeneralAttack* effect = self->ability_effect.object;

        if (effect != 0)
        {
            bool is_loaded = self->ability_effect.is_registered();

            if (is_loaded && battle_get_part_frame((BattlePartSet*)effect->part_set.parts) <= 50.0f)
            {
                effect->is_fading = 1;
                effect->fade_rate = 0.035714287f;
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
}

struct Battle2B17D0Object3Bits546
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 6;
};

struct Battle2B17D0Object9
{
    u8 unk00[0x8];
};

class Battle2B17D0Object3
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(s32 value0, float value1, s32 value2, s32 value3);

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

    virtual u8 func_slotC8();

    u8 unk04[0x5C];
    FieldVec4A unk60;
    u8 unk70[0x20];
    u8 unk90[352];
    u8 unk1f0[854];
    union
    {
    u8 unk546;
    Battle2B17D0Object3Bits546 unk546_bits;
    };
    u8 unk547[0x2A];
    u8 unk571;
    u8 unk572[0x126];
    float unk698;
    u8 unk69c[0x18];
    float unk6b4;
    u8 unk6b8[0x3D8];
    FieldVec4A unka90;
    u8 unkaa0[0xE8];
    BattleActor* unkb88;
    u8 unkb8c[0x2C];
    s32 unkbb8;
    u8 unkbbc[0x115];
    s8 unkcd1;
    u8 unkcd2[0xD];
    u8 unkcdf;
    u8 unkce0[0x5];
    s8 unkce5;
    u8 unkce6[0xBE];
    Battle2B17D0Object9 unkda4[1059];
    u8 unk2ebc[0x4];
    Battle2B17D0Object2* unk2ec0;
    s16 unk2ec4;
    s16 unk2ec6;
    s32 unk2ec8;
};

struct Battle2B17D0Object5
{
    u8 unk00[0x8];
    float unk08;
    float unk0c;
};

struct Battle2B17D0Object7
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
    Battle2B17D0Object3* unk24;
    BattleActor* unk28;
    s32 unk2c;
    s32 unk30;
    float unk34;
    s16 unk38;
    s16 unk3a;
    s32 unk3c;
};

struct Battle2B17D0Object2
{
    u8 unk00[0x50];
    void* unk50;
    u8 unk54[0x2E8];
    s32 unk33c;
    u8 unk340[0x54];
    float unk394;
    u8 unk398[0x12];
    s8 unk3aa;
};

struct Battle2B17D0Object4
{
    u8 unk00[0x10];
};

struct Battle2B17D0Object6
{
    u8 unk00[0x10];
};

/**
 * @brief Get the radius of an actor's body.
 * @param actor Actor to read.
 * @return Radius.
 */
static inline float body_radius(const BattleActor* actor)
{
    return actor->radius;
}

/**
 * @brief Update the ability in which Fayt steps to one side of his target and then strikes.
 *
 * The side with more free room is chosen, or a random one when both are free.
 *
 * @param self Fayt.
 *
 * TODO: My guess is that this is the skill Reflection.
 */
void update_sidestep_attack(Battle2B17D0Object3* self)
{
    FieldVec4A origin;
    Battle2B17D0Object4 forward;
    FieldVec4A left_direction;
    FieldVec4A right_direction;
    FieldVec4A zero;
    Battle2B17D0Object5 sine_cosine;
    Battle2B17D0Object6 hit;
    FieldVec4A velocity;
    Battle2B17D0Object7 settings;
    u8 dodge_motion;

    switch (self->unk571)
    {
    case 0:
        end_enchant_weapon((BattleFaytActor*)((void*)self));
        self->unk2ec0 = 0;
        self->unkcd1 = 1;
        self->unk571++;
        origin = self->unk60;
        float height = self->unk698;
        origin.y -= 0.25f * height;
        func_004CCBE0(self->unk90, &forward);
        clear_vector((LibVector4*)&zero);
        float angle = battle_get_angle_between(&zero, (FieldVec4A*)&forward, 0);
        float step = 0.80285144f;
        float left = angle - step;
        float right = step + angle;
        func_004CC2D0(left, &sine_cosine);
        clear_vector((LibVector4*)&left_direction);
        left_direction.x = sine_cosine.unk08;
        left_direction.z = sine_cosine.unk0c;
        func_004CF5E0(&left_direction);
        func_004CC2D0(right, &sine_cosine);
        clear_vector((LibVector4*)&right_direction);
        right_direction.x = sine_cosine.unk08;
        right_direction.z = sine_cosine.unk0c;
        func_004CF5E0(&right_direction);
        g_ground_test_radius = 5.0f;
        float left_distance = cast_battle_ray(&origin, &left_direction, &hit, 1, self, 1, 500.0f, 100.0f);
        float right_distance = cast_battle_ray(&origin, &right_direction, &hit, 1, self, 1, 500.0f, 100.0f);
        *(s32*)&g_ground_test_radius = 0;

        if (left_distance == -1.0f && right_distance == -1.0f)
        {
            if ((func_0010CF80() & 0xFF) <= 0x7F)
            {
                dodge_motion = 0xE;
                velocity = left_direction;
            }
            else
            {
                dodge_motion = 0xD;
                velocity = right_direction;
            }
        }
        else if (left_distance == -1.0f)
        {
            dodge_motion = 0xE;
            velocity = left_direction;
        }
        else if (right_distance == -1.0f)
        {
            dodge_motion = 0xD;
            velocity = right_direction;
        }
        else if (!(left_distance < right_distance))
        {
            dodge_motion = 0xE;
            velocity = left_direction;
        }
        else
        {
            dodge_motion = 0xD;
            velocity = right_direction;
        }

        float speed = 0.5f * body_radius(self->unkb88);
        speed = ee_max(speed, 12.0f);
        speed = ee_min(speed, 30.0f);
        velocity.x *= speed;
        velocity.y = -8.5f;
        velocity.z *= speed;
        self->unka90 = velocity;
        self->unkce5 = dodge_motion;

        if (self->unk6b4 < 60.0f)
        {
            self->unk6b4 = 60.0f;
            self->unk546_bits.bit1 = 0;
        }
    case 1:
        if (update_dodge_step((Battle278C40Object2*)self) != 0)
        {
            self->func_slot20(find_ability_slot((BattlePlayerActor*)((void*)self), (s32)self->unkcdf) * 8 + 0xB8, 0.0f, 0, 0);
            self->unk571++;
            void* record = &self->unkda4[find_ability_slot((BattlePlayerActor*)((void*)self), (s32)self->unkcdf)];
            void* sequencer = (void*)self->unkbb8;

            if (sequencer != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
                self->unkbb8 = 0;
            }

            self->unkbb8 = (int)battle_start_sequencer(self, (void*)battle_get_indexed_entry((BattleIndexedData*)record, (s32)5));
            settings.unk20 = 0;
            settings.unk1c = 0;
            settings.unk14 = 0;
            settings.unk00 = (s32)record;
            settings.unk04 = 0;
            settings.unk0c = 1;
            settings.unk08 = 2;
            settings.unk10 = (s32)&self->unk60;
            settings.unk18 = (s32)self->unk90;
            settings.unk24 = self;
            settings.unk28 = self->unkb88;
            settings.unk2c = 2;
            settings.unk30 = self->unkcdf;
            settings.unk34 = 8.0f;
            Battle2B17D0Object2* attack = (Battle2B17D0Object2*)create_attack_from_settings((Battle3AC5F0Object5*)((void*)&settings));

            if (attack != 0)
            {
                attack->unk394 = from_sixteenths(self->func_slotC8());
                attack->unk3aa = 1;
                attack->unk33c = func_00473390(attack->unk50, D_3E05D0);
                add_attack_window((Battle3C8390Object2*)((void*)attack), (s32)4, (float)26.0f, (float)45.0f);
                self->unk2ec6 = settings.unk3a;
                self->unk2ec4 = settings.unk38;
                self->unk2ec8 = settings.unk3c;
            }

            self->unk2ec0 = attack;
        }

        battle_actor_turn_to_actor((BattleActor*)((void*)self), (BattleActor*)((void*)self->unkb88), (float)0.0f);
        break;
    default:
        if (battle_part_is_finished((BattlePartSet*)((void*)self->unk1f0)))
        {
            self->unkcd1 = 0;
            self->unk2ec0 = 0;
            battle_actor_set_state((Battle2A0720Object4*)((void*)self), (s32)0);
            void* sequencer2 = (void*)self->unkbb8;

            if (sequencer2 != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, sequencer2, 3);
                self->unkbb8 = 0;
            }
        }

        break;
    }
}

/**
 * @brief Stop the two hit attack: end its sounds and fade its hit effect out if the last hit has not come yet.
 * @param self Fayt.
 */
void func_002B1CE0(BattleFaytActor* self)
{
    self->ability_active = 0;
    void* sequencer = (void*)(s32)self->sequencer;

    if (sequencer != 0)
    {
        schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
        self->sequencer = 0;
    }

    if (g_battle->status->phase <= 5)
    {
        BattleGeneralAttack* effect = self->ability_effect.object;

        if (effect != 0)
        {
            bool is_loaded = self->ability_effect.is_registered();

            if (is_loaded && battle_get_part_frame((BattlePartSet*)effect->part_set.parts) <= 57.0f)
            {
                effect->is_fading = 1;
                effect->fade_rate = 0.035714287f;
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
}

struct Battle2B1DD0Object3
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
    BattleFaytActor* unk24;
    s32 unk28;
    s32 unk2c;
    s32 unk30;
    float unk34;
    s16 unk38;
    s16 unk3a;
    s32 unk3c;
};

/**
 * @brief Update the ability in which Fayt hits twice in one motion. The second hit pushes harder.
 * @param self Fayt.
 *
 * TODO: My guess is that this is the skill Side Kick.
 */
void func_002B1DD0(BattleFaytActor* self)
{
    Battle2B1DD0Object3 settings;

    switch (self->action_step)
    {
    case 0:
        end_enchant_weapon(self);
        self->ability_active = 1;
        self->set_motion(find_ability_slot(self, self->ability) * 8 + 0xB8, 0.0f, 0, 0);
        self->action_step++;
        void* record = &self->ability_data[find_ability_slot(self, self->ability)];

        if (self->sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, self->sequencer, 3);
            self->sequencer = 0;
        }

        self->sequencer = battle_start_sequencer(self, (void*)battle_get_indexed_entry((BattleIndexedData*)record, 5));
        settings.unk20 = 0;
        settings.unk1c = 0;
        settings.unk14 = 0;
        settings.unk18 = 0;
        settings.unk04 = 0;
        settings.unk08 = 1;
        settings.unk0c = 2;
        settings.unk10 = (s32)&self->position;
        settings.unk00 = (s32)record;
        settings.unk18 = (s32)&self->rotation;
        settings.unk20 = 9;
        settings.unk24 = self;
        settings.unk28 = (s32)self->target;
        settings.unk2c = 2;
        settings.unk30 = self->ability;
        settings.unk34 = 8.0f;
        BattleGeneralAttack* attack = (BattleGeneralAttack*)create_attack_from_settings((Battle3AC5F0Object5*)&settings);

        if (attack != 0)
        {
            attack->power_rate = from_sixteenths(self->get_chain_bonus());
            add_attack_window((Battle3C8390Object2*)attack, 4, 21.0f, 41.0f);
            s32 window = add_attack_window((Battle3C8390Object2*)attack, 8, 57.0f, 87.0f);
            set_attack_window_knockback_resistance((IndexedRecordTableOwnertext_003C1A40*)attack, window, 0x20);
            set_attack_window_sound((IndexedRecordTableOwnertext_003C1A40*)attack, window, 0x18D);
            self->ability_effect.pool = settings.unk3a;
            self->ability_effect.slot = settings.unk38;
            self->ability_effect.serial = settings.unk3c;
        }

        self->ability_effect.object = attack;
        break;
    default:
        if (battle_part_is_finished((BattlePartSet*)self->part_set.parts))
        {
            self->ability_active = 0;
            self->ability_effect.object = 0;
            battle_actor_set_state((Battle2A0720Object4*)self, 0);
            void* sequencer = self->sequencer;

            if (sequencer != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
                self->sequencer = 0;
            }
        }

        break;
    }
}

class Battle2B2050Object4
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

    virtual u8 func_slotC8();

    u8 unk04[0x4C];
    LibEntryManager* unk50;
    u8 unk54[0xC];
    FieldVec4A unk60;
    u8 unk70[0x20];
    u8 unk90[2808];
    s32 unkb88;
    u8 unkb8c[0x153];
    u8 unkcdf;
    u8 unkce0[0xC4];
    u8 unkda4[1][8];
};

class Battle2B2050Object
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

struct Battle2B2050Object2
{
    float unk00;
    float unk04;
    float unk08;
    float unk0c;
};

extern Battle2B2050Object2 D_3E05A0[];

struct Battle2B2050Object5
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
    Battle2B2050Object4* unk24;
    s32 unk28;
    s32 unk2c;
    s32 unk30;
    float unk34;
    u8 unk38[0x8];
};

struct Battle2B2050Object3
{
    u8 unk00[0x50];
    LibEntryManager* unk50;
    u8 unk54[0x2E8];
    s32 unk33c;
    u8 unk340[0x50];
    s32 unk390;
    float unk394;
    u8 unk398[0x12];
    s8 unk3aa;
};

/**
 * @brief Create the hit effect of one of the three strikes.
 * @param self Fayt.
 * @param strike Strike number from 0 to 2. The later two are placed behind the Bip01 node.
 */
void create_blade_reactor_attack(Battle2B2050Object4* self, s32 strike)
{
    float height;
    float distance;
    FieldVec4A position;
    FieldVec4A forward;
    Battle2B2050Object5 settings;
    s32 second;
    s32 third;
    s32 first = strike * 3;
    second = first + 1;
    third = second + 1;
    position = self->unk60;

    if (strike != 0)
    {
        height = position.y;
        func_004CCBE0(self->unk90, &forward);
        Battle2B2050Object* node = (Battle2B2050Object*)lib_find_named_entry(self->unk50, (char*)D_3E05E0);

        if (node->unk61 == 0)
        {
            node->func_slot60();
        }

        position.x = node->unk9c;
        position.y = node->unkac;
        position.z = node->unkbc;
        position.w = 1.0f;

        if (strike == 1)
        {
            distance = 90.1f;
        }

        if (strike == 2)
        {
            distance = 238.4f;
        }

        position.x -= forward.x * distance;
        position.y = height;
        position.z -= forward.z * distance;
    }

    const Battle2B2050Object2* row = &D_3E05A0[strike];
    s32 life = row->unk0c;
    float start_frame = row->unk00;
    float end_frame = row->unk04;
    float radius = row->unk08;
    settings.unk20 = 0;
    settings.unk1c = 0;
    settings.unk14 = 0;
    settings.unk18 = 0;
    s32 slot = find_ability_slot((BattlePlayerActor*)self, (s32)self->unkcdf);
    settings.unk04 = first;
    settings.unk08 = second;
    settings.unk0c = third;
    settings.unk00 = (s32)&self->unkda4[slot];
    settings.unk10 = (s32)&position;
    settings.unk18 = (s32)self->unk90;
    settings.unk1c = (s32)self->unk50;
    settings.unk24 = self;
    settings.unk28 = self->unkb88;
    settings.unk2c = 2;
    settings.unk30 = self->unkcdf;
    settings.unk34 = radius;
    Battle2B2050Object3* attack = (Battle2B2050Object3*)create_attack_from_settings((Battle3AC5F0Object5*)&settings);

    if (attack != 0)
    {
        attack->unk394 = from_sixteenths(self->func_slotC8());

        if (strike != 0)
        {
            attack->unk3aa = 1;
            attack->unk33c = (s32)lib_find_named_entry(attack->unk50, (char*)D_3E05E8);
        }

        add_attack_window((Battle3C8390Object2*)attack, (s8)4, start_frame, end_frame);
        attack->unk390 = life;
    }
}

void battle_set_part_frame(BattlePartSet* object, float value);

/**
 * @brief Update the ability with three strikes that are chained by a button and paid with fury.
 *
 * The wait before a strike gets shorter with the level of the ability. Without a player the later strikes need an earlier hit and some luck.
 *
 * @param self Fayt.
 */
void update_blade_reactor(BattleFaytActor* self)
{
    float wait_time;
    float last_wait_time;
    u8 step = self->action_step;
    bool has_ended = 0;

    switch (step)
    {
    case 0:
        end_enchant_weapon(self);
        self->has_hit_target = 0;
        self->ability_active = 1;
        self->set_motion(find_ability_slot(self, (s32)self->ability) * 8 + 0xB8, 0.0f, 0, 0);
        self->action_step = 1;
        self->sequencer = 0;
        create_blade_reactor_attack((Battle2B2050Object4*)self, 0);
        void* record = &self->ability_data[find_ability_slot(self, (s32)self->ability)];

        if (self->sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, self->sequencer, 3);
            self->sequencer = 0;
        }

        void* sequencer2 = battle_start_sequencer(self, (void*)battle_get_indexed_entry((BattleIndexedData*)record, 0xB));

        if (sequencer2 != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, sequencer2, 300);
        }

        break;
    case 1:
        if (self->action_counter2 == 0 && check_chain_input(self, 0x13, 0, -1) != 0)
        {
            self->action_counter2 = 1;
        }

        if (!(battle_get_part_frame((BattlePartSet*)((void*)self->part_set.parts)) < 18.0f))
        {
            self->action_step = 2;
            self->unkcc0 = 0.0f;
        }

        break;
    case 2:
        if (self->action_counter2 == 0 && check_chain_input(self, 0x13, 0, -1) != 0)
        {
            self->action_counter2 = 1;
        }

        s32 level = self->get_ability_level(self->ability);

        if (level <= 9)
        {
            wait_time = 34.0f - 3.4f * (level - 1);
        }
        else
        {
            wait_time = 0.0f;
        }

        if (self->action_counter3 == 0)
        {
            battle_actor_turn_to_actor(self, (BattleActor*)((void*)self->target), (0.016666668f * wait_time));
            self->action_counter3 = 1;
        }

        float timer = self->unkcc0 + D_1B6688;
        self->unkcc0 = timer;

        if (!(timer < wait_time))
        {
            u8 is_controlled = func_003AC860(self);
            bool goes_on = 0;

            if (is_controlled != 0)
            {
                if (self->action_counter2 != 0 && pay_skill_step_fury(self, 0x13, 0, 1) != 0)
                {
                    goes_on = 1;
                }
            }
            else if ((self->action_counter2 != 0 || (self->has_hit_target != 0 && func_0010C8E0() <= 0.5f)) && pay_skill_step_fury(self, 0x13, 0, 1) != 0)
            {
                goes_on = 1;
            }

            if (goes_on)
            {
                skip_motion_movement((BattlePartSet*)self->part_set.parts);
                battle_set_part_frame((BattlePartSet*)((void*)self->part_set.parts), (float)97.0f);
                self->action_step = 5;
                self->action_counter2 = 0;
                self->action_counter3 = 0;
                create_blade_reactor_attack((Battle2B2050Object4*)self, 1);
                void* sequencer3 = battle_start_sequencer(
                    self,
                    (void*)battle_get_indexed_entry((BattleIndexedData*)((void*)(&self->ability_data[find_ability_slot(self, (s32)self->ability)])), 0xC));

                if (sequencer3 != 0)
                {
                    schedule_sequencer_release(g_battle->app->sequencers, sequencer3, 300);
                }
            }
            else
            {
                self->action_step = 3;
            }
        }

        break;
    case 3:
        if (check_chain_input(self, 0x13, 0, -1) != 0 && pay_skill_step_fury(self, 0x13, 0, 1) != 0)
        {
            skip_motion_movement((BattlePartSet*)self->part_set.parts);
            battle_set_part_frame((BattlePartSet*)((void*)self->part_set.parts), (float)97.0f);
            self->action_step = 5;
            self->action_counter2 = 0;
            self->action_counter3 = 0;
            create_blade_reactor_attack((Battle2B2050Object4*)self, 1);
            void* sequencer4 = battle_start_sequencer(
                self, (void*)battle_get_indexed_entry((BattleIndexedData*)((void*)(&self->ability_data[find_ability_slot(self, (s32)self->ability)])), 0xC));

            if (sequencer4 != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, sequencer4, 300);
            }
        }
        else if (!(battle_get_part_frame((BattlePartSet*)((void*)self->part_set.parts)) < 59.0f))
        {
            self->action_step = 4;
        }

        break;
    case 4:
        if (!(battle_get_part_frame((BattlePartSet*)((void*)self->part_set.parts)) < 85.0f))
        {
            has_ended = 1;
        }

        break;
    case 5:
        if (self->action_counter2 == 0 && check_chain_input(self, 0x13, 0, -1) != 0)
        {
            self->action_counter2 = 1;
        }

        if (!(battle_get_part_frame((BattlePartSet*)((void*)self->part_set.parts)) < 114.0f))
        {
            self->action_step = 6;
            self->unkcc0 = 0.0f;
        }

        break;
    case 6:
        if (self->action_counter2 == 0 && check_chain_input(self, 0x13, 0, -1) != 0)
        {
            self->action_counter2 = 1;
        }

        self->get_ability_level(self->ability);

        if (self->action_counter3 == 0)
        {
            battle_actor_turn_to_actor(self, (BattleActor*)((void*)self->target), (float)0.0f);
            self->action_counter3 = 1;
        }

        float timer2 = self->unkcc0 + D_1B6688;
        self->unkcc0 = timer2;

        if (!(timer2 < 0.0f))
        {
            if (self->action_counter2 != 0 && pay_skill_step_fury(self, 0x13, 0, 1) != 0)
            {
                skip_motion_movement((BattlePartSet*)self->part_set.parts);
                battle_set_part_frame((BattlePartSet*)((void*)self->part_set.parts), (float)115.0f);
                self->action_step = 8;
                self->action_counter2 = 0;
                self->action_counter3 = 0;
                void* sequencer5 = battle_start_sequencer(
                    self,
                    (void*)battle_get_indexed_entry((BattleIndexedData*)((void*)(&self->ability_data[find_ability_slot(self, (s32)self->ability)])), 0xD));

                if (sequencer5 != 0)
                {
                    schedule_sequencer_release(g_battle->app->sequencers, sequencer5, 300);
                }
            }
            else
            {
                self->action_step = 7;
            }
        }

        break;
    case 7:
        if (check_chain_input(self, 0x13, 0, -1) != 0 && pay_skill_step_fury(self, 0x13, 0, 1) != 0)
        {
            self->action_step = 8;
            self->action_counter2 = 0;
            self->action_counter3 = 0;
            void* sequencer6 = battle_start_sequencer(
                self, (void*)battle_get_indexed_entry((BattleIndexedData*)((void*)(&self->ability_data[find_ability_slot(self, (s32)self->ability)])), 0xD));

            if (sequencer6 != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, sequencer6, 300);
            }
        }
        else if (!(battle_get_part_frame((BattlePartSet*)((void*)self->part_set.parts)) < 151.0f))
        {
            has_ended = 1;
        }

        break;
    case 8:
        if (!(battle_get_part_frame((BattlePartSet*)((void*)self->part_set.parts)) < 140.0f))
        {
            self->action_step = 9;
            self->unkcc0 = 0.0f;
        }

        break;
    case 9:
        s32 level2 = self->get_ability_level(self->ability);

        if (level2 <= 9)
        {
            last_wait_time = 18.0f - 1.8f * (level2 - 1);
        }
        else
        {
            last_wait_time = 0.0f;
        }

        float timer3 = self->unkcc0 + D_1B6688;
        self->unkcc0 = timer3;

        if (!(timer3 < last_wait_time))
        {
            skip_motion_movement((BattlePartSet*)self->part_set.parts);
            battle_set_part_frame((BattlePartSet*)((void*)self->part_set.parts), (float)158.0f);
            self->action_step = 10;
            create_blade_reactor_attack((Battle2B2050Object4*)self, 2);
        }

        break;
    default:
        if (battle_part_is_finished((BattlePartSet*)((void*)self->part_set.parts)))
        {
            has_ended = 1;
        }

        break;
    }

    if (has_ended)
    {
        self->ability_active = 0;
        battle_actor_set_state((Battle2A0720Object4*)self, 0);
        void* sequencer = self->sequencer;

        if (sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
            self->sequencer = 0;
        }
    }
}
