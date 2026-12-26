#include "overlays/3454-00/skills/kuhazan.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/base_polygon_object.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/interface/effect_manager.h"
#include "overlays/3454-00/magic/fire_bolt_object.h"
#include "overlays/3454-00/system/battle_setup.h"

class BattleActor;
class BattleGeneralAttack;
struct BattleIndexedData;

struct BattlePartSet;
class BattlePlayerActor;

float func_004CCBE0(void* object0, void* object1);

/** @brief Destroy the object. */
BattleKuhazanEffect::~BattleKuhazanEffect()
{
}

struct Battle2E6BB0Object
{
    s32 unk00;
    u8 unk04[0xCC];
    u8 unkd0[24];
    s32 unke8;
    u8 unkec[0xC0];
    s8 unk1ac;
};

extern u8 D_1614F0[];

#pragma push
#pragma auto_inline on
/** @brief Construct a blade of air. */
BattleKuhazanEffect::BattleKuhazanEffect()
{
    state = 0;
}
#pragma pop

struct Battle2E6C20Object6
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0c;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1c;
    BattleAlbelActor* unk20;
    BattleAlbelActor* unk24;
    u8 unk28[0x8];
    s8 unk30;
    u8 unk31[0xF];
};

struct PointBattle2E6C20Object3
{
    float unk00[4];

    PointBattle2E6C20Object3()
    {
    }
};

/**
 * @brief Run Albel's Kuhazan: an effect at his hand and a blade of air that flies toward the target.
 * @param self Actor to work on.
 */
