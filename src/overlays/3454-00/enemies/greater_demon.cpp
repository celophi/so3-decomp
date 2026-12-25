#include "overlays/3454-00/enemies/greater_demon.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_flight.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_damage.h"
#include "overlays/3454-00/characters/character_element.h"
#include "overlays/3454-00/characters/character_element3.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/enemy_character.h"
#include "overlays/3454-00/characters/enemy_character_common.h"
#include "overlays/3454-00/characters/enemy_plan.h"
#include "overlays/3454-00/effects/breath_object.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/general_flight_object.h"
#include "overlays/3454-00/effects/multi_wave_object.h"
#include "overlays/3454-00/interface/camera_motion.h"
#include "overlays/3454-00/interface/effect_manager.h"
#include "overlays/3454-00/system/battle_setup.h"

class BattleActor;
class BattleEffect;
class BattleGeneralAttack;
struct BattleIndexedData;
struct ResidentSoundEmitter;

struct BattlePartSet;

struct Battle369BD0Object;
class Battle369F90Object;
struct Battle36B0C0Object3;

extern u8 D_3E1150[];
extern u8 D_3E1160[];
extern u8 D_3E1170[];
extern u8 D_3E1180[];
extern u8 D_3E1190[];
extern u8 D_3E11A0[];
extern FieldVec4A D_3E11B0[];
extern u8 D_3E11C0[];
extern u8 D_3E3F20[];
extern u8 D_3E3F28[];

float func_004CCBE0(void* object0, void* object1);

struct Battle369BD0Object
{
    FieldVec4A unk00;
};

struct Battle369BD0Object2
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    float unk0c;
};

/**
 * @brief Make every standing character within a radius react, without damage.
 * @param unused Unused.
 * @param position Middle of the area.
 * @param radius Radius of the area.
 */
void push_actors_near_greater_demon(void* unused, Battle369BD0Object* position, float radius)
{
    FieldVec4A center;
    Battle369BD0Object2 velocity;
    s32 i = 0;
    center = position->unk00;
    BattleCharacterManager* characters = g_battle->app->characters;

    do
    {
        BattleActor* actor = characters->actors[0];

        if (actor != 0 && battle_get_side(actor, 0) == 0 && !battle_actor_is_down(actor) && !is_out_of_battle((const BattleObjectB84*)actor) &&
            actor->is_on_ground != 0 && battle_point_near_actor((Battle3ACC50Object*)&center, (Battle3ACC50Object2*)actor, radius))
        {
            velocity.unk00 = 0;
            velocity.unk04 = 0;
            velocity.unk08 = 0;
            velocity.unk0c = 1.0f;
            apply_damage(actor, 0, 0, 1, (FieldVec4A*)&velocity, 1, 0, 0, 0);
        }

        i++;
        characters = (BattleCharacterManager*)((u8*)characters + 4);
    } while (i < 0xB);
}

class Battle369D00Object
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

    u8 unk04[0x5C];
    FieldVec4A unk60;
    u8 unk70[0x20];
    FieldVec4A unk90;
    u8 unka0[0x1F0];
    s32 unk290;
    s32 unk294;
    s32 unk298;
    float unk29c;
    u8 unk2a0[0x8];
    s32 unk2a8;
    u8 unk2ac[0x4];
    FieldVec4A unk2b0;
    u8 unk2c0[0x74];
    s32 unk334;
    BattleGreaterDemonActor* unk338;
    u8 unk33c[0x1C];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0x3A];
    s8 unk39a;
    u8 unk39b[0x7];
    s8 unk3a2;
    u8 unk3a3[0xBD];
    FieldVec4A unk460;
    u8 unk470[0x85];
    s8 unk4f5;
    u8 unk4f6[0xA];
    s32 unk500;
};

class Battle369D00Object2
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

struct Battle369D00Object4
{
    FieldVec4A unk00;
};

struct Battle369D00Object6
{
    FieldVec4A unk00;
};

struct Battle369D00Object5
{
    FieldVec4A unk00;
};

struct Battle369D00Object3
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
};

