#include "overlays/3253-00/characters/boss_dying_process.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3253-00/characters/boss_dying_effect.h"
#include "overlays/3253-00/characters/character_element.h"
#include "overlays/3253-00/characters/character_element3.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/character_voice.h"
#include "overlays/3253-00/interface/camera_motion.h"
#include "overlays/3253-00/interface/data_read_manager.h"
#include "overlays/3253-00/system/battle_app.h"

class BattleActor;

class BattleEnemyActor;

struct Battle1DF530Object;
struct Battle2492C0Object6;
struct Battle249620Object;
struct Battle2584D0Object3;
struct Battle258A30Object3;
struct Battle258B00Object2;
class Battle26EDD0Object3;
struct Battle26EDD0Object5;
struct Battle26F0F0Object2;
class Battle26F220Object2;
struct Battle26F220Object4;
struct Battle26FA20Object5;
class Battle26FE50Object;
class Battle2A0720Object4;
struct Battle2AE610Object3;

void func_002774E0(void* object0, void* object1, void* object2);

struct Battle26EDD0Object6
{
    u8 unk00[0x14];
    Battle26EDD0Object5* unk14;
    u8 unk18[0x28];
    FieldVec4A unk40;
    Battle26EDD0Object3* unk50[4];
    FieldVec4A unk60[3];
    float unk90[3];
    u8 unk9c[4];
    s32 unka0;
};

class Battle26EDD0Object3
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

    virtual void func_slot88(s32 value0, s32 value1);

    u8 unk04[0x5C];
    FieldVec4A unk60;
    u8 unk70[0x20];
    FieldVec4A unk90;
    u8 unka0[0x4C7];
    u8 unk55e;
    s8 unk55f;
    u8 unk560[0x127];
    s32 unk688;
    s32 unk68c;
    u8 unk690[0x368];
    u8 unka00[16];
    FieldVec4A unka10;
};

struct Battle26EDD0Object5
{
    u8 unk00[0x60];
    FieldVec4A unk60;
};

float func_004E8EE0(void* object0, const void* object1);

/**
 * @brief Divide a vector by its length.
 * @param vector Vector.
 * @param length Length of the vector.
 * @return Vector of length 1.
 */
static inline FieldVec4A normalized(const FieldVec4A& vector, float length)
{
    FieldVec4A scaled = vector;
    return scale_vector(scaled, 1.0f / length);
}

/**
 * @brief Compute the rotation that faces away from a direction.
 * @param result Receives the rotation.
 * @param direction Direction; x and z are negated.
 */
static inline void get_rotation_away_from(FieldVec4A* result, FieldVec4A* direction)
{
    FieldVec4A rotation;
    clear_vector((LibVector4*)&rotation);
    direction->x = -direction->x;
    direction->z = -direction->z;
    func_004E9850(&rotation, direction, 0.0f);
    func_004E8EE0(result, &rotation);
}

/**
 * @brief Start to turn an actor by its direction from a position.
 * @param self Actor to turn.
 * @param position Position.
 */
static inline void face_away(Battle26EDD0Object3* self, const FieldVec4A* position)
{
    FieldVec4A direction = *position;
    direction.x = self->unk60.x - direction.x;
    direction.y = self->unk60.y - direction.y;
    direction.z = self->unk60.z - direction.z;
    func_004EA000(&direction);
    direction.y = 0.0f;
    direction.w = 1.0f;
    get_rotation_away_from((FieldVec4A*)self->unka00, &direction);
    self->unka10 = self->unk90;
    self->unk688 = 0x3E4CCCCD;
    self->unk68c = 0;
}

/**
 * @brief Subtract a vector in place and copy the result.
 * @param offset Receives the result.
 * @param vector Vector to change.
 * @param other Vector to subtract.
 */
static inline void subtract_to(FieldVec4A& offset, FieldVec4A& vector, const FieldVec4A& other)
{
    offset = subtract_vector(vector, other);
}

/**
 * @brief Make the party members near a dying boss jump back.
 * @param self Dying process.
 */
