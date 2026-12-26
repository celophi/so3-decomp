#include "overlays/3454-00/skills/adray.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_records.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_flight.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/battle_magic_manager.h"
#include "overlays/3454-00/characters/player_actions.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/effect_owner.h"
#include "overlays/3454-00/effects/general_attack_object.h"
#include "overlays/3454-00/effects/general_flight_object.h"
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3454-00/skills/adray_chaos_tide.h"
#include "overlays/3454-00/skills/adray_emotion_torrent.h"
#include "overlays/3454-00/skills/adray_sea_gate.h"
#include "overlays/3454-00/skills/adray_shot.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/skills/adray_titan_fist.h"
#include "overlays/3454-00/system/battle_setup.h"

class BattleAdrayCharge;
class BattleAdrayShot;

/**
 * @brief Run Adray's cast of a spell. His motion loops until the spell is finished.
 */
void BattleAdrayActor::update_adray_spell()
{
    s32 marker;

    switch (action_step)
    {
    case 0:
        ability_active = 1;
        set_motion(80, 0.0f, 0, 0);
        set_motion_repeat(&part_set, 0);
        action_step++;
        break;
    case 1:
        if (!(battle_get_part_frame(&part_set) < 59.0f))
        {
            turn_to_actor(target, 0.2f);
            action_step++;
        }

        break;
    case 2:
        if (get_motion_marker(&part_set, (float*)&marker))
        {
            action_step++;
            set_motion_repeat(&part_set, 1);
            BattleIndexedData* skill_data = &ability_data[find_ability_slot(ability)];
            s32 started_slot = g_battle->app->magic->start_on_target(ability, this, target, skill_data->block, 0);

            if (started_slot >= 0)
            {
                action_counter2 = started_slot;
                return;
            }

            action_counter2 = 0xFF;
            return;
        }

        break;
    case 3:
        s32 magic_slot = action_counter2;

        if (magic_slot != 0xFF)
        {
            if (g_battle->app->magic->is_slot_finished(magic_slot) != 0)
            {
                g_battle->app->magic->release_slot(magic_slot);
                set_motion_repeat(&part_set, 0);
                action_step++;
                return;
            }
        }
        else
        {
            set_motion_repeat(&part_set, 0);
            action_step++;
            return;
        }

        break;
    default:
        if (battle_part_is_finished(&part_set))
        {
            ability_active = 0;
            battle_actor_set_state((Battle2A0720Object4*)this, 0);
        }

        break;
    }
}

struct Battle2F1B10Object3
{
    u8 unk00[0xC];
};

/**
 * @brief Run Adray's attack 13, which hits the ground in front of him.
 */
void BattleAdrayActor::update_adray_dash_attack()
{
    s32 marker;
    Battle2F1B10Object3 resource;

    if (can_cancel != 0)
    {
        if (check_ability_cancel((Battle278710Object4*)this, 0))
        {
            return;
        }
    }

    switch (action_step)
    {
    case 0:
        if (get_motion_marker(&part_set, (float*)&marker))
        {
            action_step++;
            BattleAttackSettings settings;
            set_indexed_data((CachedDescriptorF2520*)&resource, (BattleIndexedDataBlock*)g_battle->app->characters->files[battle_slot]);
            settings.data = (BattleIndexedData*)&resource;
            settings.model_entry = 38;
            settings.animation_entry = 40;
            settings.shape_entry = 39;
            FieldVec4A direction;
            ((FieldVec4B*)&sound_emitter->orientation)->lib_quaternion_inverse_z_direction(&direction);
            FieldVec4A position;
            vu0_move_along_xyz(&position, (u8*)&this->position, &direction, 80.0f);
            float ground_height = get_ground_height(&position);
            settings.attacker = this;
            settings.position = &position;
            position.y = ground_height;
            settings.rotation = &rotation;
            settings.emitter_count = 9;
            settings.target = target;
            settings.attack_kind = 1;
            settings.attack_index = action;
            settings.hit_interval = 60.0f;
            BattleGeneralAttack* attack = create_attack_from_settings(&settings);

            if (attack != 0)
            {
                attack->add_window(4, 5.0f, 33.0f);
                attack->add_window(8, 14.0f, 33.0f);
                resident_sound_play_at(g_sound, 440, sound_emitter, 0, 0, 0x7F, 0);
            }
        }

        break;
    default:
        break;
    }
}

