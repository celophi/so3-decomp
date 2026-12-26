
class LibScene;

#include "overlays/3454-00/skills/aiming_device.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/interface/effect_manager.h"
#include "overlays/3454-00/skills/aiming_device_object.h"
#include "overlays/3454-00/skills/maria.h"
#include "overlays/3454-00/system/battle_setup.h"

class BattleActor;
struct BattleIndexedData;

struct BattlePartSet;
class BattlePlayerActor;

struct Battle2D9A30Object6
{
    u8 unk00[0x8];
};

class Battle2D9A30Object4
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(s32 value0, float value1, s32 value2, s32 value3);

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

    virtual void func_slot90();

    virtual void func_slot94();

    virtual void func_slot98();

    virtual void func_slot9C();

    virtual void func_slotA0();

    virtual void func_slotA4();

    virtual void func_slotA8();

    virtual void func_slotAC();

    virtual void func_slotB0();

    virtual void func_slotB4();

    virtual void func_slotB8();

    virtual void func_slotBC();

    virtual void func_slotC0();

    virtual void func_slotC4();

    virtual u8 func_slotC8();

    u8 unk04[0x4C];
    LibEntryManager* unk50;
    u8 unk54[0x19C];
    u8 unk1f0[896];
    u8 unk570;
    u8 unk571[0x617];
    BattleActor* unkb88;
    u8 unkb8c[0x2C];
    s32 unkbb8;
    u8 unkbbc[0x115];
    s8 unkcd1;
    u8 unkcd2[0xD];
    u8 unkcdf;
    u8 unkce0[0xC4];
    Battle2D9A30Object6 unkda4[1059];
    u8 unk2ebc[0x4];
    BattleAimingDeviceEffect* unk2ec0;
    s16 unk2ec4;
    s16 unk2ec6;
    s32 unk2ec8;
    u8 unk2ecc[0x44];
    float unk2f10;
    u8 unk2f14[0x5C];
    u8 unk2f70[25];
    s8 unk2f89;
    s8 unk2f8a;
};

struct Battle2D9A30Object5
{
    s32 unk00;
    float unk04;
    float unk08;
    float unk0c;
    u8 unk10[0xC];
};

/**
 * @brief Sets where a target comes from.
 * @param target The target.
 * @param kind The kind of the origin.
 * @param index The index of the origin.
 */
static inline void set_origin(BattleAimingDeviceEffect* target, s32 kind, s32 index)
{
    target->attack_kind = kind;
    target->attack_index = index;
}

/**
 * @brief Update Aiming Device: aim with the beam at the target until the marker of the motion, then fire one laser.
 * @param actor Maria.
 */
void update_aiming_device_skill(void* actor)
{
    s32 marker;
    Battle2D9A30Object5 flash_color;
    Battle2D9A30Object4* self = (Battle2D9A30Object4*)actor;

    switch (self->unk570)
    {
    case 0:
        stop_maria_skill_effects((BattleMariaActor*)self);
        self->unkcd1 = 1;
        self->func_slot20(find_ability_slot((BattlePlayerActor*)self, (s32)self->unkcdf) * 8 + 0xB8, 0.0f, 0, 0);
        set_motion_repeat((BattlePartSet*)self->unk1f0, (u8)0);
        void* old_sequencer = (void*)self->unkbb8;

        if (old_sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, old_sequencer, 3);
            self->unkbb8 = 0;
        }

        void* ability_data = &self->unkda4[find_ability_slot((BattlePlayerActor*)self, (s32)self->unkcdf)];
        self->unkbb8 = (int)battle_start_sequencer(self, (void*)battle_get_indexed_entry((BattleIndexedData*)ability_data, (s32)4));
        BattleAimingDeviceEffect* made = new (0) BattleAimingDeviceEffect;
        BattleAimingDeviceEffect* effect = made;

        if (effect != 0)
        {
            effect->model->linked = self->unk50;
            effect->target = (void*)((s32)self->unkb88);
            effect->attacker = self;
            ((Battle2B2F50Object2*)&effect->pool)->func_slot2C();
            set_origin(effect, 2, self->unkcdf);
            bool has_failed = 1;
            effect->unk458[0] = 0;
            effect->ends_itself = 1;
            effect->waits_for_particles = 1;
            effect->max_length = 1500.0f;

            if (effect->load((void*)(battle_get_indexed_entry((BattleIndexedData*)ability_data, (s32)0)),
                                    battle_get_indexed_entry((BattleIndexedData*)ability_data, (s32)1), 0, 0) &
                0xFF)
            {
                void* manager = g_battle->app->effects;
                s32 effect_slot = battle_add_effect((Battle243E90Object3*)manager, effect, (s32)1, (s32)4);

                if (effect_slot >= 0)
                {
                    effect->end_mode = 3;
                    effect->end_limit = 0.0f;
                    has_failed = 0;
                    effect->pool = 4;
                    effect->slot = effect_slot;
                    self->unk2ec6 = 4;
                    self->unk2ec4 = effect_slot;
                    self->unk2ec8 = battle_get_effect_serial((Battle243E00Object2*)manager, (s32)4, effect_slot);
                }
            }

            if (has_failed)
            {
                effect->destroy();
                effect = 0;
                func_00121FE0(0);
            }
        }

        self->unk2ec0 = effect;
        self->unk570++;
        self->unk2f10 = 0.0f;
        break;
    case 1:
        if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < 8.0f))
        {
            self->unk570++;
            self->unk2f89 = 1;
            self->unk2f8a = 0x11;
        }

        break;
    case 2:
        if (g_battle->status->phase >= 6)
        {
            self->unk2ec0 = 0;
            self->unk570++;
            return;
        }

        self->unk2f89 = 1;
        self->unk2f8a = 0x11;

        if (get_motion_marker((BattlePartSet*)self->unk1f0, (float*)&marker))
        {
            battle_actor_turn_to_actor((BattleActor*)self, self->unkb88, (float)0.0f);
            self->unk570++;
            create_laser_shot((BattleMariaActor*)self, (s32)5, (s32)2, (float)150.0f, (float)800.0f, (float)1500.0f, self->unkcdf,
                              (FieldVec4A*)self->unk2f70, (s32)(self->func_slotC8()));
            flash_color.unk04 = 255.0f;
            flash_color.unk08 = 255.0f;
            flash_color.unk0c = 128.0f;
            flash_color.unk00 = 0;
            create_muzzle_flash((BattleMariaActor*)self, (Battle2D6F30Object5*)&flash_color);
            self->unk2ec0 = 0;
            return;
        }

        float turn_timer = self->unk2f10 - D_1B6688;
        self->unk2f10 = turn_timer;

        if (turn_timer <= 0.0f)
        {
            self->unk2f10 = 6.0f;
            battle_actor_turn_to_actor((BattleActor*)self, self->unkb88, (float)0.1f);
            return;
        }

        break;
    default:
        if (battle_part_is_finished((BattlePartSet*)self->unk1f0))
        {
            self->unkcd1 = 0;
            self->unk2ec0 = 0;
            battle_actor_set_state((Battle2A0720Object4*)self, 0);
            void* last_sequencer = (void*)self->unkbb8;

            if (last_sequencer != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, last_sequencer, 3);
                self->unkbb8 = 0;
            }
        }

        break;
    }
}