void move_party_from_dying_boss(Battle26EDD0Object6* self)
{
    FieldVec4A position;
    FieldVec4A offset;
    FieldVec4A direction;
    s32 index = 0;

    while (index < self->unka0)
    {
        if (self->unk9c[index] != 0)
        {
            self->unk90[index] = -g_battle->frame_step;

            if (self->unk90[index] <= 0.0f)
            {
                switch (self->unk9c[index])
                {
                case 1:
                    self->unk9c[index] = 4;
                    self->unk50[index]->func_slot88(0xC, (s32)&self->unk60[index]);
                    self->unk50[index]->unk55f = 0;
                    break;
                case 2:
                    Battle26EDD0Object3* member = self->unk50[index];

                    if (member->unk55e == 0)
                    {
                        position = member->unk60;
                        subtract_to(offset, position, self->unk40);
                        float distance = vector_length(&position);

                        if (distance < 550.0f)
                        {
                            float speed = 37.0f;
                            self->unk9c[index] = 1;
                            direction = self->unk60[index] = normalized(position, distance);
                            self->unk60[index].x *= speed;
                            self->unk60[index].y = -7.5f;
                            self->unk60[index].z *= speed;
                            self->unk90[index] = 180.0f + 200.0f * func_0010D3B0();
                        }
                        else
                        {
                            self->unk9c[index] = 4;
                        }
                    }

                    break;
                case 4:
                    Battle26EDD0Object3* waiting_member = self->unk50[index];

                    if (waiting_member->unk55e == 0)
                    {
                        Battle26EDD0Object5* boss = self->unk14;

                        if (boss != 0 && (void*)boss != (void*)waiting_member)
                        {
                            face_away(waiting_member, &boss->unk60);
                        }

                        self->unk9c[index] = 0;
                    }

                    break;
                }
            }
        }

        index++;
    }
}

struct Battle26F0F0Object
{
    u8 unk00[0x14];
    Battle26F0F0Object2* unk14;
    u8 unk18[0x28];
    FieldVec4A unk40;
    BattleActor* unk50[16];
    float unk90[3];
    s8 unk9c[4];
    s32 unka0;
};

struct Battle26F0F0Object2
{
    u8 unk00[0x60];
    FieldVec4A unk60;
};

/**
 * @brief Stop the standing party members and list them for the retreat from the boss.
 * @param self Dying process.
 */
void gather_party_for_dying_boss(Battle26F0F0Object* self)
{
    s32 actor_count;
    s32 index = 0;
    self->unk40 = self->unk14->unk60;
    BattleCharacterManager* slots = g_battle->app->characters;
    actor_count = slots->party_count + slots->enemy_count;
    self->unka0 = 0;

    while (index < actor_count)
    {
        BattleActor* actor = slots->actors[0];

        if (actor != 0 && !(battle_get_side(actor, 0) & 0xFF) && !battle_actor_is_down(actor))
        {
            u8 actor_state = actor->state;

            if (actor_state != 1 && actor_state != 4)
            {
                battle_actor_set_state((Battle2A0720Object4*)actor, 6);
            }

            battle_actor_set_state((Battle2A0720Object4*)actor, 0);
            self->unk50[self->unka0] = actor;
            self->unk90[self->unka0] = -1.0f;
            self->unk9c[self->unka0] = 2;
            self->unka0++;
        }

        index++;
        slots = (BattleCharacterManager*)((u8*)slots + 4);
    }
}

struct Battle26F220Object3
{
    u8 unk00[0x14];
    Battle26F220Object4* unk14;
    Battle26F220Object2* unk18;
    void* unk1c;
    void* unk20;
    u32 unk24;
    s32 unk28;
    s32 unk2c;
    s32 unk30;
    s32 unk34;
    float unk38;
    s8 unk3c;
};

class Battle26F220Object2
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

    virtual void func_slot50();

    virtual void func_slot54();

    virtual void func_slot58();

    virtual void func_slot5C();

    virtual void func_slot60();

    virtual void func_slot64();

    virtual s32 func_slot68(s32 value0, s32 value1);

    u8 unk04[0x2A4];
    s32 unk2a8;
    u8 unk2ac[0x1CC];
    s8 unk478;
    s8 unk479;
    u8 unk47a[0x6];
    s32 unk480;
    s32 unk484;
    s32 unk488;
    u8 unk48c[0x4];
    s32 unk490;
    u8 unk494[0x4];
    s32 unk498;
    s32 unk49c;
    s8 unk4a0;
    s8 unk4a1;
    s8 unk4a2;
    s8 unk4a3;
    s8 unk4a4;
    u8 unk4a5[0x7];
    s32 unk4ac;
    s32 unk4b0;
};

