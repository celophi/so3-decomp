#include "overlays/3454-00/skills/turrell_mine.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3454-00/skills/roger.h"
#include "overlays/3454-00/skills/tri_funnel.h"
#include "overlays/3454-00/skills/turrell_mine_object.h"
#include "overlays/3454-00/system/battle_setup.h"

class BattleActor;
struct BattleIndexedData;

struct BattlePartSet;

class BattleTurrellMine;
class BattleTurrellMineSetup;
extern u8 D_3E0920[];

/** @brief Keep the effect at its target and finish it at the frame 150. */
void BattleTurrellMineSetup::update()
{
    u8 pause_mask = effect_pause_mask;
    BattleStatus* status = g_battle->status;

    if (has_missing_bits(status->pause_flags, pause_mask) || status->phase >= 9)
    {
        return;
    }

    FieldVec4A position = ((BattleActor*)this->target)->position;
    this->position = position;
    FieldVec4A rotation = ((BattleActor*)this->target)->rotation;
    this->rotation = rotation;
    BattleEffect::update();

    if (!(battle_get_part_frame(&part_set) < 150.0f))
    {
        is_finished = 1;
    }
}

/**
 * @brief Stop the ability and let its setup effect finish.
 */
void BattleRogerActor::stop_turrell_mine()
{
    ability_active = 0;
    has_placed_object = 0;
    release_sequencer(3);

    if (g_battle->status->phase <= 5)
    {
        s32 effect = (s32)ability_effect.object;

        if (effect != 0)
        {
            bool is_loaded = ability_effect.is_registered();

            if (is_loaded != 0)
            {
                battle_set_part_frame((BattlePartSet*)((void*)(effect + 0x1F0)), 150.0f);
            }

            ability_effect.clear();
        }
    }
}

/**
 * @brief Drop the mines one after the other while Roger moves, and end the ability three seconds after the last one.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void BattleRogerActor::drop_turrell_mines()
{
    FieldVec4A position;
    FieldVec4A size;

    if (g_battle->status->phase >= 6)
    {
        ability_active = 0;
        has_placed_object = 0;
        release_sequencer(3);

        return;
    }

    switch (mine_step)
    {
    case 1:
        float interval = mine_interval;
        float timer = mine_timer;
        timer += g_frame_ticks;

        if (!(timer < interval))
        {
            u8 mine_index = dropped_mine_count;
            timer -= interval;
            BattleTurrellMine* new_effect = new (0) BattleTurrellMine;
            BattleTurrellMine* mine = new_effect;

            if (mine != 0)
            {
                mine->set_actors(mine_target, this);
                s32 ability = this->ability;
                mine->set_attack(2, ability);
                mine->position = position = this->position;
                size.x = 1.6f;
                size.y = 1.6f;
                size.z = 1.6f;
                size.w = 1.0f;
                mine->model_scale = size;
                void* record;
                bool has_failed;
                record = (void*)((s32)this + find_ability_slot(this->ability) * 8 + 0xDA4);
                has_failed = 1;

                if (mine->load((void*)battle_get_indexed_entry((BattleIndexedData*)record, 2), battle_get_indexed_entry((BattleIndexedData*)record, 3), 0, 0) &
                    0xFF)
                {
                    BattleEffectManager* manager = g_battle->app->effects;
                    s32 slot = manager->add(mine, 1, 2);

                    if (slot >= 0)
                    {
                        float chain_rate = from_sixteenths(mine_chain_bonus);
                        has_failed = 0;
                        mine->power_rate = chain_rate;
                        mine->ability_record = (s32)record;
                        mine->pool = 2;
                        mine->slot = slot;
                        mine->hit_mode = 1;
                        s32 index = mine_index & 0xFF;
                        mines[index].pool = 2;
                        mines[index].slot = slot;
                        mines[index].serial = manager->get_serial(2, slot);
                    }
                }

                if (has_failed)
                {
                    mine->destroy();
                    mine = 0;
                    FlushCache(0);
                }
            }

            mines[mine_index & 0xFF].object = mine;
            dropped_mine_count++;

            if (dropped_mine_count >= mine_count)
            {
                mine_step = 2;
                timer = 0.0f;
                release_sequencer(3);
            }
        }

        mine_timer = timer;
        break;
    case 2:
        float wait_timer = mine_timer + g_frame_ticks;
        mine_timer = wait_timer;

        if (!(wait_timer < 180.0f))
        {
            ability_active = 0;
            has_placed_object = 0;
        }

        break;
    }
}

/**
 * @brief Store which attack an effect belongs to.
 * @param effect Effect to change.
 * @param kind Kind of the attack.
 * @param index Attack or ability number.
 */
