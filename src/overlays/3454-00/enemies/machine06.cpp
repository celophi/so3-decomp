#include "overlays/3454-00/enemies/machine06.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_element.h"
#include "overlays/3454-00/characters/character_element3.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/enemy_behavior.h"
#include "overlays/3454-00/characters/enemy_character.h"
#include "overlays/3454-00/characters/enemy_character_common.h"
#include "overlays/3454-00/characters/enemy_plan.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/general_flight_object.h"
#include "overlays/3454-00/effects/ring_object.h"
#include "overlays/3454-00/interface/effect_manager.h"
#include "overlays/3454-00/system/battle_setup.h"

class BattleActor;
class BattleEffect;
struct BattleIndexedData;
struct ResidentSoundEmitter;

class BattleEnemyActor;
struct BattlePartSet;
struct Obj27E060;

struct Battle330370Object5;
struct Battle330370Object6;
struct Battle330370Object7;
struct Battle330370Object8;
struct Battle330370Object9;
struct Battle330610Object2;
struct Battle330610Object3;
struct Battle330610Object6;
struct Battle330E10Object3;
struct Battle330E10Object8;
class Battle331290Object6;

extern float D_1B6178;
extern float D_1B617C;
extern u8 D_3E25D0[];
extern u8 D_3E25E0[];
extern u8 D_3E25F0[];
extern u8 D_3E3D70[];
extern u8 D_3E3D80[];
extern u8 D_3E3D90[];

float func_004CCBE0(void* object0, void* object1);

struct Battle330370ObjectBase
{
    s32 unk00;
    s8 unk04;
    s8 unk05;
    s8 unk06;
    s8 unk07;
    s32 unk08;
    s32 unk0c;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1c;
};

struct Battle330370ObjectBase20
{
    s32 unk20;
    u8 unk24[0x5C];
    FieldVec4A unk80;
    u8 unk90[0x20];
    FieldVec4A unkb0;
    u8 unkc0[0x1F0];
    s32 unk2b0;
    s32 unk2b4;
    s32 unk2b8;
    float unk2bc;
    u8 unk2c0[0x8];
    s32 unk2c8;
    u8 unk2cc[0x4];
    FieldVec4A unk2d0;
    u8 unk2e0[0x74];
    s32 unk354;
    BattleMachine06Actor* unk358;
    u8 unk35c[0x1C];
    s32 unk378;
    s32 unk37c;
    u8 unk380[0x3A];
    s8 unk3ba;
    u8 unk3bb[0x7];
    s8 unk3c2;
    u8 unk3c3[0xB6];
    s8 unk479;
    u8 unk47a[0x6];
    FieldVec4A unk480;
    u8 unk490[0x85];
    s8 unk515;
    u8 unk516[0xA];
    s32 unk520;
};

struct Battle330370Object : public Battle330370ObjectBase, public Battle330370ObjectBase20
{
};

class Battle330370Object3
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

struct Battle330370Object6
{
    FieldVec4A unk00;
};

struct Battle330370Object7
{
    FieldVec4A unk00;
};

struct Battle330370Object8
{
    FieldVec4A unk00;
};

struct Battle330370Object9
{
    FieldVec4A unk00;
};

struct Battle330370Object5
{
    s32 unk00;
    s32 unk04;
};

class Battle330370Object4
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

    virtual s32 func_slot54(s32 value0, s32 value1, s32 value2, s32 value3);
};

