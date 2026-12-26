#include "overlays/3253-00/skills/fate_enchant_weapon.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_records.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/battle_sequencer.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/player_character.h"
#include "overlays/3253-00/characters/vibration_sound_sequencer.h"
#include "overlays/3253-00/effects/base_polygon_object.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/effects/effect_owner.h"
#include "overlays/3253-00/effects/root_particle_object.h"
#include "overlays/3253-00/interface/effect_manager.h"
#include "overlays/3253-00/skills/fayt.h"
#include "overlays/3253-00/skills/skill_inlines.h"
#include "overlays/3253-00/system/battle_setup.h"

class Battle2B2AF0Object2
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

        u8 unk04[0x28C];
        u8 unk290[20];
        u8 unk2a4;
        u8 unk2a5[0xC3];
        float unk368;
        u8 unk36c[0x25];
        u8 unk39d;
        u8 unk39e[0xBE];
        u8 unk460;
};

struct Battle2B2AF0ObjectBase
{
    u8 unk00[0x18];
};

class Battle2B2AF0Object : public Battle2B2AF0ObjectBase
{
    public:
        virtual void func_slot08();

        virtual float func_slot0C();
};

/** @brief Update the angel of the divine weapon, and fade it out once it was told to end. */
void BattleDivineWeaponAngel::update()
{
    Battle2B2AF0Object2* self = (Battle2B2AF0Object2*)this;

    if (!has_missing_bits(g_battle->status->pause_flags, self->unk2a4))
    {
        func_003AD2A0((Battle3B2750Object11*)self);

        if (self->unk460 == 1 && self->unk39d == 0)
        {
            self->func_slot58();

            if (self->unk39d != 0)
            {
                ((Battle2B2AF0Object*)self->unk290)->func_slot0C();
            }
        }

        self->unk368 += g_frame_ticks;
    }
}

struct Battle2B2BA0Object
{
    u8 unk00[0x380];
    float unk380;
    float unk384;
};

/**
 * @brief Let the weapon give off more particles while its owner attacks and fewer otherwise.
 * @param self Weapon effect.
 */
void update_enchant_emission(BattleEnchantWeaponEffect* self)
{
    float new_scale;

    if (self->emitter != 0)
    {
        float current_scale = self->emission_scale;

        if (((BattleActor*)self->unk338)->state == 5)
        {
            new_scale = current_scale;
            new_scale += 0.2f;
            new_scale = ee_min(new_scale, 3.0f);
        }
        else
        {
            new_scale = current_scale;
            new_scale -= 0.2f;
            new_scale = ee_max(new_scale, 1.0f);
        }

        self->emission_scale = new_scale;
        Battle2B2BA0Object* emitter = self->emitter;
        emitter->unk380 = new_scale;
        emitter->unk384 = new_scale;
    }
}

struct Battle2B2C30Object2
{
    u8 unk00[0x1F0];
    u8 unk1f0[160];
    u8 unk290[20];
    u8 unk2a4;
    u8 unk2a5[0x53];
    Battle2B2C30Object* unk2f8;
    u8 unk2fc[0x3C];
    BattleActor* unk338;
    u8 unk33c[0x20];
    s32 unk35c;
    u8 unk360[0x8];
    float unk368;
    u8 unk36c;
    u8 unk36d[0x26];
    s8 unk39f;
    u8 unk3a0[0x1];
    s8 unk3a1;
    u8 unk3a2[0xBA];
    s32 unk460;
    s32 unk464;
    float unk468;
    float unk46c;
    s8 unk470;
    s8 unk471;
};

struct Battle2B2C30Object
{
    u8 unk00[0x22C];
    float unk22c;
};

/**
 * @brief Get the emitter number that belongs to a kind of enchantment.
 * @param kind Kind of the enchantment.
 * @return Emitter number.
 */
static inline s32 motion_for_kind(s32 kind)
{
    switch (kind)
    {
    case 0:
    case 1:
        return 2;
    case 2:
        return 0;
    }

    return 1;
}

/**
 * @brief Update the effect that wraps the enchanted weapon.
 *
 * It waits for the start frame, runs for 30 to 60 seconds depending on the level of the ability, and then ends. It also ends when the battle is over.
 *
 */
