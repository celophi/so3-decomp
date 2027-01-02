#include "overlays/3454-00/skills/fujin.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_effect_body.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/battle_sequencer.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/effect_owner.h"
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3454-00/skills/nel.h"
#include "overlays/3454-00/system/Init.h"

class Battle2D01A0Object;

/**
 * @brief Let the whirlwind end.
 */
void BattleFujinEffect::fade_out_fujin()
{
    if (fade_timer == 0.0f)
    {
        state = 2;
        advances_motion = 0;
    }

    fade_timer += g_frame_ticks;
}

/**
 * @brief Hit an actor with the whirlwind. The hit has no origin.
 * @param origin Unused.
 * @param contact_point Point of contact.
 * @param actor Actor that was hit.
 */
void BattleEffect::hit_actor_with_fujin(s32 origin, void* contact_point, void* actor)
{
    battle_apply_attack_hit(attacker, actor, contact_point, attack_kind, attack_index, 0, power_rate * power, 0, 0);
}

/** @brief Find the two wind models and the three nodes that spin. */
void BattleFujinEffect::on_model_created()
{
    void* model_scene = model;
    wind_model = (LibColorModel*)lib_find_renderable_entry((LibEntryManager*)model_scene, g_wind01_text);
    spin_nodes[0] = (LibTransform*)lib_find_named_entry((LibEntryManager*)model_scene, g_dummy06_text);
    spin_nodes[1] = (LibTransform*)lib_find_named_entry((LibEntryManager*)model_scene, g_dummy_wind_text);
    spin_nodes[2] = (LibTransform*)lib_find_named_entry((LibEntryManager*)model_scene, g_dummy_box01_text);
    second_wind_model = (LibColorModel*)lib_find_renderable_entry((LibEntryManager*)model_scene, g_box01_text);
}

struct Battle2D01A0Object4
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    FieldVec4A unk70;
    u8 unk80[0x210];
    u8 unk290[20];
    u8 unk2a4;
    u8 unk2a5[0x93];
    BattleActor* unk338;
    u8 unk33c[0x14];
    float unk350;
    u8 unk354[0x14];
    float unk368;
    u8 unk36c;
    u8 unk36d[0x30];
    s8 unk39d;
    u8 unk39e[0xC2];
    Battle2D01A0Object* unk460;
    Battle2C5D70Object4* unk464;
    s32 unk468[3];
    float unk474;
    float unk478;
    float unk47c;
    s8 unk480;
    u8 unk481;
};

class Battle2D01A0Object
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

    virtual void func_slot64();

    virtual void func_slot68();

    virtual void func_slot6C();

    virtual void func_slot70();

    virtual void func_slot74();

    virtual void func_slot78();

    virtual void func_slot7C();

    virtual void func_slot80();

    virtual void func_slot84();

    virtual void func_slot88();

    virtual void func_slot8C();

    u8 unk04[0x55C];
    FieldVec4A unk560;
    u8 unk570[0x260];
    float unk7d0;
};

/**
 * @brief Update the whirlwind: spin it around Nel and hit whoever touches it. When its time is up it stays where it is, gets wider and fades out.
 */