struct Battle2F1CE0Object6
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x20];
    FieldVec4A unk90;
    u8 unka0[0x150];
    u8 unk1f0[872];
    u8 unk558;
    u8 unk559[0x8];
    u8 unk561;
    u8 unk562[0xE];
    u8 unk570;
    u8 unk571[0x617];
    s32 unkb88;
    u8 unkb8c[0x2364];
    BattleAdrayCharge* unk2ef0;
    s16 unk2ef4;
    s16 unk2ef6;
    s32 unk2ef8;
    BattleAdrayShot* unk2efc;
    s16 unk2f00;
    s16 unk2f02;
    s32 unk2f04;
};

struct Battle2F1CE0Object8
{
    u8 unk00[0x8];
};

struct Battle2F1CE0Object9
{
    u8 unk00[0x8];
};

/**
 * @brief Run Adray's charged shot: create the charge and the shot that starts from it.
 * @param self Actor to work on.
 */
void update_adray_charged_shot_attack(Battle2F1CE0Object6* self)
{
    BattleAdrayCharge* charge;
    BattleAdrayShot* shot;
    s32 shot_slot;
    BattleEffectManager* effects;
    bool is_shot_unused;
    s32 shape_start;
    BattleEffectManager* shot_effects;
    bool has_failed;
    LibTransform* ball_node;
    FieldVec4A position;
    BattleAdrayCharge* new_charge;
    s32 charge_slot;
    BattleAdrayShot* new_shot;
    s32 shape_data;

    Battle2F1CE0Object8 resource;
    Battle2F1CE0Object9 shot_resource;
    FieldVec4A velocity;
    FieldVec4A ball_position;

    switch (self->unk570)
    {
    case 0:
        new_charge = new (0) BattleAdrayCharge;
        charge = new_charge;

        if (charge != 0)
        {
            charge->set_actors(self, self);
            position = self->unk60;
            charge->position = position;
            charge->rotation = self->unk90;
            set_indexed_data((CachedDescriptorF2520*)&resource, (BattleIndexedDataBlock*)(void*)g_battle->app->characters->files[self->unk558]);
            has_failed = 1;

            if (charge->load((void*)battle_get_indexed_entry((BattleIndexedData*)&resource, (s32)0x21),
                                    battle_get_indexed_entry((BattleIndexedData*)&resource, (s32)0x22), 0, 0) &
                0xFF)
            {
                effects = g_battle->app->effects;
                charge_slot = effects->add(charge, 1, 2);

                if (charge_slot >= 0)
                {
                    charge->ends_itself = 1;
                    has_failed = 0;
                    charge->end_mode = 3;
                    charge->end_limit = 0;
                    charge->pool = 2;
                    charge->slot = charge_slot;
                    self->unk2ef6 = 2;
                    self->unk2ef4 = charge_slot;
                    self->unk2ef8 = effects->get_serial((s32)2, charge_slot);
                }
            }

            if (has_failed)
            {
                charge->destroy();
                charge = 0;
                FlushCache(0);
            }
        }

        self->unk2ef0 = charge;

        if (charge != 0)
        {
            new_shot = new (0) BattleAdrayShot;
            shot = new_shot;

            if (shot != 0)
            {
                shot->set_actors((void*)self->unkb88, self);
                s32 action = self->unk561;
                shot->set_attack(1, action);
                shot->set_homing(0, 0, 0.0f);
                clear_vector((LibVector4*)&velocity);
                shot->speed = velocity;
                shot->end_mode = 1;
                shot->end_limit = 850.0f;
                shot->deletes_itself = 1;
                ball_node = (LibTransform*)charge->ball_node;

                if (ball_node->matrix_ready == 0)
                {
                    ball_node->update_transform_matrix();
                }

                ball_position.x = ball_node->transform.m[0][3];
                ball_position.y = ball_node->transform.m[1][3];
                ball_position.z = ball_node->transform.m[2][3];
                ball_position.w = 1.0f;
                shot->position = ball_position;
                shot->rotation = self->unk90;
                set_indexed_data((CachedDescriptorF2520*)&shot_resource, (BattleIndexedDataBlock*)(void*)g_battle->app->characters->files[self->unk558]);
                shape_start = battle_get_indexed_entry((BattleIndexedData*)&shot_resource, (s32)0x24);
                shape_data = battle_copy_aligned(shape_start, battle_get_indexed_entry((BattleIndexedData*)&shot_resource, (s32)0x25) - shape_start);
                is_shot_unused = 1;

                if (shape_data != 0)
                {
                    if (shot->load((void*)battle_get_indexed_entry((BattleIndexedData*)&shot_resource, (s32)0x23),
                                          battle_get_indexed_entry((BattleIndexedData*)&shot_resource, (s32)0x25), shape_data, 1) &
                        0xFF)
                    {
                        shot_effects = g_battle->app->effects;
                        shot_slot = shot_effects->add(shot, 1, 2);

                        if (shot_slot >= 0)
                        {
                            s32 id = self->unk2ef8;
                            s32 slot = self->unk2ef4;
                            s32 kind = self->unk2ef6;
                            shot->charge = charge;
                            shot->charge_pool = kind;
                            shot->charge_slot = slot;
                            shot->charge_serial = id;
                            shot->hit_target_flags = 7;
                            shot->hit_mode = 1;
                            shot->pool = 2;
                            shot->slot = shot_slot;
                            set_hit_flash((BattleEffectOwner*)&shot->pool, (s8)0x26, (Battle3B4160Object2*)0);
                            shot->can_hit = 0;
                            shot->ends_at_hit = 0;
                            self->unk2f02 = 2;
                            is_shot_unused = 0;
                            self->unk2f00 = shot_slot;
                            self->unk2f04 = shot_effects->get_serial((s32)2, shot_slot);
                        }
                    }
                }

                if (is_shot_unused)
                {
                    shot->destroy();
                    shot = 0;
                    FlushCache(0);
                }
            }

            self->unk2efc = shot;
        }

        self->unk570++;
        break;
    case 1:
        if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < 77.0f))
        {
            self->unk2efc = 0;
            self->unk570++;
        }

        break;
    }
}

