#include "overlays/3454-00/skills/kikousyou.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_records.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/interface/effect_manager.h"
#include "overlays/3454-00/skills/kikousyou_object.h"
#include "overlays/3454-00/system/battle_setup.h"

class BattleActor;
class BattleGeneralAttack;
struct BattleIndexedData;

struct BattleIndexedDataBlock;
struct BattlePartSet;
class BattlePlayerActor;

class Battle2E5FF0Object4;
class Battle2E78D0Object5;

extern u8 D_3E0E28[];
extern u8 D_3E0E58[];

float func_004CCBE0(void* object0, void* object1);

struct Battle2E37F0ObjectBase
{
    u8 unk00[0xC];
};

class Battle2E37F0Object : public Battle2E37F0ObjectBase
{
public:
    virtual void func_slot08(s32 value0);
};

/** @brief Destroy the effect with its burst of sparks. */
BattleKikousyouEffect::~BattleKikousyouEffect()
{
    Battle2E37F0Object* burst = this->burst;

    if (burst != 0)
    {
        if (burst != 0)
        {
            burst->func_slot08(1);
        }

        this->burst = 0;
    }
}

struct Battle2E38C0Object6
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
    s16 unk28;
    s16 unk2a;
    s32 unk2c;
    s8 unk30;
    u8 unk31[0xB];
};

/**
 * @brief Run Albel's Kikousyou: an effect while he prepares, then the shot that flies from his hand.
 * @param self Actor to work on.
 */
void update_albel_kikousyou(BattleAlbelActor* self)
{
    bool is_loaded;
    void* palm_data;
    s32 shape_data;
    float chain_rate;
    bool has_failed;
    s32 aura_wall;
    s32 slot;
    void* skill_data;
    void* finished_sequencer;
    void* old_sequencer;
    s32 shape_start;
    LibTransform* node;
    float marker;
    Battle2E38C0Object6 settings;
    FieldVec4A position;
    FieldVec4A rotation;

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
            is_loaded = battle_is_effect_loaded((Battle243D50Object*)(g_battle->app->effects), self->aura_wall_pool, self->aura_wall_slot, self->aura_wall_serial);

            if (is_loaded)
            {
                battle_set_part_frame((BattlePartSet*)((void*)(aura_wall + 0x1F0)), 300.0f);
            }

            self->aura_wall = 0;
            self->aura_wall_pool = -1;
            self->aura_wall_slot = -1;
            self->aura_wall_serial = -1;
        }

        self->ability_active = 1;
        self->set_motion(((BattlePlayerActor*)self)->find_ability_slot(self->ability) * 8 + 0xB8, 0.0f, 0, 0);
        void* running_sequencer = (void*)(s32)self->sequencer;

        if (running_sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, running_sequencer, 3);
            self->sequencer = 0;
        }

        skill_data = &self->ability_data[((BattlePlayerActor*)self)->find_ability_slot(self->ability)];
        self->sequencer = (BattleSequencer*)((s32)battle_start_sequencer(self, (void*)battle_get_indexed_entry((BattleIndexedData*)skill_data, 7)));
        settings.unk1c = 0;
        settings.unk18 = 0;
        settings.unk10 = 0;
        settings.unk14 = 0;
        settings.unk00 = (s32)skill_data;
        settings.unk08 = 1;
        settings.unk0c = (s32)&self->position;
        settings.unk30 = 0;
        settings.unk04 = 0;
        settings.unk14 = (s32)&self->rotation;
        settings.unk18 = (s32)self->model;
        settings.unk20 = self;
        settings.unk24 = self;
        s32 start_effect = (s32)create_effect_from_settings((Battle3AC3F0Object5*)&settings);

        if (start_effect != 0)
        {
            self->skill_effect.pool = settings.unk2a;
            self->skill_effect.slot = settings.unk28;
            self->skill_effect.serial = settings.unk2c;
        }

        self->skill_effect.object = (BattleGeneralAttack*)start_effect;
        self->action_step++;
        break;
    case 1:
        if (!(battle_get_part_frame((BattlePartSet*)&self->part_set) < 30.0f))
        {
            ((BattleActor*)self)->turn_to_actor(self->target, 0.2f);
            self->action_step++;
        }

        break;
    case 2:
        get_motion_marker((BattlePartSet*)&self->part_set, &marker);

        if (!(marker < 1.0f))
        {
            self->skill_effect.object = 0;

            if (g_battle->status->phase <= 5)
            {
                BattleKikousyouEffect* palm = (BattleKikousyouEffect*)new (0) BattleKikousyouEffect;

                if (palm != 0)
                {
                    palm->target = (void*)((s32)self->target);
                    palm->attacker = (void*)self;
                    ((Battle2B2F50Object2*)&palm->pool)->func_slot2C();
                    s32 ability = self->ability;
                    palm->attack_kind = 2;
                    palm->attack_index = ability;
                    node = (LibTransform*)func_00473390(self->model, D_3E0E28);

                    if (node->matrix_ready == 0)
                    {
                        node->update_transform_matrix();
                    }

                    position.x = node->transform.m[0][3];
                    position.y = node->transform.m[1][3];
                    position.z = node->transform.m[2][3];
                    position.w = 1.0f;
                    palm->position = position;
                    palm->rotation = rotation = *(FieldVec4A*)&self->sound_emitter->orientation;
                    palm_data = &self->ability_data[((BattlePlayerActor*)self)->find_ability_slot(self->ability)];
                    shape_start = battle_get_indexed_entry((BattleIndexedData*)palm_data, 4);
                    shape_data = battle_copy_aligned(shape_start, battle_get_indexed_entry((BattleIndexedData*)palm_data, 5) - shape_start);
                    palm->unk458[0] = 0;
                    has_failed = 1;

                    if (shape_data != 0)
                    {
                        if (palm->load((void*)(battle_get_indexed_entry((BattleIndexedData*)palm_data, 2)),
                                              battle_get_indexed_entry((BattleIndexedData*)palm_data, 3), shape_data, 1) &
                            0xFF)
                        {
                            slot = battle_add_effect((Battle243E90Object3*)(g_battle->app->effects), palm, 1, 2);

                            if (slot >= 0)
                            {
                                chain_rate = from_sixteenths(self->get_chain_bonus());
                                has_failed = 0;
                                palm->power_rate = chain_rate;
                                palm->pool = 2;
                                palm->slot = slot;
                            }
                        }
                    }

                    if (has_failed)
                    {
                        palm->destroy();
                        func_00121FE0(0);
                    }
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