void update_albel_kuhazan(BattleAlbelActor* self)
{
    void* old_sequencer;
    s32 ability;
    s32 shape_start;
    LibTransform* hand_node;
    void* effect;
    void* skill_data;
    bool has_failed;
    s32 slot;
    BattleKuhazanEffect* wave;
    void* running_sequencer;
    s32 aura_wall;
    void* finished_sequencer;
    s32 shape_data;
    float marker;
    FieldVec4A position;
    FieldVec4A rotation;
    Battle2E6C20Object6 settings;
    FieldVec4A direction;
    FieldVec4A angles;

    switch (self->action_step)
    {
    case 0:
        self->ability_active = 0;
        self->has_placed_object = 0;
        old_sequencer = (void*)(s32)self->sequencer;

        if (old_sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, old_sequencer, 3);
            self->sequencer = 0;
        }

        aura_wall = self->aura_wall;

        if (aura_wall != 0)
        {
            bool is_loaded = battle_is_effect_loaded((Battle243D50Object*)(g_battle->app->effects), (s32)self->aura_wall_pool, (s32)self->aura_wall_slot, self->aura_wall_serial);

            if (is_loaded)
            {
                battle_set_part_frame((BattlePartSet*)((void*)(aura_wall + 0x1F0)), (float)300.0f);
            }

            self->aura_wall = 0;
            self->aura_wall_pool = -1;
            self->aura_wall_slot = -1;
            self->aura_wall_serial = -1;
        }

        self->ability_active = 1;
        self->set_motion(((BattlePlayerActor*)self)->find_ability_slot((s32)self->ability) * 8 + 0xB8, 0.0f, 0, 0);
        set_motion_repeat((BattlePartSet*)&self->part_set, (u8)0);
        self->action_step++;
        running_sequencer = (void*)(s32)self->sequencer;

        if (running_sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, running_sequencer, 3);
            self->sequencer = 0;
        }

        self->sequencer = (BattleSequencer*)((s32)battle_start_sequencer(
            self, (void*)battle_get_indexed_entry((BattleIndexedData*)(&self->ability_data[((BattlePlayerActor*)self)->find_ability_slot((s32)self->ability)]), (s32)6)));
        break;
    case 1:
        if (!(battle_get_part_frame((BattlePartSet*)&self->part_set) < 40.0f))
        {
            ((BattleActor*)self)->turn_to_actor(self->target, (float)0.1f);
            self->action_step++;
        }

        break;
    case 2:
        get_motion_marker((BattlePartSet*)&self->part_set, &marker);

        if (!(marker < 1.0f))
        {
            hand_node = (LibTransform*)self->control_joint2;

            if (hand_node->matrix_ready == 0)
            {
                hand_node->update_transform_matrix();
            }

            position.x = hand_node->transform.m[0][3];
            position.y = hand_node->transform.m[1][3];
            position.z = hand_node->transform.m[2][3];
            position.w = 1.0f;
            rotation = self->rotation;
            s32 data_offset = ((BattlePlayerActor*)self)->find_ability_slot((s32)self->ability) * 8;
            settings.unk1c = 0;
            settings.unk18 = 0;
            skill_data = (void*)((s32)self + data_offset + 0xDA4);
            settings.unk10 = 0;
            settings.unk14 = 0;
            settings.unk04 = 2;
            settings.unk08 = 3;
            settings.unk0c = (s32)&position;
            settings.unk30 = 0;
            settings.unk00 = (s32)skill_data;
            settings.unk14 = (s32)&rotation;
            settings.unk20 = self;
            settings.unk24 = self;
            effect = (void*)(s32)create_effect_from_settings((Battle3AC3F0Object5*)&settings);

            if (effect != 0)
            {
                ((BattleGeneralAttack*)effect)->start_effect_sequencer((void*)battle_get_indexed_entry((BattleIndexedData*)skill_data, (s32)7), 0);
            }

            wave = (BattleKuhazanEffect*)new (0) BattleKuhazanEffect;

            if (wave != 0)
            {
                wave->target = (void*)((s32)self->target);
                wave->attacker = (void*)self;
                ((Battle2B2F50Object2*)&wave->pool)->func_slot2C();
                ability = self->ability;
                wave->attack_kind = 2;
                wave->attack_index = ability;
                wave->position = position;
                func_004CCBE0(&rotation, &direction);
                turn_direction_by_yaw_pitch(&position, (void*)((s32)self->target + 0x60), (FieldVec4A*)&direction, (float)0.05235988f, (float)0.0f);
                wave->direction = direction;
                wave->takes_rotation_direction = 0;
                clear_vector((LibVector4*)&angles);
                func_004CEE30(&angles, &direction, 0.0f);
                func_004CE4C0(&wave->rotation, &angles);
                shape_start = battle_get_indexed_entry((BattleIndexedData*)skill_data, (s32)1);
                shape_data = battle_copy_aligned(shape_start, battle_get_indexed_entry((BattleIndexedData*)skill_data, (s32)2) - shape_start);
                has_failed = 1;

                if (shape_data != 0 && wave->load((void*)(battle_get_indexed_entry((BattleIndexedData*)skill_data, (s32)0)), shape_data, 1) & 0xFF)
                {
                    slot = battle_add_effect((Battle243E90Object3*)(g_battle->app->effects), wave, (s32)1, (s32)2);

                    if (slot >= 0)
                    {
                        wave->power_rate = from_sixteenths(self->get_chain_bonus());
                        ((BattleFireBoltEffect*)wave)->start_model_effect_sequencer((void*)battle_get_indexed_entry((BattleIndexedData*)skill_data, (s32)8), 0);
                        has_failed = 0;
                        wave->pool = 2;
                        wave->slot = slot;
                    }
                }

                if (has_failed)
                {
                    wave->destroy();
                    func_00121FE0(0);
                }
            }

            self->action_step++;
            return;
        }

        break;
    default:
        if (battle_part_is_finished((BattlePartSet*)&self->part_set))
        {
            self->ability_active = 0;
            battle_actor_set_state((Battle2A0720Object4*)self, 0);
            finished_sequencer = (void*)(s32)self->sequencer;

            if (finished_sequencer != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, finished_sequencer, 3);
                self->sequencer = 0;
            }
        }

        break;
    }
}