struct Battle2F21C0Object6
{
    u8 unk00[0x58];
    LibTransform* unk58;
    u8 unk5c[0x4];
    u8 unk60[48];
    u8 unk90[352];
    u8 unk1f0[116];
    LibTransform* unk264;
    u8 unk268[0x2F0];
    u8 unk558;
    u8 unk559[0x8];
    u8 unk561;
    u8 unk562[0xE];
    u8 unk570;
    u8 unk571[0x617];
    BattleActor* unkb88;
    u8 unkb8c[0x2364];
    Battle2CC6B0Object2* unk2ef0;
    s16 unk2ef4;
    s16 unk2ef6;
    s32 unk2ef8;
};

struct Battle2F21C0Object7
{
    u8 unk00[0xC];
};

struct Battle2F21C0Object8
{
    u8 unk00[0x8];
};

/**
 * @brief Run Adray's shot: an effect while he prepares, then a shot that flies straight at the target.
 * @param self Actor to work on.
 */
void update_adray_shot_attack(Battle2F21C0Object6* self)
{
    s32 marker;
    Battle2F21C0Object7 resource;
    Battle2F21C0Object8 shot_resource;

    switch (self->unk570)
    {
    case 0:
    {
        set_indexed_data((CachedDescriptorF2520*)&resource, (BattleIndexedDataBlock*)(void*)g_battle->app->characters->files[self->unk558]);
        BattleEffectSettings settings;
        settings.data = (BattleIndexedData*)&resource;
        settings.model_entry = 28;
        settings.animation_entry = 29;
        settings.position = (FieldVec4A*)self->unk60;
        settings.rotation = (FieldVec4A*)self->unk90;
        settings.attacker = (BattleActor*)self;
        settings.target = (BattleActor*)self;
        Battle2CC6B0Object2* effect = (Battle2CC6B0Object2*)create_effect_from_settings(&settings);

        if (effect != 0)
        {
            effect->unk3a5 = 0;
            effect->unk3a6 = 1;
            effect->unk3a7 = 0;
            self->unk2ef6 = settings.pool;
            self->unk2ef4 = settings.slot;
            self->unk2ef8 = settings.serial;
        }

        self->unk2ef0 = effect;
        self->unk570++;
        break;
    }
    case 1:
        if (get_motion_marker((BattlePartSet*)self->unk1f0, (float*)&marker))
        {
            BattleGeneralFlight* shot = (BattleGeneralFlight*)new (0) BattleGeneralFlight;

            if (shot != 0)
            {
                shot->set_actors((void*)self->unkb88, self);
                s32 action = self->unk561;
                shot->set_attack(1, action);
                shot->set_homing(0, 0, 0.0f);
                FieldVec4A velocity;
                velocity.y = 0.0f;
                velocity.x = 40.0f;
                velocity.z = 40.0f;
                velocity.w = 0.0f;
                shot->speed = velocity;
                shot->end_mode = 1;
                shot->end_limit = 850.0f;
                shot->deletes_itself = 1;
                LibTransform* hand_node = self->unk264;

                if (hand_node->matrix_ready == 0)
                {
                    hand_node->update_transform_matrix();
                }

                FieldVec4A position;
                position.x = hand_node->transform.m[0][3];
                position.y = hand_node->transform.m[1][3];
                position.z = hand_node->transform.m[2][3];
                position.w = 1.0f;
                FieldVec4A direction;
                ((FieldVec4B*)self->unk90)->lib_quaternion_inverse_z_direction(&direction);
                position.x += 30.0f * direction.x;
                position.z += 30.0f * direction.z;
                shot->position = position;
                FieldVec4A target_position;
                target_position = self->unkb88->position;
                target_position.y -= 0.5f * self->unkb88->height;
                turn_direction_by_yaw_pitch(&position, &target_position, (FieldVec4A*)&direction, (float)0.0f, (float)0.20943952f);
                shot->direction = direction;
                shot->takes_rotation_direction = 0;
                FieldVec4A angles;
                clear_vector((LibVector4*)&angles);
                lib_direction_angles_xz((LibVector4*)&angles, (const LibVector4*)&direction, 0.0f);
                lib_quaternion_from_euler((FieldVec4B*)&shot->rotation, (const float*)&angles);
                set_indexed_data((CachedDescriptorF2520*)&shot_resource, (BattleIndexedDataBlock*)(void*)g_battle->app->characters->files[self->unk558]);
                s32 shape_start = battle_get_indexed_entry((BattleIndexedData*)&shot_resource, (s32)0x1F);
                s32 shape_data = battle_copy_aligned(shape_start, battle_get_indexed_entry((BattleIndexedData*)&shot_resource, (s32)0x20) - shape_start);
                bool has_failed = 1;

                if (shape_data != 0)
                {
                    if (shot->load((void*)battle_get_indexed_entry((BattleIndexedData*)&shot_resource, (s32)30),
                                          battle_get_indexed_entry((BattleIndexedData*)&shot_resource, (s32)0x20), shape_data, 1) &
                        0xFF)
                    {
                        s32 slot = g_battle->app->effects->add(shot, 1, 2);

                        if (slot >= 0)
                        {
                            shot->hit_mode = 1;
                            shot->pool = 2;
                            shot->slot = slot;
                            set_hit_flash((BattleEffectOwner*)&shot->pool, (s8)20, (Battle3B4160Object2*)0);
                            has_failed = 0;
                            resident_sound_play_at(g_sound, 530, self->unk58, 0, 0, 0x7F, 0x1F40);
                        }
                    }
                }

                if (has_failed)
                {
                    shot->destroy();
                    FlushCache(0);
                }
            }

            self->unk2ef0 = 0;
            self->unk570++;
        }

        break;
    }
}

