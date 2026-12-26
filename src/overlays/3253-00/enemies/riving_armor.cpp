#include "overlays/3253-00/enemies/riving_armor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/enemy_character_common.h"
#include "overlays/3253-00/effects/status_effect.h"
#include "overlays/3253-00/interface/camera_motion.h"

class LibTransform;
struct ResidentSoundEmitter;

class BattleEnemyActor;

extern u8 D_3E5150[];
extern const char D_3E7EC0[];
extern u8 D_3E7EB8[];

struct Battle35F3B0Object2 : public BattleEnemyActor
{
    float unk2f90;
    float unk2f94;
    float unk2f98;
    float unk2f9c;
};

struct Battle35F3B0Object3
{
    float unk00;
    float unk04;
    s32 unk08;
    float unk0c;
};

/**
 * @brief Let the weapon hit the ground: make the attack, two sounds, a camera shake and dust.
 * @param self Enemy that acts.
 */
void start_riving_armor_impact(Battle35F3B0Object2* self)
{
    Battle35F3B0Object3 amplitude;
    LibTransform* node = (LibTransform*)lib_find_named_entry((LibEntryManager*)self->model, (char*)D_3E7EB8);

    if (node == 0)
    {
        func_115C20(92, D_3E7EC0, 0x18A9A, 0, 0, 0, 0);
    }

    if (!node->matrix_ready)
    {
        node->update_transform_matrix();
    }

    self->unk2f90 = node->transform.m[0][3];
    self->unk2f94 = node->transform.m[1][3];
    self->unk2f98 = node->transform.m[2][3];
    self->unk2f9c = 1.0f;
    battle_enemy_create_attack(self, (Battle27BF90Object6*)D_3E5150, 4, (Battle27BF90Object7*)&self->unk2f90, (Battle27BF90Object8*)&self->rotation,
                               (s32)self->model, 0, 60.0f);
    resident_sound_play_at(g_sound, 0x1CE, (ResidentSoundEmitter*)node, 0, 0, 0x7F, -0x3E8);
    resident_sound_play_at(g_sound, 0x1D2, (ResidentSoundEmitter*)node, 0, 0, 0x7F, 0);
    amplitude.unk0c = 1.0f;
    amplitude.unk08 = 0;
    amplitude.unk00 = 20.0f;
    amplitude.unk04 = 20.0f;
    start_battle_camera_shake_at(g_battle->app->camera, &amplitude, (Battle249560Object*)node, 30.0f, 0.0f);
    func_003B7F70((Battle3BCBE0Object2*)g_battle->app->unkf0, (Battle3BCBE0Object3*)&self->unk2f90, 0, 150.0f);
}

/** @brief Run skill 1: hit the ground when the third hit window opens. */
void BattleRivingArmorActor::update_skill_1()
{
    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        BattleActionTiming* timing = &action_data[action]->timings[2];
        float frame = battle_get_part_frame(&part_set);
        u16 start_frame = timing->start_frame;
        float start_time = (float)(u32)start_frame;

        if (!(frame < start_time))
        {
            start_riving_armor_impact((Battle35F3B0Object2*)this);
            action_step++;
        }

        break;
    }

    this->BattleEnemyActor::update_skill_1();
}
