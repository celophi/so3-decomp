#include "overlays/3454-00/magic/lightning_bind.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_sequencer.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/interface/effect_manager.h"
#include "overlays/3454-00/magic/magic_start_effect.h"
#include "overlays/3454-00/system/battle_setup.h"

class BattleActor;
class BattleEffect;

struct Battle3AE190Object;

float func_004CCBE0(void* object0, void* object1);

class Battle386850Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual s32 func_slot1C();

    s32 unk04;
    s32 unk08;
    u8 unk0c[0x2];
    s8 unk0e;
    s8 unk0f;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1c;
    s32 unk20;
    u8 unk24[0x1];
    s8 unk25;
    u8 unk26[0xA];
    FieldVec4A unk30;
    FieldVec4A unk40;
    BattleActor* unk50;
    BattleActorBody* unk54;
    s32 unk58;
    s32 unk5c;
    float unk60;
    s32 unk64;
    s32 unk68;
    float unk6c;
    s8 unk70;
};

/**
 * @brief Shoot the lightning of Lightning Blast from the hand of the caster toward the first target.
 */
void BattleMagicScript::create_lightning_blast()
{
    FieldVec4A position;
    FieldVec4A goal;
    FieldVec4A direction;
    void* allocated = (void*)func_00100AC0(0x80, 0);
    Battle386850Object* blast = (Battle386850Object*)allocated;

    if (allocated != 0)
    {
        *(s32*)((u8*)blast) = (s32)D_15BE40;
        *(s32*)((u8*)blast) = (s32)D_15BE50;
        blast->unk04 = 0;
        blast->unk08 = 0;
        *(s32*)((u8*)blast) = (s32)D_15BE60;
        blast->unk0e = 0;
        blast->unk0f = 0;
        blast->unk10 = 0;
        *(s32*)((u8*)blast) = (s32)D_15ED70;
        blast->unk14 = -1;
        blast->unk18 = -1;
        blast->unk1c = 0;
        blast->unk20 = 0;
        blast->unk25 = 0;
        *(s32*)((u8*)blast) = (s32)D_16C3B0;
        blast->unk5c = 0;
        blast->unk60 = 6.0f;
        blast->unk6c = 1.0f;
        blast->unk70 = 0;
    }

    if (blast != 0)
    {
        LibTransform* hand = (LibTransform*)caster->control_joint2;

        if (hand->matrix_ready == 0)
        {
            hand->update_transform_matrix();
        }

        position.x = hand->transform.m[0][3];
        position.y = hand->transform.m[1][3];
        position.z = hand->transform.m[2][3];
        position.w = 1.0f;
        BattleActorBody* target_actor = (BattleActorBody*)targets[0];
        goal = target_actor->position;
        goal.y -= 0.5f * target_actor->height;
        func_004CCBE0(((u8*)&caster->rotation), &direction);
        turn_direction_by_yaw_pitch(&position, &goal, (Battle3AE190Object*)&direction, 0.5235988f, 0.7853982f);
        direction.w = 0.0f;
        position.x += 20.0f * direction.x;
        position.z += 20.0f * direction.z;
        blast->unk40 = direction;
        blast->unk30 = position;
        blast->unk54 = target_actor;
        blast->unk50 = caster;
        blast->unk64 = 0;
        blast->unk68 = 4;
        blast->unk58 = battle_get_indexed_entry(&data, (s32)0);
        bool has_failed = 1;

        if (blast->func_slot1C() != 0)
        {
            s32 slot = battle_add_effect((Battle243E90Object3*)(g_battle->app->effects), blast, 1, 2);

            if (slot >= 0)
            {
                if (state.is_chained != 0)
                {
                    blast->unk6c = from_sixteenths(caster->get_chain_bonus());
                }

                effects[0].slot = slot;
                has_failed = 0;
                effects[0].pool = 2;
            }
        }

        if (has_failed)
        {
            blast->func_slot10();
            blast = 0;
            func_00121FE0(0);
        }
    }

    effects[0].effect = (BattleEffect*)blast;
    sequencer = (BattleSequencer*)(int)battle_start_sequencer(caster, (void*)battle_get_indexed_entry(&data, (s32)1));
}

struct Battle386B50Object2
{
    u8 unk00[0x70];
    u8 unk70;
};

/**
 * @brief Run the spell Lightning Blast. It ends when the lightning is over; the caster is free after 45 ticks.
 */
void BattleMagicScript::update_lightning_blast_spell()
{
    if (g_battle->status->pause_flags == 0)
    {
        switch (step)
        {
        case 0:
            step = 1;
            LibCharacterRecord* record = (LibCharacterRecord*)((s32)caster->record + 0);
            s32 character_id = record->character_id;

            if (state.is_file_borrowed == 0 || character_id != 2)
            {
                create_magic_start_rings(0, 0.75f);
            }

            if (state.is_file_borrowed != 0)
            {
                state.is_caster_free = 1;
            }

            create_lightning_blast();
            break;
        case 1:
            if (this->sequencer != 0)
            {
                float sequence_time = second_timer + g_frame_ticks;
                second_timer = sequence_time;

                if (!(sequence_time < 35.0f))
                {
                    void* sequencer = this->sequencer;

                    if (sequencer != 0)
                    {
                        schedule_sequencer_release(g_battle->app->sequencers, sequencer, 20);
                        this->sequencer = 0;
                    }
                }
            }

            Battle386B50Object2* blast = (Battle386B50Object2*)effects[0].effect;

            if (blast != 0 && blast->unk70 != 0)
            {
                battle_remove_effect((Battle2440D0Object3*)g_battle->app->effects, effects[0].pool, effects[0].slot);
                effects[0].effect = 0;
                step = 2;
            }

            break;
        case 2:
            if (state.is_caster_free != 0)
            {
                state.is_finished = 1;
                file_index = 0;
                state.is_running = 0;
            }

            break;
        default:
            step = 2;
            break;
        }

        if (state.is_caster_free == 0)
        {
            float time = timer + g_frame_ticks;
            timer = time;

            if (!(time < 45.0f))
            {
                state.is_caster_free = 1;
            }
        }
    }
}