struct Battle26F220Object4
{
    u8 unk00[0x55B];
    u8 unk55b;
};

void* func_00100E70(s32 size, s32 line, const char* file);

/**
 * @brief Queue a resource for loading.
 * @param loader Loader of the scene.
 * @param id Resource.
 * @return Handle, or a negative number.
 */
static inline s32 queue_load(s32 loader, s32 id)
{
    return queue_file_read((Battle2584D0Object3*)loader, id, 0, 1, 1, func_0011F340(D_1B6610, id), 0, 0x34BC0, 0);
}

/**
 * @brief Run the death of a boss: read the effect and the last voice, play them, and wait until both have ended.
 * @param self Dying process.
 */
void update_boss_dying_process(Battle26F220Object3* self)
{
    float byte_rate;

    switch (self->unk24)
    {
    case 0:
        s32 resource = get_dying_effect_kind((BattleActor*)self->unk14) + 0x1792;
        self->unk28 = queue_load((s32)g_battle->app->file_reader, resource);

        if (self->unk28 >= 0)
        {
            if (get_dying_effect_kind((BattleActor*)self->unk14) == 4)
            {
                void* camera = g_battle->app->camera;
                set_camera_actor((Battle249620Object*)camera, (s32)self->unk14);
                set_camera_mode((Battle2492C0Object6*)camera, (s32)0xE, (s32)1);
                gather_party_for_dying_boss((Battle26F0F0Object*)self);
            }

            self->unk24++;
        }

        break;
    case 1:
        if (get_file_read_state((Battle258B00Object2*)g_battle->app->file_reader, self->unk28) == 0)
        {
            self->unk1c = (void*)take_file_read_data((Battle258A30Object3*)g_battle->app->file_reader, self->unk28);

            if (self->unk1c == 0)
            {
                g_battle->pending_boss_file_count--;
                self->unk24 = 0xFF;
            }
            else
            {
                self->unk24++;
            }
        }

        break;
    case 2:
        bool has_no_voice = 0;
        s32 voice = play_defeat_voice((BattleEnemyActor*)self->unk14, (s32)1);
        s32 battle_id = g_battle->status->battle_id;

        if (func_00102FF0(D_1B6614) == 0 && battle_id != 0xF6 && battle_id != 0xF5)
        {
            voice = -1;
        }

        if (voice <= -1)
        {
            has_no_voice = 1;
        }
        else
        {
            s32 buffer;
            s32 voice_size = func_0011F340(D_1B6610, voice);
            self->unk30 = voice_size;
            buffer = allocate_low_block((Battle1DF530Object*)g_battle->app, voice_size, 0x80);
            func_0013DAA0(0);

            if (buffer != 0)
            {
                self->unk28 = queue_file_read((Battle2584D0Object3*)g_battle->app->file_reader, voice, buffer, 0, 0, voice_size, 0, 0x34BC0, 0);

                if (self->unk28 >= 0)
                {
                    self->unk34 = voice;
                    self->unk24++;
                }
                else
                {
                    func_00137038(buffer);
                    has_no_voice = 1;
                }
            }
            else
            {
                has_no_voice = 1;
            }
        }

        if (has_no_voice)
        {
            g_battle->pending_boss_file_count--;
            self->unk30 = 0;
            self->unk24 += 2;
        }

        break;
    case 3:
        if (get_file_read_state((Battle258B00Object2*)g_battle->app->file_reader, self->unk28) == 0)
        {
            g_battle->pending_boss_file_count--;
            self->unk20 = (void*)take_file_read_data((Battle258A30Object3*)g_battle->app->file_reader, self->unk28);
            self->unk24++;
        }

        break;
    case 4:
        s32 voice_file = (s32)self->unk20;

        if (voice_file != 0)
        {
            self->unk2c = play_dying_voice((BattleActor*)self->unk14, voice_file);

            if (self->unk2c <= -1)
            {
                func_00100D60(self->unk20);
                self->unk20 = 0;
            }
        }

        Battle26F220Object2* new_effect = (Battle26F220Object2*)new (188, D_3E1570) BattleBossDyingEffect;

        if (new_effect != 0)
        {
            if (new_effect->func_slot68((s32)self->unk14, (s32)self->unk1c) != 0)
            {
                self->unk18 = new_effect;
            }
            else
            {
                if (new_effect != 0)
                {
                    new_effect->func_slot08(1);
                }

                func_00100D60(self->unk1c);
                self->unk1c = 0;
            }
        }
        else
        {
            func_00100D60(self->unk1c);
            self->unk1c = 0;
        }

        self->unk24++;
        break;
    case 5:
        if (self->unk2c >= 0)
        {
            s32 voice_id = self->unk14->unk55b;

            if (self->unk34 == 0x115C || voice_id == 0x66)
            {
                byte_rate = 21600.0f;
            }
            else if (voice_id == 0x47)
            {
                byte_rate = 12000.0f;
            }
            else if (voice_id == 0x61)
            {
                byte_rate = 19200.0f;
            }
            else if (voice_id == 0x67)
            {
                byte_rate = 16000.0f;
            }
            else
            {
                byte_rate = 24000.0f;
            }

            float voice_time = 60.0f * (self->unk30 / (2.0f * byte_rate / 3.5f));
            float wait_time = voice_time - 120.0f;
            self->unk38 = voice_time;
            self->unk38 = wait_time;

            if (wait_time <= 80.0f)
            {
                self->unk38 = 80.0f;
            }

            self->unk24++;
        }
        else if (self->unk1c != 0)
        {
            self->unk38 = 80.0f;
            self->unk24++;
        }
        else
        {
            self->unk24 = 0xFF;
        }

        break;
    case 6:
        self->unk38 -= g_battle->frame_ticks;

        if (self->unk38 <= 0.0f)
        {
            Battle26F220Object2* started_effect = self->unk18;

            if (started_effect != 0)
            {
                started_effect->unk4a0 = 1;
                self->unk38 = 0.0f;
                self->unk24++;
            }
            else
            {
                self->unk24 = 0xFF;
            }
        }

        break;
    case 7:
        Battle26F220Object2* shrinking_effect = self->unk18;

        if ((u8)shrinking_effect->unk4a3 != 0)
        {
            shrinking_effect->unk4a4 = 1;
            self->unk38 = 10.0f;
            self->unk24++;
        }

        break;
    case 8:
        self->unk38 -= g_battle->frame_ticks;

        if (self->unk38 <= 0.0f && g_noise_filter_count <= 0)
        {
            self->unk38 = 10.0f;
            self->unk24++;
        }

        break;
    case 9:
        float time_left = self->unk38 - 1.0f;
        self->unk38 = time_left;

        if (time_left <= 0.0f)
        {
            func_00100D60(self->unk1c);
            self->unk1c = 0;
            self->unk38 = 0.0f;
            self->unk24++;
        }

        break;
    default:
        self->unk3c = 1;
        break;
    }

    move_party_from_dying_boss((Battle26EDD0Object6*)self);
}

