#include "overlays/3253-00/enemies/earth_pluto.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/character_voice.h"
#include "overlays/3253-00/characters/enemy_plan.h"
#include "overlays/3253-00/effects/base_polygon_object.h"
#include "overlays/3253-00/effects/battle_field_modifier.h"
#include "overlays/3253-00/effects/breath_object.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/effects/general_attack_object.h"
#include "overlays/3253-00/effects/multi_wave_object.h"
#include "overlays/3253-00/system/battle_setup.h"
#include "overlays/3253-00/enemies/enemy_inlines.h"
#include "overlays/3253-00/enemies/enemy_vu0.h"

extern const char D_3E7E40[];
extern const char D_3E7E60[];

class BattleGeneralAttack;
struct BattleIndexedData;
struct ResidentSoundEmitter;

class BattleEnemyActor;
struct BattlePartSet;
struct IndexedRecordTableOwnertext_003C1A40;

struct Battle3B1520Object;
class Battle3B1590Object;
struct Battle3B1590Object2;

float func_004E7600(void* object0, void* object1);

struct Battle35E4E0Object4
{
    u8 unk00[0xB8];
    s32 unkb8;
    u8 unkbc[0x68];
    BattleEarthPlutoActor* unk124;
    s32 unk128;
    s32 unk12c;
    u8 unk130[0x30];
};

/** @brief Run skill 2: breathe with a visible breath and a second one that hits, from frame 100 to 175. */
void BattleEarthPlutoActor::update_skill_2()
{
    Battle35E4E0Object4 settings;

    if (g_battle->status->phase >= 5)
    {
        BattleBreathObject* breath = this->breath;

        if (breath != 0)
        {
            breath->stop();
            this->breath = 0;
        }

        BattleBreathObject* hit_breath = this->hit_breath;

        if (hit_breath != 0)
        {
            hit_breath->stop();
            this->hit_breath = 0;
        }

        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        battle_enemy_play_voice(this, 0x11E2);
        action_step++;
        break;
    case 1:
        if (!(battle_get_part_frame(&part_set) < 100.0f))
        {
            BattleIndexedData* records = &effect_records;
            action_step++;
            ResidentSoundEmitter* node = get_muzzle_joint(this);

            if (node == 0)
            {
                func_115C20(403, D_3E7E28, 0x18A89, 0, 0, 0, 0);
            }

            for (s32 i = 0; i < 2; i++)
            {
                memcpy(&settings, (void*)battle_get_indexed_entry(records, i + 0x16), 0x160);
                settings.unkb8 = battle_get_indexed_entry(records, 0x15);

                if (i == 0)
                {
                    this->breath = battle_create_breath(this, &settings, (s32)node, 0, 0, 0.0f);
                }
                else
                {
                    settings.unk124 = this;
                    settings.unk128 = 1;
                    settings.unk12c = 0x13;
                    this->hit_breath = battle_create_breath(this, &settings, (s32)node, 1, 0, 500.0f);
                }

                if ((&this->breath)[i] == 0)
                {
                    battle_show_debug_text(new (424, D_3E7E28) BattleDebugText, D_3E7E40);
                }
            }

            if (this->breath != 0)
            {
                start_breath_sequencer((Battle3B6630Object*)this->breath, (void*)battle_get_indexed_entry(records, 0x1A));
            }
        }

        break;
    case 2:
        if (!(battle_get_part_frame(&part_set) < 175.0f))
        {
            action_step++;
            BattleBreathObject* breath2 = this->breath;

            if (breath2 != 0)
            {
                breath2->stop();
                this->breath = 0;
            }

            BattleBreathObject* hit_breath2 = this->hit_breath;

            if (hit_breath2 != 0)
            {
                hit_breath2->stop();
                this->hit_breath = 0;
            }
        }

        break;
    default:
        if (battle_part_is_finished(&part_set))
        {
            battle_actor_set_state((Battle2A0720Object4*)this, 0);
        }

        break;
    }
}

/**
 * @brief Make the attack in front of the enemy that spreads in three hit windows.
 * @param self Enemy that attacks.
 */