/** @brief Run Adray's normal attacks by action number. */
void BattleAdrayActor::update_attack()
{
    u8 action = this->action;

    if (0 <= action && action <= 5 && check_ability_cancel((Battle278710Object4*)this, 4) != 0)
    {
        can_cancel = 1;
        return;
    }

    switch (action)
    {
    case 0xC:
        update_dash_attack_loop(16.0f, 18.0f);
        break;
    case 0xD:
        update_adray_dash_attack();
        break;
    case 2:
        update_adray_shot_attack((Battle2F21C0Object6*)this);
        break;
    case 8:
        update_adray_charged_shot_attack((Battle2F1CE0Object6*)this);
        break;
    }

    this->BattlePlayerActor::update_attack();
}

/** @brief Run the battle skill or spell in use, unless it was canceled into another one. */
void BattleAdrayActor::update_ability()
{
    if (can_cancel == 0 || !check_ability_cancel((Battle278710Object4*)this, 0))
    {
        switch (ability)
        {
        case 0x6B:
            update_adray_sirocco();
            return;
        case 0x6C:
            update_adray_titan_fist((BattleAdrayActor*)this);
            return;
        case 0x6D:
            update_adray_chaos_tide((BattleAdrayActor*)this);
            return;
        case 110:
            update_adray_sea_gate((BattleAdrayActor*)this);
            return;
        case 0x6F:
            update_adray_emotion_torrent((BattleAdrayActor*)this);
            return;
        default:
            update_adray_spell();
            break;
        }
    }
}

