#include "overlays/3253-00/enemies/aqua_regia.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/battle_sequencer.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_damage.h"
#include "overlays/3253-00/characters/character_element.h"
#include "overlays/3253-00/characters/character_element2.h"
#include "overlays/3253-00/characters/character_element3.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/character_voice.h"
#include "overlays/3253-00/characters/enemy_character.h"
#include "overlays/3253-00/characters/enemy_plan.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/effects/general_attack_object.h"
#include "overlays/3253-00/interface/effect_manager.h"
#include "overlays/3253-00/system/battle_setup.h"

struct Battle3C7E70Object3;
class Battle35A620Object11;
struct Battle35A620Object3;
struct Battle35A620Object4;
struct Battle3C8640Object;
extern u8 D_3E7D48[];

struct Battle35A430Object
{
    u8 unk00[0x5D1];
    u8 unk601;
    u8 unk602[0x2];
    s32 unk604;
};

/**
 * @brief Hit an actor. While nobody is held, a hit actor that can act is held by the attack.
 * @param self Attack that hits.
 * @param origin Position the hit comes from.
 * @param point Position of the contact.
 * @param hit_actor Actor that was hit.
 */
void hit_actor_with_aqua_regia_attack(Battle35A430Object* self, void* origin, void* point, void* hit_actor)
{
    if (self->unk601 == 0 && !battle_actor_is_down((BattleActor*)hit_actor) && !is_out_of_battle((const BattleObjectB84*)hit_actor) &&
        is_actor_invincible((BattleActor*)hit_actor) == 0 && !get_actor_disable_flags((BattleActor*)hit_actor))
    {
        self->unk604 = (s32)hit_actor;
    }

    apply_attack_window_hit((Battle3C7E70Object3*)self, origin, point, hit_actor);
}

void battle_set_part_frame(BattlePartSet* object, float value);

/**
 * @brief Move the attack to its next state: 1 holds the actor, 2 lets it go.
 * @param self Attack to change.
 * @param state State to enter.
 */
void set_aqua_regia_attack_state(BattleAquaRegiaAttack* self, s32 state)
{
    switch (state & 0xFF)
    {
    case 1:
        self->hit_mode = 0;

        if (self->held_actor == 0)
        {
            set_aqua_regia_attack_state((BattleAquaRegiaAttack*)((u32)self), 2);
            return;
        }

        if (self->phase != 1)
        {
            resident_sound_play_at(g_sound, 0x1A7, self->sound_emitter, 0, 0, 0x7F, 0);
        }
    default:
        break;
    case 2:
        self->hit_mode = 0;

        if (battle_get_part_frame(&self->part_set) < 356.0f)
        {
            battle_set_part_frame(&self->part_set, 356.0f);
        }

        s32 held_actor = (s32)self->held_actor;

        if (held_actor != 0 && self->holds_actor != 0)
        {
            self->released_actor = (void*)held_actor;
        }

        self->held_actor = 0;

        if (self->phase != 2)
        {
            resident_sound_play_at(g_sound, 0x1A8, self->sound_emitter, 0, 0, 0x7F, 0x7D0);
        }

        break;
    }

    self->phase = state;
}

struct Battle35A620Object8
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x180];
    u8 unk1f0[0x3E0];
    u8 unk600;
    u8 unk601;
    u8 unk602[0x2];
    Battle35A620Object4* unk604;
    Battle35A620Object3* unk608;
    Battle35A620Object11* unk60c;
    float unk610;
    float unk614;
};

struct Battle35A620Object3
{
    u8 unk00[0x5C];
    s32 unk58;
    u8 unk5c[0x507];
    u8 unk55e;
    u8 unk55f[0x6C];
    s32 unk5cc;
    u8 unk5d0[0x5AC];
    LibCharacterRecord* unkb84;
};

struct Battle35A620Object4
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x30];
    FieldVec4A unka0;
};

