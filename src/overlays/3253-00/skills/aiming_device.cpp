#include "overlays/3253-00/skills/aiming_device.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/player_character.h"
#include "overlays/3253-00/characters/vibration_sound_sequencer.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/interface/effect_manager.h"
#include "overlays/3253-00/skills/aiming_device_object.h"
#include "overlays/3253-00/skills/maria.h"
#include "overlays/3253-00/skills/skill_checks.h"
#include "overlays/3253-00/system/battle_setup.h"

class BattleActor;
struct BattleIndexedData;

class Battle2D9A30Object2;
struct Battle2D9A30Object9;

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
    s32 unk50;
    u8 unk54[0x19C];
    u8 unk1f0[0x389];
    u8 unk570;
    u8 unk571[0x60E];
    BattleActor* unkb88;
    u8 unkb8c[0x2C];
    s32 unkbb8;
    u8 unkbbc[0x125];
    s8 unkcd1;
    u8 unkcd2[0xC];
    u8 unkcdf;
    u8 unkce0[0xAD];
    Battle2D9A30Object6 unkda4[1059];
    Battle2D9A30Object2* unk2ec0;
    s16 unk2ec4;
    s16 unk2ec6;
    s32 unk2ec8;
    u8 unk2ecc[0x30];
    float unk2f10;
    u8 unk2f14[0x5C];
    u8 unk2f70[25];
    s8 unk2f89;
    s8 unk2f8a;
};

class Battle2D9A30Object2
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

    virtual u8 func_slot54(s32 value0, s32 value1, s32 value2, s32 value3);

    u8 unk04[0x4C];
    Battle2D9A30Object9* unk50;
    u8 unk54[0x23C];
    s32 unk290;
    s32 unk294;
    s32 unk298;
    s32 unk29c;
    u8 unk2a0[0x8];
    s32 unk2a8;
    u8 unk2ac[0x88];
    s32 unk334;
    Battle2D9A30Object4* unk338;
    u8 unk33c[0x1C];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0x33];
    s8 unk39f;
    u8 unk3a0[0x1];
    s8 unk3a1;
    u8 unk3a2[0xB2];
    s8 unk458;
    u8 unk459[0x13];
    s32 unk46c;
};

struct Battle2D9A30Object9
{
    u8 unk00[0x7C];
    s32 unk7c;
};

/**
 * @brief Sets where a target comes from.
 * @param target The target.
 * @param kind The kind of the origin.
 * @param index The index of the origin.
 */
static inline void set_origin(Battle2D9A30Object2* target, s32 kind, s32 index)
{
    target->unk358 = kind;
    target->unk35c = index;
}

/**
 * @brief Update Aiming Device: aim with the beam at the target until the marker of the motion, then fire one laser.
 * @param actor Maria.
 */
void update_aiming_device_skill(BattleMariaActor* self)
{
    s32 marker;

    switch (self->action_step)
    {
    case 0:
    {
        stop_maria_skill_effects(self);
        self->ability_active = 1;
        self->set_motion(find_ability_slot(self, self->ability) * 8 + 0xB8, 0.0f, 0, 0);
        set_motion_repeat(&self->part_set, 0);

        if (self->sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, self->sequencer, 3);
            self->sequencer = 0;
        }

        BattleIndexedData* data = &self->ability_data[find_ability_slot(self, self->ability)];
        self->sequencer = battle_start_sequencer(self, (void*)battle_get_indexed_entry(data, 4));

        if (self->sequencer == 0)
        {
            battle_show_debug_text(new (59, D_3E3CA0) BattleDebugText, D_3E3CC0);
        }

        BattleAimingDeviceEffect* effect = new (62, D_3E3CA0) BattleAimingDeviceEffect;

        if (effect != 0)
        {
            effect->model->linked = self->model;
            set_effect_actors(*effect, self->target, self);
            set_effect_attack(*effect, 2, self->ability);
            bool has_failed = 1;
            effect->unk458[0] = 0;
            effect->ends_itself = 1;
            effect->waits_for_particles = 1;
            effect->max_length = 2000.0f;

            if (effect->load((void*)battle_get_indexed_entry(data, 0), battle_get_indexed_entry(data, 1), 0, 0) & 0xFF)
            {
                void* manager = g_battle->app->effects;
                s32 slot = battle_add_effect((Battle243E90Object3*)manager, effect, 1, 4);

                if (slot >= 0)
                {
                    effect->set_range(3, 0);
                    has_failed = 0;
                    effect->unk290 = 4;
                    effect->unk294 = slot;
                    self->ability_effect.pool = 4;
                    self->ability_effect.slot = slot;
                    self->ability_effect.serial = battle_get_effect_serial((Battle243E00Object2*)manager, 4, slot);
                }
            }

            if (has_failed)
            {
                effect->destroy();
                effect = 0;
                FlushCache(0);
            }
        }

        if (effect == 0)
        {
            battle_show_debug_text(new (94, D_3E3CA0) BattleDebugText, D_3E3CE0);
        }

        self->ability_effect.object = effect;
        self->action_step++;
        self->skill_timer = 0.0f;
        break;
    }
    case 1:
        if (!(battle_get_part_frame(&self->part_set) < 8.0f))
        {
            self->action_step++;
            self->is_aiming = 1;
            self->aim_flags = 1;
        }

        break;
    case 2:
        if (g_battle->status->phase >= 6)
        {
            self->ability_effect.object = 0;
            self->action_step++;
            return;
        }

        self->is_aiming = 1;
        self->aim_flags = 0x11;

        if (get_motion_marker(&self->part_set, (float*)&marker))
        {
            battle_actor_turn_to_actor(self, self->target, 0.0f);
            self->action_step++;
            create_laser_shot(self, 5, 2, 150.0f, 800.0f, 2000.0f, self->ability, &self->aim_direction);
            FieldVec4A color(0.0f, 255.0f, 255.0f, 128.0f);
            create_muzzle_flash(self, &color);
            self->ability_effect.object = 0;
        }
        else
        {
            self->skill_timer -= g_frame_ticks;

            if (self->skill_timer <= 0.0f)
            {
                self->skill_timer = 6.0f;
                battle_actor_turn_to_actor(self, self->target, 0.1f);
            }
        }

        break;
    default:
        if (battle_part_is_finished(&self->part_set))
        {
            self->ability_active = 0;
            self->ability_effect.object = 0;
            battle_actor_set_state((Battle2A0720Object4*)self, 0);

            if (self->sequencer != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, self->sequencer, 3);
                self->sequencer = 0;
            }
        }

        break;
    }
}