/**
 * @brief End the sequence and the effects that an earlier battle skill left behind.
 */
void BattleAdrayActor::reset_adray_skill_effects()
{
    ability_active = 0;
    has_placed_object = 0;
    release_sequencer(3);

    titan_fist_effect.release(0.035714287f);

    sea_gate_effect.release(0.083333336f);

    stop_adray_emotion_torrent_effects();
}

struct Battle2F28D0Object3
{
    BattleGeneralAttack* unk00;
    s16 unk04;
    s16 unk06;
    s32 unk08;
};

struct Battle2F28D0Object : public BattlePlayerActor
{
    Battle2F28D0Object3 unk2ec0[1];
};

/**
 * @brief Stop the battle skill early and fade out its effects.
 * @param self Actor to work on.
 * @param count Number of effects the skill uses.
 */
void stop_adray_skill(Battle2F28D0Object* self, s32 count)
{
    self->ability_active = 0;
    BattleSequencer* sequencer = self->sequencer;
    Battle2F28D0Object* self2 = self;

    if (sequencer != 0)
    {
        g_battle->app->sequencers->schedule_release(sequencer, 3);
        self2->sequencer = 0;
    }

    if (g_battle->status->phase <= 5)
    {
        for (s32 i = 0; i < count; i++)
        {
            BattleGeneralAttack* effect = self2->unk2ec0[i].unk00;

            if (effect != 0)
            {
                bool is_loaded = g_battle->app->effects->is_loaded(self2->unk2ec0[i].unk06, self2->unk2ec0[i].unk04,
                                                         self2->unk2ec0[i].unk08);

                if (is_loaded)
                {
                    effect->follows_owner_position = 0;
                    effect->follows_owner_rotation = 0;
                    effect->follows_owner_direction = 0;
                    effect->is_fading = 1;
                    effect->fade_rate = 0.035714287f;
                }

                self2->unk2ec0[i].unk00 = 0;
                self2->unk2ec0[i].unk06 = -1;
                self2->unk2ec0[i].unk04 = -1;
                self2->unk2ec0[i].unk08 = -1;
            }
        }
    }
    else
    {
        s32 index = 0;

        while (index < count)
        {
            self2->unk2ec0[index].unk00 = 0;
            index++;
        }
    }
}