struct Battle35A620Object10
{
    s32 unk00;
    float unk04;
    s32 unk08;
    float unk0c;
};

class Battle35A620Object11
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

    virtual void func_slot34(s32 value0);
};

struct Battle35A620Object9
{
    u8 unk00[0x10];
};

float func_004E8EE0(void* object0, const void* object1);

/**
 * @brief Set the angles of a turn around the vertical axis.
 * @param axis Receives the angles.
 * @param angle Angle to turn by.
 * @return The angles.
 */
static inline Battle35A620Object10* set_axis(Battle35A620Object10* axis, float angle)
{
    axis->unk04 = angle;
    axis->unk0c = 1.0f;
    axis->unk00 = 0;
    axis->unk08 = 0;
    return axis;
}

/**
 * @brief Update the attack: hold the actor in the middle, throw it away at the end, and spin the inner node ever slower.
 */
void BattleAquaRegiaAttack::update()
{
    Battle35A620Object8* self = (Battle35A620Object8*)this;
    float marker;
    float marker2;
    FieldVec4A throw_velocity;
    FieldVec4A pull;
    Battle35A620Object9 rotation;

    BattleStatus* status = g_battle->status;

    if (status->pause_flags == 0 && status->phase <= 8)
    {
        switch (self->unk601)
        {
        case 0:
            get_motion_marker((BattlePartSet*)self->unk1f0, &marker);

            if (!(marker < 1.0f))
            {
                set_aqua_regia_attack_state((BattleAquaRegiaAttack*)self, 1);
            }

            break;
        case 1:
            get_motion_marker((BattlePartSet*)self->unk1f0, &marker2);

            if (!(marker2 < 2.0f))
            {
                set_aqua_regia_attack_state((BattleAquaRegiaAttack*)self, 2);
            }

            if (g_battle->status->phase >= 5)
            {
                self->unk604 = 0;
                set_aqua_regia_attack_state((BattleAquaRegiaAttack*)self, 2);
            }

            break;
        case 2:
            Battle35A620Object3* thrown_actor = self->unk608;

            if (thrown_actor != 0)
            {
                if (!(read_character_flags(thrown_actor->unkb84) & 0x26))
                {
                    Battle35A620Object3* thrown_actor2 = self->unk608;

                    if (!(thrown_actor2->unk5cc & 0x1F) && thrown_actor2->unk55e != 0x10)
                    {
                        if (g_battle->status->phase < 5)
                        {
                            throw_velocity.x = 0.0f;
                            throw_velocity.y = -20.0f;
                            throw_velocity.z = -20.0f;
                            throw_velocity.w = 0.0f;
                            vu0_dot_matrix_rows((void*)(self->unk608->unk58 + 0x90), &throw_velocity, &throw_velocity);
                            apply_damage((BattleActor*)self->unk608, 0, 0, 1, &throw_velocity, 1, 0, 0, 0);
                        }

                        self->unk608 = 0;
                    }
                }
            }

            break;
        }

        Battle35A620Object4* held_actor = self->unk604;

        if (held_actor != 0)
        {

            if (battle_actor_is_down((BattleActor*)held_actor) || is_out_of_battle((const BattleObjectB84*)self->unk604) || g_battle->status->phase >= 5)
            {
                self->unk604 = 0;
                set_aqua_regia_attack_state((BattleAquaRegiaAttack*)self, 2);
            }
            else if (self->unk600 != 0)
            {
                func_002AFF00((Battle2AAA10Object*)self->unk604);
                const FieldVec4A* own_position = &self->unk60;
                subtract_xyz(&pull, own_position, &self->unk604->unk60);
                float length = vector_length(&pull);

                if (!(length <= 20.0f))
                {
                    length = 20.0f;
                    func_004EA000(&pull);
                    FieldVec4A unused_copy = scale_vector(pull, length);
                }

                self->unk604->unka0 = pull;
            }
        }
    }

    func_003C38B0((Battle3C83D0Object6*)self);
    BattleStatus* status2 = g_battle->status;

    if (status2->pause_flags == 0 && status2->phase <= 8 && self->unk60c != 0)
    {
        if (self->unk601 == 1)
        {
            float angle = self->unk610;
            angle += self->unk614;
            float new_angle = angle;

            if (!(new_angle < 3.1415927f))
            {
                new_angle -= 6.2831855f;
            }

            self->unk610 = new_angle;
            float spin = self->unk614;
            spin -= 0.00012928365f;
            float new_spin = spin;

            if (new_spin < 0.0f)
            {
                new_spin = 0.0f;
            }

            self->unk614 = new_spin;
        }

        Battle35A620Object10 angles;

        func_004E8EE0(&rotation, set_axis(&angles, self->unk610));
        self->unk60c->func_slot34((s32)&rotation);
    }
}