void create_earth_pluto_ground_attack(BattleEarthPlutoActor* self)
{
    FieldVec4A direction;
    FieldVec4A position;
    BattleIndexedData* records = &self->effect_records;
    void* memory = operator new(0x5D0, 288, D_3E7E28);

    if (memory != 0)
    {
        memory = (void*)func_003C3BC0(memory);
    }

    BattleGeneralAttack* attack = (BattleGeneralAttack*)memory;

    if (attack != 0)
    {
        attack->rotation = self->rotation;
        func_004E7600(&self->rotation, &direction);
        attack->direction = direction;
        attack->takes_rotation_direction = 0;
        position = self->position;
        position.y = 0.0f;
        vu0_begin_move_along_xyzw(&position, &direction, self->radius);
        attack->target = self->target;
        attack->unk338 = self;
        static_cast<BattleEffectOwner&>(*attack).link_owner();
        attack->attack_kind = 1;
        attack->attack_index = 0x12;
        attack->unk458[0] = 0;
        vu0_store_moved_along_xyzw(&attack->position);
        s32 data = battle_get_indexed_entry(records, 0x14);
        data = battle_copy_aligned(data, battle_get_indexed_entry(records, 0x15) - data);
        bool is_ready = 0;

        if (attack->load((void*)battle_get_indexed_entry(records, 0x12), battle_get_indexed_entry(records, 0x13), data, 1) & 0xFF)
        {
            s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, attack, 1, 2);

            if (slot >= 0)
            {
                attack->unk290 = 2;
                attack->unk294 = slot;
                attack->hit_interval = 20.0f;
                BattleActionData* action_data = self->action_data[self->action];
                s32 window = add_attack_window((Battle3C8390Object2*)attack, 4, 32.0f, 80.0f);
                set_attack_window_sound((IndexedRecordTableOwnertext_003C1A40*)attack, window, action_data->hit_sound);
                window = add_attack_window((Battle3C8390Object2*)attack, 8, 50.0f, 80.0f);
                set_attack_window_sound((IndexedRecordTableOwnertext_003C1A40*)attack, window, action_data->hit_sound);
                window = add_attack_window((Battle3C8390Object2*)attack, 0x10, 65.0f, 80.0f);
                set_attack_window_sound((IndexedRecordTableOwnertext_003C1A40*)attack, window, action_data->hit_sound);
                is_ready = 1;
            }
        }

        if (!is_ready)
        {
            attack->destroy();
            attack = 0;
            func_0013DAA0(0);
        }
    }

    self->ground_attack = attack;

    if (attack == 0)
    {
        battle_show_debug_text(new (353, D_3E7E28) BattleDebugText, D_3E7E60);
    }

    if (attack != 0)
    {
        start_effect_sequencer(attack, (void*)battle_get_indexed_entry(records, 0x1B), 0);
    }
}

struct Battle35E930Object3
{
    s32 unk00;
    u8 unk04[0xC];
    FieldVec4A unk10;
    float unk20;
    float unk24;
    float unk28;
    float unk2c;
    u8 unk30[0x24];
    s8 unk54;
    u8 unk55[0xB];
    float unk60;
    float unk64;
    s32 unk68;
    float unk6c;
    u8 unk70[0x4];
    s8 unk74;
};

struct Battle35E930Object3Init : Battle35E930Object3
{
    Battle35E930Object3Init()
    {
        func_003ABF00((Battle3B1520Object*)this);
    }

    ~Battle35E930Object3Init();
};

struct Battle35E930Object3Made : Battle35E930Object3Init
{
    Battle35E930Object3Made()
    {
        unk00 = (s32)D_1691F0;
        *(s32*)&unk60 = 0;
        *(s32*)&unk64 = 0;
        unk68 = 0;
        unk74 = 0;
    }
};

struct Battle35E930Layer
{
    FieldVec4A size;
    FieldVec4A end_size;
    u8 unk20[0x10];
    float unk30;
    float unk34;
    float unk38;
    s32 unk3c;
    u8 unk40[0x4];
    u32 color;
    u8 unk48[0x8];

    Battle35E930Layer()
    {
    }
};

struct Battle35E930Particles
{
    Battle35E930Layer layers[2];
    FieldVec4A position;
    s32 unkb0;
    s16 unkb4;
    s32 unkb8;
    s32 unkbc;
};