void BattleFujinEffect::update()
{
    Battle2D01A0Object4* self = (Battle2D01A0Object4*)this;
    float opacity;
    s32 node_index;
    void* node_rotation;
    FieldVec4A node_angles;
    FieldVec4A new_scale;
    FieldVec4A hit_position;
    FieldVec4A color;

    if (has_missing_bits(g_battle->status->pause_flags, self->unk2a4) || g_battle->status->phase >= 9)
    {
        return;
    }

    ((BattleEffect*)self)->BattleEffect::update();
    Battle2D01A0Object* wind_model = self->unk460;

    if (wind_model != 0)
    {
        float texture_offset = self->unk474 + 0.022727273f * g_frame_ticks;

        if (!(texture_offset <= 1.0f))
        {
            texture_offset -= 1.0f;
        }

        self->unk474 = texture_offset;
        wind_model->unk7d0 = texture_offset;
    }

    node_index = 0;

    while (node_index < 3)
    {
        s32 spin_node = self->unk468[node_index];
        node_rotation = (void*)(spin_node + 0x30);

        if (spin_node != 0)
        {
            ((LibVector4*)&node_angles)->set_angles_from_quaternion((LibVector4*)node_rotation);
            float yaw = node_angles.y + g_frame_ticks * D_3E0478[node_index];
            node_angles.y = yaw;

            if (!(yaw < 6.2831855f))
            {
                node_angles.y = yaw - 6.2831855f;
            }

            lib_quaternion_from_euler((FieldVec4B*)node_rotation, (float*)&node_angles);
        }

        node_index++;
    }

    u8 step = self->unk36c;

    if (step < 3)
    {
        self->unk60 = self->unk338->position;
    }

    if ((step & 0xFF) >= 2)
    {
        float growth_time = self->unk478;
        float width = 1.0f + 0.0005f * growth_time * growth_time;
        new_scale.y = 1.0f;
        new_scale.w = 1.0f;
        new_scale.x = width;
        new_scale.z = width;
        self->unk70 = new_scale;
        growth_time += g_frame_ticks;
        self->unk478 = growth_time;
    }

    switch (step & 0xFF)
    {
    case 0:
        float start_time = self->unk368 + g_frame_ticks;
        self->unk368 = start_time;

        if (!(start_time < 84.0f))
        {
            self->unk36c++;
            self->unk480 = 1;
            self->unk350 = 8.0f;
        }

        break;
    case 1:
        if (g_battle->status->phase >= 6)
        {
            self->unk36c++;
            return;
        }

        hit_position = self->unk60;
        float height = self->unk338->height;
        hit_position.y -= 0.5f * height;
        ((BattleEffectOwner*)self->unk290)->test_effect_hit(&hit_position, HITS_TARGET_SIDE | HITS_ACTORS, FIRST_HIT_SHAPE);
        float time = self->unk368 + g_frame_ticks;
        self->unk368 = time;

        if (!(time < self->unk47c))
        {
            self->unk36c++;
            return;
        }

        break;
    case 2:
        Battle2D01A0Object* fading_model = self->unk460;
        opacity = 0.0f;

        if (fading_model != 0)
        {
            color = fading_model->unk560;
            opacity = color.w - 0.033333335f * g_frame_ticks;
            opacity = ee_max(opacity, 0.0f);
            color.w = opacity;
            Battle2D01A0Object* first_model = self->unk460;
            first_model->unk560 = color;
            first_model->func_slot8C();
            Battle2C5D70Object4* second_model = self->unk464;

            if (second_model != 0)
            {
                second_model->unk560 = color;
                second_model->func_slot8C();
            }
        }
        else if (self->unk464 != 0)
        {
            FieldVec4A second_color = self->unk464->unk560;
            opacity = second_color.w - 0.033333335f * g_frame_ticks;
            opacity = ee_max(opacity, 0.0f);
            second_color.w = opacity;
            Battle2C5D70Object4* only_second_model = self->unk464;
            only_second_model->unk560 = second_color;
            only_second_model->func_slot8C();
        }

        if (opacity <= 0.0f)
        {
            ((BattleEffectOwner*)self->unk290)->stop_effect_emitters();
            self->unk36c++;
            return;
        }

        break;
    default:
        if (!((BattleEffectOwner*)self->unk290)->has_live_particles())
        {
            self->unk39d = 1;

            if (self->unk481 != 0)
            {
                ((BattleEffectOwner*)self->unk290)->release();
            }
        }

        break;
    }
}

/** @brief Destroy the object. */
BattleFujinEffect::~BattleFujinEffect()
{
}

/**
 * @brief Remove the whirlwind once it has finished and end the ability. When the battle is over it is faded out.
 */