/**
 * @brief Load the attack and look up its spinning node.
 * @param self Attack to load.
 * @param model_data Model file.
 * @param animation_data Animation file, or zero.
 * @param shape_data Hit shape file, or zero.
 * @param owns_shape_data Nonzero to free the shape file with the attack.
 * @return Whether loading worked.
 */
s32 load_aqua_regia_attack(BattleAquaRegiaAttack* self, void* model_data, s32 animation_data, s32 shape_data, s32 owns_shape_data)
{
    s32 is_loaded = load_general_attack((Battle3C8640Object*)self, model_data, animation_data, shape_data, owns_shape_data) & 0xFF;

    if (is_loaded != 0)
    {
        self->spinning_node = lib_find_named_entry((LibEntryManager*)self->model, (char*)D_3E7D48);
        self->spin_speed = 0.02617994f;
    }

    return is_loaded;
}

class BattleActor;
class BattleGeneralAttack;
struct BattleIndexedData;

struct BattlePartSet;
struct IndexedRecordTableOwnertext_003C1A40;

struct Battle35AB20Object3;
struct Battle35AB20Object5;
struct Battle35B060Object;

extern u8 D_3E51B0[];

class Battle35AB20Object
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
    u8 unk298[0x10];
    s32 unk2a8;
    u8 unk2ac[0x88];
    s32 unk334;
    Battle35AB20Object5* unk338;
    u8 unk33c[0x14];
    float unk350;
    u8 unk354[0x4];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0x2D];
    s8 unk399;
    u8 unk39a[0x7];
    s8 unk3a1;
    u8 unk3a2[0xB2];
    s8 unk458;
    s8 unk459;
    u8 unk45a[0x1A6];
    s8 unk600;
    s8 unk601;
    u8 unk602[0x2];
    s32 unk604;
    s32 unk608;
    s32 unk60c;
};

struct Battle35AB20Object5
{
    u8 unk00[0x56A];
    u8 unk561;
    u8 unk562[0x61D];
    s32 unkb88;
    u8 unkb8c[0x6C];
    Battle35AB20Object3* unkbf8[50];
    u8 unkcc0_old[0x10];
    u8 unkcc0[0x4];
};

struct Battle35AB20Object2Base
{
    u8 unk00[0x18];
};

class Battle35AB20Object2 : public Battle35AB20Object2Base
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
};

struct Battle35AB20Object6
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0c;
};

struct Battle35AB20Object7
{
    FieldVec4A unk00;
};

struct Battle35AB20Object8
{
    FieldVec4A unk00;
};

struct Battle35AB20Object3
{
    u8 unk00[0x20];
    u8 unk20[48];
    u16 unk50;
    u16 unk52;
};

struct Battle35AB20Object4
{
    u8 unk00[0x2];
    u16 unk02;
    u16 unk04;
};

struct Battle35AB20Object9
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    Battle35AB20Object* unk0c;
};