static inline void set_origin(BattleTurrellMineSetup* effect, s32 kind, s32 index)
{
    effect->set_attack(kind, index);
}

/**
 * @brief Update the ability that prepares the mines. The level decides how many there are and how fast they are dropped.
 */
void BattleRogerActor::update_turrell_mine_skill()
{
    u8 step = action_step;

    switch (step)
    {
    case 0:
        ability_active = 0;
        has_placed_object = 0;
        release_sequencer(3);

        for (s32 i = 0; i < 10; i++)
        {
            mines[i].release(0.035714287f);
        }

        end_tri_funnel();
        stop_roger_skill_effects();
        ability_active = 1;
        has_placed_object = 1;
        set_motion(find_ability_slot(ability) * 8 + 0xB8, 0.0f, 0, 0);
        action_step++;
        release_sequencer(3);

        void* record = &ability_data[find_ability_slot(ability)];
        this->sequencer = battle_start_sequencer(this, (void*)battle_get_indexed_entry((BattleIndexedData*)record, (s32)9));
        mine_step = 0;
        dropped_mine_count = 0;
        mine_chain_bonus = get_chain_bonus();
        mine_timer = 0;
        mine_target = target;
        BattleTurrellMineSetup* new_effect = new (0) BattleTurrellMineSetup;
        BattleTurrellMineSetup* effect = new_effect;

        if (effect != 0)
        {
            effect->set_actors(this, this);
            set_origin(effect, 2, ability);
            effect->model->linked = model;
            effect->unk458[0] = 0;
            bool has_failed = 1;
            effect->ends_itself = 1;
            effect->waits_for_particles = 1;

            if (effect->load((void*)battle_get_indexed_entry((BattleIndexedData*)record, (s32)0), battle_get_indexed_entry((BattleIndexedData*)record, (s32)1),
                                    0, 0) &
                0xFF)
            {
                BattleEffectManager* manager = g_battle->app->effects;
                s32 slot = manager->add(effect, 1, 4);

                if (slot >= 0)
                {
                    effect->pool = 4;
                    effect->slot = slot;
                    effect->end_mode = 3;
                    has_failed = 0;
                    effect->end_limit = 0;
                    ability_effect.pool = 4;
                    ability_effect.slot = slot;
                    ability_effect.serial = manager->get_serial((s32)4, slot);
                }
            }

            if (has_failed)
            {
                effect->destroy();
                effect = 0;
                FlushCache(0);
            }
        }

        ability_effect.object = (BattleGeneralAttack*)effect;
        s32 level = get_ability_level(0x56);

        if (level < 0)
        {
            level = -level;
        }

        switch (level)
        {
        case 0:
            *(s32*)&mine_interval = 0;
            mine_count = 0;
            return;
        case 2:
        case 1:
            mine_interval = 50.0f;
            mine_count = 4;
            return;
        case 5:
        case 4:
        case 3:
            mine_interval = 40.0f;
            mine_count = 6;
            return;
        case 7:
        case 6:
            mine_interval = 30.0f;
            mine_count = 8;
            return;
        default:
            mine_interval = 25.0f;
            mine_count = 10;
            return;
        }

        break;
    case 1:
        BattleTurrellMineSetup* effect2 = (BattleTurrellMineSetup*)ability_effect.object;

        if (effect2 != 0)
        {
            bool is_loaded2 = ability_effect.is_registered();

            if (is_loaded2)
            {
                if (effect2->is_finished == 0)
                {
                    return;
                }

                ability_effect.object = 0;
                action_step++;
                return;
            }

            ability_effect.object = 0;
            action_step++;
            return;
        }

        action_step = step + 1;
        break;
    default:
        if (battle_part_is_finished(&part_set))
        {
            mine_step = 1;
            ability_effect.object = 0;
            battle_actor_set_state((Battle2A0720Object4*)this, 0);
        }

        break;
    }
}
