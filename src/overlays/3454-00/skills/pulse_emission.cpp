#include "overlays/3454-00/skills/pulse_emission.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/effect_owner.h"
#include "overlays/3454-00/effects/faint_light_object.h"
#include "overlays/3454-00/effects/general_laser_object.h"
#include "overlays/3454-00/effects/root_particle_object.h"
#include "overlays/3454-00/interface/effect_manager.h"
#include "overlays/3454-00/skills/maria.h"
#include "overlays/3454-00/system/battle_setup.h"

/**
 * @brief Stop Pulse Emission: release its sounds and end the effect.
 * @param self Maria.
 */
void stop_pulse_emission(BattleMariaActor* self)
{
    self->ability_active = 0;
    void* sequencer = (void*)(s32)self->sequencer;

    if (sequencer != 0)
    {
        schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
        self->sequencer = 0;
    }

    if (g_battle->status->phase <= 5)
    {
        BattleEffect* effect = self->ability_effect.object;

        if (effect != 0)
        {
            bool is_loaded = self->ability_effect.is_registered();

            if (is_loaded != 0)
            {
                effect->unk1dd = 1;
            }

            self->ability_effect.clear();
        }
    }
    else
    {
        self->ability_effect.object = 0;
    }
}

class Battle2B2050Object;
class BattleActor;
struct BattleIndexedData;

struct BattlePartSet;
class BattlePlayerActor;

class Battle2DA6B0Object2;
class Battle2DA6B0Object6;
struct Battle3AAC80Object2;

struct Battle2DA6B0Object10
{
    u8 unk00[0x8];
};

class Battle2DA6B0Object7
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

    virtual s32 func_slot6C(s32 value0);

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

    u8 unk04[0x1EC];
    u8 unk1f0[120];
    Battle2B2050Object* unk268;
    u8 unk26c[0x304];
    u8 unk570;
    u8 unk571;
    u8 unk572;
    u8 unk573;
    u8 unk574[0x614];
    BattleActor* unkb88;
    u8 unkb8c[0x2C];
    s32 unkbb8;
    u8 unkbbc[0x115];
    s8 unkcd1;
    u8 unkcd2[0xD];
    u8 unkcdf;
    u8 unkce0[0xC4];
    Battle2DA6B0Object10 unkda4[1059];
    u8 unk2ebc[0x4];
    Battle2DA6B0Object2* unk2ec0;
    s16 unk2ec4;
    s16 unk2ec6;
    s32 unk2ec8;
    u8 unk2ecc[0x24];
    FieldVec4A unk2ef0;
    FieldVec4A unk2f00;
    u8 unk2f10[0x10];
    u8 unk2f20;
    u8 unk2f21[0x4F];
    FieldVec4A unk2f70;
    u8 unk2f80[0x9];
    s8 unk2f89;
    s8 unk2f8a;
};

class Battle2DA6B0Object2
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

    u8 unk04[0xCC];
    s32 unkd0;
    s32 unkd4;
    u8 unkd8[0x105];
    s8 unk1dd;
    u8 unk1de[0x4E];
    s32 unk22c;
};

class Battle2DA6B0Object4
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

    u8 unk04[0x5C];
    FieldVec4A unk60;
    u8 unk70[0x20];
    u8 unk90[64];
    s32 unkd0;
    s32 unkd4;
    u8 unkd8[0x18];
    FieldVec4A unkf0;
    u8 unk100[0x74];
    s32 unk174;
    Battle2DA6B0Object7* unk178;
    u8 unk17c[0x1C];
    s32 unk198;
    s32 unk19c;
    u8 unk1a0[0x34];
    float unk1d4;
    u8 unk1d8[0xA];
    s8 unk1e2;
    u8 unk1e3[0x61];
    Battle2DA6B0Object6* unk244;
    Battle2DA6B0Object2* unk248;
    u8 unk24c[0xC];
    float unk258;
    s32 unk25c;
    float unk260;
    u8 unk264[0x10];
    s8 unk274;
    s8 unk275;
    u8 unk276[0x1];
    s8 unk277;
};

