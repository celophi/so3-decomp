#include "overlays/3454-00/skills/adray_sirocco.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_records.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_flight.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/general_attack_object.h"
#include "overlays/3454-00/skills/adray.h"
#include "overlays/3454-00/system/battle_setup.h"

class Battle2B2050Object;
class Battle2B8150Object6;
struct Battle2DEF80Object;
class BattleActor;
class BattleEffect;
class BattleGeneralAttack;
struct BattleIndexedData;
class LibTransform;
struct ResidentSoundEmitter;

struct BattleIndexedDataBlock;
struct BattlePartSet;
class BattlePlayerActor;
struct IndexedRecordTableOwnertext_003C1A40;

class Battle249560Object;
struct Battle2EFD20Object4;
class Battle2F00B0Object3;
struct Battle2F00B0Object8;
class Battle2F0510Object;
struct Battle2F09F0Object3;
class Battle2F0E00Object;
struct Battle2F1420Object3;
struct Battle2F1420Object4;
class Battle2F1CE0Object;
class Battle2F1CE0Object4;
struct Battle2F28D0Object2;
struct Battle2F2F50Object2;
struct Battle2F2F50Object3;
struct Battle2F2F50Object6;
class Battle2F3190Object2;
class Battle2F3190Object5;
struct Battle2F3850Object2;
class Battle2F3850Object4;
struct Battle2F3850Object8;
struct Battle3B4160Object2;

extern u8 D_161B30[];
extern float D_3DD648[];
extern u8 D_3DD658[];
extern char D_3E00C0[5][0x11];
extern float D_3E0120[];
extern const u8 D_3E1008[];
extern const u8 D_3E1018[];
extern u8 D_3E1028[];
extern u8 D_3E1038[];
extern const u8 D_3E1048[];
extern u8 D_3E1058[];
extern u8 D_3E1068[];
extern u8 D_3E1078[];

u32 func_0010CF80();

float func_004CCBE0(void* object0, void* object1);

struct Battle2EF640Object3
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0c;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1c;
    s32 unk20;
    BattleAdrayActor* unk24;
    s32 unk28;
    s32 unk2c;
    s32 unk30;
    float unk34;
    s16 unk38;
    s16 unk3a;
    s32 unk3c;
};

/**
 * @brief Run Adray's Sirocco: one attack with a long hit window and a last hit that pushes the target up.
 * @param self Actor to work on.
 */
void update_adray_sirocco(BattleAdrayActor* self)
{
    Battle2EF640Object3 settings;
    FieldVec4A position;
    FieldVec4A direction;

    switch (self->action_step)
    {
    case 0:
        reset_adray_skill_effects(self);
        self->ability_active = 1;
        self->set_motion(find_ability_slot(self, self->ability) * 8 + 0xB8, 0.0f, 0, 0);
        set_motion_repeat((BattlePartSet*)self->part_set.parts, 0);
        self->action_step++;
        void* old_sequencer = self->sequencer;

        if (old_sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, old_sequencer, 3);
            self->sequencer = 0;
        }

        void* skill_data = &self->ability_data[find_ability_slot(self, self->ability)];
        self->sequencer = battle_start_sequencer(self, (void*)battle_get_indexed_entry((BattleIndexedData*)skill_data, 5));
        settings.unk20 = 0;
        settings.unk1c = 0;
        settings.unk14 = 0;
        settings.unk18 = 0;
        settings.unk00 = (s32)skill_data;
        settings.unk04 = 0;
        settings.unk08 = 2;
        settings.unk0c = 1;
        settings.unk10 = (s32)&self->position;
        settings.unk18 = (s32)&self->rotation;
        settings.unk1c = (s32)self->model;
        settings.unk20 = 8;
        settings.unk24 = self;
        settings.unk28 = (s32)self->target;
        settings.unk2c = 2;
        settings.unk30 = self->ability;
        settings.unk34 = 15.0f;
        BattleGeneralAttack* attack = (BattleGeneralAttack*)create_attack_from_settings((Battle3AC5F0Object5*)&settings);

        if (attack != 0)
        {
            attack->power_rate = from_sixteenths(self->get_chain_bonus());
            add_attack_window((Battle3C8390Object2*)attack, 4, 193.0f, 267.0f);
            s32 last_window = add_attack_window((Battle3C8390Object2*)attack, 4, 268.0f, 285.0f);
            set_all_attack_windows_resistance((Battle3C8150Object2*)attack, 0x20);
            set_attack_window_down_chance((IndexedRecordTableOwnertext_003C1A40*)attack, last_window, 0xFF);
            set_attack_window_knockback((IndexedRecordTableOwnertext_003C1A40*)attack, last_window, 30.0f, 40.0f);
            set_attack_window_sound((IndexedRecordTableOwnertext_003C1A40*)attack, last_window, 0x17A);
            self->skill_effect_pool = settings.unk3a;
            self->skill_effect_slot = settings.unk38;
            self->skill_effect_serial = settings.unk3c;
        }

        self->skill_effect = attack;
        break;
    case 1:
        if (!(battle_get_part_frame((BattlePartSet*)self->part_set.parts) < 191.0f))
        {
            BattleGeneralAttack* moved_attack = self->skill_effect;

            if (moved_attack != 0)
            {
                position = self->position;
                func_004CCBE0(&self->rotation, &direction);
                position.x -= 571.048f * direction.x;
                position.z -= 571.048f * direction.z;
                position.y = get_ground_height(&position);
                moved_attack->position = position;
            }

            self->action_step++;
        }

        break;
    case 2:
        if (!(battle_get_part_frame((BattlePartSet*)self->part_set.parts) < 268.0f))
        {
            BattleGeneralAttack* running_attack = self->skill_effect;

            if (running_attack != 0)
            {
                running_attack->hit_interval = 10.0f;
            }

            self->action_step++;
            return;
        }

        break;
    default:
        if (battle_part_is_finished((BattlePartSet*)self->part_set.parts))
        {
            self->ability_active = 0;
            self->skill_effect = 0;
            battle_actor_set_state((Battle2A0720Object4*)self, 0);
            void* finished_sequencer = self->sequencer;

            if (finished_sequencer != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, finished_sequencer, 3);
                self->sequencer = 0;
            }
        }

        break;
    }
}