/** @brief Run skill 1: hit the ground, then make rings on it and bend the field at that place. */
void BattleEarthPlutoActor::update_skill_1()
{
    FieldVec4A impact;
    FieldVec4A direction;

    if (g_battle->status->phase >= 5)
    {
        ground_attack = 0;
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        battle_enemy_play_voice(this, 0x11E5);
        action_step++;
        break;
    case 1:
        if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < 56.0f))
        {
            action_step++;
            create_earth_pluto_ground_attack(this);
        }

        break;
    case 2:
        if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < 77.0f))
        {
            action_step++;
            ground_attack = 0;
            s32 node = (s32)sound_emitter;
            resident_sound_play_at(g_sound, 0x204, (ResidentSoundEmitter*)node, 0, 0, 0x7F, 0x5DC);
            impact = position;
            impact.y = 0.0f;
            func_004E7600(&rotation, &direction);
            vu0_move_along_xyzw(&impact, &impact, &direction, 250.0f);
            FieldVec4A size;
            clear_vector((LibVector4*)&size);
            FieldVec4A end_size;
            clear_vector((LibVector4*)&end_size);
            size.x = size.y = 1500.0f;
            end_size.x = end_size.y = 2000.0f;
            Battle35E930Particles particles;
            Battle35E930Layer* layer = particles.layers;
            layer->unk30 = -400.0f;
            layer->unk34 = -250.0f;
            layer->unk38 = 200.0f;
            layer->unk3c = 0;
            layer->color = 0x70FFFFFF;
            layer->size = size;
            layer->end_size = end_size;
            layer++;
            layer->unk30 = -400.0f;
            layer->unk34 = -250.0f;
            layer->unk38 = 0.0f;
            layer->unk3c = 0;
            layer->color = 0;
            size.x = size.y = 500.0f;
            end_size.x = end_size.y = 1000.0f;
            layer->size = size;
            layer->end_size = end_size;
            particles.position = impact;
            particles.position.y = -15.0f;
            particles.unkb0 = 0x24;
            particles.unkb4 = -1;
            particles.unkb8 = 0;
            particles.unkbc = 0;
            (s32) battle_create_multi_wave((Battle39FAD0Object6*)&particles, 1, 0);
            void* field_model = (void*)g_battle->app->stage_holder->stage->unk178;
            Battle35E930Object3* modifier = new (245, D_3E7E28) Battle35E930Object3Made;

            if (modifier != 0)
            {
                modifier->unk10 = impact;
                modifier->unk20 = 500.0f;
                modifier->unk24 = 100.0f;
                modifier->unk28 = 30.0f;
                modifier->unk2c = 170.0f;
                modifier->unk54 = 2;
                modifier->unk60 = 2.0f;
                modifier->unk64 = 150.0f;
                modifier->unk68 = 0x3E20D97C;
                modifier->unk6c = 152.0f;
                add_field_modifier((Battle3B1590Object2*)field_model, (Battle3B1590Object*)modifier);
            }

            if (modifier == 0)
            {
                battle_show_debug_text(new (263, D_3E7E28) BattleDebugText, D_3E7E80);
            }
        }

        break;
    default:
        if (battle_part_is_finished((BattlePartSet*)part_set.parts))
        {
            battle_actor_set_state((Battle2A0720Object4*)this, 0);
        }

        break;
    }
}

/** @brief Walk to the target and play a footstep every 40 ticks. */
void BattleEarthPlutoActor::update_approach()
{
    if (g_battle->status->phase <= 6)
    {
        switch (action_step)
        {
        case 0:
            action_timer = 20.0f;
            action_step++;
        case 1:
            float timer = action_timer;

            if (timer <= 0.0f)
            {
                float roll = battle_random_fraction();
                s32 volume = 0x7F - (s32)(48.0f * roll);
                s32 pan = 0x600 - (s32)(3072.0f * roll);

                if (footstep_sound != 0)
                {
                    resident_sound_play_at(g_sound, footstep_sound, sound_emitter, 0, 0, volume, pan);
                }

                timer = 40.0f;
            }

            timer -= g_frame_ticks;
            action_timer = timer;
            break;
        }
    }

    this->BattleEnemyActor::update_approach();
}

/**
 * @brief Handle a state change: stop both breaths and let the ground attack fade.
 * @param new_state State it enters.
 * @param previous_state State it leaves.
 */
void BattleEarthPlutoActor::on_state_change(u8 new_state, u8 previous_state)
{
    if (previous_state == 0xC)
    {
        BattleBreathObject* breath = this->breath;

        if (breath != 0)
        {
            breath->stop();
            this->breath = 0;
        }

        BattleBreathObject* hit_breath = this->hit_breath;

        if (hit_breath != 0)
        {
            hit_breath->stop();
            this->hit_breath = 0;
        }

        BattleGeneralAttack* attack = ground_attack;

        if (attack != 0)
        {
            attack->release();
            ground_attack = 0;
        }
    }

    reset_enemy_plan_on_state_change(this, new_state, previous_state);
}