/**
 * @brief Shoot one shot of the special attack.
 * @param self Enemy that acts.
 * @param records Records of the shot.
 * @param position Place to start from.
 * @param direction Direction to fly in.
 * @param handle Receives the effect slot and the shot, or null.
 * @param range Distance it flies.
 */
void shoot_greater_demon_wave(BattleGreaterDemonActor* self, Battle369D00Object3* records, Battle369D00Object4* position, Battle369D00Object5* direction,
                              Battle369D00Object6* handle, float range)
{
    void* records_table;
    Battle369D00Object* flight = (Battle369D00Object*)new (0) BattleGeneralFlight;

    if (flight != 0)
    {
        flight->unk334 = (s32)self->target;
        flight->unk338 = self;
        ((Battle369D00Object2*)&flight->unk290)->func_slot2C();
        s32 action = self->action;
        flight->unk358 = 1;
        flight->unk35c = action;
        set_flight_homing((Battle3C9A30Object*)&flight->unk460, 0, 0, 0.0f);
        records_table = (void*)((s32)self + 0xCC0);
        flight->unk298 = 1;
        flight->unk29c = range;
        flight->unk4f5 = 1;
        flight->unk460 = D_3E11B0[0];
        flight->unk60 = position->unk00;
        flight->unk90 = handle->unk00;
        flight->unk2b0 = direction->unk00;
        flight->unk3a2 = 0;
        s32 shape_data = battle_get_indexed_entry((BattleIndexedData*)records_table, records->unk08);
        s32 copied_shape_data = battle_copy_aligned(shape_data, battle_get_indexed_entry((BattleIndexedData*)records_table, records->unk08 + 1) - shape_data);
        bool has_failed = 1;

        if (copied_shape_data != 0)
        {
            if (flight->func_slot54(battle_get_indexed_entry((BattleIndexedData*)records_table, records->unk00),
                                    battle_get_indexed_entry((BattleIndexedData*)records_table, records->unk04), copied_shape_data, 1) &
                0xFF)
            {
                s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, flight, 1, 2);

                if (slot >= 0)
                {
                    flight->unk39a = 1;
                    flight->unk290 = 2;
                    has_failed = 0;
                    flight->unk294 = slot;
                }
            }
        }

        if (has_failed)
        {
            flight->func_slot10();
            FlushCache(0);
        }
    }
}

/** @brief Run skill 7: play one motion to its end. */
void BattleGreaterDemonActor::update_skill_7()
{
    switch (action_step)
    {
    case 0:
        set_motion(0xE8, 0.0f, 0, 0);
        action_step++;
        break;
    default:
        if (battle_part_is_finished(&part_set))
        {
            battle_actor_set_state((Battle2A0720Object4*)this, 0);
        }

        break;
    }
}

class Battle369F90Object
{
public:
    virtual void func_slot08(s32 value0);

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
    FieldVec4A unk70;
    u8 unk80[0x10];
    FieldVec4A unk90;
    u8 unka0[0x30];
    s32 unkd0;
    s32 unkd4;
    u8 unkd8[0x10];
    s32 unke8;
    u8 unkec[0xB4];
    s32 unk1a0;
    u8 unk1a4[0x3B];
    s8 unk1df;
    u8 unk1e0[0x9];
    s8 unk1e9;
};

class Battle369F90Object5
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

    virtual float func_slot38(s32 value0, s32 value1);
};

struct Battle369F90Object4
{
    float unk00;
    float unk04;
    float unk08;
    float unk0c;
};