void BattleEnchantWeaponEffect::update()
{
    Battle2B2C30Object2* self = (Battle2B2C30Object2*)this;

    if (!has_missing_bits(g_battle->status->pause_flags, self->unk2a4))
    {
        func_003AD2A0((Battle3B2750Object11*)self);

        if (g_battle->status->phase >= 6 && self->unk36c != 3)
        {
            self->unk36c = 3;
            self->unk39f = 1;
            self->unk3a1 = 1;
        }

        u8 state = self->unk36c;

        switch (state)
        {
        case 0:
            self->unk368 += g_frame_ticks;

            if (!(self->unk368 < D_3E1F20[self->unk464]))
            {
                self->unk470 = 1;
                self->unk36c = 1;

                self->unk460 = get_effect_emitter(self->unk290, motion_for_kind(self->unk464));
                self->unk468 = 1.0f;
                s32 level = self->unk338->get_ability_level(self->unk35c);

                if (level < 0)
                {
                    level = -level;
                }

                switch (level)
                {
                case 0:
                    self->unk46c = 0.0f;
                    return;
                case 3:
                case 2:
                case 1:
                    self->unk46c = 1800.0f;
                    return;
                case 7:
                case 6:
                case 5:
                case 4:
                    self->unk46c = 2700.0f;
                    return;
                default:
                    self->unk46c = 3600.0f;
                    return;
                }
            }

            break;
        case 1:
            if (is_motion_held((BattlePartSet*)self->unk1f0) != 0)
            {
                self->unk368 = 0.0f;
                self->unk36c = 2;
                return;
            }

            break;
        case 2:
            update_enchant_emission((BattleEnchantWeaponEffect*)self);

            if (self->unk464 == 2)
            {
                Battle2B2C30Object* light = self->unk2f8;

                if (light != 0)
                {
                    float time = self->unk368;
                    light->unk22c = 1.0f - 0.25f * (time - 4.0f * (s32)(0.25f * time));
                }

                if (is_motion_held((BattlePartSet*)self->unk1f0) != 0)
                {
                    resume_motion((BattlePartSet*)self->unk1f0);
                    battle_set_part_frame((BattlePartSet*)self->unk1f0, 180.0f);
                }
            }

            float timer = self->unk368 + g_frame_ticks;
            self->unk368 = timer;

            if (!(timer < self->unk46c))
            {
                self->unk471 = 1;
                self->unk36c = 3;
                set_motion_hold((BattlePartSet*)self->unk1f0, 0);
                resume_motion((BattlePartSet*)self->unk1f0);
                self->unk39f = 1;
                self->unk3a1 = 1;
            }

            break;
        }
    }
}

/**
 * @brief Load the effect and let its motion stop at the end.
 * @param self Weapon effect.
 * @param model_data Model file.
 * @param animation_data Animation file, or zero.
 * @param shape_data Hit shape file, or zero.
 * @param owns_shape_data Nonzero to free the shape file with the effect.
 * @return Whether loading worked.
 */
s32 load_enchant_weapon_effect(BattleEnchantWeaponEffect* self, void* model_data, s32 animation_data, s32 shape_data, s32 owns_shape_data)
{
    self->unk458[0] = 0;

    if (!(load_effect((Battle3B31B0Object2*)self, model_data, animation_data, shape_data, owns_shape_data) & 0xFF))
    {
        return 0;
    }

    set_motion_hold(&self->part_set, 1);
    return 1;
}

class Battle2B2050Object;
struct Battle2B5C60Object;
class BattleActor;
class BattleEffect;
class BattleGeneralAttack;
struct BattleIndexedData;

struct BattleIndexedDataBlock;
struct BattlePartSet;
class BattlePlayerActor;
struct IndexedRecordTableOwnertext_003C1A40;

struct Battle243E00Object2;
struct Battle243E90Object3;
struct Battle270480Object4;
struct Battle270810Object6;
class Battle276C80Actor;
class Battle277C90Object4;
struct Battle277C90Object5;
class Battle278710Object4;
struct Battle27AE10Object2;
struct Battle286650Object;
struct Battle290B90Object;
class Battle2928D0Object2;
struct Battle2928D0Object3;
class Battle2A0C90Object5;
struct Battle2A1390Object4;
struct Battle2B2F50Object4;
class Battle2B3100Object;
class Battle2B3610Object;
struct Battle2B3610Object6;
class Battle2B60B0Object2;
class Battle2B60B0Object4;
struct Battle2B60B0Object6;
class Battle2B6A60Object8;
struct Battle39DE90Object;
struct Battle3AC3F0Object5;
struct Battle3B2F80Object;
struct Battle3B5870Object;
struct Battle3B5BE0Object3;
struct Battle3B5CC0Object7;
struct Battle3BCBE0Object2;
struct Battle3BCBE0Object3;
struct Battle3C83D0Object6;
struct Battle3D9D20Object5;
struct BattleObjectB84;
struct CachedDescriptorF2520;
extern u8 D_15B140[];
extern float D_1B60F8[2];
extern float D_1B6100[2];
extern const u8 D_3E22A8[];
extern u8 D_3E2388[];
extern u8 D_3E2398[];
extern u8 D_3E23B0[];

