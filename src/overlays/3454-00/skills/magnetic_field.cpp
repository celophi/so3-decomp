#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_effect_body.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/base_polygon_object.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3454-00/skills/magnetic_field_object.h"
#include "overlays/3454-00/skills/maria.h"
#include "overlays/3454-00/system/battle_setup.h"

class BattleGeneralAttack;
struct BattleIndexedData;

extern const char g_bip01_r_hand_text[];
extern const char g_bip01_l_hand_text[];

/** @brief Destroy the object. */
BattleMagneticFieldEffect::~BattleMagneticFieldEffect()
{
}

/** @brief Update Magnetic Field: create the field around Maria and wait for the end of the motion. */
void BattleMariaActor::update_magnetic_field_skill()
{
    BattleMagneticFieldEffect* effect;
    BattleMagneticFieldEffect* made;
    void* ability_data;
    bool has_failed;
    s32 effect_slot;
    BattleEffectManager* manager;
    float chain_bonus;
    BattleSequencer* last_sequencer;
    BattleSequencer* old_sequencer;

    FieldVec4A start_position;

    switch (action_step)
    {
    case 0:
        stop_maria_skill_effects();
        ability_active = 1;
        has_placed_object = 1;
        unkcc0 = 0;
        set_motion(find_ability_slot(this->ability) * 8 + 0xB8, 0.0f, 0, 0);
        motion_player.set_repeat((u8)0);
        action_step++;
        release_sequencer(3);

        sequencer = battle_start_sequencer(
            this, (void*)battle_get_indexed_entry((BattleIndexedData*)(void*)(&this->ability_data[find_ability_slot(this->ability)]),
                                                  (s32)4));
        made = new (0) BattleMagneticFieldEffect;
        effect = made;

        if (effect != 0)
        {
            effect->set_actors(target, this);
            s32 ability = this->ability;
            effect->set_attack(2, ability);
            effect->unk458[0] = 0;
            effect->has_filters = 1;
            effect->position = start_position = position;
            ability_data = &this->ability_data[find_ability_slot(this->ability)];
            has_failed = 1;

            if (effect->load((void*)(battle_get_indexed_entry((BattleIndexedData*)ability_data, (s32)0)),
                                    battle_get_indexed_entry((BattleIndexedData*)ability_data, (s32)1), 0, 0) &
                0xFF)
            {
                manager = g_battle->app->effects;
                effect_slot = manager->add(effect, 1, 2);

                if (effect_slot >= 0)
                {
                    chain_bonus = from_sixteenths(get_chain_bonus());
                    has_failed = 0;
                    effect->power_rate = chain_bonus;
                    effect->pool = 2;
                    effect->slot = effect_slot;
                    effect->hit_interval = 30.0f;
                    magnetic_field_effect.pool = 2;
                    magnetic_field_effect.slot = effect_slot;
                    magnetic_field_effect.serial = manager->get_serial((s32)2, effect_slot);
                    ((BattleGeneralAttack*)effect)->start_effect_sequencer((void*)battle_get_indexed_entry((BattleIndexedData*)ability_data, (s32)5), (s32)0);
                }
            }

            if (has_failed)
            {
                effect->destroy();
                effect = 0;
                FlushCache(0);
            }
        }

        magnetic_field_effect.object = effect;
        break;
    default:
        if (motion_player.is_finished())
        {
            battle_actor_set_state((Battle2A0720Object4*)this, 0);
            release_sequencer(3);
        }

        break;
    }
}