/**
 * @brief Drop a bomb.
 * @param self Enemy.
 * @param files Record numbers of the model and the shape.
 * @param position Start of the bomb.
 * @param rotation Rotation.
 * @param direction Direction of the fall.
 * @param velocity Velocity.
 * TODO: My guess is that the dropped object is a bomb.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void drop_machine06_bomb(BattleMachine06Actor* self, Battle330370Object5* files, Battle330370Object6* position, Battle330370Object7* rotation,
                         Battle330370Object8* direction, Battle330370Object9* velocity)
{
    Battle330370Object* bomb;
    Battle330370ObjectBase20* flight;
    s32 action;
    void* records;
    s32 shape_entry;
    s32 shape_data;
    bool has_failed;
    s32 slot;

    if ((bomb = (Battle330370Object*)operator new(0x530, 0)) != 0)
    {
        flight = (Battle330370ObjectBase20*)&bomb->unk20;
        bomb->unk1c = (s32)D_162048;
        bomb->unk04 = 0;
        bomb->unk05 = 0;
        bomb->unk06 = 0;
        bomb->unk07 = 0;
        bomb->unk08 = -1;
        bomb->unk14 = 0;
        bomb->unk18 = 0x7F7FFFFF;
        func_003B3430(flight);
        func_003C9DF0((Battle3C9DF0Object*)&flight->unk480);
        flight->unk20 = (s32)D_1701D0;
        flight->unk2c8 = (s32)D_1701F4;
        flight->unk520 = (s32)D_170230;
        bomb->unk1c = (s32)D_161EF0;
        bomb->unk20 = (s32)D_161EFC;
        bomb->unk2c8 = (s32)D_161F20;
        bomb->unk520 = (s32)D_161F5C;
    }

    if (bomb != 0)
    {
        bomb->unk00 = (s32)D_3E25F0;
        bomb->unk04 = 1;
        bomb->unk06 = 1;
        bomb->unk08 = 440;
        bomb->unk0c = 0x7F;
        bomb->unk10 = -0x3E8;
        bomb->unk354 = (s32)self->target;
        bomb->unk358 = self;
        ((Battle330370Object3*)&bomb->unk2b0)->func_slot2C();
        action = self->action;
        bomb->unk378 = 1;
        bomb->unk37c = action;
        bomb->unk515 = 1;
        bomb->unk3ba = 1;
        set_flight_homing((Battle3C9A30Object*)&bomb->unk480, 0, 0, 0.0f);
        records = (void*)((s32)self + 0xCC0);
        bomb->unk80 = position->unk00;
        bomb->unkb0 = rotation->unk00;
        bomb->unk2d0 = direction->unk00;
        bomb->unk3c2 = 0;
        bomb->unk480 = velocity->unk00;
        bomb->unk2b8 = 2;
        bomb->unk2bc = 3600.0f;
        shape_entry = battle_get_indexed_entry((BattleIndexedData*)records, files->unk04);
        shape_data = battle_copy_aligned(shape_entry, battle_get_indexed_entry((BattleIndexedData*)records, files->unk04 + 1) - shape_entry);
        bomb->unk479 = 1;
        has_failed = 1;

        if (((Battle330370Object4*)&bomb->unk20)->func_slot54(battle_get_indexed_entry((BattleIndexedData*)records, files->unk00), 0, shape_data, 1) != 0)
        {
            void* effects = g_battle->app->effects;
            slot = battle_add_effect((Battle243E90Object3*)effects, (Battle330370ObjectBase20*)bomb, 1, 2);

            if (slot >= 0)
            {
                has_failed = 0;
                bomb->unk2b0 = 2;
                bomb->unk2b4 = slot;
            }
        }

        if (has_failed)
        {
            ((Battle330370Object4*)&bomb->unk20)->func_slot10();
            FlushCache(0);
        }
    }
}

struct Battle330610Object5
{
    FieldVec4A unk00;
};

struct Battle330610Object4
{
    u8 unk00[0x561];
    u8 unk561;
    u8 unk562[0x696];
    Battle330610Object6* unkbf8[2283];
    float unk2fa4[1];
};

struct Battle330610Object6
{
    u8 unk00[0x50];
    u16 unk50;
};

struct Battle330610Object2
{
    u8 unk00[0x78];
    Battle330610Object3* unk78[1];
};

struct Battle330610Object3
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x4B0];
    float unk520;
    u8 unk524[0x174];
    float unk698;

    float get_unk698() const
    {
    return unk698;
    }
};

float battle_apply_attack_hit(void* object0, void* object1, void* object2, s32 value3, s32 value4, void* object5, s32 value6, s32 value7, s32 value8);

/**
 * @brief Hit every opponent near a point.
 *
 * Each one can be hit again only after a delay.
 *
 * @param self Enemy.
 * @param center Center of the area.
 * @param radius Radius of the area.
 */