u32 func_0010DA50();

float func_004E7600(void* object0, void* object1);

class Battle2B2F50Object2
{
    public:
        u8 unk00[0x18];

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
};

struct Battle2B2F50Object3
{
    u8 unk00[0x30];
    FieldVec4A unk30;
};

/**
 * @brief Create the angel that appears while the divine weapon is cast.
 * @param self Fayt.
 */
void create_divine_weapon_angel(BattleFaytActor* self)
{
    FieldVec4A position;
    FieldVec4A rotation;
    BattleDivineWeaponAngel* effect = new (346, D_3E2170) BattleDivineWeaponAngel;

    if (effect != 0)
    {
        effect->target = self->target;
        effect->unk338 = self;
        static_cast<BattleEffectOwner&>(*effect).link_owner();
        s32 ability = self->ability;
        effect->attack_kind = 2;
        effect->attack_index = ability;
        effect->unk458[0] = 0;
        position = self->position;
        effect->position = position;
        rotation = ((Battle2B2F50Object3*)self->sound_emitter)->unk30;
        effect->rotation = rotation;
        BattleIndexedData* record = &self->ability_data[find_ability_slot(self, self->ability)];
        bool has_failed = 1;

        if (effect->load((void*)battle_get_indexed_entry(record, 0), battle_get_indexed_entry(record, 1), 0, 0) & 0xFF)
        {
            s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, effect, 1, 2);

            if (slot >= 0)
            {
                effect->ends_itself = 1;
                effect->waits_for_particles = 1;
                effect->unk298 = 3;
                effect->unk29c = 0;
                effect->unk290 = 2;
                has_failed = 0;
                effect->unk294 = slot;
            }
        }

        if (has_failed)
        {
            delete effect;
            effect = 0;
            FlushCache(0);
        }
    }

    self->divine_weapon_angel = effect;

    if (effect == 0)
    {
        battle_show_debug_text(new (385, D_3E2170) BattleDebugText, D_3E2190);
    }
}

class Battle2B3100Object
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

        virtual u8 func_slot50(s32 value0, s32 value1, s32 value2);

        virtual void func_slot54();

        virtual void func_slot58();

        virtual void func_slot5C(s32 value0, s32 value1);

        u8 unk04[0xCC];
        s32 unkd0;
        s32 unkd4;
};

s32 func_00100E70(u32 size, s32 line, const char* file);

/**
 * @brief Give off enchantment particles at a position, and create the particle effect on the first call.
 * @param self Fayt.
 * @param position Where the particles appear.
 */
void emit_enchant_particles(BattleFaytActor* self, void* position)
{
    Battle2B3100Object* particles;
    Battle2B3100Object* new_effect;
    s32 slot;
    bool has_failed;
    BattleIndexedData* record;
    particles = (Battle2B3100Object*)self->enchant_particles;

    if (particles != 0)
    {
        particles->func_slot5C((s32)position, 6);
        return;
    }

    new_effect = (Battle2B3100Object*)func_00100E70(0x220, 315, D_3E2170);

    if (new_effect != 0)
    {
        new_effect = (Battle2B3100Object*)func_003977C0((Battle39DE90Object*)new_effect);
    }

    if (new_effect != 0)
    {
        record = &self->ability_data[find_ability_slot(self, self->ability)];
        has_failed = 1;

        if (new_effect->func_slot50(battle_get_indexed_entry(record, 2), 0, 0) & 0xFF)
        {
            slot = battle_add_effect((Battle243E90Object3*)(g_battle->app->effects), new_effect, 1, 0);

            if (slot >= 0)
            {
                new_effect->func_slot5C((s32)position, 6);
                new_effect->unkd0 = 0;
                has_failed = 0;
                new_effect->unkd4 = slot;
            }
        }

        if (has_failed)
        {
            new_effect->func_slot10();
            new_effect = 0;
            func_0013DAA0(0);
        }
    }

    self->enchant_particles = (BattleEffect*)new_effect;

    if (new_effect == 0)
    {
        battle_show_debug_text(new (335, D_3E2170) BattleDebugText, D_3E21B0);
    }
}