/**
 * @brief Create the attack that can hold an actor, and place it.
 * @param enemy Enemy that owns the attack.
 * @param records Records of the attack.
 * @param position Position, or null.
 * @param rotation Rotation, or null.
 * @param handle Receives the effect slot and the attack, or null.
 * @return Attack, or null if it could not be created.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* create_aqua_regia_attack(void* enemy, void* records, void* position, void* rotation, void* handle)
{
    s32 animation_data;
    Battle35AB20Object5* self = (Battle35AB20Object5*)enemy;
    Battle35AB20Object6* record_data = (Battle35AB20Object6*)records;
    Battle35AB20Object7* position_data = (Battle35AB20Object7*)position;
    Battle35AB20Object8* rotation_data = (Battle35AB20Object8*)rotation;
    Battle35AB20Object9* handle_data = (Battle35AB20Object9*)handle;
    Battle35AB20Object* new_attack = (Battle35AB20Object*)new (205, D_3E7D58) BattleAquaRegiaAttack;
    Battle35AB20Object* attack = new_attack;

    s32 slot = -1;
    s32 serial = -1;

    if (attack != 0)
    {
        attack->unk334 = self->unkb88;
        attack->unk338 = self;
        ((Battle35AB20Object2*)&attack->unk290)->func_slot2C();
        s32 action = self->unk561;
        attack->unk358 = 1;
        attack->unk35c = action;
        attack->unk399 = record_data->unk0c;
        attack->unk458 = 0;
        attack->unk3a1 = 1;

        if (position_data != 0)
        {
            attack->unk60 = position_data->unk00;
        }

        if (rotation_data != 0)
        {
            attack->unk90 = rotation_data->unk00;
        }

        s32 animation_index = record_data->unk04;
        void* records_table = self->unkcc0;

        if (animation_index >= 0)
        {
            animation_data = battle_get_indexed_entry((BattleIndexedData*)records_table, animation_index);
        }
        else
        {
            animation_data = 0;
        }

        s32 shape_data = battle_get_indexed_entry((BattleIndexedData*)records_table, record_data->unk08);
        s32 copied_shape_data =
            battle_copy_aligned(shape_data, battle_get_indexed_entry((BattleIndexedData*)records_table, record_data->unk08 + 1) - shape_data);
        attack->unk459 = 1;
        bool has_failed = 1;

        if (attack->func_slot54(battle_get_indexed_entry((BattleIndexedData*)records_table, record_data->unk00), animation_data, copied_shape_data, 1) & 0xFF)
        {
            void* effects = g_battle->app->effects;
            slot = battle_add_effect((Battle243E90Object3*)effects, attack, 1, 2);

            if (slot >= 0)
            {
                attack->unk290 = 2;
                attack->unk294 = slot;
                serial = battle_get_effect_serial((Battle243E00Object2*)effects, 2, slot);
                has_failed = 0;
                Battle35AB20Object3* action_data = self->unkbf8[self->unk561];
                Battle35AB20Object4* timing = (Battle35AB20Object4*)action_data->unk20;
                attack->unk350 = (float)(s32)action_data->unk50;
                set_attack_window_sound((IndexedRecordTableOwnertext_003C1A40*)attack,
                                        add_attack_window((Battle3C8390Object2*)attack, 4, (float)(u32)timing->unk02, (float)(u32)timing->unk04),
                                        action_data->unk52);
            }
        }

        if (has_failed)
        {
            attack->func_slot10();
            attack = 0;
            FlushCache(0);
        }
    }

    if (handle_data != 0)
    {
        handle_data->unk00 = slot;
        handle_data->unk04 = serial;
        handle_data->unk08 = 2;
        handle_data->unk0c = attack;
    }

    return attack;
}

/** @brief Run skill 2: take 50 fury from every character within 3 meters while the motion runs. */
void BattleAquaRegiaActor::update_skill_2()
{
    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        set_motion(0xE8, 0.0f, 0, 0);
        battle_enemy_play_voice(this, 0x11F2);
        action_step++;
        break;
    case 1:
        if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < 40.0f))
        {
            action_step++;
            drained_count = 0;
        }

        break;
    case 2:
        s32 i = 0;
        FieldVec4A center = position;
        BattleCharacterManager* characters = g_battle->app->characters;

        do
        {
            void* actor = characters->actors[0];

            if (actor != 0 && ((BattleActor*)actor)->is_enemy == 0)
            {
                bool is_new = 1;

                for (s32 j = 0; j < drained_count; j++)
                {
                    if (drained_actors[j] == (s32)actor)
                    {
                        is_new = 0;
                        break;
                    }
                }

                if (is_new && !battle_actor_is_down((BattleActor*)actor) && !is_out_of_battle((const BattleObjectB84*)actor) &&
                    is_actor_in_range(&center, (BattleActor*)actor, 300.0f))
                {
                    battle_actor_use_fury((BattleActor*)actor, 50.0f);
                    drained_actors[drained_count] = (s32)actor;
                    drained_count++;
                }
            }

            i++;
            characters = (BattleCharacterManager*)((u8*)characters + 4);
        } while (i < 0xB);

        if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < 110.0f))
        {
            action_step++;
            return;
        }

        break;
    default:
        if (battle_part_is_finished((BattlePartSet*)part_set.parts))
        {
            battle_actor_set_state((Battle2A0720Object4*)this, 0);
        }

        break;
    }
}