/** @brief Run skill 6: hit the ground, with an attack, a camera shake and an effect that stays for 48 ticks. */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void BattleGreaterDemonActor::update_skill_6()
{
    FieldVec4A impact;
    Battle369F90Object4 amplitude;
    FieldVec4A scale;

    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
        Battle369F90Object* effect = (Battle369F90Object*)impact_effect;

        if (effect != 0)
        {
            effect->unk1e9 = 1;
            effect->unk1a0 = 0x3EAAAAAB;
            impact_effect = 0;
        }
    }

    switch (action_step)
    {
    case 0:
        if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < 80.0f))
        {
            this->effect.object =
                (BattleEffect*)create_enemy_model_effect(this, (Battle27BD10Object3*)D_3E1190, (Battle27BD10Object4*)&position, (Battle27BD10Object5*)&rotation,
                                                         (s32)model, (Battle27BD10Object6*)&this->effect.slot, 0.0f);
            action_step++;
        }

        break;
    case 1:
        BattleActionTiming* timing = (BattleActionTiming*)((s32)action_data[action] + 40);

        if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < (float)(u32)timing->start_frame))
        {
            impact = position;
            impact.y = ((Battle369F90Object5*)g_battle->app->stage_holder->stage)->func_slot38((s32)&impact, 0) - 5.0f;
            battle_enemy_create_attack(this, (Battle27BF90Object6*)D_3E11A0, 4, (Battle27BF90Object7*)&impact, (Battle27BF90Object8*)&rotation, 0, 0, 20.0f);
            amplitude.unk00 = 20.0f;
            amplitude.unk08 = 0.0f;
            amplitude.unk04 = 20.0f;
            amplitude.unk0c = 1.0f;
            start_battle_camera_shake_at(g_battle->app->camera, &amplitude, (Battle249560Object*)sound_emitter, 30.0f, 0.0f);
            resident_sound_play_at(g_sound, 0x257, sound_emitter, 0, 0, 0x7F, 0);
            resident_sound_play_at(g_sound, 0x20C, sound_emitter, 0, 0, 0x7F, 0);
            Battle369F90Object* new_effect = (Battle369F90Object*)new (0) BattleModelEffect;

            impact_effect = new_effect;
            Battle369F90Object* effect2 = (Battle369F90Object*)impact_effect;

            if (effect2 != 0)
            {
                effect2->unk1df = 1;
                ((Battle369F90Object*)impact_effect)->unk60 = position;
                ((Battle369F90Object*)impact_effect)->unk90 = rotation;
                scale.x = 1.5f;
                scale.y = 1.0f;
                bool has_failed = 1;
                scale.z = 1.5f;
                scale.w = 1.0f;
                ((Battle369F90Object*)impact_effect)->unk70 = scale;

                if (((Battle369F90Object*)impact_effect)->func_slot50(battle_get_indexed_entry(&effect_records, 0x26), 0, 0) & 0xFF)
                {
                    s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, impact_effect, 1, 2);

                    if (slot >= 0)
                    {
                        Battle369F90Object* added_effect = (Battle369F90Object*)impact_effect;
                        has_failed = 0;
                        added_effect->unkd0 = 2;
                        added_effect->unkd4 = slot;
                    }
                }

                if (has_failed)
                {
                    Battle369F90Object* failed_effect = (Battle369F90Object*)impact_effect;

                    if (failed_effect != 0)
                    {
                        failed_effect->func_slot08(1);
                    }

                    impact_effect = 0;
                    FlushCache(0);
                }
            }

            action_step++;
        }

        break;
    case 2:
        float time = action_timer + g_frame_ticks;

        if (!(time < 48.0f))
        {
            Battle369F90Object* effect3 = (Battle369F90Object*)impact_effect;

            if (effect3 != 0)
            {
                effect3->unk1e9 = 1;
                effect3->unk1a0 = 0x3EAAAAAB;
                impact_effect = 0;
            }

            action_step++;
        }

        action_timer = time;
        break;
    }

    battle_enemy_update_action(this);
}

struct Battle36A360Object3
{
    u8 unk00[0x4];
    u16 unk04;
};

struct Battle36A360Object5
{
    u8 unk00[0xB8];
    s32 unkb8;
    u8 unkbc[0x68];
    BattleGreaterDemonActor* unk124;
    s32 unk128;
    s32 unk12c;
    u8 unk130[0x30];
};

