#include "overlays/3454-00/skills/mirage_blazing_cannon.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/battle_sequencer.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_element.h"
#include "overlays/3454-00/characters/character_element3.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/player_actions.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/general_attack_object.h"
#include "overlays/3454-00/effects/general_flight_object.h"
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3454-00/skills/mirage.h"
#include "overlays/3454-00/system/battle_setup.h"
#include "overlays/3454-00/battle_root_particle.h"

struct Battle2EB120Object
{
    u8 unk00[0x1F0];
    u8 unk1f0[168];
    s32 unk298;
    s32 unk29c;
    u8 unk2a0[0x1C0];
    FieldVec4A unk460;
};

/**
 * @brief Stop the shot where it is and hit an actor.
 * @param self Effect to work on.
 * @param origin Position the hit comes from.
 * @param point Position of the contact.
 * @param hit_actor Actor that was hit.
 */
void hit_actor_with_blazing_cannon(Battle2EB120Object* self, s32 origin, void* point, void* hit_actor)
{
    set_motion_repeat((BattlePartSet*)self->unk1f0, 0);
    ((BattleFlightState*)&self->unk460)->set_homing(0, 0, 0.0f);
    FieldVec4A velocity;
    clear_vector((LibVector4*)&velocity);
    self->unk460 = velocity;
    self->unk298 = 1;
    self->unk29c = 0;
    hit_actor_with_flight((Battle3C8990Object*)self, origin, (Battle3C8990Object2*)point, hit_actor);
}

struct Battle2EB1B0Object
{
    FieldVec4A unk00;
};

/**
 * @brief Show an effect during Blazing Cannon. The first one appears in front of Mirage, the later ones at the given position.
 * @param position Position of the effect.
 */
void BattleMirageActor::show_mirage_blazing_cannon_hit(Battle2EB1B0Object* position)
{
    if (g_battle->status->phase <= 5 && battle_get_part_frame(&part_set) < 120.0f && action_counter2 == 0)
    {
        BattleEffectSettings settings;
        settings.data = &ability_data[find_ability_slot(ability)];
        settings.model_entry = 7;
        settings.animation_entry = 8;
        FieldVec4A effect_position;

        if (action_counter3 != 0)
        {
            effect_position = position->unk00;
        }
        else
        {
            effect_position = this->position;
            FieldVec4A direction;
            ((FieldVec4B*)&rotation)->lib_quaternion_inverse_z_direction(&direction);
            effect_position.x += 60.0f * direction.x;
            effect_position.y -= 0.6f * height;
            effect_position.z += 60.0f * direction.z;
            action_counter3++;
        }

        settings.position = &effect_position;
        settings.rotation = &rotation;
        settings.attacker = this;
        settings.target = this;
        create_effect_from_settings(&settings);
        action_counter2 = 1;
    }
}

/**
 * @brief Stop Blazing Cannon early, end its particles and fade out its attack.
 */
void BattleMirageActor::stop_mirage_blazing_cannon()
{
    ability_active = 0;
    BattleSequencer* ending_sequencer = this->sequencer;

    if (ending_sequencer != 0)
    {
        ending_sequencer->signals[6] = 1;
    }

    BattleSequencer* sequencer = this->sequencer;

    release_sequencer(3);

    if (g_battle->status->phase <= 5)
    {
        BattleGeneralAttack* particles = skill_effect.object;

        if (particles != 0)
        {
            bool is_loaded = skill_effect.is_registered();

            if (is_loaded != 0)
            {
                particles->unk1dd = 1;
            }

            skill_effect.clear();
        }
    }
    else
    {
        skill_effect.object = 0;
    }

    if (g_battle->status->phase <= 5)
    {
        BattleEffect* attack = combo_attack.object;

        if (attack != 0)
        {
            bool is_attack_loaded = combo_attack.is_registered();

            if (is_attack_loaded != 0)
            {
                attack->is_fading = 1;
                attack->fade_rate = 0.035714287f;
            }

            combo_attack.clear();
        }
    }
    else
    {
        combo_attack.object = 0;
    }
}