void hit_actors_near_machine06_point(Battle330610Object4* self, Battle330610Object5* center, float radius)
{
    FieldVec4A center_position;
    FieldVec4A direction;
    FieldVec4A other_position;
    center_position = center->unk00;
    float hit_delay = (float)(s32)self->unkbf8[self->unk561]->unk50;

    if (hit_delay == 0.0f)
    {
        hit_delay = 3.4028235e38f;
    }

    Battle330610Object2* characters = (Battle330610Object2*)g_battle->app->characters;
    s32 i = 0;

    while (i < 0xB)
    {
        Battle330610Object3* member = characters->unk78[i];

        if (member != 0 && battle_get_side((BattleActor*)member, 0) == 0 && !battle_actor_is_down((BattleActor*)member) &&
            !is_out_of_battle((const BattleObjectB84*)member))
        {
            float hit_delay2 = self->unk2fa4[i];

            if (hit_delay2 <= 0.0f)
            {
                if (battle_point_near_actor((Battle3ACC50Object*)&center_position, (Battle3ACC50Object2*)member, radius))
                {
                    other_position = member->unk60;
                    other_position.y -= 0.5f * member->get_unk698();
                    direction = other_position;
                    direction.x = center_position.x - direction.x;
                    direction.y = center_position.y - direction.y;
                    direction.z = center_position.z - direction.z;
                    direction.w = center_position.w;
                    func_004CF5E0(&direction);
                    vu0_scale_and_add_xyz(&direction, &direction, &other_position, member->unk520);
                    battle_apply_attack_hit(self, member, &direction, 1, self->unk561, 0, 0x100, 0, 0);
                    self->unk2fa4[i] = hit_delay;
                }
            }
            else
            {
                self->unk2fa4[i] = hit_delay2 - D_1B6688;
            }
        }

        i++;
    }
}

struct Battle330830Object2
{
    FieldVec4A unk00;
    FieldVec4A unk10;
    u8 unk20[0x10];
    float unk30;
    float unk34;
};

class Battle330830Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(s32 value0);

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

    virtual s32 func_slot108(s32 value0, s32 value1);

    u8 unk04[0x81C];
    s32 unk820;
    s32 unk824;
    s32 unk828;
    s32 unk82c;
    u8 unk830[0xE0];
    FieldVec4A unk910;
    u8 unk920[0x18];
    s32 unk938;
    u8 unk93c[0x30];
    s8 unk96c;
    u8 unk96d[0x3];
    Battle330830Object2 unk970;
    Battle330830Object2 unk9b0;
};

struct Battle330830Object5
{
    FieldVec4A unk00;
};

/**
 * @brief Create a ring for the flame of the machine.
 * @param self Enemy.
 * @param position Center of the ring.
 * @param rotation Rotation of the ring.
 * @return The ring, or null if it could not be made.
 */
void* create_machine06_heat_ring(void* self, void* position, Battle330830Object5* rotation)
{
    FieldVec4A angles;
    FieldVec4A angles2;
    Battle330830Object* heat_ring = (Battle330830Object*)operator new(0xAC0, 0);

    if (heat_ring != 0)
    {
        heat_ring = (Battle330830Object*)func_003977D0((Battle3977D0Object*)heat_ring);
    }

    Battle330830Object* heat_ring2 = heat_ring;

    if (heat_ring2 != 0)
    {
        heat_ring2->unk910 = rotation->unk00;
        heat_ring2->func_slot20((s32)position);
        set_ring_shape((Battle3AE210Object*)heat_ring2, 0, 0x60408080, 0.0f, 20.0f, 0.0f);
        heat_ring2->unk828 = 0;
        heat_ring2->unk82c = 0;
        heat_ring2->unk938 = 1;
        heat_ring2->unk96c = 0x10;
        clear_vector((LibVector4*)&angles);
        angles.y = 1000.0f;
        angles.x = 1000.0f;
        Battle330830Object2* ring_settings = &heat_ring2->unk970;
        clear_vector((LibVector4*)&angles2);
        angles2.y = 500.0f;
        angles2.x = 500.0f;
        ring_settings->unk00 = angles;
        vu0_scale_xyz(&ring_settings->unk10, &angles2, 0.5f);
        ring_settings->unk30 = -600.0f;
        ring_settings->unk34 = -250.0f;
        ring_settings->unk34 *= 0.5f;
        Battle330830Object2* ring_settings2 = &heat_ring2->unk9b0;
        ring_settings2->unk00 = angles;
        vu0_scale_xyz(&ring_settings2->unk10, &angles2, 0.5f);
        ring_settings2->unk30 = -600.0f;
        ring_settings2->unk34 = -250.0f;
        ring_settings2->unk34 *= 0.5f;
        bool has_loaded = 0;

        if (heat_ring2->func_slot108((s32)ring_settings2, (s32)ring_settings) != 0)
        {
            s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, heat_ring2, 0, 2);

            if (slot >= 0)
            {
                has_loaded = 1;
                heat_ring2->unk820 = 2;
                heat_ring2->unk824 = slot;
            }
        }

        if (!has_loaded)
        {
            heat_ring2->func_slot10();
            heat_ring2 = 0;
            FlushCache(0);
        }
    }

    return heat_ring2;
}

