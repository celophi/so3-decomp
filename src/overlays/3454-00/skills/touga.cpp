#include "overlays/3454-00/skills/touga.h"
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
#include "overlays/3454-00/effects/general_flight_object.h"
#include "overlays/3454-00/effects/root_particle_object.h"
#include "overlays/3454-00/interface/effect_manager.h"
#include "overlays/3454-00/skills/nel.h"
#include "overlays/3454-00/skills/touga_object.h"
#include "overlays/3454-00/system/battle_setup.h"

class Battle2B8480Object3;
class BattleActor;
struct BattleIndexedData;

struct BattlePartSet;
class BattlePlayerActor;

struct Battle2D2660Object2;
struct Battle3C8B30Object4;

float func_001423C0(float value0, float value1);

float func_004CCBE0(void* object0, void* object1);

/** @brief Release the shared ice particles and stop the sound. */
BattleTougaKunai::~BattleTougaKunai()
{
    Battle2B8480Object3* target = particles;

    if (target != 0)
    {
        target->unk22c--;

        if (target->unk22c <= 0)
        {
            target->unk1dd = 1;
        }

        particles = 0;
    }

    if (sound_emitter != 0)
    {
        resident_sound_stop(g_sound, sound, 0);
        (sound_emitter)->func_slot10();
        sound_emitter = 0;
    }
}

struct Battle2D1E70Object10
{
    u8 unk00[0x8];
};

class Battle2D1E70Object6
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
    u8 unk54[0xC];
    FieldVec4A unk60;
    u8 unk70[0x20];
    u8 unk90[352];
    u8 unk1f0[896];
    u8 unk570;
    u8 unk571[0x127];
    float unk698;
    u8 unk69c[0x4EC];
    BattleActor* unkb88;
    u8 unkb8c[0x2C];
    s32 unkbb8;
    u8 unkbbc[0x115];
    s8 unkcd1;
    u8 unkcd2[0xD];
    u8 unkcdf;
    u8 unkce0[0xC4];
    Battle2D1E70Object10 unkda4[1059];
    u8 unk2ebc[0x4];
    s32 unk2ec0;
    s16 unk2ec4;
    s16 unk2ec6;
    s32 unk2ec8;
};

struct Battle2D1E70Object7
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0c;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1c;
    Battle2D1E70Object6* unk20;
    BattleActor* unk24;
    s16 unk28;
    s16 unk2a;
    s32 unk2c;
    s8 unk30;
    u8 unk31[0xF];
};

class Battle2D1E70Object4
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
    s32 unkd8;
    float unkdc;
    u8 unke0[0x8];
    s32 unke8;
    u8 unkec[0x4];
    FieldVec4A unkf0;
    u8 unk100[0x74];
    BattleActor* unk174;
    Battle2D1E70Object6* unk178;
    u8 unk17c[0x1C];
    s32 unk198;
    s32 unk19c;
    u8 unk1a0[0x34];
    float unk1d4;
    u8 unk1d8[0x2];
    s8 unk1da;
    u8 unk1db[0x7];
    s8 unk1e2;
    u8 unk1e3[0x3D];
    FieldVec4A unk220;
    u8 unk230[0x78];
    float unk2a8;
    u8 unk2ac[0x9];
    s8 unk2b5;
    u8 unk2b6[0x3];
    s8 unk2b9;
    u8 unk2ba[0x6];
    s32 unk2c0;
    u8 unk2c4[0xC];
    Battle2B8480Object3* unk2d0;
    s32 unk2d4;
    u8 unk2d8[0x4];
    s8 unk2dc;
};

/**
 * @brief Update Touga: at frame 36 throw three ice daggers in a fan. They share one particle object.
 * @param self Nel.
 */