struct Battle2B3260Object
{
    u8 unk00[0x360];
    s32 unk360;
    u8 unk364[0x2F];
    s8 unk39f;
    u8 unk3a0[0x1];
    s8 unk3a1;
    u8 unk3a2[0x6];
    s8 unk3a9;
    u8 unk3aa[0xC3];
    u8 unk470;
};

struct Battle2B3260Object2
{
    u8 unk00[0x450];
    s8 unk460;
};

/**
 * @brief Cancel an enchantment that was interrupted before it took hold. The element is taken away from the attacks again.
 * @param self Fayt.
 */
void cancel_enchant_weapon(BattleFaytActor* self)
{
    Battle2B3260Object* enchant_effect = (Battle2B3260Object*)self->enchant_effect;

    if (enchant_effect != 0 && enchant_effect->unk470 == 0)
    {
        self->ability_active = 0;
        self->unkcda = 0;
        void* sequencer = (void*)(s32)self->sequencer;

        if (sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
            self->sequencer = 0;
        }

        self->attack_elements &= ~self->enchant_elements & 0xFF;

        if (g_battle->status->phase < 6)
        {
            Battle2B3260Object* fading_effect = (Battle2B3260Object*)self->enchant_effect;
            fading_effect->unk3a9 = 1;
            fading_effect->unk360 = 0x3D124925;
            ((Battle2B3260Object*)self->enchant_effect)->unk39f = 1;
            ((Battle2B3260Object*)self->enchant_effect)->unk3a1 = 1;
        }

        self->enchant_effect = 0;
        self->enchant_effect_slot = -1;
        self->enchant_effect_serial = -1;
        Battle2B3260Object2* angel = (Battle2B3260Object2*)self->divine_weapon_angel;

        if (angel != 0)
        {
            angel->unk460 = 1;
            self->divine_weapon_angel = 0;
        }
    }
}

struct Battle2B3340Object
{
    u8 unk00[0x1F0];
    u8 unk1f0[380];
    u8 unk36c;
    u8 unk36d[0x26];
    s8 unk39f;
    u8 unk3a0[0x1];
    s8 unk3a1;
    u8 unk3a2[0xCA];
    s8 unk470;
    s8 unk471;
};

/**
 * @brief End the enchantment: let its effects run out and take the element away from the attacks.
 * @param self Fayt.
 */
void end_enchant_weapon(BattleFaytActor* self)
{
    if ((Battle2B3340Object*)self->enchant_effect != 0)
    {
        bool is_loaded = battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, 4, self->enchant_effect_slot, self->enchant_effect_serial);

        if (is_loaded != 0)
        {
            Battle2B3340Object* enchant_effect = (Battle2B3340Object*)self->enchant_effect;

            if (enchant_effect->unk36c != 3)
            {
                enchant_effect->unk36c = 3;
                enchant_effect->unk470 = 1;
                enchant_effect->unk471 = 1;
                set_motion_hold((BattlePartSet*)enchant_effect->unk1f0, 0);
                resume_motion((BattlePartSet*)enchant_effect->unk1f0);
                enchant_effect->unk39f = 1;
                enchant_effect->unk3a1 = 1;
            }
        }

        self->enchant_effect = 0;
        self->enchant_effect_slot = -1;
        self->enchant_effect_serial = -1;
    }

    BattleEffect* particles = self->enchant_particles;

    if (particles != 0)
    {
        particles->unk1dd = 1;
        self->enchant_particles = 0;
    }

    self->ability_active = 0;
    self->unkcda = 0;
    void* sequencer = (void*)(s32)self->sequencer;

    if (sequencer != 0)
    {
        schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
        self->sequencer = 0;
    }

    self->attack_elements &= ~self->enchant_elements & 0xFF;
}

struct Battle2B3450Object3
{
    u8 unk00[0x460];
    u8 unk470;
    u8 unk471;
};

/**
 * @brief Watch a running enchantment, and clean up once its effect has ended or the battle is over.
 * @param self Fayt.
 */