/** @brief Run skill 5: breathe on the characters while the hit window is open. */
void BattleGreaterDemonActor::update_skill_5()
{
    Battle36A360Object5 settings;
    Battle36A360Object3* end_timing;

    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
        BattleBreathObject* target = this->breath;

        if (target != 0)
        {
            target->stop();
            this->breath = 0;
        }
    }

    u8 step = action_step;

    switch (step)
    {
    case 0:
        BattleActionTiming* timing = &action_data[action]->timings[0];
        float frame = battle_get_part_frame(&part_set);
        u16 start_frame = timing->start_frame;
        float start_time = (float)(u32)start_frame;

        if (!(frame < start_time))
        {
            s32 node = (s32)control_joint3;

            if (node != 0)
            {
                end_timing = (Battle36A360Object3*)&effect_records;
                memcpy(&settings, (void*)battle_get_indexed_entry((BattleIndexedData*)end_timing, 0x2E), 0x160);
                settings.unkb8 = battle_get_indexed_entry((BattleIndexedData*)end_timing, 0x27);
                settings.unk124 = this;
                settings.unk128 = 1;
                settings.unk12c = action;
                this->breath = battle_create_breath(this, &settings, node, 2, 1, 500.0f);

                if (this->breath != 0)
                {
                    start_breath_sequencer((Battle3B6630Object*)this->breath, (void*)battle_get_indexed_entry((BattleIndexedData*)end_timing, 0x2F));
                }
            }

            action_step++;
        }

        break;
    case 1:
        end_timing = (Battle36A360Object3*)((s32)action_data[action] + 0x20);
        float frame2 = battle_get_part_frame(&part_set);
        u16 end_frame = end_timing->unk04;
        float end_time = (float)(u32)end_frame;

        if (!(frame2 < end_time))
        {
            BattleBreathObject* breath = this->breath;

            if (breath != 0)
            {
                breath->stop();
                this->breath = 0;
            }

            action_step++;
        }

        break;
    }

    battle_enemy_update_action(this);
}

struct Battle36A580Object6
{
    u8 unk00[0xB8];
    s32 unkb8;
    u8 unkbc[0x68];
    BattleGreaterDemonActor* unk124;
    s32 unk128;
    s32 unk12c;
    u8 unk130[0x30];
};

struct Battle36A580Object7
{
    u8 unk00[0xB8];
    s32 unkb8;
    u8 unkbc[0x68];
    BattleGreaterDemonActor* unk124;
    s32 unk128;
    s32 unk12c;
    u8 unk130[0x30];
};

/** @brief Run skill 4: breathe from two heads while the hit window is open. */
void BattleGreaterDemonActor::update_skill_4()
{
    Battle36A580Object6 settings;
    Battle36A580Object7 second_settings;

    if (g_battle->status->phase >= 5)
    {
        BattleBreathObject* breath = this->breath;

        if (breath != 0)
        {
            breath->stop();
            this->breath = 0;
        }

        BattleBreathObject* second_breath = this->second_breath;

        if (second_breath != 0)
        {
            second_breath->stop();
            this->second_breath = 0;
        }

        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        effect.object = (BattleEffect*)create_enemy_model_effect(this, (Battle27BD10Object3*)D_3E1180, (Battle27BD10Object4*)&position,
                                                                 (Battle27BD10Object5*)&rotation, (s32)model, (Battle27BD10Object6*)&effect.slot, 0.0f);
        action_step++;
        break;
    case 1:
        BattleActionTiming* timing = &action_data[action]->timings[0];

        if (!(battle_get_part_frame(&part_set) < (float)(u32)timing->start_frame))
        {
            BattleIndexedData* records = &effect_records;
            s32 node = (s32)control_joint3;

            if (node != 0)
            {
                memcpy(&settings, (void*)battle_get_indexed_entry(records, 0x2D), 0x160);
                settings.unkb8 = battle_get_indexed_entry(records, 40);
                settings.unk124 = this;
                settings.unk128 = 1;
                settings.unk12c = action;
                this->breath = battle_create_breath(this, &settings, node, 2, 1, 300.0f);

                if (this->breath != 0)
                {
                    start_breath_sequencer((Battle3B6630Object*)this->breath, (void*)battle_get_indexed_entry(records, 0x30));
                }
            }

            s32 second_node = (s32)control_joint4;

            if (second_node != 0)
            {
                memcpy(&second_settings, (void*)battle_get_indexed_entry(records, 0x2D), 0x160);
                second_settings.unkb8 = battle_get_indexed_entry(records, 40);
                second_settings.unk124 = this;
                second_settings.unk128 = 1;
                second_settings.unk12c = action;
                this->second_breath = battle_create_breath(this, &second_settings, second_node, 2, 1, 300.0f);
            }

            action_step++;
        }

        break;
    case 2:
        BattleActionTiming* timing2 = &action_data[action]->timings[0];

        if (!(battle_get_part_frame(&part_set) < (float)(u32)timing2->end_frame))
        {
            BattleBreathObject* breath2 = this->breath;

            if (breath2 != 0)
            {
                breath2->stop();
                this->breath = 0;
            }

            BattleBreathObject* second_breath2 = this->second_breath;

            if (second_breath2 != 0)
            {
                second_breath2->stop();
                this->second_breath = 0;
            }

            action_step++;
        }

        break;
    }

    battle_enemy_update_action(this);
}