struct Battle26FA20Object
{
    u8 unk00[0x10];
    s32 unk10;
};

struct Battle26FA20Object5
{
    u8 unk00[0xA4];
    s32 unka4[1];
};

/**
 * @brief Mark the slot of an owner for release.
 * @param slots Slot list.
 * @param owner Owner of the slot, or 0.
 */
static inline void release_slot(Battle26FA20Object5* slots, Battle26FA20Object* owner)
{
    if (owner != 0)
    {
        s32 index = owner->unk10;

        if (index >= 0 && index < 0x24)
        {
            slots->unka4[index] = 3;
        }
    }
}

// TODO: only matches with this inline depth; I haven't worked out what the original did.
#pragma push
#pragma inline_depth(1)
/** @brief Schedule the release of the effect's sequencer and free the lists of the boss model. */
BattleBossDyingEffect::~BattleBossDyingEffect()
{
    Battle26FA20Object* sequencer = unk4b0;

    if (sequencer != 0)
    {
        release_slot((Battle26FA20Object5*)g_battle->app->sequencers, sequencer);
    }

    if (&model_owner != 0)
    {
        void* emitters = (void*)unk488;

        if (emitters != 0)
        {
            func_00100CB0(emitters);
            unk488 = 0;
        }

        void* eyes = (void*)this->eyes;

        if (eyes != 0)
        {
            func_00100CB0(eyes);
            this->eyes = 0;
        }
    }
}