void update_touga_skill(Battle2D1E70Object6* self)
{
    Battle2B8480Object3* particles;
    s32 index;
    float angle;
    bool has_particles_failed;
    s32 shape_data;
    s32 effect_slot;
    Battle2D1E70Object4* kunai;
    s32 shape_source;
    void* flight_data;
    s32 particles_slot;
    bool has_failed;
    Battle2D1E70Object7 settings;
    FieldVec4A particle_color;
    FieldVec4A hand_position;
    FieldVec4A direction;
    FieldVec4A goal;
    FieldVec4A zero;
    FieldVec4A speed_settings;
    s32 shape_size;

    if (g_battle->status->phase >= 6)
    {
        self->unk2ec0 = 0;
    }

    switch (self->unk570)
    {
    case 0:
        stop_nel_skill_effects((BattleNelActor*)self);
        self->unkcd1 = 1;
        self->func_slot20(find_ability_slot((BattlePlayerActor*)self, (s32)self->unkcdf) * 8 + 0xB8, 0.0f, 0, 0);
        self->unk570++;
        void* old_sequencer = (void*)self->unkbb8;

        if (old_sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, old_sequencer, 3);
            self->unkbb8 = 0;
        }

        void* ability_data = &self->unkda4[find_ability_slot((BattlePlayerActor*)self, (s32)self->unkcdf)];
        self->unkbb8 = (s32)battle_start_sequencer(self, (void*)battle_get_indexed_entry((BattleIndexedData*)ability_data, (s32)7));
        settings.unk1c = 0;
        settings.unk18 = 0;
        settings.unk10 = 0;
        settings.unk14 = 0;
        settings.unk00 = (s32)ability_data;
        settings.unk08 = 1;
        settings.unk0c = (s32)&self->unk60;
        settings.unk30 = 0;
        settings.unk04 = 0;
        settings.unk14 = (s32)self->unk90;
        settings.unk18 = self->unk50;
        settings.unk20 = self;
        settings.unk24 = self->unkb88;
        s32 start_effect = (s32)create_effect_from_settings((Battle3AC3F0Object5*)&settings);

        if (start_effect != 0)
        {
            self->unk2ec6 = settings.unk2a;
            self->unk2ec4 = settings.unk28;
            self->unk2ec8 = settings.unk2c;
        }

        self->unk2ec0 = start_effect;
        break;
    case 1:
        if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < 36.0f))
        {
            flight_data = &self->unkda4[find_ability_slot((BattlePlayerActor*)self, (s32)self->unkcdf)];
            particles = (Battle2B8480Object3*)func_00100AC0(640, 0);

            if (particles != 0)
            {
                particles = (Battle2B8480Object3*)(s32)func_0039D770((Battle39D770Object2*)particles, 3);
            }

            if (particles != 0)
            {
                has_particles_failed = 1;

                if (particles->func_slot50(battle_get_indexed_entry((BattleIndexedData*)flight_data, (s32)4), 0, 0) & 0xFF)
                {
                    particles_slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, particles, (s32)1, (s32)0);

                    if (particles_slot >= 0)
                    {
                        particle_color.x = 0.6f;
                        particle_color.y = 0.9f;
                        particle_color.z = 1.0f;
                        particle_color.w = 1.0f;
                        has_particles_failed = 0;
                        particles->unk250 = particle_color;
                        particles->unk264 = 0x3F4CCCCD;
                        particles->unk268 = 0x3D23D70A;
                        particles->unk26c = 200.0f;
                        particles->unkd0 = 0;
                        particles->unkd4 = particles_slot;
                    }
                }

                if (has_particles_failed)
                {
                    particles->func_slot10();
                    particles = 0;
                    func_00121FE0(0);
                }
            }

            self->unk2ec0 = 0;
            self->unk570++;
            func_004CCBE0(self->unk90, &direction);
            hand_position = self->unk60;
            hand_position.x += 50.0f * direction.x;
            hand_position.y -= 0.5f * self->unk698;
            hand_position.z += 50.0f * direction.z;
            BattleActor* target_actor = self->unkb88;
            goal = target_actor->position;
            goal.y -= 0.65f * target_actor->height;
            turn_direction_by_yaw_pitch(&hand_position, &goal, (Battle3AE190Object*)&direction, (float)0.0f, (float)1.0471976f);
            clear_vector((LibVector4*)&zero);
            float yaw = battle_get_angle_between(&zero, &direction, (u8)0);
            angle = yaw - 0.2617994f;
            speed_settings.x = 50.0f;
            speed_settings.y = -0.5f;
            speed_settings.z = 42.0f;
            speed_settings.w = 0.0f;
            shape_source = battle_get_indexed_entry((BattleIndexedData*)flight_data, (s32)3);
            shape_size = battle_get_indexed_entry((BattleIndexedData*)flight_data, (s32)4) - shape_source;
            s32 kunai_count = 0;
            index = 0;

            do
            {
                Battle2D1E70Object4* made = (Battle2D1E70Object4*)new (0) BattleTougaKunai;
                kunai = made;

                if (kunai != 0)
                {
                    kunai->unk174 = target_actor;
                    kunai->unk178 = self;
                    ((Battle2B2F50Object2*)&kunai->unkd0)->func_slot2C();
                    s32 ability = self->unkcdf;
                    kunai->unk198 = 2;
                    kunai->unk19c = ability;
                    set_flight_homing((Battle3C9A30Object*)&kunai->unk220, (s32)0, (FieldVec4A*)0, (float)0.0f);
                    kunai->unk2b5 = 1;
                    kunai->unkd8 = 1;
                    kunai->unkdc = 800.0f;
                    kunai->unk220 = speed_settings;
                    kunai->unk60 = hand_position;
                    FieldVec4A sine_cosine;
                    func_004CC2D0(angle, &sine_cosine);
                    FieldVec4A kunai_direction;
                    clear_vector((LibVector4*)&kunai_direction);
                    kunai_direction.x = sine_cosine.z;
                    kunai_direction.z = sine_cosine.w;
                    func_004CF5E0(&kunai_direction);
                    turn_direction_by_yaw_pitch(&hand_position, &goal, (Battle3AE190Object*)&kunai_direction, (float)0.0f, (float)0.5235988f);
                    FieldVec4A angles;
                    clear_vector((LibVector4*)&angles);
                    func_004CEE30(&angles, &kunai_direction, 0.0f);
                    func_004CE4C0(kunai->unk90, &angles);
                    kunai->unkf0 = kunai_direction;
                    kunai->unk1e2 = 0;
                    shape_data = battle_copy_aligned(shape_source, shape_size);
                    has_failed = 1;

                    if (shape_data != 0 && kunai->func_slot50(battle_get_indexed_entry((BattleIndexedData*)flight_data, (s32)2), shape_data, 1) & 0xFF)
                    {
                        effect_slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, kunai, (s32)1, (s32)2);

                        if (effect_slot >= 0)
                        {
                            kunai->unk1d4 = from_sixteenths(self->func_slotC8());

                            if (particles != 0)
                            {
                                kunai->unk2d0 = particles;
                                Battle2B8480Object3* shared_particles = kunai->unk2d0;
                                shared_particles->unk22c++;
                            }

                            kunai->unk2a8 = 20.0f;
                            kunai->unk2b9 = 1;
                            kunai->unk1da = 1;
                            kunai->unkd0 = 2;
                            has_failed = 0;
                            kunai_count++;
                            kunai->unkd4 = effect_slot;
                        }
                    }

                    if (has_failed)
                    {
                        kunai->func_slot10();
                        func_00121FE0(0);
                    }
                }

                angle += 0.2617994f;
                index++;
            } while (index < 3);

            if (kunai_count == 0 && particles != 0)
            {
                particles->unk1dd = 1;
            }
        }

        break;
    default:
        if (battle_part_is_finished((BattlePartSet*)self->unk1f0))
        {
            self->unkcd1 = 0;
            battle_actor_set_state((Battle2A0720Object4*)self, (u8)0);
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