class Battle2DA6B0Object6
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(void* value0);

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

    virtual void func_slotC8();

    virtual void func_slotCC();

    virtual void func_slotD0();

    virtual void func_slotD4();

    virtual void func_slotD8();

    virtual void func_slotDC();

    virtual void func_slotE0();

    virtual void func_slotE4();

    virtual void func_slotE8();

    virtual void func_slotEC();

    virtual void func_slotF0();

    virtual void func_slotF4();

    virtual void func_slotF8();

    virtual void func_slotFC();

    virtual void func_slot100();

    virtual void func_slot104();

    virtual s32 func_slot108();

    u8 unk04[0x81C];
    s32 unk820;
    s32 unk824;
    u8 unk828[0x110];
    s32 unk938;
    u8 unk93c[0x14];
    float unk950;
    s32 unk954;
    s32 unk958;
};

/**
 * @brief Run Maria's Pulse Emission. Each of its volleys fires more lasers at higher skill levels.
 * @param self Actor to work on.
 */
void update_maria_pulse_emission(Battle2DA6B0Object7* self)
{
    Battle2DA6B0Object4* shot;
    s32 particle_slot;
    s32 shape_start;
    void* skill_data;
    Battle2DA6B0Object6* glow;
    s32 skill_level;
    float marker;
    FieldVec4A position;
    FieldVec4A direction;
    FieldVec4A origin;
    Battle2B17D0Object5 sine_cosine;
    FieldVec4A angles;
    Battle2D7B00Object4 flash_settings;
    u8 step = self->unk570;

    switch (step)
    {
    case 0:
        stop_maria_skill_effects((BattleMariaActor*)self);
        self->unkcd1 = 1;
        self->func_slot20(find_ability_slot((BattlePlayerActor*)self, (s32)self->unkcdf) * 8 + 0xB8, 0.0f, 0, 0);
        set_motion_repeat((BattlePartSet*)self->unk1f0, (u8)0);
        self->unk570++;
        void* old_sequencer = (void*)self->unkbb8;

        if (old_sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, old_sequencer, 3);
            self->unkbb8 = 0;
        }

        void* start_data = &self->unkda4[find_ability_slot((BattlePlayerActor*)self, (s32)self->unkcdf)];
        self->unkbb8 = (s32)battle_start_sequencer(self, (void*)battle_get_indexed_entry((BattleIndexedData*)start_data, (s32)5));
        Battle2DA6B0Object2* new_particles = (Battle2DA6B0Object2*)func_00100AC0(0x240, 0);

        if (new_particles != 0)
        {
            new_particles = (Battle2DA6B0Object2*)(s32)func_0039DE90((Battle39DE90Object*)new_particles);
        }

        Battle2DA6B0Object2* particles = new_particles;

        if (particles != 0)
        {
            bool has_failed = 1;
            u8 is_particle_loaded = particles->func_slot50(battle_get_indexed_entry((BattleIndexedData*)start_data, (s32)2), 0, 0);

            if (is_particle_loaded)
            {
                void* effects = g_battle->app->effects;
                particle_slot = battle_add_effect((Battle243E90Object3*)effects, particles, (s32)1, (s32)2);

                if (particle_slot >= 0)
                {
                    particles->unkd0 = 2;
                    particles->unkd4 = particle_slot;
                    has_failed = 0;
                    self->unk2ec6 = 2;
                    self->unk2ec4 = particle_slot;
                    self->unk2ec8 = battle_get_effect_serial((Battle243E00Object2*)effects, (s32)2, particle_slot);
                }
            }

            if (has_failed)
            {
                particles->func_slot10();
                particles = 0;
                func_00121FE0(0);
            }
        }

        self->unk2ec0 = particles;
        skill_level = self->func_slot6C(0x2D);

        if (skill_level < 0)
        {
            skill_level = -skill_level;
        }

        switch (skill_level)
        {
        case 0:
            self->unk2f20 = 0;
            return;
        case 3:
        case 2:
        case 1:
            self->unk2f20 = 1;
            return;
        case 7:
        case 6:
        case 5:
        case 4:
            self->unk2f20 = 2;
            return;
        default:
            self->unk2f20 = 3;
            return;
        }

        break;
    case 1:
        if (g_battle->status->phase >= 6)
        {
            self->unk570 = step + 1;
            return;
        }

        if (self->unk572 != 0)
        {
            self->unk573 += (s32)D_1B6688 & 0xFF;
        }

        bool fires = 0;
        get_motion_marker((BattlePartSet*)self->unk1f0, &marker);

        if ((s32)marker > self->unk571)
        {
            self->unk571++;
            Battle2B2050Object* muzzle = self->unk268;
            fires = 1;

            if (muzzle->unk61 == 0)
            {
                muzzle->func_slot60();
            }

            position.x = muzzle->unk9c;
            position.y = muzzle->unkac;
            position.z = muzzle->unkbc;
            position.w = 1.0f;
            self->unk2f89 = 1;
            self->unk2f8a = 0;
            aim_maria_gun((Battle2D7720Object3*)self);
            vu0_move_along_xyz(&position, &position, &self->unk2f70, 20.0f);
            self->unk2ef0 = position;
            self->unk2f00 = self->unk2f70;
            direction = self->unk2f70;
        }
        else if (self->unk573 >= 2)
        {
            self->unk573 = 0;
            fires = 1;
            position = self->unk2ef0;
            direction = self->unk2f00;
        }

        if (fires)
        {
            Battle2DA6B0Object4* new_shot = (Battle2DA6B0Object4*)func_00100AC0(640, 0);

            if (new_shot != 0)
            {
                new_shot = (Battle2DA6B0Object4*)(s32)func_003C7DA0((Battle3C7DA0Object*)new_shot);
            }

            shot = new_shot;

            if (shot != 0)
            {
                shot->unk174 = (s32)self->unkb88;
                shot->unk178 = self;
                ((Battle2B2F50Object2*)&shot->unkd0)->func_slot2C();
                s32 ability = self->unkcdf;
                shot->unk198 = 2;
                shot->unk19c = ability;
                shot->unk258 = 60.0f;
                shot->unk25c = 0x44BB8000;
                shot->unk260 = 300.0f;
                shot->unk277 = 1;
                set_hit_flash((Battle3B4160Object*)&shot->unkd0, 20, 0);
                Battle2DA6B0Object2* shared_particles = self->unk2ec0;

                if (shared_particles != 0)
                {
                    bool is_loaded =
                        battle_is_effect_loaded((Battle243D50Object*)(g_battle->app->effects), (s32)self->unk2ec6, (s32)self->unk2ec4, self->unk2ec8);

                    if (is_loaded)
                    {
                        shot->unk248 = shared_particles;
                        shared_particles->unk22c++;
                    }
                    else
                    {
                        self->unk2ec0 = 0;
                    }
                }

                if (self->unk572 > 0)
                {
                    clear_vector((LibVector4*)&origin);
                    float yaw = battle_get_angle_between(&origin, &direction, (u8)0);
                    float pitch = battle_get_angle_between(&origin, &direction, (u8)1);
                    yaw += 0.017453292f * (6.0f - 12.0f * battle_random_fraction());
                    func_004CC2D0(yaw, &sine_cosine);
                    direction.x = sine_cosine.unk08;
                    direction.z = sine_cosine.unk0c;
                    pitch += 0.017453292f * (6.0f - 12.0f * battle_random_fraction());
                    direction.y = func_004CC690(pitch);
                    func_004CF5E0(&direction);
                }

                shot->unk60 = position;
                shot->unkf0 = direction;
                shot->unk1e2 = 0;
                clear_vector((LibVector4*)&angles);
                func_004CEE30(&angles, &direction, 0.0f);
                func_004CE4C0(shot->unk90, &angles);
                skill_data = &self->unkda4[find_ability_slot((BattlePlayerActor*)self, (s32)self->unkcdf)];
                shape_start = battle_get_indexed_entry((BattleIndexedData*)skill_data, (s32)1);
                s32 shape_data = battle_copy_aligned(shape_start, battle_get_indexed_entry((BattleIndexedData*)skill_data, (s32)2) - shape_start);
                bool is_shot_unused = 1;

                if (shape_data != 0 && shot->func_slot50(battle_get_indexed_entry((BattleIndexedData*)skill_data, (s32)0), shape_data, 1) & 0xFF)
                {
                    s32 shot_slot = battle_add_effect((Battle243E90Object3*)(g_battle->app->effects), shot, (s32)1, (s32)2);

                    if (shot_slot >= 0)
                    {
                        float chain_rate = from_sixteenths(self->func_slotC8());
                        is_shot_unused = 0;
                        shot->unk1d4 = chain_rate;
                        shot->unkd0 = 2;
                        shot->unkd4 = shot_slot;
                    }
                }

                if (is_shot_unused)
                {
                    shot->func_slot10();
                    shot = 0;
                    func_00121FE0(0);
                }
            }

            if (shot != 0)
            {
                void* glow_memory = (void*)func_00100AC0(0x960, 0);

                if (glow_memory != 0)
                {
                    glow_memory = (void*)(s32)func_003AAC80((Battle3AAC80Object2*)glow_memory);
                }

                glow = (Battle2DA6B0Object6*)glow_memory;

                if (glow != 0)
                {
                    glow->func_slot20(&position);
                    glow->unk950 = 100.0f;
                    glow->unk954 = 0x80A04000;
                    glow->unk958 = 0;
                    glow->unk938 = 1;
                    bool is_glow_added = 0;

                    if (glow->func_slot108() != 0)
                    {
                        s32 glow_slot = battle_add_effect((Battle243E90Object3*)(g_battle->app->effects), glow, (s32)0, (s32)2);

                        if (glow_slot >= 0)
                        {
                            glow->unk820 = 2;
                            glow->unk824 = glow_slot;
                            is_glow_added = 1;
                            shot->unk244 = glow;
                            shot->unk274 = get_faint_light_color((u8*)glow, 0x81);
                            shot->unk275 = get_faint_light_color((u8*)glow, 0x82);
                        }
                    }

                    if (!is_glow_added)
                    {
                        glow->func_slot10();
                        func_00121FE0(0);
                    }
                }
            }

            flash_settings.unk04 = 48.0f;
            flash_settings.unk08 = 255.0f;
            flash_settings.unk0c = 128.0f;
            flash_settings.unk00 = 0;
            create_muzzle_flash((BattleMariaActor*)self, (Battle2D6F30Object5*)&flash_settings);
            self->unk572++;

            if (self->unk572 >= self->unk2f20)
            {
                self->unk572 = 0;

                if (self->unk571 >= 4)
                {
                    self->unk570++;
                    break;
                }

                battle_actor_turn_to_actor((BattleActor*)self, self->unkb88, (float)0.1f);
            }
        }

        break;
    default:
        Battle2DA6B0Object2* last_particles = self->unk2ec0;

        if (last_particles != 0)
        {
            last_particles->unk1dd = 1;
            self->unk2ec0 = 0;
        }

        if (battle_part_is_finished((BattlePartSet*)self->unk1f0))
        {
            self->unkcd1 = 0;
            battle_actor_set_state((Battle2A0720Object4*)self, 0);
            void* finished_sequencer = (void*)self->unkbb8;

            if (finished_sequencer != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, finished_sequencer, 3);
                self->unkbb8 = 0;
            }
        }

        break;
    }
}