struct Battle36A880Object4
{
    float unk00;
    float unk04;
    float unk08;
    float unk0c;
};

struct Battle36A880Layer
{
    FieldVec4A size;
    FieldVec4A end_size;
    u8 unk20[0x10];
    float unk30;
    float unk34;
    float unk38;
    s32 unk3c;
    u8 unk40[0x4];
    u32 color;
    u8 unk48[0x8];
};

struct Battle36A880Particles
{
    Battle36A880Layer layers[2];
    FieldVec4A position;
    s32 unkb0;
    s16 unkb4;
    s32 unkb8;
    s32 unkbc;
};

/**
 * @brief Run skill 3: stamp on the ground so that everyone near the demon staggers, with rings and a camera shake.
 */
void BattleGreaterDemonActor::update_skill_3()
{
    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        BattleActionTiming* timing = (BattleActionTiming*)((s32)action_data[action] + 40);

        if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < (float)(u32)timing->start_frame))
        {
            FieldVec4A size;
            FieldVec4A end_size;
            Battle36A880Particles particles;
            clear_vector((LibVector4*)&size);
            clear_vector((LibVector4*)&end_size);
            size.x = size.y = 500.0f;
            end_size.x = end_size.y = 1000.0f;
            particles.layers[0].unk30 = -400.0f;
            particles.layers[1].unk30 = -400.0f;
            particles.layers[0].unk38 = 300.0f;
            particles.layers[0].unk34 = -250.0f;
            particles.layers[1].unk34 = -250.0f;
            particles.layers[0].unk3c = 0;
            particles.layers[1].unk38 = 0.0f;
            particles.layers[1].unk3c = 0;
            particles.layers[0].color = 0x80808080;
            particles.layers[1].color = 0;
            particles.layers[0].size = size;
            particles.layers[0].end_size = end_size;
            size.x = size.y = 500.0f;
            end_size.x = end_size.y = 1000.0f;
            particles.layers[1].size = size;
            particles.layers[1].end_size = end_size;
            particles.position = position;
            particles.position.y = -15.0f;
            particles.unkb0 = 0x24;
            particles.unkb4 = -1;
            particles.unkb8 = 0;
            particles.unkbc = 0;
            battle_create_multi_wave((Battle39FAD0Object6*)&particles, 1, 0);
            push_actors_near_greater_demon(this, (Battle369BD0Object*)&position, 400.0f);
            resident_sound_play_at(g_sound, 0x257, sound_emitter, 0, 0, 0x7F, 0);
            Battle36A880Object4 amplitude;
            amplitude.unk00 = 10.0f;
            amplitude.unk04 = 10.0f;
            amplitude.unk08 = 0.0f;
            amplitude.unk0c = 1.0f;
            start_battle_camera_shake_at(g_battle->app->camera, &amplitude, (Battle249560Object*)sound_emitter, 30.0f, 0.0f);
            action_step++;
        }

        break;
    }

    battle_enemy_update_action(this);
}

/** @brief Run skill 2: play a heavy sound at frame 98. */
void BattleGreaterDemonActor::update_skill_2()
{
    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        if (!(battle_get_part_frame((BattlePartSet*)((void*)((s32)this + 0x1F0))) < 98.0f))
        {
            action_step++;
            resident_sound_play_at(g_sound, 0x257, sound_emitter, 0, 0, 0x7F, 0);
        }

        break;
    }

    battle_enemy_update_action(this);
}

