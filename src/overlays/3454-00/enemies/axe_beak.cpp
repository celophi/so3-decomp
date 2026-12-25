#include "overlays/3454-00/enemies/axe_beak.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_element.h"
#include "overlays/3454-00/characters/character_element3.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/enemy_character.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/multi_wave_object.h"
#include "overlays/3454-00/effects/status_effect.h"
#include "overlays/3454-00/enemies/tutorial_enemy.h"
#include "overlays/3454-00/interface/camera_motion.h"

class BattleActor;
class BattleGeneralAttack;

class BattleEnemyActor;
struct BattlePartSet;
class BattleTutorialEnemyActor;
struct IndexedRecordTableOwnertext_003C1A40;
struct Obj27E060;

struct Battle35F5E0Object2;
struct Battle35F5E0Object3;

extern u8 D_3E1620[];
extern u8 D_3E1630[];
extern u8 D_3E1640[];
extern u8 D_3E1650[];

struct Battle35F5E0Object4
{
    u8 unk00[0x2FA0];
    FieldVec4A unk2fa0;
    Battle35F5E0Object3* unk2fb0[3];
    s32 unk2fbc;
};

struct Battle35F5E0Object2
{
    u8 unk00[0x78];
    Battle35F5E0Object3* unk78[1];
};

struct Battle35F5E0Object3
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x4B0];
    float unk520;
    u8 unk524[0x174];
    float unk698;

    float get_unk698() const
    {
    return unk698;
    }
};

float battle_apply_attack_hit(void* object0, void* object1, void* object2, s32 value3, s32 value4, void* object5, s32 value6, s32 value7, s32 value8);

/**
 * @brief Hit every character within 3.5 meters of the last impact once.
 * @param self Axe beak that attacks.
 */
void hit_actors_near_axe_beak_impact(Battle35F5E0Object4* self)
{
    FieldVec4A center;
    FieldVec4A contact;
    FieldVec4A actor_center;
    center = self->unk2fa0;
    BattleState* battle = g_battle;
    Battle303A80Object* app = (Battle303A80Object*)&battle->app;
    Battle35F5E0Object2* characters = (Battle35F5E0Object2*)app->unk00->unk70;
    s32 i = 0;

    while (i < 0xB)
    {
        Battle35F5E0Object3* actor = characters->unk78[i];

        if (actor != 0 && battle_get_side((BattleActor*)actor, 0) == 0)
        {
            bool is_new = 1;
            s32 j = 0;

            while (j < self->unk2fbc)
            {
                if (self->unk2fb0[j] == actor)
                {
                    is_new = 0;
                    break;
                }

                j++;
            }

            if (is_new && !battle_actor_is_down((BattleActor*)actor) && !is_out_of_battle((const BattleObjectB84*)actor) &&
                battle_point_near_actor((Battle3ACC50Object*)&center, (Battle3ACC50Object2*)actor, 350.0f))
            {
                actor_center = actor->unk60;
                actor_center.y -= 0.5f * actor->get_unk698();
                contact = actor_center;
                contact.x = center.x - contact.x;
                contact.y = center.y - contact.y;
                contact.z = center.z - contact.z;
                contact.w = center.w;
                func_004CF5E0(&contact);
                vu0_scale_and_add_xyz(&contact, &contact, &actor_center, actor->unk520);
                battle_apply_attack_hit(self, actor, &actor_center, 1, 0x12, 0, 0x100, 0, 0);
                self->unk2fb0[self->unk2fbc] = actor;
                self->unk2fbc++;
            }
        }

        i++;
    }
}

struct Battle35F7E0Object4
{
    float unk00;
    float unk04;
    float unk08;
    float unk0c;
};

class Battle35F7E0Object2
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

struct Battle35F7E0Layer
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
};

struct Battle35F7E0Particles
{
    Battle35F7E0Layer layers[2];
    FieldVec4A position;
    s32 unkb0;
    s16 unkb4;
    s32 unkb8;
    s32 unkbc;
};

/**
 * @brief Let the axe beak hit the ground: remember the place and make two sounds, a camera shake, rings and dust.
 * @param self Enemy that acts.
 */
