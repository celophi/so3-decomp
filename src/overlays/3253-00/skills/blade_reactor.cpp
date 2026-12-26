#include "overlays/3253-00/skills/blade_reactor.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/player_actions.h"
#include "overlays/3253-00/characters/player_character.h"
#include "overlays/3253-00/characters/vibration_sound_sequencer.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/effects/general_attack_object.h"
#include "overlays/3253-00/skills/fate_enchant_weapon.h"
#include "overlays/3253-00/skills/fayt.h"
#include "overlays/3253-00/skills/skill_inlines.h"
#include "overlays/3253-00/system/battle_setup.h"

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
class Battle3B31B0Object2;
struct Battle3C8390Object2;
struct IndexedRecordTableOwnertext_003C1A40;

extern float D_3E1F20[];
extern u8 D_3E2F60[];

u32 func_0010DA50();

float func_004E7600(void* object0, void* object1);

struct N57Owner2F0C
{
    u8 unk00[0x50];
    u32 unk50;
    u8 unk54[0x2E98];
    u32 unk2f0c;
};

struct N57Owner2F24
{
    u8 unk00[0x50];
    u32 unk50;
    u8 unk54[0x2EB0];
    u32 unk2f24;
};

extern u8 D_1575F0[];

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
        u8 slows_in_air;

        u8 is_ready;

        u8 touches_ground;

        u8 ignores_gravity;

        u8 skips_state_update;

        u8 has_vanished;

        u8 unk545_2;

        u8 aligns_to_model;

        u8 is_landing;

        u8 fades_when_blocking_view;

        u8 snaps_to_standing;

        u8 was_restarted;
        u8 unk547[0x28];
        u8 unk571;
        u8 unk572[0x125];
        float unk698;
        u8 unk69c[0x18];
        float unk6b4;
        u8 unk6b8[0x3D0];
        FieldVec4A unka90;
        u8 unkaa0[0xE8];
        BattleActor* unkb88;
        u8 unkb8c[0x2C];
        s32 unkbb8;
        u8 unkbbc[0x125];
        s8 unkcd1;
        u8 unkcd2[0xC];
        u8 unkcdf;
        u8 unkce0[0x5];
        s8 unkce5;
        u8 unkce6[0xA7];
        Battle2B17D0Object9 unkda4[6];
        u8 unkdd4[0x20E8];
        Battle2B17D0Object2* unk2ec0;
        s16 unk2ec4;
        s16 unk2ec6;
        s32 unk2ec8;
        u8 unk2ec0_old[0x10];
};

struct Battle2B17D0Object5
{
    u8 unk00[0x8];
    float unk08;
    float unk0c;
};