struct Battle36AB40Object5
{
    u8 unk00[0xB8];
    s32 unkb8;
    u8 unkbc[0x68];
    BattleGreaterDemonActor* unk124;
    s32 unk128;
    s32 unk12c;
    u8 unk130[0x30];
};

/** @brief Run skill 1: breathe on the characters while the hit window is open. */
void BattleGreaterDemonActor::update_skill_1()
{
    Battle36AB40Object5 settings;
    BattleBreathObject* breath2;

    if (g_battle->status->phase >= 5)
    {
        BattleBreathObject* breath = this->breath;

        if (breath != 0)
        {
            breath->stop();
            this->breath = 0;
        }

        action_step = 100;
    }

    u8 step = action_step;

    switch (step)
    {
    case 0:
        BattleActionTiming* timing = &action_data[action]->timings[0];
        float frame = battle_get_part_frame(&part_set);
        u16 start_frame = timing->start_frame;
        float start_time = (float)(u32)start_frame;

        if (!(frame < start_time))
        {
            s32 node = (s32)control_joint3;

            if (node != 0)
            {
                breath2 = (BattleBreathObject*)&effect_records;
                memcpy(&settings, (void*)battle_get_indexed_entry((BattleIndexedData*)breath2, 0x2C), 0x160);
                settings.unkb8 = battle_get_indexed_entry((BattleIndexedData*)breath2, 0x27);
                settings.unk124 = this;
                settings.unk128 = 1;
                settings.unk12c = action;
                this->breath = battle_create_breath(this, &settings, node, 2, 1, 400.0f);

                if (this->breath != 0)
                {
                    start_breath_sequencer((Battle3B6630Object*)this->breath, (void*)battle_get_indexed_entry((BattleIndexedData*)breath2, 0x2F));
                }
            }

            action_step++;
        }

        break;
    case 1:
        BattleActionTiming* timing2 = &action_data[action]->timings[0];
        float frame2 = battle_get_part_frame(&part_set);
        u16 end_frame = timing2->end_frame;
        float end_time = (float)(u32)end_frame;

        if (!(frame2 < end_time))
        {
            breath2 = this->breath;

            if (breath2 != 0)
            {
                breath2->stop();
                this->breath = 0;
            }

            action_step++;
        }

        break;
    }

    battle_enemy_update_action(this);
}

struct Battle36AD60Object2
{
    float unk00;
    float unk04;
};

float func_004CE4C0(void* object0, const void* object1);

/** @brief Run the special attack: shoot shots at set frames and angles. */
void BattleGreaterDemonActor::update_special_attack_1()
{
    FieldVec4A start;
    Battle369D00Object5 direction;
    FieldVec4A rotation;
    FieldVec4A angles;

    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < 20.0f))
        {
            u32 own_rotation = (u32) & this->rotation;
            u32 own_position = (u32) & this->position;
            effect.object = (BattleEffect*)create_enemy_model_effect(this, (Battle27BD10Object3*)D_3E1150, (Battle27BD10Object4*)own_position,
                                                                     (Battle27BD10Object5*)own_rotation, (s32)model, (Battle27BD10Object6*)&effect.slot, 0.0f);
            action_step++;
        }

        break;
    case 1:
        Battle36AD60Object2* shot_timing = (Battle36AD60Object2*)((s32)D_3E11C0 + action_counter2 * 8);

        if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < shot_timing->unk00))
        {
            action_counter2++;
            start = this->position;
            start.y -= 50.0f;
            angles.y = shot_timing->unk04;
            angles.w = 1.0f;
            angles.x = 0.0f;
            angles.z = 0.0f;
            func_004CE4C0(&rotation, (const void*)(s32)&angles);
            vu0_quaternion_multiply_assign((FieldVec4B*)&rotation, (FieldVec4B*)&this->rotation);
            func_004CCBE0(&rotation, &direction);
            shoot_greater_demon_wave(this, (Battle369D00Object3*)D_3E1160, (Battle369D00Object4*)&start, &direction, (Battle369D00Object6*)&rotation, 500.0f);
            resident_sound_play_at(g_sound, 560, sound_emitter, 0, 0, 0x7F, 0);
        }

        break;
    default:
        if (battle_part_is_finished((BattlePartSet*)part_set.parts))
        {
            effect.object = 0;
        }

        break;
    }

    battle_enemy_update_action(this);
}