void start_axe_beak_impact(BattleAxeBeakActor* self)
{
    Battle35F7E0Object4 amplitude;
    FieldVec4A size;
    FieldVec4A end_size;
    Battle35F7E0Particles particles;
    resident_sound_play_at(g_sound, 0x23E, self->sound_emitter, 0, 0, 0x7F, 0x5DC);
    resident_sound_play_at(g_sound, 0x20C, self->sound_emitter, 0, 0, 0x7F, 0);
    amplitude.unk00 = 20.0f;
    amplitude.unk04 = 20.0f;
    amplitude.unk08 = 0.0f;
    amplitude.unk0c = 1.0f;
    start_battle_camera_shake_at(g_battle->app->camera, &amplitude, (Battle249560Object*)self->sound_emitter, 30.0f, 0.0f);
    Battle35F7E0Object2* node = (Battle35F7E0Object2*)func_00473390(self->model, D_3E3F00);

    if (node->unk61 == 0)
    {
        node->func_slot60();
    }

    self->impact_position.x = node->unk9c;
    self->impact_position.y = node->unkac;
    self->impact_position.z = node->unkbc;
    self->impact_position.w = 1.0f;
    clear_vector((LibVector4*)&size);
    clear_vector((LibVector4*)&end_size);
    size.x = size.y = 500.0f;
    end_size.x = end_size.y = 1000.0f;
    particles.layers[0].unk30 = -400.0f;
    particles.layers[0].unk34 = -250.0f;
    particles.layers[0].unk38 = 200.0f;
    particles.layers[0].unk3c = 0;
    particles.layers[0].color = 0x70FFFFFF;
    particles.layers[1].unk30 = -400.0f;
    particles.layers[1].unk34 = -250.0f;
    particles.layers[1].unk38 = 0.0f;
    particles.layers[1].unk3c = 0;
    particles.layers[1].color = 0;
    particles.layers[0].size = size;
    particles.layers[0].end_size = end_size;
    size.x = size.y = 100.0f;
    end_size.x = end_size.y = 300.0f;
    particles.layers[1].size = size;
    particles.layers[1].end_size = end_size;
    particles.position = self->impact_position;
    particles.position.y = -15.0f;
    particles.unkb0 = 0x24;
    particles.unkb4 = -1;
    particles.unkb8 = 0;
    particles.unkbc = 0;
    (s32) battle_create_multi_wave((Battle39FAD0Object6*)&particles, 1, 0);
    func_003BCBE0((Battle3BCBE0Object2*)(g_battle->app->unkf0), (Battle3BCBE0Object3*)&self->impact_position, 0, 15.0f);
}

/** @brief Run skill 1: hit the ground and everyone near it while the hit window is open. */
void BattleAxeBeakActor::update_skill_1()
{
    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    u8 step = action_step;

    switch (step)
    {
    case 0:
        BattleActionTiming* timing = &action_data[action]->timings[0];
        float frame = battle_get_part_frame(&part_set);
        u16 start_frame = timing->start_frame;
        float start_time = (float)(u32)start_frame;

        if (!(frame < start_time))
        {
            start_axe_beak_impact(this);
            hit_count = 0;
            action_step++;
        }

        break;
    case 1:
        BattleActionTiming* timing2 = &action_data[action]->timings[0];
        float frame2 = battle_get_part_frame(&part_set);
        u16 end_frame = timing2->end_frame;
        float end_time = (float)(u32)end_frame;

        if (!(frame2 < end_time))
        {
            action_step++;
        }
        else
        {
            hit_actors_near_axe_beak_impact((Battle35F5E0Object4*)this);
        }

        break;
    }

    battle_enemy_update_action(this);
}

/** @brief Pick the variant from the character id, then look up the joints. */
void BattleAxeBeakActor::on_model_created()
{
    switch (record->character_id)
    {
    case 0x25:
        variant = 0;
        break;
    case 0x112:
        variant = 1;
        break;
    case 0x113:
        variant = 2;
        break;
    case 0x114:
        variant = 3;
        break;
    case 0x115:
        variant = 4;
        break;
    }

    find_model_joints((Battle2A1390Object4*)this);
}