class Battle2EB470Object11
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

    u8 unk04[0x4C];
    s32 unk50;
    u8 unk54[0xC];
    FieldVec4A unk60;
    u8 unk70[0x20];
    FieldVec4A unk90;
    u8 unka0[0x150];
    u8 unk1f0[40];
    LibTransform* unk218;
    LibTransform* unk21c;
    u8 unk220[0x350];
    u8 unk570;
    s8 unk571;
    u8 unk572;
    u8 unk573;
    u8 unk574[0x614];
    void* unkb88;
    u8 unkb8c[0x2C];
    BattleSequencer* unkbb8;
    u8 unkbbc[0x115];
    s8 unkcd1;
    u8 unkcd2[0xD];
    u8 unkcdf;
    u8 unkce0[0xC4];
    BattleIndexedData unkda4[1059];
    u8 unk2ebc[0x4];
    BattleRootParticle* unk2ec0;
    s16 unk2ec4;
    s16 unk2ec6;
    s32 unk2ec8;
    BattleActor* unk2ecc;
    u8 unk2ed0[0x8];
    BattleEffect* unk2ed8;
    s16 unk2edc;
    s16 unk2ede;
    s32 unk2ee0;
    u8 unk2ee4[0xC];
    FieldVec4A unk2ef0;
    float unk2f00;
    float unk2f04;
    float unk2f08;
    float unk2f0c;
};

/**
 * @brief Run Mirage's Blazing Cannon. She rushes at the target, and if she reaches an opponent she hits it several times and shoots from both hands. The shots
 * repeat for as long as the player chains it.
 * @param self Actor to work on.
 */
