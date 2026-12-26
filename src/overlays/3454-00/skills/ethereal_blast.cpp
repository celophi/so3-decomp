#include "overlays/3454-00/skills/ethereal_blast.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_records.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/battle_sequencer.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/effect_owner.h"
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3454-00/skills/fate_enchant_weapon.h"
#include "overlays/3454-00/skills/fayt.h"
#include "overlays/3454-00/system/battle_setup.h"

class BattleEtherealBlastEffect;

struct Battle2B5C60Object
{
    u8 unk00[0x22C];
    float unk22c;
};

/**
 * @brief Start to end the beam: stop its emitters and let its light fade.
 * @param self Beam effect.
 */
void fade_out_ethereal_blast(BattleEtherealBlastEffect* self)
{
    if (self->fade_timer == 0.0f)
    {
        self->is_ending = 1;
        stop_effect_emitters(&self->pool);
        self->advances_motion = 0;
        self->light = (Battle2B5C60Object*)self->model->lib_find_light_entry((const char*)D_3E06D8);
        Battle2B5C60Object* light = self->light;

        if (light != 0)
        {
            self->light_brightness = light->unk22c;
        }

        self->timer = 0.0f;
    }

    self->fade_timer += g_frame_ticks;
}

void test_effect_hit(BattleEffectOwner* self, void* object, u8 value, s8 value2);

/** @brief Update the beam. It hits between the times 52 and 80, and its light fades when it ends. */
void BattleEtherealBlastEffect::update()
{
    FieldVec4A position;

    if (!!has_missing_bits(g_battle->status->pause_flags, effect_pause_mask) || g_battle->status->phase >= 9)
    {
        return;
    }

    BattleEffect::update();

    if (is_ending == 0)
    {
        u8 state = this->state;

        if (state == 0)
        {
            float time = timer;

            if (52.0f <= time)
            {
                if (80.0f <= time)
                {
                    this->state = state + 1;
                }

                if (get_emitter_position((BattleEffectOwner*)&pool, &position, 1) == 0)
                {
                    position = ((BattleActor*)target)->position;
                    float height = ((BattleActor*)target)->height;
                    position.y -= 0.55f * height;
                }

                test_effect_hit((BattleEffectOwner*)&pool, &position, 0xF, 4);
            }
        }
        else if (((BattleEffectOwner*)(&pool))->has_live_particles() == 0)
        {
            static_cast<BattleEffectOwner&>(*this).release();
        }
    }
    else if (light != 0 && second_step == 0)
    {
        float brightness = light_brightness * (1.0f - 0.05f * timer);
        brightness = ee_max(brightness, 0.0f);
        (light)->unk22c = brightness;

        if (brightness == 0.0f)
        {
            second_step++;
        }
    }
    else if (((BattleEffectOwner*)(&pool))->has_live_particles() == 0)
    {
        static_cast<BattleEffectOwner&>(*this).release();
    }

    timer += g_frame_ticks;
}

/** @brief Destroy the object. */
BattleEtherealBlastEffect::~BattleEtherealBlastEffect()
{
}

struct Battle2B5FB0Object
{
    u8 unk00[0x50];
    s32 unk50;
    u8 unk54[0x97];
    s8 unkeb;
    u8 unkec[0x1A4];
    u8 unk290[216];
    s32 unk368;
    u8 unk36c[0xF4];
    Battle2B5C60Object* unk460;
    float unk464;
    s8 unk468;
};

/**
 * @brief Stop the ability and let its beam fade.
 */
void BattleFaytActor::stop_ethereal_blast()
{
    ability_active = 0;
    release_sequencer(3);

    if (g_battle->status->phase <= 5)
    {
        Battle2B5FB0Object* effect = (Battle2B5FB0Object*)ability_effect.object;

        if (effect != 0)
        {
            bool is_loaded = ability_effect.is_registered();

            if (is_loaded != 0)
            {
                effect->unk468 = 1;
                stop_effect_emitters(effect->unk290);
                effect->unkeb = 0;
                effect->unk460 = (Battle2B5C60Object*)((LibScene*)effect->unk50)->lib_find_light_entry((const char*)D_3E06D8);
                Battle2B5C60Object* light = effect->unk460;

                if (light != 0)
                {
                    effect->unk464 = light->unk22c;
                }

                effect->unk368 = 0;
            }

            ability_effect.clear();
        }
    }
    else
    {
        ability_effect.object = 0;
    }
}

/**
 * @brief Update the ability that shoots a beam. It creates a flash and the beam, then waits for the motion to end.
 */
void BattleFaytActor::update_ethereal_blast_skill()
{
    FieldVec4A position;
    FieldVec4A rotation;

    switch (action_step)
    {
    case 0:
    {
        end_enchant_weapon();
        ability_active = 1;
        set_motion(find_ability_slot(ability) * 8 + 0xB8, 0.0f, 0, 0);
        BattleIndexedData* record = &ability_data[find_ability_slot(ability)];

        release_sequencer(3);

        sequencer = battle_start_sequencer(this, (void*)battle_get_indexed_entry(record, (s32)7));
        position = this->position;
        rotation = *(FieldVec4A*)&sound_emitter->orientation;
        BattleEffectSettings settings;
        settings.animation_entry = 1;
        settings.position = &position;
        settings.data = record;
        settings.model_entry = 0;
        settings.rotation = &rotation;
        settings.parent = model;
        settings.attacker = this;
        settings.target = target;
        create_effect_from_settings(&settings);
        BattleEtherealBlastEffect* new_effect = new (0) BattleEtherealBlastEffect;
        BattleEtherealBlastEffect* effect = new_effect;

        if (effect != 0)
        {
            effect->set_actors(target, this);
            s32 index = ability;
            effect->set_attack(2, index);
            effect->position = position;
            effect->rotation = rotation;
            effect->unk458[0] = 0;
            s32 source = battle_get_indexed_entry(record, (s32)4);
            s32 copy = battle_copy_aligned(source, battle_get_indexed_entry(record, (s32)5) - source);
            bool has_failed = 1;

            if (copy != 0)
            {
                if (effect->load((void*)battle_get_indexed_entry(record, (s32)2),
                                        battle_get_indexed_entry(record, (s32)3), copy, 1) &
                    0xFF)
                {
                    s32 slot;
                    BattleEffectManager* manager = g_battle->app->effects;
                    slot = manager->add(effect, 1, 2);

                    if (slot >= 0)
                    {
                        effect->power_rate = from_sixteenths(get_chain_bonus());
                        effect->shape_follows_node = 1;
                        effect->shape_node = (void*)lib_find_named_entry((const LibEntryManager*)effect->model, (const char*)D_3E06E0);
                        effect->pool = 2;
                        effect->slot = slot;
                        ability_effect.pool = 2;
                        has_failed = 0;
                        ability_effect.slot = slot;
                        ability_effect.serial = manager->get_serial((s32)2, slot);
                    }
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
        action_step++;
        break;
    }
    default:
        if (battle_part_is_finished(&part_set))
        {
            ability_active = 0;
            ability_effect.object = 0;
            battle_actor_set_state((Battle2A0720Object4*)this, 0);

            release_sequencer(3);
        }

        break;
    }
}