void update_active_enchant(BattleFaytActor* self)
{
    if (g_battle->status->phase >= 6)
    {
        BattleEffect* particles = self->enchant_particles;

        if (particles != 0)
        {
            particles->unk1dd = 1;
            self->enchant_particles = 0;
        }

        self->ability_active = 0;
        self->unkcda = 0;
        void* sequencer = self->sequencer;

        if (sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
            self->sequencer = 0;
        }

        self->attack_elements &= ~self->enchant_elements & 0xFF;
        goto block_22;
    }

    if ((Battle2B3450Object3*)self->enchant_effect != 0)
    {
        bool is_loaded = battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, 4, self->enchant_effect_slot, self->enchant_effect_serial);

        if (is_loaded)
        {
            if ((s32)self->divine_weapon_angel != 0 && ((Battle2B3450Object3*)self->enchant_effect)->unk470 != 0)
            {
                self->divine_weapon_angel = 0;
            }

            if (((Battle2B3450Object3*)self->enchant_effect)->unk471 != 0)
            {
                self->enchant_effect = 0;
                self->enchant_effect_slot = -1;
                self->enchant_effect_serial = -1;
                BattleEffect* particles2 = self->enchant_particles;

                if (particles2 != 0)
                {
                    particles2->unk1dd = 1;
                    self->enchant_particles = 0;
                }

                self->ability_active = 0;
                self->unkcda = 0;
                void* last_sequencer = self->sequencer;

                if (last_sequencer != 0)
                {
                    schedule_sequencer_release(g_battle->app->sequencers, last_sequencer, 3);
                    self->sequencer = 0;
                }

                self->attack_elements &= ~self->enchant_elements & 0xFF;
                goto block_22;
            }
        }
    }
    else
    {
        self->ability_active = 0;
        self->unkcda = 0;
        void* sequencer3 = self->sequencer;

        if (sequencer3 != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, sequencer3, 3);
            self->sequencer = 0;
        }

        self->attack_elements &= ~self->enchant_elements & 0xFF;
    block_22:;
    }
}

struct Battle2B3610Object5
{
    u8 unk00[0x8];
};

class Battle2B3610Object4
{
    public:
        virtual void func_slot08();

        virtual void func_slot0C();

        virtual void func_slot10();

        virtual void func_slot14();

        virtual void func_slot18();

        virtual void func_slot1C();

        virtual void func_slot20(s32 value0, float value1, s32 value2, s32 value3);

        u8 unk04[0x4C];
        s32 unk50;
        u8 unk54[0xC];
        FieldVec4A unk60;
        u8 unk70[0x20];
        FieldVec4A unk90;
        u8 unka0[0x150];
        u8 unk1f0[0x381];
        u8 unk568;
        u8 unk569[0x7];
        u8 unk570;
        u8 unk571[0x60E];
        s32 unkb88;
        u8 unkb8c[0x2C];
        void* unkbb8;
        u8 unkbbc[0x125];
        s8 unkcd1;
        u8 unkcd2[0x8];
        s8 unkcda;
        u8 unkcdb[0x3];
        u8 unkcdf;
        u8 unkce0[0xAD];
        Battle2B3610Object5 unkda4[6];
        u8 unkdd4[0x2138];
        u8 unk2f0c[0x4];
        Battle2B3610Object* unk2f10;
        s32 unk2f14;
        s32 unk2f18;
        s32 unk2f1c;
};

class Battle2B3610Object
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
        Battle2B3610Object6* unk50;
        u8 unk54[0xC];
        FieldVec4A unk60;
        u8 unk70[0x20];
        FieldVec4A unk90;
        u8 unka0[0x1F0];
        s32 unk290;
        s32 unk294;
        s32 unk298;
        s32 unk29c;
        u8 unk2a0[0x8];
        s32 unk2a8;
        u8 unk2ac[0x88];
        s32 unk334;
        Battle2B3610Object4* unk338;
        u8 unk33c[0x1C];
        s32 unk358;
        s32 unk35c;
        u8 unk360[0x39];
        s8 unk3a5;
        s8 unk3a6;
        u8 unk3a8[0xB9];
        s32 unk460;
        s32 unk464;
        u8 unk468[0x4];
        s8 unk470;
        s8 unk471;
};

struct Battle2B3610Object6
{
    u8 unk00[0x7C];
    s32 unk7c;
};

