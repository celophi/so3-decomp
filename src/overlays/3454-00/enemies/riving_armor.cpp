#include "overlays/3454-00/enemies/riving_armor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/enemy_character_common.h"
#include "overlays/3454-00/effects/status_effect.h"
#include "overlays/3454-00/interface/camera_motion.h"

class LibTransform;

class BattleEnemyActor;

extern u8 D_3E1660[];
extern u8 D_3E3EF8[];

struct Battle35F3B0Object3
{
    float unk00;
    float unk04;
    s32 unk08;
    float unk0c;
};

/**
 * @brief Let the weapon hit the ground: make the attack, two sounds, a camera shake and dust.
 */
void BattleRivingArmorActor::start_riving_armor_impact()
{
    Battle35F3B0Object3 amplitude;
    LibTransform* node = (LibTransform*)lib_find_named_entry((LibEntryManager*)model, (char*)D_3E3EF8);

    if (!node->matrix_ready)
    {
        node->update_transform_matrix();
    }

    impact_x = node->transform.m[0][3];
    impact_y = node->transform.m[1][3];
    impact_z = node->transform.m[2][3];
    unk2f9c = 1.0f;
    battle_enemy_create_attack((Battle27BF90Object6*)D_3E1660, 4, (Battle27BF90Object7*)&impact_x, (Battle27BF90Object8*)&rotation,
                               (s32)model, 0, 60.0f);
    resident_sound_play_at(g_sound, 520, node, 0, 0, 0x7F, -0x3E8);
    resident_sound_play_at(g_sound, 0x20C, node, 0, 0, 0x7F, 0);
    amplitude.unk0c = 1.0f;
    amplitude.unk08 = 0;
    amplitude.unk00 = 20.0f;
    amplitude.unk04 = 20.0f;
    start_battle_camera_shake_at(g_battle->app->camera, &amplitude, node, 30.0f, 0.0f);
    func_003BCBE0((Battle3BCBE0Object2*)g_battle->app->dust_bursts, (Battle3BCBE0Object3*)&impact_x, 0, 150.0f);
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
            start_riving_armor_impact();
            action_step++;
        }

        break;
    }

    this->BattleEnemyActor::update_skill_1();
}