struct Battle2B17D0Object2
{
    u8 unk00[0x50];
    void* unk50;
    u8 unk54[0x23C];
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
void update_sidestep_attack(BattleFaytActor* self)
{
    FieldVec4A origin;
    Battle2B17D0Object4 forward;
    FieldVec4A left_direction;
    FieldVec4A right_direction;
    FieldVec4A zero;
    Battle2B17D0Object5 sine_cosine;
    Battle2B17D0Object6 hit;
    FieldVec4A velocity;
    FieldVec4A position;
    FieldVec4A rotation;
    u8 dodge_motion;

    switch (self->action_counter2)
    {
    case 0:
        end_enchant_weapon((BattleFaytActor*)self);
        self->ability_effect.object = 0;
        self->ability_active = 1;
        self->action_counter2++;
        origin = self->position;
        float height = self->height;
        origin.y -= 0.25f * height;
        func_004E7600(&self->rotation, &forward);
        clear_vector((LibVector4*)&zero);
        float angle = battle_get_angle_between(&zero, (FieldVec4A*)&forward, 0);
        float step = 0.80285144f;
        float left = angle - step;
        float right = step + angle;
        func_004E6CF0(left, &sine_cosine);
        clear_vector((LibVector4*)&left_direction);
        left_direction.x = sine_cosine.unk08;
        left_direction.z = sine_cosine.unk0c;
        func_004EA000(&left_direction);
        func_004E6CF0(right, &sine_cosine);
        clear_vector((LibVector4*)&right_direction);
        right_direction.x = sine_cosine.unk08;
        right_direction.z = sine_cosine.unk0c;
        func_004EA000(&right_direction);
        g_ground_test_radius = 5.0f;
        float left_distance = cast_battle_ray(&origin, &left_direction, &hit, 1, self, 1, 500.0f, 100.0f);
        float right_distance = cast_battle_ray(&origin, &right_direction, &hit, 1, self, 1, 500.0f, 100.0f);
        *(s32*)&g_ground_test_radius = 0;

        if (left_distance == -1.0f && right_distance == -1.0f)
        {
            if ((resident_next_random_word() & 0xFF) <= 0x7F)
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

        float speed = 0.5f * body_radius(self->target);
        speed = ee_max(speed, 12.0f);
        speed = ee_min(speed, 30.0f);
        velocity.x *= speed;
        velocity.y = -8.5f;
        velocity.z *= speed;
        self->dodge_velocity = velocity;
        self->dodge_motion = dodge_motion;

        if (self->brief_invincibility_timer < 60.0f)
        {
            self->brief_invincibility_timer = 60.0f;
        }
    case 1:
        if (update_dodge_step((Battle278C40Object2*)self) != 0)
        {
            self->set_motion(find_ability_slot(self, self->ability) * 8 + 0xB8, 0.0f, 0, 0);
            self->action_counter2++;
            BattleIndexedData* record = &self->ability_data[find_ability_slot(self, self->ability)];
            void* sequencer = self->sequencer;

            if (sequencer != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
                self->sequencer = 0;
            }

            self->sequencer = battle_start_sequencer(self, (void*)battle_get_indexed_entry(record, 5));

            if (self->sequencer == 0)
            {
                battle_show_debug_text(new (170, D_3E1F60) BattleDebugText, D_3E1F80);
            }

            BattleGeneralAttack* attack = new (174, D_3E1F60) BattleGeneralAttack;

            if (attack != 0)
            {
                attack->target = self->target;
                attack->attacker = self;
                static_cast<BattleEffectOwner&>(*attack).link_owner();
                s32 ability = self->ability;
                attack->attack_kind = 2;
                attack->attack_index = ability;
                position = self->position;
                attack->position = position;
                rotation = self->rotation;
                attack->rotation = rotation;
                s32 shape_source = battle_get_indexed_entry(record, 1);
                s32 shape_data = battle_copy_aligned(shape_source, battle_get_indexed_entry(record, 2) - shape_source);
                bool has_failed = 1;

                if (shape_data != 0)
                {
                    if (attack->load((void*)battle_get_indexed_entry(record, 0), battle_get_indexed_entry(record, 2), shape_data, 1) & 0xFF)
                    {
                        void* effects = g_battle->app->effects;
                        s32 slot = battle_add_effect((Battle243E90Object3*)effects, attack, 1, 2);

                        if (slot >= 0)
                        {
                            attack->pool = 2;
                            attack->slot = slot;
                            attack->hit_interval = 8.0f;
                            has_failed = 0;
                            add_attack_window((Battle3C8390Object2*)attack, 4, 26.0f, 45.0f);
                            self->ability_effect.pool = 2;
                            self->ability_effect.slot = slot;
                            self->ability_effect.serial = battle_get_effect_serial((Battle243E00Object2*)effects, 2, slot);
                        }
                    }
                }

                if (has_failed)
                {
                    attack->destroy();
                    attack = 0;
                    FlushCache(0);
                }
            }

            self->ability_effect.object = attack;

            if (attack == 0)
            {
                battle_show_debug_text(new (222, D_3E1F60) BattleDebugText, D_3E1FA0);
            }
        }

        battle_actor_turn_to_actor(self, (BattleActor*)(self->target), 0.0f);
        break;
    default:
        if (battle_part_is_finished(&self->part_set))
        {
            self->ability_active = 0;
            self->ability_effect.object = 0;
            battle_actor_set_state((Battle2A0720Object4*)self, 0);
            void* last_sequencer = self->sequencer;

            if (last_sequencer != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, last_sequencer, 3);
                self->sequencer = 0;
            }
        }

        break;
    }
}

/**
 * @brief Stop the two hit attack: end its sounds and fade its hit effect out if the last hit has not come yet.
 * @param self Fayt.
 */
void func_002B7190(BattleFaytActor* self)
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

/**
 * @brief Update the ability in which Fayt hits twice in one motion. The second hit pushes harder.
 * @param self Fayt.
 *
 * TODO: My guess is that this is the skill Side Kick.
 */
void func_002B7280(BattleFaytActor* self)
{
    FieldVec4A position;
    FieldVec4A rotation;

    switch (self->action_step)
    {
    case 0:
        end_enchant_weapon(self);
        self->ability_active = 1;
        self->set_motion(find_ability_slot(self, self->ability) * 8 + 0xB8, 0.0f, 0, 0);
        self->action_step++;
        BattleIndexedData* record = &self->ability_data[find_ability_slot(self, self->ability)];

        if (self->sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, self->sequencer, 3);
            self->sequencer = 0;
        }

        self->sequencer = battle_start_sequencer(self, (void*)battle_get_indexed_entry(record, 5));

        if (self->sequencer == 0)
        {
            battle_show_debug_text(new (64, D_3E1FC0) BattleDebugText, D_3E1FE0);
        }

        BattleGeneralAttack* attack = new (68, D_3E1FC0) BattleGeneralAttack;

        if (attack != 0)
        {
            attack->target = self->target;
            attack->attacker = self;
            static_cast<BattleEffectOwner&>(*attack).link_owner();
            s32 ability = self->ability;
            attack->attack_kind = 2;
            attack->attack_index = ability;
            attack->position = position = self->position;
            attack->rotation = rotation = self->rotation;
            attack->emitter_count = 9;
            s32 shape_source = battle_get_indexed_entry(record, 2);
            s32 shape_data = battle_copy_aligned(shape_source, battle_get_indexed_entry(record, 3) - shape_source);
            bool has_failed = 1;

            if (shape_data != 0)
            {
                if (attack->load((void*)battle_get_indexed_entry(record, 0), battle_get_indexed_entry(record, 1), shape_data, 1) & 0xFF)
                {
                    s32 slot;
                    void* effects = g_battle->app->effects;
                    slot = battle_add_effect((Battle243E90Object3*)effects, attack, 1, 2);

                    if (slot >= 0)
                    {
                        attack->pool = 2;
                        attack->slot = slot;
                        attack->hit_interval = 8.0f;
                        has_failed = 0;
                        add_attack_window((Battle3C8390Object2*)attack, 4, 21.0f, 41.0f);
                        s32 window = add_attack_window((Battle3C8390Object2*)attack, 8, 57.0f, 87.0f);
                        set_attack_window_knockback_resistance((IndexedRecordTableOwnertext_003C1A40*)attack, window, 0x20);
                        set_attack_window_sound((IndexedRecordTableOwnertext_003C1A40*)attack, window, 0x153);
                        self->ability_effect.pool = 2;
                        self->ability_effect.slot = slot;
                        self->ability_effect.serial = battle_get_effect_serial((Battle243E00Object2*)effects, 2, slot);
                    }
                }
            }

            if (has_failed)
            {
                attack->destroy();
                attack = 0;
                FlushCache(0);
            }
        }

        self->ability_effect.object = attack;

        if (attack == 0)
        {
            battle_show_debug_text(new (121, D_3E1FC0) BattleDebugText, D_3E2000);
        }

        break;
    default:
        if (battle_part_is_finished(&self->part_set))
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

/** When one strike of the blade reactor hits, and how often. */
struct BladeReactorTiming
{
    float start_frame;
    float end_frame;
    float hit_interval;
};

extern BladeReactorTiming D_3E1F30[];

/**
 * @brief Create the hit effect of one of the three strikes.
 * @param self Fayt.
 * @param strike Strike number from 0 to 2. The later two are placed behind the Bip01 node.
 */
void create_blade_reactor_attack(BattleFaytActor* self, s32 strike)
{
    float height;
    float distance;
    FieldVec4A position;
    FieldVec4A forward;
    FieldVec4A rotation;
    s32 second;
    s32 third;
    s32 first = strike * 3;
    second = first + 1;
    third = second + 1;
    position = self->position;

    if (strike != 0)
    {
        height = position.y;
        func_004E7600(&self->rotation, &forward);
        Battle2B2050Object* node = (Battle2B2050Object*)func_4A0B70((u32)self->model, D_3E2020);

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

    const BladeReactorTiming* row = &D_3E1F30[strike];
    float start_frame = row->start_frame;
    float end_frame = row->end_frame;
    float hit_interval = row->hit_interval;
    BattleGeneralAttack* attack = new (404, D_3E2030) BattleGeneralAttack;

    if (attack != 0)
    {
        attack->target = self->target;
        attack->attacker = self;
        static_cast<BattleEffectOwner&>(*attack).link_owner();
        s32 ability = self->ability;
        attack->attack_kind = 2;
        attack->attack_index = ability;
        attack->position = position;
        attack->rotation = rotation = self->rotation;
        attack->model->linked = self->model;
        BattleIndexedData* data = &self->ability_data[find_ability_slot(self, self->ability)];
        s32 shape_source = battle_get_indexed_entry(data, third);
        s32 shape_data = battle_copy_aligned(shape_source, battle_get_indexed_entry(data, third + 1) - shape_source);
        bool has_failed = 1;

        if (shape_data != 0)
        {
            if (attack->load((void*)battle_get_indexed_entry(data, first), battle_get_indexed_entry(data, second), shape_data, 1) & 0xFF)
            {
                s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, attack, 1, 4);

                if (slot >= 0)
                {
                    has_failed = 0;
                    attack->pool = 4;
                    attack->slot = slot;

                    if (strike != 0)
                    {
                        attack->shape_follows_node = 1;
                        attack->shape_node = (void*)func_4A0B70((u32)attack->model, D_3E2048);
                    }

                    attack->hit_interval = hit_interval;
                    add_attack_window((Battle3C8390Object2*)attack, 4, start_frame, end_frame);
                }
            }
        }

        if (has_failed)
        {
            attack->destroy();
            attack = 0;
            FlushCache(0);
        }
    }

    switch (strike)
    {
    case 0:
        if (attack == 0)
        {
            battle_show_debug_text(new (453, D_3E2030) BattleDebugText, D_3E2060);
        }

        break;
    case 1:
        if (attack == 0)
        {
            battle_show_debug_text(new (456, D_3E2030) BattleDebugText, D_3E2080);
        }

        break;
    default:
        if (attack == 0)
        {
            battle_show_debug_text(new (459, D_3E2030) BattleDebugText, D_3E20A0);
        }

        break;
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
        self->ability_active = 1;
        self->set_motion(find_ability_slot(self, (s32)self->ability) * 8 + 0xB8, 0.0f, 0, 0);
        self->action_step = 1;
        self->sequencer = 0;
        create_blade_reactor_attack(self, 0);
        void* record = &self->ability_data[find_ability_slot(self, (s32)self->ability)];

        if (self->sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, self->sequencer, 3);
            self->sequencer = 0;
        }

        void* last_sequencer = battle_start_sequencer(self, (void*)battle_get_indexed_entry((BattleIndexedData*)record, 0xB));

        if (last_sequencer == 0)
        {
            battle_show_debug_text(new (116, D_3E2030) BattleDebugText, D_3E20C0);
        }

        if (last_sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, last_sequencer, 300);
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

        float timer = self->unkcc0 + D_1B66B4;
        self->unkcc0 = timer;

        if (!(timer < wait_time))
        {
            if (self->action_counter2 != 0 && pay_skill_step_fury(self, 0x13, 0, 1) != 0)
            {
                skip_motion_movement((BattlePartSet*)self->part_set.parts);
                battle_set_part_frame((BattlePartSet*)((void*)self->part_set.parts), (float)97.0f);
                self->action_step = 5;
                self->action_counter2 = 0;
                self->action_counter3 = 0;
                create_blade_reactor_attack(self, 1);
                void* sequencer3 = battle_start_sequencer(
                    self,
                    (void*)battle_get_indexed_entry((BattleIndexedData*)((void*)(&self->ability_data[find_ability_slot(self, (s32)self->ability)])), 0xC));

                if (sequencer3 == 0)
                {
                    battle_show_debug_text(new (173, D_3E2030) BattleDebugText, D_3E20E0);
                }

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
            create_blade_reactor_attack(self, 1);
            void* sequencer4 = battle_start_sequencer(
                self, (void*)battle_get_indexed_entry((BattleIndexedData*)((void*)(&self->ability_data[find_ability_slot(self, (s32)self->ability)])), 0xC));

            if (sequencer4 == 0)
            {
                battle_show_debug_text(new (201, D_3E2030) BattleDebugText, D_3E20E0);
            }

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

        float timer2 = self->unkcc0 + D_1B66B4;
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

                if (sequencer5 == 0)
                {
                    battle_show_debug_text(new (275, D_3E2030) BattleDebugText, D_3E2100);
                }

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

            if (sequencer6 == 0)
            {
                battle_show_debug_text(new (299, D_3E2030) BattleDebugText, D_3E2100);
            }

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

        float timer3 = self->unkcc0 + D_1B66B4;
        self->unkcc0 = timer3;

        if (!(timer3 < last_wait_time))
        {
            skip_motion_movement((BattlePartSet*)self->part_set.parts);
            battle_set_part_frame((BattlePartSet*)((void*)self->part_set.parts), (float)158.0f);
            self->action_step = 10;
            create_blade_reactor_attack(self, 2);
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
