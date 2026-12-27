#include "overlays/3253-00/magic/gravitation_object.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_effect_body.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_element.h"
#include "overlays/3253-00/characters/character_element2.h"
#include "overlays/3253-00/characters/character_element3.h"
#include "overlays/3253-00/effects/battle_field_modifier.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/effects/general_attack_object.h"
#include "overlays/3253-00/interface/camera_motion.h"
#include "overlays/lib/scene.h"

class BattleActor;

struct BattleMotionPlayer;

struct Battle388FE0Object3;
struct ObjAAAA0;

extern float D_3DE160[];
extern const char g_uzu_text[];
extern const char g_sphere00_text[];

/**
 * @brief Find the joints and the two meshes with moving textures in the model.
 * TODO: My guess is that the two nodes are meshes with moving textures; the update writes two values per node that run from 0 to 1.
 */
void BattleGravitationEffect::on_model_created()
{
    this->BattleEffectBody::on_model_created();
    void* model = this->model;
    first_mesh = (void*)lib_find_renderable_entry((LibEntryManager*)model, g_uzu_text);
    second_mesh = (s32)lib_find_renderable_entry((LibEntryManager*)model, g_sphere00_text);
}

struct Battle388FE0Object2
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x180];
    u8 unk1f0[180];
    u8 unk2a4;
    u8 unk2a5[0x63];
    float unk308[11];
    BattleActor* unk334;
    void* unk338;
    u8 unk33c[0x30];
    u8 unk36c;
    u8 unk36d[0x263];
    Battle388FE0Object3* unk600[2];
    float unk608[4];
    s32 unk618;
    float unk61c;
};

struct Battle388FE0Object3
{
    u8 unk00[0x7D0];
    float unk7d0;
    float unk7d4;
};

struct Battle388FE0Object9
{
    float unk00;
    float unk04;
    s32 unk08;
    u8 unk0c[0x4];
};

/**
 * @brief Update the gravity field. While it is open it slows the actors on the side of the target and holds them still at random.
 */