/** @brief Run skill 2: move while dropping ten bombs. */
void BattleMachine06Actor::update_skill_2()
{
    float marker;
    float marker2;

    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        get_motion_marker(&part_set, &marker);

        if (!(marker < 2.0f))
        {
            action_step++;
            loop_motion_section(this, 6, 2, 2, 0);
            bomb_count = 10;
            bomb_delay = 0;
        }

        break;
    case 1:
        FieldVec4A forward;
        clear_vector((LibVector4*)&forward);
        forward.z = 8.0f;
        vu0_dot_matrix_rows((void*)((s32)sound_emitter + 0x90), &forward, &velocity);
        get_motion_marker(&part_set, &marker2);

        if (!(marker2 < 3.0f))
        {
            action_step++;
        }

        break;
    }

    battle_enemy_update_action(this);
}

/** @brief Run skill 1: move while dropping ten bombs. */
void BattleMachine06Actor::update_skill_1()
{
    float marker;
    float marker2;

    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        get_motion_marker(&part_set, &marker);

        if (!(marker < 2.0f))
        {
            action_step++;
            loop_motion_section(this, 6, 2, 2, 0);
            bomb_count = 10;
            bomb_delay = 0;
        }

        break;
    case 1:
        FieldVec4A forward;
        clear_vector((LibVector4*)&forward);
        forward.z = -8.0f;
        vu0_dot_matrix_rows((void*)((s32)sound_emitter + 0x90), &forward, &velocity);
        get_motion_marker(&part_set, &marker2);

        if (!(marker2 < 3.0f))
        {
            action_step++;
        }

        break;
    }

    battle_enemy_update_action(this);
}

/** @brief Run the special attack: drop three bombs. */
void BattleMachine06Actor::update_special_attack_1()
{
    float marker;

    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        get_motion_marker(&part_set, &marker);

        if (!(marker < 2.0f))
        {
            action_step++;
            loop_motion_section(this, 3, 2, 2, 0);
            bomb_count = 3;
            bomb_delay = 0;
        }

        break;
    }

    battle_enemy_update_action(this);
}

struct Battle330E10Object3
{
    u8 unk00[0x90];
    u8 unk90[12];
    float unk9c;
    u8 unka0[0xC];
    float unkac;
    u8 unkb0[0xC];
    float unkbc;
};

struct Battle330E10Object8
{
    u8 unk00[0x208];
    Battle330E10Object3* unk208;
};

struct Battle330E10Object6
{
    u8 unk00[0x10];
};