/** @brief Run a normal attack. Attack 6 makes an attack and plays two sounds at the weapon. */
void BattleGreaterDemonActor::update_attack()
{
    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    u8 action = this->action;

    if (action == 6)
    {
        u8 step = action_step;

        switch (step)
        {
        case 0:
            attack.object =
                (BattleGeneralAttack*)battle_enemy_create_attack(this, (Battle27BF90Object6*)D_3E1170, 4, (Battle27BF90Object7*)&position,
                                                                 (Battle27BF90Object8*)&rotation, (s32)model, (Battle27BF90Object9*)&attack.slot, 20.0f);
            action_step++;
            break;
        case 1:
            BattleActionTiming* timing = &action_data[action]->timings[0];
            float frame = battle_get_part_frame(&part_set);
            u16 start_frame = timing->start_frame;
            float start_time = (float)(u32)start_frame;

            if (!(frame < start_time))
            {
                action_step++;
                s32 weapon_node = weapon_joint3;
                resident_sound_play_at(g_sound, 0x156, (ResidentSoundEmitter*)weapon_node, 0, 0, 0x7F, 0);
                resident_sound_play_at(g_sound, 0x1B7, (ResidentSoundEmitter*)weapon_node, 0, 0, 0x7F, 0);
            }

            break;
        }
    }

    battle_enemy_update_action(this);
}

struct Battle36B0C0Object3
{
    u8 unk00[0x1A0];
    s32 unk1a0;
    u8 unk1a4[0x45];
    s8 unk1e9;
};

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
/**
 * @brief Handle a state change: stop the breaths and the effects, and use skill 7 now and then when idle with more than half the HP.
 * @param new_state State it enters.
 * @param previous_state State it leaves.
 */
void BattleGreaterDemonActor::on_state_change(u8 new_state, u8 previous_state)
{
    if (previous_state == 0xC)
    {
        BattleBreathObject* breath = this->breath;

        if (breath != 0)
        {
            breath->stop();
            this->breath = 0;
        }

        BattleBreathObject* second_breath = this->second_breath;

        if (second_breath != 0)
        {
            second_breath->stop();
            this->second_breath = 0;
        }

        Battle36B0C0Object3* impact_effect = (Battle36B0C0Object3*)this->impact_effect;

        if (impact_effect != 0)
        {
            impact_effect->unk1e9 = 1;
            impact_effect->unk1a0 = 0x3EAAAAAB;
            this->impact_effect = 0;
        }
    }

    if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, this->effect.pool, this->effect.slot, this->effect.serial) == 0)
    {
        this->effect.slot = -1;
        this->effect.serial = -1;
        this->effect.pool = -1;
        this->effect.object = 0;
    }

    BattleEffect* effect = this->effect.object;

    if (is_other_object(effect, 0) != 0)
    {
        effect->is_fading = 1;
        effect->fade_rate = 0.035714287f;
        this->effect.object = 0;
    }

    if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, this->attack.pool, this->attack.slot, this->attack.serial) == 0)
    {
        this->attack.slot = -1;
        this->attack.serial = -1;
        this->attack.pool = -1;
        this->attack.object = 0;
    }

    BattleGeneralAttack* attack = this->attack.object;

    if (is_other_object(attack, 0) != 0)
    {
        attack->is_fading = 1;
        attack->fade_rate = 0.035714287f;
        this->attack.object = 0;
    }

    if (new_state == 0)
    {
        float hp = character_hp(record);
        s32 max_hp = character_max_hp(record);

        if (!(hp / (float)max_hp < 0.5f) && (resident_next_random_word() & 0xFF) <= 0xC)
        {
            battle_actor_set_state((Battle2A0720Object4*)this, 0xC);
            set_action(0x18);
        }
    }

    reset_enemy_plan_on_state_change(this, new_state, previous_state);
}
#pragma pop