void BattleGravitationEffect::update()
{
    Battle388FE0Object2* self = (Battle388FE0Object2*)this;
    Battle388FE0Object9 shake;
    FieldVec4A position;
    FieldVec4A center;
    FieldVec4A end_position;

    if (!has_missing_bits(g_battle->status->pause_flags, self->unk2a4))
    {
        BattleGeneralAttack::update();

        for (s32 i = 0; i < 2; i++)
        {
            Battle388FE0Object3* mesh = self->unk600[i];

            if (mesh != 0)
            {
                s32 index = i * 2;

                for (s32 axis = 0; axis < 2; axis++, index++)
                {
                    float offset = self->unk608[index] + g_frame_ticks * D_3DE160[index];

                    if (!(offset <= 1.0f))
                    {
                        offset -= 1.0f;
                    }
                    else if (offset < 0.0f)
                    {
                        offset += 1.0f;
                    }

                    self->unk608[index] = offset;

                    if (axis == 0)
                    {
                        mesh->unk7d0 = offset;
                    }
                    else
                    {
                        mesh->unk7d4 = offset;
                    }
                }
            }
        }

        switch (self->unk36c)
        {
        case 0:
            if (!(((BattleEffectBody*)self)->motion_player.get_frame() < 218.0f))
            {
                shake.unk08 = 0;
                shake.unk00 = 6.0f;
                shake.unk04 = 6.0f;
                position = self->unk60;
                (g_battle->app->camera)->start_battle_camera_shake((FieldVec4A*)&shake, (FieldVec4A*)&position, 416.0f, 0.1f);
                void* field_modifiers = (void*)g_battle->app->stage_holder->stage->field_modifier;
                BattleSinkingGround* modifier = (BattleSinkingGround*)new (184, g_gravitation_object_cpp_name) BattleSinkingGround;

                if (modifier != 0)
                {
                    modifier->unk10 = position;
                    modifier->unk20 = 1000.0f;
                    modifier->unk24 = 200.0f;
                    modifier->unk28 = 50.0f;
                    modifier->unk2c = 20.0f;
                    modifier->unk54 = 2;
                    add_field_modifier((Battle3B1590Object2*)field_modifiers, (BattleFieldModifier*)modifier);
                }

                if (modifier == 0)
                {
                    battle_show_debug_text(new (195, g_gravitation_object_cpp_name) BattleDebugText, g_gravitation_field_modify_data_text);
                }

                self->unk36c++;
                return;
            }

            break;
        case 1:
            if (g_battle->status->phase <= 4)
            {
                center = self->unk60;
                s32 target_side = self->unk334->is_enemy;
                s32 i;
                BattleCharacterManager* actors = g_battle->app->characters;

                for (i = 0; i < 11; i++)
                {
                    void* actor = (actors->actors)[i];

                    if (actor != 0 && target_side == ((BattleActor*)actor)->is_enemy &&
                        !((BattleActor*)actor)->is_down() && !is_out_of_battle((const BattleObjectB84*)actor) &&
                        is_actor_in_range(&center, (BattleActor*)actor, 1000.0f))
                    {
                        extend_slow_time((ObjAAAA0*)actor, 10.0f);

                        if (self->unk308[i] <= 0.0f)
                        {
                            if (!(self->unk618 & (s32)resident_next_random_word()))
                            {
                                self->unk308[i] = self->unk61c;
                            }
                        }
                        else if (!((BattleActor*)actor)->get_actor_disable_flags())
                        {
                            ((BattleActor*)actor)->func_002AFE70();
                            self->unk308[i] -= g_frame_ticks;
                        }
                    }
                }
            }

            if (!(((BattleEffectBody*)self)->motion_player.get_frame() < 320.0f))
            {
                void* old_field_modifiers = (void*)g_battle->app->stage_holder->stage->field_modifier;
                BattleRisingGround* end_modifier = (BattleRisingGround*)new (247, g_gravitation_object_cpp_name) BattleRisingGround;

                if (end_modifier != 0)
                {
                    end_modifier->unk10 = end_position = self->unk60;
                    end_modifier->unk20 = 1000.0f;
                    end_modifier->unk24 = 200.0f;
                    end_modifier->unk28 = 50.0f;
                    end_modifier->unk2c = 20.0f;
                    end_modifier->unk54 = 2;
                    add_field_modifier((Battle3B1590Object2*)old_field_modifiers, (BattleFieldModifier*)end_modifier);
                }

                if (end_modifier == 0)
                {
                    battle_show_debug_text(new (260, g_gravitation_object_cpp_name) BattleDebugText, g_gravitation_field_modify_data_text);
                }

                self->unk36c++;
            }

            break;
        }
    }
}

/**
 * @brief Load the gravity field. The level of the spell decides how often and how long it holds actors still.
 * @param model_data Model file.
 * @param animation_data Animation file.
 * @param shape_data Hit shape file, or zero.
 * @param owns_shape_data Nonzero if the effect frees the hit shape.
 * @return One if the effect was loaded, zero otherwise.
 */
s32 BattleGravitationEffect::load_gravitation(void* model_data, s32 animation_data, s32 shape_data, s32 owns_shape_data)
{
    float hold_time;
    s32 chance_mask;

    if (!(load_general_attack(model_data, animation_data, shape_data, owns_shape_data) & 0xFF))
    {
        return 0;
    }

    s32 level = ((BattleActor*)attacker)->get_ability_mastery(0x18);

    if (level < 0)
    {
        level = -level;
    }

    switch (level)
    {
    case 0:
        hold_time = 0.0f;
        chance_mask = -1;
        break;
    case 3:
    case 2:
    case 1:
        hold_time = 30.0f;
        chance_mask = 0x1FF;
        break;
    case 7:
    case 6:
    case 5:
    case 4:
        hold_time = 45.0f;
        chance_mask = 0xFF;
        break;
    default:
        chance_mask = 0x7F;
        hold_time = 60.0f;
        break;
    }

    hold_chance_mask = chance_mask;
    this->hold_time = hold_time;
    ((BattleActor*)this)->loop_motion_section(9, 1, 1, 0);
    return 1;
}