/** @brief Run the attacks: a flame thrower that hits in front of the machine. The long attack adds rings. */
void BattleMachine06Actor::update_attack()
{
    FieldVec4A joint_position;
    Battle330E10Object6 rotation;
    Battle330830Object5 forward;
    FieldVec4A forward2;

    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    u8 action = this->action;

    if (action == 0 || action == 6)
    {
        switch (action_step)
        {
        case 0:
            BattleActionTiming* timing = (BattleActionTiming*)((s32)action_data[this->action] + 0x20);

            if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < (float)(u32)timing->start_frame))
            {
                action_step++;
                flame_effect.object = (BattleEffect*)create_enemy_model_effect(this, (Battle27BD10Object3*)D_3E25D0, 0, 0, (s32)model,
                                                                               (Battle27BD10Object6*)&flame_effect.slot, -1.0f);

                if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, flame_effect.pool, flame_effect.slot, flame_effect.serial) == 0)
                {
                    flame_effect.slot = -1;
                    flame_effect.serial = -1;
                    flame_effect.pool = -1;
                    flame_effect.object = 0;
                }

                BattleEffect* effect = flame_effect.object;

                if (is_other_object(effect, 0) != 0)
                {
                    Battle330E10Object3* joint = (Battle330E10Object3*)control_joint3;
                    ((Battle330E10Object8*)effect->sound_emitter)->unk208 = joint;
                    this->sound_handle = resident_sound_play_at(g_sound, 0x1AA, (ResidentSoundEmitter*)joint, 0, 0, 100, 0);
                }

                memset(hit_delays, 0, 0x2C);
            case_0:
                Battle330E10Object3* joint2 = (Battle330E10Object3*)control_joint3;
                joint_position.x = joint2->unk9c;
                joint_position.y = joint2->unkac;
                joint_position.z = joint2->unkbc;
                joint_position.w = 1.0f;
                lib_matrix_to_quaternion((FieldVec4B*)&rotation, (LibMatrix44Value*)joint2->unk90);

                if (this->action == 6)
                {
                    float action_timer = this->action_timer;
                    action_timer += g_frame_ticks;

                    if (!(action_timer < D_1B6178))
                    {
                        action_timer -= D_1B6178;
                        func_004CCBE0(&rotation, &forward);
                        create_machine06_heat_ring(this, &joint_position, &forward);
                    }

                    this->action_timer = action_timer;
                }

                func_004CCBE0(&rotation, &forward2);
                vu0_move_along_xyz(&joint_position, &joint_position, &forward2, 300.0f);
                hit_actors_near_machine06_point((Battle330610Object4*)this, (Battle330610Object5*)&joint_position, 320.0f);
                BattleActionTiming* timing2 = (BattleActionTiming*)((s32)action_data[this->action] + 0x20);

                if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < (float)(u32)timing2->end_frame))
                {
                    action_step++;

                    if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, flame_effect.pool, flame_effect.slot, flame_effect.serial) == 0)
                    {
                        flame_effect.slot = -1;
                        flame_effect.serial = -1;
                        flame_effect.pool = -1;
                        flame_effect.object = 0;
                    }

                    BattleEffect* effect2 = flame_effect.object;

                    if (is_other_object(effect2, 0) != 0)
                    {
                        effect2->is_fading = 1;
                        effect2->fade_rate = 0.33333334f;
                        flame_effect.object = 0;
                    }

                    s32 sound_handle = this->sound_handle;

                    if (sound_handle >= 0)
                    {
                        resident_sound_stop(g_sound, sound_handle, 0);
                        this->sound_handle = -1;
                    }
                }
            }

            break;
        case 1:
            goto case_0;
        }
    }

    battle_enemy_update_action(this);
}

/**
 * @brief Put out the flame, stop its sound and drop no more bombs.
 * @param new_state State that starts.
 * @param previous_state State that ended.
 */
void BattleMachine06Actor::on_state_change(u8 new_state, u8 previous_state)
{
    if ((previous_state & 0xFF) == 5)
    {
        BattleEffect* target = flame_effect.get();

        if (is_other_object(target, 0) != 0)
        {
            target->is_fading = 1;
            target->fade_rate = 0.33333334f;
            flame_effect.object = 0;
        }

        s32 sound_handle = this->sound_handle;

        if (sound_handle >= 0)
        {
            resident_sound_stop(g_sound, sound_handle, 0);
            this->sound_handle = -1;
        }
    }

    bomb_count = 0;
    reset_enemy_plan_on_state_change((BattleEnemyActor*)(Obj27E060*)this, new_state, previous_state);
}

struct Battle331290Object
{
    u8 unk00[0x50];
    void* unk50;
    u8 unk54[0x3C];
    u8 unk90[1204];
    union
    {
    u8 unk544;
    BattleFlagBits unk544_bits;
    };
    u8 unk545[0x2A8B];
    s32 unk2fd0;
    float unk2fd4;
    Battle331290Object6* unk2fd8[2];
    float unk2fe0[1];
};

class Battle331290Object4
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

    u8 unk04[0x5D];
    u8 unk61;
    u8 unk62[0x3A];
    float unk9c;
    u8 unka0[0xC];
    float unkac;
    u8 unkb0[0xC];
    float unkbc;
};

class Battle331290Object6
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

    virtual float func_slot34(void* value0);
};

struct Battle331290Object5
{
    u8 unk00[0x10];
};

float func_004CE4C0(void* object0, const void* object1);

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
/**
 * @brief Return a random number at or above a value.
 * @param low Lowest value.
 * @param range Size of the range.
 * @return Random number.
 */
static inline float random_from(float low, float range)
{
    return low + range * battle_random_fraction();
}