void update_mirage_blazing_cannon(Battle2EB470Object11* self)
{
    FieldVec4A first_direction;
    FieldVec4A first_velocity;
    FieldVec4A direction;
    FieldVec4A angles;
    FieldVec4A velocity;
    FieldVec4A next_position;
    FieldVec4A reach_position;
    FieldVec4A last_position;
    FieldVec4A zero_velocity;
    s32 turn_index;
    s32 move_index;
    LibTransform* hand_node;

    switch (self->unk570)
    {
    case 0:
        self->unkcd1 = 1;
        self->func_slot20(((BattlePlayerActor*)self)->find_ability_slot((s32)self->unkcdf) * 8 + 0xB8, 0.0f, 0, 0);
        set_motion_hold((BattlePartSet*)self->unk1f0, (u8)1);
        self->unk570++;
        ((BattleActor*)self)->release_sequencer(3);

        self->unkbb8 = (BattleSequencer*)(s32)battle_start_sequencer(
            self,
            (void*)battle_get_indexed_entry((BattleIndexedData*)(&self->unkda4[((BattlePlayerActor*)self)->find_ability_slot((s32)self->unkcdf)]), (s32)0xB));
        break;
    case 1:
        if (is_motion_held((BattlePartSet*)self->unk1f0) != 0)
        {
            BattleRootParticle* particle_memory = new (0) BattleRootParticle;

            BattleRootParticle* particles = particle_memory;

            if (particles != 0)
            {
                bool has_failed = 1;
                u8 is_particle_loaded = particles->load(
                    (void*)(battle_get_indexed_entry((BattleIndexedData*)(&self->unkda4[((BattlePlayerActor*)self)->find_ability_slot((s32)self->unkcdf)]), (s32)6)), 0,
                    0);

                if (is_particle_loaded)
                {
                    BattleEffectManager* effects = g_battle->app->effects;
                    s32 particle_slot = effects->add(particles, (s32)1, (s32)2);

                    if (particle_slot >= 0)
                    {
                        particles->pool = 2;
                        particles->slot = particle_slot;
                        has_failed = 0;
                        self->unk2ec6 = 2;
                        self->unk2ec4 = particle_slot;
                        self->unk2ec8 = effects->get_serial((s32)2, particle_slot);
                    }
                }

                if (has_failed)
                {
                    particles->destroy();
                    particles = 0;
                    FlushCache(0);
                }
            }

            self->unk2ec0 = particles;
            skip_motion_movement((BattlePartSet*)self->unk1f0);
            battle_set_part_frame((BattlePartSet*)self->unk1f0, (float)52.0f);
            set_motion_hold((BattlePartSet*)self->unk1f0, (u8)0);
            resume_motion((BattlePartSet*)self->unk1f0);
            set_motion_repeat((BattlePartSet*)self->unk1f0, (u8)1);
            self->unk2f00 = 30.0f;
            self->unk2f04 = 0.08726646f;
            self->unk2f08 = 0.0f;
            ((FieldVec4B*)&self->unk90)->lib_quaternion_inverse_z_direction(&first_direction);
            vu0_scale_xyz(&first_velocity, &first_direction, 30.0f);
            knock_back_actor((BattleActor*)self, (Battle2928D0Object3*)&first_velocity, (s32)0, (s32)1);
            self->unk2ef0 = self->unk60;
            self->unk570++;
        }

        break;
    case 2:
        float speed = self->unk2f00;
        speed += 0.5f * g_frame_ticks;
        speed = ee_min(speed, 40.0f);
        self->unk2f00 = speed;
        float turn_angle = self->unk2f04;
        turn_angle += 0.004363323f * g_frame_ticks;
        turn_angle = ee_min(turn_angle, 0.43633232f);
        self->unk2f04 = turn_angle;
        ((FieldVec4B*)&self->unk90)->lib_quaternion_inverse_z_direction(&direction);
        turn_direction_by_yaw_pitch(&self->unk60, (void*)((s32)self->unkb88 + 0x60), (FieldVec4A*)&direction, turn_angle, (float)0.0f);
        clear_vector((LibVector4*)&angles);
        lib_direction_angles_xz((LibVector4*)&angles, (const LibVector4*)&direction, 0.0f);
        lib_quaternion_from_euler((FieldVec4B*)&self->unk90, (const float*)&angles);
        vu0_scale_xyz(&velocity, &direction, speed);
        knock_back_actor((BattleActor*)self, (Battle2928D0Object3*)&velocity, (s32)0, (s32)1);
        BattleRootParticle* trail_particles = self->unk2ec0;

        if (trail_particles != 0)
        {
            bool is_loaded = g_battle->app->effects->is_loaded((s32)self->unk2ec6, (s32)self->unk2ec4, self->unk2ec8);

            if (is_loaded)
            {
                trail_particles->queue_particle_request((const FieldVec4A*)((s32)&self->unk60), 3);
            }
        }

        bool ends_rush = 0;
        reach_position = self->unk60;
        next_position = reach_position;
        reach_position.x += 150.0f * direction.x;
        reach_position.z += 150.0f * direction.z;
        bool has_hit = 0;

        if (((BattleActor*)self->unkb88)->is_down() || is_out_of_battle((const BattleObjectB84*)self->unkb88))
        {
            ends_rush = 1;
        }
        else
        {
            BattleCharacterManager* characters = (BattleCharacterManager*)g_battle->app->characters;
            s32 side = battle_get_side((BattleActor*)self->unkb88, self) & 0xFF;
            s32 actor_index = 0;

            while (actor_index < 0xB)
            {
                void* actor = (void*)(int)characters->actors[actor_index];

                if (actor != 0 && (side & 0xFF) == (battle_get_side((BattleActor*)actor, self) & 0xFF) && !((BattleActor*)actor)->is_down() &&
                    !is_out_of_battle((const BattleObjectB84*)actor) && is_actor_in_range(&reach_position, (BattleActor*)((s32)actor), 120.0f) != 0)
                {
                    self->unk2ecc = (BattleActor*)actor;
                    has_hit = ends_rush = 1;
                    break;
                }

                actor_index++;
            }

            if (!ends_rush)
            {
                last_position = self->unk2ef0;
                next_position.x += direction.x * speed;
                next_position.z += direction.z * speed;
                self->unk2ef0 = next_position;

                if (vector_distance(&last_position, &next_position) < 15.0f)
                {
                    ends_rush = 1;
                }
            }

            if (!ends_rush)
            {
                float rush_time = self->unk2f08 + g_frame_ticks;
                self->unk2f08 = rush_time;

                if (!(rush_time < 120.0f))
                {
                    ends_rush = 1;
                }
            }
        }

        if (ends_rush)
        {
            clear_vector((LibVector4*)&zero_velocity);
            knock_back_actor((BattleActor*)self, (Battle2928D0Object3*)&zero_velocity, (s32)0, (s32)1);
            skip_motion_movement((BattlePartSet*)self->unk1f0);
            set_motion_repeat((BattlePartSet*)self->unk1f0, (u8)0);

            if (has_hit)
            {
                if (g_battle->status->phase <= 5)
                {
                    BattleRootParticle* ended_particles = self->unk2ec0;

                    if (ended_particles != 0)
                    {
                        bool is_still_loaded =
                            g_battle->app->effects->is_loaded((s32)self->unk2ec6, (s32)self->unk2ec4, self->unk2ec8);

                        if (is_still_loaded)
                        {
                            ended_particles->is_finished = 1;
                        }

                        self->unk2ec0 = 0;
                        self->unk2ec6 = -1;
                        self->unk2ec4 = -1;
                        self->unk2ec8 = -1;
                    }
                }
                else
                {
                    self->unk2ec0 = 0;
                }

                battle_set_part_frame((BattlePartSet*)self->unk1f0, (float)54.0f);
                ((BattleActor*)self)->release_sequencer(20);

                self->unkbb8 = (BattleSequencer*)(s32)battle_start_sequencer(
                    self, (void*)battle_get_indexed_entry((BattleIndexedData*)(&self->unkda4[((BattlePlayerActor*)self)->find_ability_slot((s32)self->unkcdf)]),
                                                          (s32)0xC));
                BattleAttackSettings attack_settings;
                BattleIndexedData* attack_data = &self->unkda4[((BattlePlayerActor*)self)->find_ability_slot((s32)self->unkcdf)];
                attack_settings.model_entry = 0;
                attack_settings.animation_entry = 2;
                attack_settings.data = attack_data;
                attack_settings.shape_entry = 1;
                attack_settings.position = &self->unk60;
                attack_settings.rotation = &self->unk90;
                s32 owner = self->unk50;
                attack_settings.parent = (BattleScene*)owner;
                attack_settings.emitter_count = 5;
                attack_settings.attacker = (BattleActor*)self;
                attack_settings.target = self->unk2ecc;
                attack_settings.attack_kind = 2;
                attack_settings.attack_index = self->unkcdf;
                attack_settings.hit_interval = 10.0f;
                BattleGeneralAttack* attack = create_attack_from_settings(&attack_settings);

                if (attack != 0)
                {
                    attack->power_rate = from_sixteenths(self->func_slotC8());
                    attack->shape_follows_node = 1;
                    attack->shape_node = (void*)lib_find_named_entry(attack->model, (const char*)D_3E05D0);
                    s32 first_window = attack->add_window((s8)4, (float)16.0f, (float)21.0f);
                    s32 second_window = attack->add_window((s8)4, (float)51.0f, (float)60.0f);
                    s32 third_window = attack->add_window((s8)4, (float)94.0f, (float)102.0f);
                    s32 fourth_window = attack->add_window((s8)4, (float)192.0f, (float)201.0f);
                    s32 last_window = attack->add_window((s8)4, (float)233.0f, (float)251.0f);
                    attack->set_window_sound(first_window, (u32)0x17E);
                    attack->set_window_sound(second_window, (u32)0x180);
                    attack->set_window_sound(third_window, (u32)0x17D);
                    attack->set_window_sound(fourth_window, (u32)0x17D);
                    attack->set_window_sound(last_window, (u32)0x17E);
                    attack->set_window_knockback(first_window, (float)55.0f, (float)0.0f);
                    attack->set_window_knockback(second_window, (float)0.0f, (float)83.0f);
                    attack->set_window_knockback(third_window, (float)0.0f, (float)56.0f);
                    attack->set_window_knockback(fourth_window, (float)0.0f, (float)36.0f);
                    attack->set_window_knockback(last_window, (float)60.0f, (float)25.0f);
                    attack->set_windows_down_chance(second_window, last_window, 0xFF);
                    self->unk2ede = attack_settings.pool;
                    self->unk2edc = attack_settings.slot;
                    self->unk2ee0 = attack_settings.serial;
                }

                self->unk2ed8 = attack;
            }
            else
            {
                ((BattleMirageActor*)self)->stop_mirage_blazing_cannon();
                battle_actor_set_state((Battle2A0720Object4*)self, (u8)0);
            }

            self->unk570++;
            self->unk571 = 0;
            self->unk572 = 0;
            return;
        }

        break;
    case 0xB:
    case 7:
    case 5:
    case 3:
        self->unk571 = 0;
        u8 turn_step = self->unk570;

        if (turn_step <= 7)
        {
            turn_index = (turn_step - 3) >> 1;
        }
        else
        {
            turn_index = 4;
        }

        const Battle2B2050Object2* turn = &D_3E01F0[turn_index];

        if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < turn->unk00))
        {
            ((BattleActor*)self)->turn_to_actor(self->unk2ecc, (float)turn->unk04);
            self->unk570++;
            return;
        }

        break;
    case 0xC:
    case 8:
    case 6:
    case 4:
        self->unk571 = 0;
        u8 move_step = self->unk570;

        if (move_step <= 8)
        {
            move_index = (move_step - 4) >> 1;
        }
        else
        {
            move_index = 4;
        }

        const Battle2B2050Object2* move = &D_3E01F0[move_index];

        if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < move->unk08))
        {
            BattleEffect* moved_attack = self->unk2ed8;

            if (moved_attack != 0)
            {
                FieldVec4A attack_direction;
                ((FieldVec4B*)&self->unk90)->lib_quaternion_inverse_z_direction(&attack_direction);
                vu0_move_against_xyz(&moved_attack->position, &self->unk60, &attack_direction, move->unk0c);
                const FieldVec4A* rotation = &self->unk90;
                moved_attack->rotation = *rotation;
            }

            self->unk570++;
            return;
        }

        break;
    case 9:
        if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < 181.0f))
        {
            set_motion_hold((BattlePartSet*)self->unk1f0, (u8)1);
            ((BattleActor*)self)->release_sequencer(20);

            if (g_battle->status->phase == 4)
            {
                self->unkbb8 = (BattleSequencer*)(s32)battle_start_sequencer(
                    self, (void*)battle_get_indexed_entry((BattleIndexedData*)(&self->unkda4[((BattlePlayerActor*)self)->find_ability_slot((s32)self->unkcdf)]),
                                                          (s32)0xD));
            }

            const Battle2B2050Object2* entry = &D_3E0220[0];
            ((BattleActor*)self)->turn_to_actor(self->unk2ecc, (float)entry->unk04);
            self->unk572 = 0;
            self->unk2f0c = entry->unk08 - entry->unk00;
            self->unk573 = 0;
            self->unk570++;
            return;
        }

        break;
    case 10:
        if (self->unk573 == 0 && ((BattlePlayerActor*)self)->check_chain_input((s32)0x17, (s32)0, (u32)-1) != 0)
        {
            self->unk573 = 1;
        }

        switch (self->unk572)
        {
        case 0:
            float move_delay = self->unk2f0c - g_frame_ticks;
            self->unk2f0c = move_delay;

            if (move_delay <= 0.0f)
            {
                BattleEffect* loop_attack = self->unk2ed8;

                if (loop_attack != 0)
                {
                    bool is_attack_loaded =
                        g_battle->app->effects->is_loaded((s32)self->unk2ede, (s32)self->unk2edc, self->unk2ee0);

                    if (is_attack_loaded)
                    {
                        const Battle2B2050Object2* entry = &D_3E0220[0];
                        FieldVec4A loop_direction;
                        ((FieldVec4B*)&self->unk90)->lib_quaternion_inverse_z_direction(&loop_direction);
                        vu0_move_against_xyz(&loop_attack->position, &self->unk60, &loop_direction, entry->unk0c);
                        const FieldVec4A* rotation = &self->unk90;
                        loop_attack->rotation = *rotation;
                    }
                }

                self->unk572++;
            }

            break;
        case 1:
        case 2:
            if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < D_3E023C[self->unk572]))
            {
                BattleBlazingCannonShot* shot = new (0) BattleBlazingCannonShot;

                if (shot != 0)
                {
                    shot->set_actors(self->unk2ecc, self);
                    s32 ability = self->unkcdf;
                    shot->set_attack(2, ability);
                    FieldVec4A homing;
                    homing.x = 0.017453292f;
                    homing.z = 0.017453292f;
                    FieldVec4A shot_velocity;
                    shot_velocity.x = 40.0f;
                    shot_velocity.z = 40.0f;
                    homing.y = 0.0f;
                    homing.w = 0.0f;
                    shot_velocity.y = 0.0f;
                    shot_velocity.w = 0.0f;
                    shot->set_homing(2, &homing, 30.0f);
                    shot->speed = shot_velocity;
                    shot->end_mode = 1;
                    shot->end_limit = 500.0f;
                    shot->deletes_itself = 1;

                    if (self->unk572 == 1)
                    {
                        hand_node = self->unk21c;
                    }
                    else
                    {
                        hand_node = self->unk218;
                    }

                    if (hand_node->matrix_ready == 0)
                    {
                        hand_node->update_transform_matrix();
                    }

                    FieldVec4A shot_position;
                    shot_position.x = hand_node->transform.m[0][3];
                    shot_position.y = hand_node->transform.m[1][3];
                    shot_position.z = hand_node->transform.m[2][3];
                    shot_position.w = 1.0f;
                    shot->position = shot_position;
                    FieldVec4A shot_direction;
                    ((FieldVec4B*)&self->unk90)->lib_quaternion_inverse_z_direction(&shot_direction);
                    shot_direction.y = -1.1f;
                    lib_normalize_vector3((float*)&shot_direction);
                    shot->direction = shot_direction;
                    shot->takes_rotation_direction = 0;
                    FieldVec4A shot_angles;
                    clear_vector((LibVector4*)&shot_angles);
                    lib_direction_angles_xz((LibVector4*)&shot_angles, (const LibVector4*)&shot_direction, 0.0f);
                    lib_quaternion_from_euler((FieldVec4B*)&shot->rotation, (const float*)&shot_angles);
                    void* shot_data = &self->unkda4[((BattlePlayerActor*)self)->find_ability_slot((s32)self->unkcdf)];
                    s32 shape_data = battle_get_indexed_entry((BattleIndexedData*)shot_data, (s32)4);
                    shape_data = battle_copy_aligned(shape_data, battle_get_indexed_entry((BattleIndexedData*)shot_data, (s32)5) - shape_data);
                    bool is_shot_unused = 1;

                    if (shape_data != 0)
                    {
                        if (shot->load((void*)battle_get_indexed_entry((BattleIndexedData*)shot_data, (s32)3),
                                              battle_get_indexed_entry((BattleIndexedData*)shot_data, (s32)5), shape_data, 1) &
                            0xFF)
                        {
                            s32 shot_slot = g_battle->app->effects->add(shot, (s32)1, (s32)2);

                            if (shot_slot >= 0)
                            {
                                shot->hit_mode = 1;
                                shot->pool = 2;
                                shot->slot = shot_slot;
                                set_motion_repeat(&shot->part_set, (u8)1);
                                shot->ends_at_hit = 0;
                                shot->hit_override.sound = 0x17D;
                                is_shot_unused = 0;
                                shot->hit_override_flags |= HIT_OVERRIDES_SOUND;
                                shot->hit_override.knockback_forward = 0.0f;
                                shot->hit_override.knockback_up = 36.0f;
                                shot->hit_override_flags |= HIT_OVERRIDES_KNOCKBACK;
                                shot->hit_override.down_chance = 0xFF;
                                shot->hit_override_flags |= HIT_OVERRIDES_DOWN_CHANCE;
                            }
                        }
                    }

                    if (is_shot_unused)
                    {
                        shot->destroy();
                        FlushCache(0);
                    }
                }

                self->unk572++;
            }

            break;
        }

        if (is_motion_held((BattlePartSet*)self->unk1f0) != 0)
        {
            BattleEffect* held_attack = self->unk2ed8;

            if (held_attack != 0)
            {
                bool is_held_attack_loaded =
                    g_battle->app->effects->is_loaded((s32)self->unk2ede, (s32)self->unk2edc, self->unk2ee0);

                if (!is_held_attack_loaded)
                {
                    self->unk2ed8 = 0;
                    held_attack = 0;
                }
            }

            bool ends_loop = 1;

            if (g_battle->status->phase <= 5 && self->unk573 != 0 && ((BattlePlayerActor*)self)->pay_skill_step_fury(0x17, 0, 1) != 0)
            {
                battle_set_part_frame((BattlePartSet*)self->unk1f0, (float)181.0f);

                if (held_attack != 0)
                {
                    battle_set_part_frame((BattlePartSet*)&held_attack->part_set, (float)127.0f);
                }

                const Battle2B2050Object2* entry = &D_3E0220[0];
                ((BattleActor*)self)->turn_to_actor(self->unk2ecc, (float)entry->unk04);
                self->unk572 = 0;
                ends_loop = 0;
                self->unk2f0c = entry->unk08 - entry->unk00;
                self->unk573 = 0;
            }

            if (ends_loop)
            {
                battle_set_part_frame((BattlePartSet*)self->unk1f0, (float)236.0f);

                if (held_attack != 0)
                {
                    battle_set_part_frame((BattlePartSet*)&held_attack->part_set, (float)182.0f);
                }

                set_motion_hold((BattlePartSet*)self->unk1f0, (u8)0);
                BattleSequencer* loop_sequencer = self->unkbb8;

                if (loop_sequencer != 0)
                {
                    loop_sequencer->signals[6] = 1;
                }

                ((BattleActor*)self)->release_sequencer(20);

                if (g_battle->status->phase == 4)
                {
                    self->unkbb8 = (BattleSequencer*)(s32)battle_start_sequencer(
                        self, (void*)battle_get_indexed_entry(
                                  (BattleIndexedData*)(&self->unkda4[((BattlePlayerActor*)self)->find_ability_slot((s32)self->unkcdf)]), (s32)0xE));
                }

                self->unk570++;
            }

            resume_motion((BattlePartSet*)self->unk1f0);
            return;
        }

        break;
    default:
        if (battle_part_is_finished((BattlePartSet*)self->unk1f0))
        {
            self->unkcd1 = 0;
            self->unk2ec0 = 0;
            battle_actor_set_state((Battle2A0720Object4*)self, (u8)0);
            ((BattleActor*)self)->release_sequencer(3);
        }

        break;
    }
}