class Battle35B060Object3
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

    virtual float func_slot38(void* object0, s32 value1);
};

struct Battle35B060Object
{
    u8 unk00[0x5BE];
    u8 unk5f6;
    u8 unk5f7[0x11];
    s8 unk600;
    u8 unk601[0x3];
    Battle2AAA10Object* unk604;
};

/** @brief Run skill 1: create the holding attack in front of the enemy and wait until it caught someone. */
void BattleAquaRegiaActor::update_skill_1()
{
    FieldVec4A position;
    Battle35B060Object* attack;
    void* held_actor;
    bool has_caught;

    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        position.x = 0.0f;
        position.y = 0.0f;
        position.z = 150.0f;
        position.w = 1.0f;
        vu0_dot_matrix_rows((void*)((s32)sound_emitter + 0x90), &position, &position);
        position.y = ((Battle35B060Object3*)g_battle->app->stage_holder->stage)->func_slot38(&position, 0);
        this->attack.object = (BattleGeneralAttack*)create_aqua_regia_attack(this, D_3E51B0, &position, (void*)(s32)&rotation, &this->attack.slot);
        battle_enemy_play_voice(this, 0x11F1);
        action_step++;
        break;
    case 1:
        attack = (Battle35B060Object*)this->attack.get();

        if (is_other_object(attack, 0) != 0 && attack->unk5f6 != 0)
        {
            held_actor = attack->unk604;

            if (held_actor != 0 && !get_actor_disable_flags((BattleActor*)held_actor))
            {
                func_002AFF00(attack->unk604);
                has_caught = 1;
                attack->unk600 = 1;
            }
            else
            {
                has_caught = 0;
            }

            if (has_caught)
            {
                this->attack.object = 0;
                action_step++;
            }
        }

        break;
    }

    battle_enemy_update_action(this);
}

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
/**
 * @brief Handle a state change: forget the attack, and use skill 2 with a chance of 10 percent when idle with much HP.
 * @param new_state State it enters.
 * @param previous_state State it leaves.
 */
void BattleAquaRegiaActor::on_state_change(u8 new_state, u8 previous_state)
{
    attack.object = 0;

    if (new_state == 0)
    {
        if (!((float)character_hp(record) / (float)character_max_hp(record) < 0.7f) && resident_random_fraction() < 0.1f)
        {
            battle_actor_set_state((Battle2A0720Object4*)this, 0xC);
            set_action(0x13);
        }
    }

    reset_enemy_plan_on_state_change(this, new_state, previous_state);
}
#pragma pop
