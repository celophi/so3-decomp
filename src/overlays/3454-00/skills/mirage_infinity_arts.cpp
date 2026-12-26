#include "overlays/3454-00/skills/mirage_infinity_arts.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/battle_sequencer.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/general_attack_object.h"
#include "overlays/3454-00/system/battle_setup.h"
#include "overlays/3454-00/skills/mirage.h"

class BattleActor;
class BattleEffect;
class BattleGeneralAttack;
struct BattleIndexedData;

struct BattlePartSet;
class BattlePlayerActor;

extern u8 D_1617D0[];
extern u8 D_3E0160[];
extern u8 D_3E0180[];
extern Battle2B2050Object2 D_3E01F0[];
extern Battle2B2050Object2 D_3E0220[];
extern float D_3E023C[];
extern Battle2B2050Object2 D_3E0250[];
extern u8 D_3E0F08[];
extern u8 D_3E0F98[];
extern u8 D_3E0FF8[];

/**
 * @brief Run Mirage's Infinity Arts: ten hits, turning to the target and moving the attack along between them.
 * @param self Actor to work on.
 */
void update_mirage_infinity_arts(BattleMirageActor* self)
{
    u8 step = self->action_step;

    switch (step)
    {
    case 0:
    {
        self->ability_active = 1;
        self->set_motion(((BattlePlayerActor*)self)->find_ability_slot((s32)self->ability) * 8 + 0xB8, 0.0f, 0, 0);
        self->action_step++;
        self->release_sequencer(3);

        BattleIndexedData* skill_data = &self->ability_data[((BattlePlayerActor*)self)->find_ability_slot((s32)self->ability)];
        self->sequencer = (BattleSequencer*)((int)battle_start_sequencer(self, (void*)battle_get_indexed_entry(skill_data, (s32)5)));
        BattleAttackSettings settings;
        settings.data = skill_data;
        settings.model_entry = 0;
        settings.animation_entry = 2;
        settings.shape_entry = 1;
        settings.position = &self->position;
        settings.rotation = &self->rotation;
        settings.emitter_count = 8;
        settings.attacker = self;
        settings.target = self->target;
        settings.attack_kind = 2;
        settings.attack_index = self->ability;
        settings.hit_interval = 12.0f;
        BattleGeneralAttack* attack = create_attack_from_settings(&settings);

        if (attack != 0)
        {
            attack->power_rate = from_sixteenths(self->get_chain_bonus());
            attack->shape_follows_node = 1;
            attack->shape_node = (void*)lib_find_named_entry(attack->model, (const char*)D_3E0F08);
            attack->add_window(4, 21.0f, 28.0f);
            s32 second_window = attack->add_window(4, 54.0f, 70.0f);
            s32 third_window = attack->add_window(4, 94.0f, 100.0f);
            s32 fourth_window = attack->add_window(4, 114.0f, 118.0f);
            s32 fifth_window = attack->add_window(4, 131.0f, 134.0f);
            s32 sixth_window = attack->add_window(4, 158.0f, 162.0f);
            s32 seventh_window = attack->add_window(4, 175.0f, 180.0f);
            s32 eighth_window = attack->add_window(4, 204.0f, 213.0f);
            s32 ninth_window = attack->add_window(4, 234.0f, 242.0f);
            s32 last_window = attack->add_window(4, 264.0f, 270.0f);
            attack->set_all_windows_resistance((s32)0x20);
            attack->set_windows_down_chance(third_window, last_window, 0xFF);
            attack->set_window_knockback(second_window, (float)28.0f, (float)0.0f);
            attack->set_window_knockback(third_window, (float)22.0f, (float)38.0f);
            attack->set_window_sound(third_window, (u32)0x180);
            attack->set_window_knockback(fourth_window, (float)20.0f, (float)30.0f);
            attack->set_window_knockback(fifth_window, (float)24.0f, (float)32.0f);
            attack->set_window_knockback(sixth_window, (float)24.0f, (float)25.0f);
            attack->set_window_knockback(seventh_window, (float)24.0f, (float)35.0f);
            attack->set_window_knockback(eighth_window, (float)30.0f, (float)45.0f);
            attack->set_window_sound(eighth_window, (u32)0x180);
            attack->set_window_knockback(ninth_window, (float)30.0f, (float)16.0f);
            attack->set_window_knockback(last_window, (float)20.0f, (float)90.0f);
            attack->set_window_sound(last_window, (u32)0x180);
            self->skill_effect.pool = settings.pool;
            self->skill_effect.slot = settings.slot;
            self->skill_effect.serial = settings.serial;
        }

        self->skill_effect.object = (BattleGeneralAttack*)attack;
        break;
    }
    case 0xD:
    case 0xB:
    case 9:
    case 7:
    case 5:
    case 3:
    case 1:
        Battle2B7510Object* turn = (Battle2B7510Object*)&D_3E0250[step >> 1];

        if (!(battle_get_part_frame((BattlePartSet*)&self->part_set) < turn->unk00))
        {
            ((BattleActor*)self)->turn_to_actor(self->target, turn->unk04);
            self->action_step++;
        }

        break;
    case 0xE:
    case 0xC:
    case 10:
    case 8:
    case 6:
    case 4:
    case 2:
        Battle2B2050Object2* move = &D_3E0250[(step - 1) >> 1];

        if (!(battle_get_part_frame((BattlePartSet*)&self->part_set) < move->unk08))
        {
            BattleEffect* running_attack = (BattleEffect*)self->skill_effect.object;

            if (running_attack != 0)
            {
                FieldVec4A heading;
                ((FieldVec4B*)&self->rotation)->lib_quaternion_inverse_z_direction(&heading);
                vu0_move_against_xyz(&running_attack->position, &self->position, &heading, move->unk0c);
                const FieldVec4A* direction = &self->rotation;
                running_attack->rotation = *direction;
            }

            self->action_step++;
            return;
        }

        break;
    default:
        if (battle_part_is_finished((BattlePartSet*)&self->part_set))
        {
            self->ability_active = 0;
            self->skill_effect.object = 0;
            battle_actor_set_state((Battle2A0720Object4*)self, 0);
            self->release_sequencer(3);
        }

        break;
    }
}
