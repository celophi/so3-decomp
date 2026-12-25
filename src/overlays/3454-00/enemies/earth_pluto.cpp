#include "overlays/3454-00/enemies/earth_pluto.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/character_voice.h"
#include "overlays/3454-00/characters/enemy_plan.h"
#include "overlays/3454-00/effects/base_polygon_object.h"
#include "overlays/3454-00/effects/battle_field_modifier.h"
#include "overlays/3454-00/effects/breath_object.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/general_attack_object.h"
#include "overlays/3454-00/effects/multi_wave_object.h"
#include "overlays/3454-00/system/battle_setup.h"

class BattleGeneralAttack;
struct BattleIndexedData;
struct ResidentSoundEmitter;

class BattleEnemyActor;
struct BattlePartSet;
struct IndexedRecordTableOwnertext_003C1A40;
struct Obj27E060;

struct Battle35E780Object;
struct Battle3B1520Object;
class Battle3B1590Object;
struct Battle3B1590Object2;

float func_004CCBE0(void* object0, void* object1);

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
        battle_enemy_play_voice(this, 0x1685);
        action_step++;
        break;
    case 1:
        if (battle_get_part_frame((BattlePartSet*)((void*)((s32)this + 0x1F0))) < 100.0f)
        {
            return;
        }
        else
        {
            void* records = (void*)((s32)this + 0xCC0);
            s32 i = 0;
            action_step++;
            s32 node = (s32)control_joint3;

            do
            {
                memcpy(&settings, (void*)battle_get_indexed_entry((BattleIndexedData*)records, i + 0x16), 0x160);
                settings.unkb8 = battle_get_indexed_entry((BattleIndexedData*)records, 0x15);

                if (i == 0)
                {
                    this->breath = battle_create_breath(this, &settings, node, 0, 0, 0.0f);
                }
                else
                {
                    settings.unk124 = this;
                    settings.unk128 = 1;
                    settings.unk12c = 0x13;
                    this->hit_breath = battle_create_breath(this, &settings, node, 1, 0, 500.0f);
                }

                i++;
            } while (i < 2);

            if (this->breath != 0)
            {
                start_breath_sequencer((Battle3B6630Object*)this->breath, (void*)battle_get_indexed_entry((BattleIndexedData*)records, 0x1A));
                return;
            }
        }

        break;
    case 2:
        if (!(battle_get_part_frame((BattlePartSet*)((void*)((s32)this + 0x1F0))) < 175.0f))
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
                return;
            }
        }

        break;
    default:
        if (battle_part_is_finished((BattlePartSet*)((void*)((s32)this + 0x1F0))))
        {
            battle_actor_set_state((Battle2A0720Object4*)this, 0);
        }

        break;
    }
}

struct Battle35E780Object2
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x20];
    u8 unk90[1168];
    float unk520;
    u8 unk524[0x3D];
    u8 unk561;
    u8 unk562[0x626];
    s32 unkb88;
    u8 unkb8c[0x6C];
    Battle35E780Object* unkbf8[50];
    u8 unkcc0[8920];
    s32 unk2f98;
};

struct Battle35E780Object3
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
    Battle35E780Object2* unk24;
    s32 unk28;
    s32 unk2c;
    s32 unk30;
    float unk34;
    u8 unk38[0x8];
};

struct Battle35E780Object
{
    u8 unk00[0x52];
    u16 unk52;
};

/**
 * @brief Make the attack in front of the enemy that spreads in three hit windows.
 * @param enemy Address of the enemy.
 */
void create_earth_pluto_ground_attack(s32 enemy)
{
    Battle35E780Object3 settings;
    FieldVec4A direction;
    FieldVec4A position;
    Battle35E780Object2* self = (Battle35E780Object2*)enemy;
    void* rotation = self->unk90;
    void* records = self->unkcc0;
    settings.unk04 = 0x12;
    settings.unk18 = (s32)rotation;
    settings.unk08 = 0x13;
    settings.unk20 = 0;
    settings.unk0c = 20;
    settings.unk1c = 0;
    settings.unk14 = 0;
    settings.unk00 = (s32)records;
    func_004CCBE0(rotation, &direction);
    settings.unk14 = (s32)&direction;
    position = self->unk60;
    position.y = 0.0f;
    vu0_move_along_xyzw(&position, &position, &direction, self->unk520);
    settings.unk10 = (s32)&position;
    settings.unk24 = self;
    settings.unk28 = self->unkb88;
    settings.unk2c = 1;
    settings.unk30 = 0x12;
    settings.unk34 = 20.0f;
    void* attack = (void*)create_attack_from_settings((Battle3AC5F0Object5*)&settings);

    if (attack != 0)
    {
        Battle35E780Object* action_data = self->unkbf8[self->unk561];
        set_attack_window_sound((IndexedRecordTableOwnertext_003C1A40*)attack, add_attack_window((Battle3C8390Object2*)attack, 4, 32.0f, 80.0f),
                                action_data->unk52);
        set_attack_window_sound((IndexedRecordTableOwnertext_003C1A40*)attack, add_attack_window((Battle3C8390Object2*)attack, 8, 50.0f, 80.0f),
                                action_data->unk52);
        set_attack_window_sound((IndexedRecordTableOwnertext_003C1A40*)attack, add_attack_window((Battle3C8390Object2*)attack, 0x10, 65.0f, 80.0f),
                                action_data->unk52);
        start_effect_sequencer((BattleGeneralAttack*)(Battle3B3060Object3*)attack, (void*)battle_get_indexed_entry((BattleIndexedData*)records, 0x1B), 0);
    }

    self->unk2f98 = (s32)attack;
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
    func_003B1520((Battle3B1520Object*)this);
    }

    ~Battle35E930Object3Init();
};

struct Battle35E930Object3Made : Battle35E930Object3Init
{
    Battle35E930Object3Made()
    {
    unk00 = (s32)D_16F450;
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
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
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
        battle_enemy_play_voice(this, 0x1688);
        action_step++;
        break;
    case 1:
        if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < 56.0f))
        {
            action_step++;
            create_earth_pluto_ground_attack((s32)this);
        }

        break;
    case 2:
        if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < 77.0f))
        {
            action_step++;
            ground_attack = 0;
            s32 node = (s32)sound_emitter;
            resident_sound_play_at(g_sound, 0x23E, (ResidentSoundEmitter*)node, 0, 0, 0x7F, 0x5DC);
            impact = position;
            impact.y = 0.0f;
            func_004CCBE0(&rotation, &direction);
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
            Battle35E930Object3* modifier = new (0) Battle35E930Object3Made;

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
                return;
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

            timer -= D_1B6688;
            action_timer = timer;
            break;
        }
    }

    this->BattleEnemyActor::update_approach();
}

struct Battle35EDF0Object3
{
    u8 unk00[0x360];
    float unk360;
    u8 unk364[0x45];
    s8 unk3a9;
};

/**
 * @brief Handle a state change: stop both breaths and let the ground attack fade.
 * @param new_state State it enters.
 * @param previous_state State it leaves.
 */
void BattleEarthPlutoActor::on_state_change(u8 new_state, u8 previous_state)
{
    if ((previous_state & 0xFF) == 0xC)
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

        Battle35EDF0Object3* attack = ground_attack;

        if (attack != 0)
        {
            attack->unk3a9 = 1;
            attack->unk360 = 0.25f;
            ground_attack = 0;
        }
    }

    reset_enemy_plan_on_state_change((BattleEnemyActor*)(Obj27E060*)this, new_state, previous_state);
}