void BattleNelActor::update_active_fujin()
{
    if (g_battle->status->phase <= 4)
    {
        BattleFujinEffect* effect = fujin_effect.object;

        if (effect != 0)
        {
            if (effect->is_finished != 0)
            {
                ability_active = 0;
                has_placed_object = 0;
                g_battle->app->effects->remove(fujin_effect.pool, fujin_effect.slot);
                release_sequencer(3);
            }
        }
        else
        {
            ability_active = 0;
            has_placed_object = 0;
            release_sequencer(3);
        }
    }
    else
    {
        BattleFujinEffect* ending_effect = fujin_effect.object;

        if (ending_effect != 0)
        {
            bool is_loaded = fujin_effect.is_registered();

            if (is_loaded != 0)
            {
                ending_effect->is_fading = 1;
                ending_effect->fade_rate = 0.035714287f;
                ending_effect->releases_itself = 1;
            }

            fujin_effect.clear();
        }
    }
}

class BattleActor;
struct BattleIndexedData;

extern float D_3E0460[];

/** @brief Update Fujin: create the whirlwind around Nel. Its time grows with the level of the ability. */
void BattleNelActor::update_fujin_skill()
{
    float extra_time;

    switch (action_step)
    {
    case 0:

        stop_nel_skill_effects();
        ability_active = 1;
        has_placed_object = 1;
        set_motion(find_ability_slot(this->ability) * 8 + 0xB8, 0.0f, 0, 0);
        release_sequencer(3);

        void* ability_data = &this->ability_data[find_ability_slot(this->ability)];
        sequencer = (BattleSequencer*)((s32)battle_start_sequencer(this, (void*)battle_get_indexed_entry((BattleIndexedData*)ability_data, 5)));
        BattleFujinEffect* made = new (0) BattleFujinEffect;
        BattleFujinEffect* effect = made;

        if (effect != 0)
        {
            effect->set_actors(target, this);
            s32 ability = this->ability;
            effect->set_attack(2, ability);
            FieldVec4A start_position = position;
            effect->position = start_position;
            effect->loops_motion = 0;
            void* manager = (void*)battle_get_indexed_entry((BattleIndexedData*)ability_data, 2);
            s32 shape_data = battle_copy_aligned((s32)manager, battle_get_indexed_entry((BattleIndexedData*)ability_data, 3) - (s32)manager);
            bool has_failed = 1;

            if (shape_data != 0)
            {
                if (effect->load((void*)(battle_get_indexed_entry((BattleIndexedData*)ability_data, 0)),
                                        battle_get_indexed_entry((BattleIndexedData*)ability_data, 1), shape_data, 1) &
                    0xFF)
                {
                    s32 effect_slot;
                    BattleEffectManager* effects = g_battle->app->effects;
                    effect_slot = effects->add(effect, 1, 2);

                    if (effect_slot >= 0)
                    {
                        float chain_bonus = from_sixteenths(get_chain_bonus());
                        has_failed = 0;
                        effect->power_rate = chain_bonus;
                        effect->hit_mode = HIT_EVERY_ACTOR;
                        effect->pool = 2;
                        effect->slot = effect_slot;
                        fujin_effect.pool = 2;
                        fujin_effect.slot = effect_slot;
                        fujin_effect.serial = effects->get_serial(2, effect_slot);
                        s32 level = get_ability_level(0x43);

                        if (level < 0)
                        {
                            level = -level;
                        }

                        switch (level)
                        {
                        case 0:
                            extra_time = 0.0f;
                            break;
                        case 3:
                        case 2:
                        case 1:
                            extra_time = 180.0f;
                            break;
                        case 7:
                        case 6:
                        case 5:
                        case 4:
                            extra_time = 300.0f;
                            break;
                        default:
                            extra_time = 480.0f;
                            break;
                        }

                        effect->duration = 84.0f + extra_time;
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

        fujin_effect.object = effect;
        action_step++;
        action_counter2 = 0;
        break;
    default:
        if (motion_player.is_finished())
        {
            battle_actor_set_state((Battle2A0720Object4*)this, 0);
        }

        break;
    }
}