/**
 * @brief Update the abilities that enchant the weapon.
 *
 * Three of them give the attacks an element. The fourth is the divine weapon, which also calls the angel.
 *
 * @param self Fayt.
 */
void update_enchant_weapon(BattleFaytActor* self)
{
    FieldVec4A position;
    FieldVec4A rotation;
    BattleEnchantWeaponEffect* effect;
    s32 model_index;
    s32 animation_index;
    s32 sequencer_index;
    s32 kind;
    u8 step = self->action_step;

    switch (step)
    {
    case 0:
        end_enchant_weapon(self);
        self->ability_active = 1;
        self->set_motion(find_ability_slot(self, self->ability) * 8 + 0xB8, 0.0f, 0, 0);
        self->action_step++;
        effect = new (61, D_3E2170) BattleEnchantWeaponEffect;

        if (effect != 0)
        {
            effect->target = self->target;
            effect->unk338 = self;
            static_cast<BattleEffectOwner&>(*effect).link_owner();
            s32 ability = self->ability;
            effect->attack_kind = 2;
            effect->attack_index = ability;
            effect->model->linked = (LibEntryManager*)self->model;
            effect->follows_owner_position = 1;
            effect->follows_owner_rotation = 1;
            position = self->position;
            effect->position = position;
            rotation = self->rotation;
            effect->rotation = rotation;

            switch (self->ability)
            {
            case 30:
                sequencer_index = 4;
                animation_index = 1;
                model_index = 0;
                kind = 0;
                self->attack_elements |= 4;
                self->enchant_elements = 4;
                break;
            case 0x21:
                model_index = 0;
                animation_index = 1;
                kind = 1;
                sequencer_index = 5;
                self->attack_elements |= 2;
                self->enchant_elements = 2;
                break;
            case 0x22:
                animation_index = 1;
                kind = 2;
                model_index = 0;
                sequencer_index = 4;
                self->attack_elements |= 8;
                self->enchant_elements = 8;
                break;
            case 0x25:
                create_divine_weapon_angel(self);
                animation_index = 3;
                self->enchant_elements = 0;
                model_index = 2;
                sequencer_index = 6;
                kind = 3;
                break;
            }

            BattleIndexedData* record = &self->ability_data[find_ability_slot(self, self->ability)];

            if (self->sequencer != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, self->sequencer, 3);
                self->sequencer = 0;
            }

            self->sequencer = battle_start_sequencer(self, (void*)battle_get_indexed_entry(record, sequencer_index));

            if (self->sequencer == 0)
            {
                battle_show_debug_text(new (128, D_3E2170) BattleDebugText, D_3E21D0);
            }

            bool has_failed = 1;
            u8 has_loaded = effect->load((void*)battle_get_indexed_entry(record, model_index), battle_get_indexed_entry(record, animation_index), 0, 0);

            if (has_loaded)
            {
                void* manager = g_battle->app->effects;
                s32 slot = battle_add_effect((Battle243E90Object3*)manager, effect, 1, 4);

                if (slot >= 0)
                {
                    effect->unk298 = 3;
                    effect->unk29c = 0;
                    effect->enchant_kind = kind;
                    effect->unk290 = 4;
                    effect->unk294 = slot;
                    self->enchant_effect_slot = slot;
                    self->enchant_effect_serial = battle_get_effect_serial((Battle243E00Object2*)manager, (s32)4, slot);
                    has_failed = 0;
                }
            }

            if (has_failed)
            {
                effect->destroy();
                effect = 0;
                FlushCache(0);
            }
        }

        self->enchant_effect = effect;

        if (effect == 0)
        {
            battle_show_debug_text(new (151, D_3E2170) BattleDebugText, D_3E21F0);
        }

        break;
    case 1:
        if (self->enchant_effect != 0)
        {
            bool is_loaded =
                battle_is_effect_loaded((Battle243D50Object*)(g_battle->app->effects), (s32)4, self->enchant_effect_slot, self->enchant_effect_serial);

            if (is_loaded)
            {
                if (((BattleEnchantWeaponEffect*)self->enchant_effect)->is_active != 0)
                {
                    self->unkcda = 1;
                    self->action_step++;
                }
            }
            else
            {
                self->action_step++;
            }

            break;
        }

        self->action_step = step + 1;
        break;
    case 2:
        if (battle_part_is_finished(&self->part_set))
        {
            battle_actor_set_state((Battle2A0720Object4*)self, 0);
            self->action_step++;
        }

        break;
    }
}