/**
 * @brief Clean up after a battle skill or attack that was interrupted, then do what every player character does on a state change.
 * @param new_state State that begins.
 * @param old_state State that ends.
 */
void BattleAdrayActor::change_adray_state(u8 new_state, s32 old_state)
{
    if (ability_active != 0)
    {
        s32 state = new_state & 0xFF;

        if ((state == 6 || state == 7 || state == 0x10) || (cancel_buttons != 0 && state == 0xFF))
        {
            switch (ability)
            {
            case 0x6D:
                stop_adray_skill((Battle2F28D0Object*)this, 2);
                break;
            case 0x6F:
                stop_adray_emotion_torrent();
                break;
            default:
                stop_adray_skill((Battle2F28D0Object*)this, 1);
                break;
            }
        }
    }
    else if ((old_state & 0xFF) == 5 && g_battle->status->phase <= 5)
    {
        charge_effect.release(0.06666667f);

        Battle2F13A0Object* shot = this->shot.object;

        if (shot != 0)
        {
            bool is_loaded = this->shot.is_registered();

            if (is_loaded)
            {
                shot->unk4f8 = 0;

                if (battle_get_part_frame((BattlePartSet*)shot->unk1f0) <= 95.0f)
                {
                    set_motion_repeat((BattlePartSet*)shot->unk1f0, 0);
                    battle_set_part_frame((BattlePartSet*)shot->unk1f0, 95.0f);
                    shot->unk298 = 1;
                    shot->unk29c = 0;
                    FieldVec4A velocity;
                    clear_vector((LibVector4*)&velocity);
                    shot->unk460 = velocity;
                }
            }

            this->shot.clear();
        }
    }

    update_player_on_state_change((Battle276C80Actor*)this, new_state, old_state);
}

struct Battle2F2C80Object
{
    s32 unk00;
    u8 unk04[0x2EBC];
    s32 unk2ec0;
    s16 unk2ec4;
    s16 unk2ec6;
    s32 unk2ec8;
    s32 unk2ecc;
    s16 unk2ed0;
    s16 unk2ed2;
    s32 unk2ed4;
    s32 unk2ed8;
    s16 unk2edc;
    s16 unk2ede;
    s32 unk2ee0;
    s32 unk2ee4;
    s16 unk2ee8;
    s16 unk2eea;
    s32 unk2eec;
    s32 unk2ef0;
    u8 unk2ef4[0x8];
    s32 unk2efc;
    u8 unk2f00[0x8];
    s32 unk2f08;
    u8 unk2f0c[0x8];
    s32 unk2f14;
    u8 unk2f18[0x8];
    s32 unk2f20;
    u8 unk2f24[0x8];
    s32 unk2f2c;
};

/**
 * @brief Construct Adray with no running effects.
 * @param self Actor to work on.
 * @return The actor.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* construct_adray_actor(Battle2F2C80Object* self)
{
    func_0027AE10((Battle27AE10Object2*)self);
    self->unk00 = (s32)D_161B30;
    self->unk2ec0 = 0;
    self->unk2ec4 = -1;
    self->unk2ec6 = -1;
    self->unk2ec8 = -1;
    self->unk2ecc = 0;
    self->unk2ed0 = -1;
    self->unk2ed2 = -1;
    self->unk2ed4 = -1;
    self->unk2ed8 = 0;
    self->unk2edc = -1;
    self->unk2ede = -1;
    self->unk2ee0 = -1;
    self->unk2ee4 = 0;
    self->unk2ee8 = -1;
    self->unk2eea = -1;
    self->unk2eec = -1;
    self->unk2ef0 = 0;
    self->unk2efc = 0;
    self->unk2f08 = 0;
    self->unk2f14 = 0;
    self->unk2f20 = 0;
    self->unk2f2c = 0;
    return self;
}