/** @brief Drop the next bomb when its time comes and turn the two spinning parts. */
void BattleMachine06Actor::update()
{
    Battle331290Object* self = (Battle331290Object*)this;
    FieldVec4A joint_position;
    FieldVec4A direction;
    FieldVec4A roll;
    FieldVec4A angles;
    Battle331290Object5 rotation;
    Battle331290Object* self2 = self;

    if (self->unk544_bits.is_countered != 0)
    {
        BattleStatus* status = g_battle->status;

        if (status->pause_flags == 0)
        {
            s32 phase = status->phase;

            if (phase <= 8 && phase == 4 && self2->unk2fd0 != 0)
            {
                float delay = self2->unk2fd4;

                if (delay <= 0.0f)
                {
                    Battle331290Object4* drop_node = (Battle331290Object4*)func_00473390(self2->unk50, D_3E3D70);

                    if (drop_node->unk61 == 0)
                    {
                        drop_node->func_slot60();
                    }

                    joint_position.x = drop_node->unk9c;
                    joint_position.y = drop_node->unkac;
                    joint_position.z = drop_node->unkbc;
                    joint_position.w = 1.0f;
                    joint_position.x += battle_random_scaled(25.0f) - 50.0f;
                    joint_position.z += battle_random_scaled(25.0f) - 50.0f;
                    direction.y = 1.0f;
                    direction.w = 0.0f;
                    direction.x = -0.25f + 0.5f * battle_random_unit();
                    direction.z = -0.25f + 0.5f * battle_random_unit();
                    func_004CF5E0(&direction);

                    roll.x = 6.0f + battle_random_unit();
                    roll.y = 0.4f;
                    roll.z = 50.0f;
                    drop_machine06_bomb((BattleMachine06Actor*)self2, (Battle330370Object5*)D_3E25E0, (Battle330370Object6*)&joint_position,
                                        (Battle330370Object7*)self2->unk90, (Battle330370Object8*)&direction, (Battle330370Object9*)&roll);
                    self2->unk2fd4 = 12.0f;
                    self2->unk2fd0--;
                }
                else
                {
                    self2->unk2fd4 = delay - D_1B6688;
                }
            }
        }

        update_enemy_actor((Battle27F800Object4*)self2);
        BattleStatus* status2 = g_battle->status;

        if (status2->pause_flags == 0)
        {
            if (status2->phase <= 8)
            {
                for (s32 i = 0; i < 2; i++)
                {
                    if (self2->unk2fd8[i] != 0)
                    {
                        float spin_angle = self2->unk2fe0[i];
                        clear_vector((LibVector4*)&angles);

                        angles.w = 1.0f;
                        angles.y = spin_angle;
                        func_004CE4C0(&rotation, &angles);
                        self2->unk2fd8[i]->func_slot34(&rotation);
                        spin_angle += D_1B617C * D_1B6688;

                        if (!(spin_angle < 3.1415927f))
                        {
                            spin_angle -= 6.2831855f;
                        }

                        self2->unk2fe0[i] = spin_angle;
                    }
                }
            }
        }
    }
}
#pragma pop

struct Battle331740ObjectBits798
{
    u8 bit0 : 1;
    u8 bit1 : 7;
};

struct Battle331740Object
{
    u8 unk00[0x798];
    union
    {
    u8 unk798;
    Battle331740ObjectBits798 unk798_bits;
    };
};

s32 func_00473940(void* object0, const char* name);

/** @brief Pick the variant from the character number and find the two spinning parts. */
void BattleMachine06Actor::on_model_created()
{
    FieldVec4A node_angles;
    FieldVec4A node_angles2;

    switch (record->character_id)
    {
    case 70:
        variant = 0;
        break;
    case 0x1A2:
        variant = 1;
        break;
    case 0x1A3:
        variant = 2;
        break;
    case 420:
        variant = 3;
        break;
    case 0x1A5:
        variant = 4;
        break;
    }

    this->spinning_node = lib_find_named_entry((LibEntryManager*)this->model, (char*)D_3E3D80);
    spinning_node2 = (s32)lib_find_named_entry((LibEntryManager*)this->model, (char*)D_3E3D90);
    s32 spinning_node = (s32)this->spinning_node;

    if (spinning_node != 0)
    {
        ((LibVector4*)&node_angles)->func_004CDA40((LibVector4*)((spinning_node + 0x30)));
        spin_angle = node_angles.y;
    }

    if (spinning_node2 != 0)
    {
        ((LibVector4*)&node_angles2)->func_004CDA40((LibVector4*)(((s32)this->spinning_node + 0x30)));
        spin_angle2 = node_angles2.y;
    }

    find_model_joints((Battle2A1390Object4*)this);
    void* model = this->model;
    Battle331740Object* model_node = (Battle331740Object*)func_00473940(model, 0);

    while (model_node != 0)
    {
        model_node->unk798_bits.bit0 = 0;
        model_node = (Battle331740Object*)lib_find_next_renderable_entry((LibEntryManager*)model, model_node);
    }
}
