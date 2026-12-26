#include "overlays/3253-00/enemies/norton.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/character_voice.h"
#include "overlays/3253-00/characters/enemy_character.h"
#include "overlays/3253-00/characters/enemy_character_common.h"
#include "overlays/3253-00/characters/enemy_plan.h"
#include "overlays/3253-00/effects/breath_object.h"
#include "overlays/3253-00/effects/change_clut_object.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/effects/effect_owner.h"
#include "overlays/3253-00/system/battle_setup.h"
#include "overlays/3253-00/enemies/enemy_inlines.h"

class BattleEffect;
class BattleGeneralAttack;
struct BattleIndexedData;
struct ResidentSoundEmitter;

struct BattlePartSet;

struct Battle3564A0Object4;
struct Battle3564A0Object8;
class Battle356760Object3;
struct Battle357630Object4;

extern float D_3DDCF0[];
extern const char D_3E7C70[];
extern const char D_3E7C90[];
extern const char D_3E7C58[];
extern u8 D_3DDF40[];
extern u8 D_3DDF70[];
extern u8 D_3DDFB0[];
extern u8 D_3DDFBC[];
extern u8 D_3DDFC8[];
extern u8 D_3DDFD4[];
extern u8 D_3E5270[];
extern u8 D_3E5280[];
extern s32 D_3E5290[];

struct Battle3564A0Object7
{
    u8 unk00[0xC];
};

struct Battle3564A0Object
{
    Battle3564A0Object7 unk00[1];
};

struct Battle3564A0Object8
{
    u8 unk00[0x208];
    s32 unk208;
};

/** Material with its own tint. */
struct Battle3564A0Object4
{
    /**
     * @brief Tint the material.
     * @param color Factors for the four color channels.
     */
    void set_tint(const FieldVec4A& color)
    {
        tint = color;
        vu0_multiply_xyzw(&result, &base_color, &tint);
    }

    u8 unk00[0x560];
    FieldVec4A base_color;
    FieldVec4A tint;
    FieldVec4A result;
};

struct Battle3564A0Object3
{
    u8 unk00[0x3E4];
    Battle3564A0Object4* unk3e4;
};

struct Battle3564A0Object6
{
    u8 unk00[0x10];
};

/**
 * @brief Turn toward the body of the target, seen from the muzzle.
 * @param self Enemy that acts.
 */
static inline void turn_norton_to_target(BattleNortonActor* self)
{
    FieldVec4A direction;
    void* muzzle = self->control_joint3;
    void* target_node = self->target->body_joint;

    if (muzzle == 0)
    {
        func_115C20(923, D_3E7C58, 0x18A89, 0, 0, 0, 0);
    }

    if (target_node == 0)
    {
        func_115C20(924, D_3E7C58, 0x18A89, 0, 0, 0, 0);
    }

    get_direction_between_nodes(self, (Battle27C5C0Object*)muzzle, (Battle27C5C0Object2*)target_node, &direction);
    direction.y = 0.0f;
    battle_actor_turn_to(self, &direction, 0.2f);
}

/**
 * @brief Set the four numbers of a vector.
 * @param vector Vector to set.
 * @param x X.
 * @param y Y.
 * @param z Z.
 * @param w W.
 * @return The vector.
 */
static inline FieldVec4A* place(FieldVec4A* vector, float x, float y, float z, float w)
{
    vector->x = x;
    vector->y = y;
    vector->z = z;
    vector->w = w;

    return vector;
}

/**
 * @brief Show the muzzle effect of the gun and tint it by the ammunition that is loaded.
 * @param self Enemy that acts.
 * @param duration Time it lasts. A negative number keeps it until it is released.
 */
void create_norton_muzzle_effect(BattleNortonActor* self, float duration)
{
    FieldVec4A position;
    Battle3564A0Object6 rotation;
    BattleEffect* effect;

    if (!(is_other_object(self->muzzle_effect.get(), 0) != 0) && g_battle->status->phase <= 4)
    {
        clear_vector((LibVector4*)&position);

        if (self->weapon == 0)
        {
            FieldVec4A angles;
            lib_quaternion_from_euler((FieldVec4B*)&rotation, (float*)place(&angles, 0.0f, 1.5707964f, 0.0f, 0.0f));
        }
        else
        {
            FieldVec4A angles2;
            lib_quaternion_from_euler((FieldVec4B*)&rotation, (float*)place(&angles2, 0.0f, 4.712389f, 0.0f, 0.0f));
        }

        if (duration < 0.0f)
        {
            effect = (BattleEffect*)create_enemy_model_effect(self, (Battle27BD10Object3*)((void*)((s32)((Battle3564A0Object*)D_3DDF40) + self->weapon * 0xC)),
                                                              (Battle27BD10Object4*)&position, (Battle27BD10Object5*)&rotation, (s32)self->model,
                                                              (Battle27BD10Object6*)&self->muzzle_effect.slot, duration);
            self->muzzle_effect.object = effect;
        }
        else
        {
            effect = (BattleEffect*)create_enemy_model_effect(self, (Battle27BD10Object3*)((void*)((s32)((Battle3564A0Object*)D_3DDF40) + self->weapon * 0xC)),
                                                              (Battle27BD10Object4*)&position, (Battle27BD10Object5*)&rotation, (s32)self->model, 0, duration);
        }

        if (effect != 0)
        {
            ((Battle3564A0Object8*)effect->sound_emitter)->unk208 = (s32)self->control_joint3;

            if (self->ammunition != 0)
            {
                Battle3564A0Object3* renderable = (Battle3564A0Object3*)((LibScene*)effect->model)->func_00473040(0);

                while (renderable != 0)
                {
                    Battle3564A0Object4* light = renderable->unk3e4;

                    if (self->ammunition == 1)
                    {
                        FieldVec4A red_color;
                        light->set_tint(*place(&red_color, 1.0f, 0.2f, 0.2f, 1.0f));
                    }
                    else
                    {
                        FieldVec4A blue_color;
                        light->set_tint(*place(&blue_color, 0.05f, 0.15f, 1.0f, 1.0f));
                    }

                    renderable = (Battle3564A0Object3*)((LibScene*)effect->model)->func_00472DA0(renderable);
                }
            }
        }
    }
}

struct Battle356A40Object6
{
    u8 unk00;
    u8 unk01[0x3];
};

struct Battle356760Object2
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0c;
    s32 unk10;
};

extern Battle356760Object2 D_3DDE50[];

class Battle356760Object3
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

struct Battle356760Object4
{
    u8 unk00[0x290];
    u8 unk290[0x248];
    float unk4e8;
    u8 unk4ec[0xD];
    s8 unk4f9;
    u8 unk4fa[0x1];
    s8 unk4fb;
};

struct Battle356760Object7
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0c;
};

struct Battle356760Object5
{
    u8 unk00[0xD0];
    u8 unkd0[0x1C8];
    float unk2a8;
    u8 unk2ac[0xD];
    s8 unk2b9;
    u8 unk2ba[0x1];
    s8 unk2bb;
};

/**
 * @brief Shoot the shot of attack 6 from the muzzle. The weapon and the loaded ammunition choose it.
 * @param self Enemy that acts.
 */
void shoot_norton_heavy_shot(BattleNortonActor* self)
{
    FieldVec4A start;
    FieldVec4A rotation;
    FieldVec4A start2;
    FieldVec4A rotation2;
    Battle356760Object7 model_record;

    if (g_battle->status->phase <= 4)
    {
        s32 weapon = self->weapon;
        s32 shot_index = self->ammunition + weapon * 3;
        Battle356760Object2* record = &D_3DDE50[shot_index];

        if (record->unk04 >= 0)
        {
            Battle356760Object3* node = (Battle356760Object3*)self->control_joint3;

            if (node == 0)
            {
                func_115C20(844, D_3E7C58, 0x18A89, 0, 0, 0, 0);
            }

            if (node->unk61 == 0)
            {
                node->func_slot60();
            }

            start.x = node->unk9c;
            start.y = node->unkac;
            start.z = node->unkbc;
            start.w = 1.0f;
            rotation = self->rotation;
            resident_sound_play_at(g_sound, self->weapon == 0 ? 0x16F : 0x16E, (ResidentSoundEmitter*)node, 0, 0, 0x7F, 0);
            Battle356760Object4* flight =
                (Battle356760Object4*)battle_enemy_create_flight((Battle27B490Object5*)self, (Battle27B490Object6*)record, D_3DDCF0[self->weapon],
                                                                 (Battle27B490Object7*)&start, (Battle27B490Object8*)&rotation, (const FieldVec4A*)D_3E5280, 0);

            if (flight != 0)
            {
                flight->unk4e8 = 30.0f;
                flight->unk4f9 = 1;
                set_hit_flash((Battle3B4160Object*)flight->unk290, ((Battle356A40Object6*)D_3E5290)[shot_index].unk00, 0);

                if (self->weapon == 0)
                {
                    flight->unk4fb = 1;
                }

                create_norton_muzzle_effect(self, 0.1f);
            }
        }
        else
        {
            Battle356760Object3* node2 = (Battle356760Object3*)self->control_joint3;

            if (node2 == 0)
            {
                func_115C20(844, D_3E7C58, 0x18A89, 0, 0, 0, 0);
            }

            if (node2->unk61 == 0)
            {
                node2->func_slot60();
            }

            start2.x = node2->unk9c;
            start2.y = node2->unkac;
            start2.z = node2->unkbc;
            start2.w = 1.0f;
            rotation2 = self->rotation;
            resident_sound_play_at(g_sound, self->weapon == 0 ? 0x16F : 0x16E, (ResidentSoundEmitter*)node2, 0, 0, 0x7F, 0);
            model_record.unk00 = record->unk00;
            model_record.unk04 = record->unk08;
            model_record.unk08 = record->unk0c;
            model_record.unk0c = record->unk10;
            Battle356760Object5* flight_model = (Battle356760Object5*)battle_enemy_create_flight_model(
                (Battle27B870Object5*)self, (Battle27B870Object6*)&model_record, D_3DDCF0[self->weapon], (Battle27B870Object7*)&start2,
                (Battle27B870Object8*)&rotation2, (Battle27B870Object9*)D_3E5280, 0);

            if (flight_model != 0)
            {
                flight_model->unk2a8 = 30.0f;
                flight_model->unk2b9 = 1;
                set_hit_flash((Battle3B4160Object*)flight_model->unkd0, ((Battle356A40Object6*)D_3E5290)[shot_index].unk00, 0);

                if (self->weapon == 0)
                {
                    flight_model->unk2bb = 1;
                }

                create_norton_muzzle_effect(self, 0.1f);
            }
        }
    }
}

extern Battle356760Object7 D_3DDD00[];

class Battle356A40Object5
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

    virtual void func_slot70(void* parameters);

    u8 unk04[0xCC];
    u8 unkd0[440];
    s32 unk288;
    u8 unk28c[0xC];
    float unk2a8;
    u8 unk2ac[0xD];
    s8 unk2b9;
    u8 unk2ba[0x1];
    s8 unk2bb;
};

struct Battle356A40Object7
{
    float unk00;
    float unk04;
    float unk08;
};

extern Battle356A40Object7 D_3DDDC0[];

struct Battle356A40Object9
{
    FieldVec4A unk00;
    FieldVec4A unk10;
    float unk20;
    float unk24;
    s32 unk28;
    s32 unk2c;
    u8 unk30[0x10];
};

/**
 * @brief Shoot the bullet of attack 0 from the muzzle. All bullets of one burst share a trail effect.
 * @param self Enemy that acts.
 */
void shoot_norton_bullet(BattleNortonActor* self)
{
    FieldVec4A start;
    FieldVec4A rotation;
    Battle356A40Object9 tail_settings;

    if (g_battle->status->phase <= 4)
    {
        s32 shot_index = self->ammunition + self->weapon * 3;
        Battle356760Object3* node = (Battle356760Object3*)self->control_joint3;

        if (node == 0)
        {
            func_115C20(844, D_3E7C58, 0x18A89, 0, 0, 0, 0);
        }

        if (node->unk61 == 0)
        {
            node->func_slot60();
        }

        start.x = node->unk9c;
        start.y = node->unkac;
        start.z = node->unkbc;
        start.w = 1.0f;
        rotation = self->rotation;
        resident_sound_play_at(g_sound, self->weapon == 0 ? 0x16F : 0x16E, (ResidentSoundEmitter*)node, 0, 0, 0x7F, 0);
        Battle356A40Object5* flight = (Battle356A40Object5*)battle_enemy_create_flight_model(
            (Battle27B870Object5*)self, (Battle27B870Object6*)&D_3DDD00[shot_index], D_3DDCF0[self->weapon], (Battle27B870Object7*)&start,
            (Battle27B870Object8*)&rotation, (Battle27B870Object9*)D_3E5270, 0);

        if (flight != 0)
        {
            flight->unk2a8 = 20.0f;
            flight->unk2b9 = 1;
            set_hit_flash((Battle3B4160Object*)flight->unkd0, ((Battle356A40Object6*)D_3E5290)[shot_index].unk00, 0);

            if (self->weapon == 0)
            {
                flight->unk2bb = 1;
            }

            Battle356A40Object7* tail_color = &D_3DDDC0[shot_index];
            place(&tail_settings.unk00, tail_color->unk00, tail_color->unk04, tail_color->unk08, 96.0f);
            place(&tail_settings.unk10, tail_color->unk00, tail_color->unk04, tail_color->unk08, 0.0f);
            tail_settings.unk20 = 8.0f;
            tail_settings.unk24 = 2.0f;
            tail_settings.unk28 = 6;
            tail_settings.unk2c = 1;
            flight->func_slot70(&tail_settings);
            create_norton_muzzle_effect(self, 0.1f);
        }
    }
}

/**
 * @brief Run attack 6: turn to the target, then shoot one heavy shot.
 * @param self Enemy that acts.
 */
void update_norton_heavy_attack(BattleNortonActor* self)
{

    if (g_battle->status->phase >= 5)
    {
        self->action_step = 100;
    }

    switch (self->action_step)
    {
    case 0:
        BattleActionTiming* timing = &self->action_data[6]->timings[0];

        if (!(battle_get_part_frame(&self->part_set) < (float)(u32)timing->start_frame - 12.0f))
        {
            turn_norton_to_target((BattleNortonActor*)self);
            self->action_step++;
        block_15:;
        }

        break;
    case 1:
        BattleActionTiming* timing2 = &self->action_data[6]->timings[0];

        if (!(battle_get_part_frame(&self->part_set) < (float)(u32)timing2->start_frame))
        {
            shoot_norton_heavy_shot(self);
            self->action_step++;
            goto block_15;
        }

        break;
    }

    battle_enemy_update_action(self);
}

/**
 * @brief Run attack 0 for most shooters: turn to the target and shoot once in each pass of the motion loop, up to two times.
 * @param self Enemy that acts.
 */
void update_norton_burst_attack(BattleNortonActor* self)
{
    float marker;
    s32 end_marker;

    if (g_battle->status->phase >= 5)
    {
        self->action_step = 100;
    }

    s32 step = self->action_step;
    BattleActionData* action_data = self->action_data[0];

    switch (step)
    {
    case 0:
        get_motion_marker((BattlePartSet*)self->part_set.parts, &marker);

        if (!(marker < 1.0f))
        {
            loop_motion_section(self, 2, 1, 1, 0);
            self->action_step++;
        }

        break;
    case 1:
        if (!(battle_get_part_frame((BattlePartSet*)self->part_set.parts) < (float)(u32)action_data->timings[0].start_frame - 12.0f))
        {
            turn_norton_to_target((BattleNortonActor*)self);
            self->action_step++;
        }

        break;
    case 2:
        if (!(battle_get_part_frame((BattlePartSet*)self->part_set.parts) < (float)(u32)action_data->timings[0].start_frame))
        {
            shoot_norton_bullet(self);
            self->action_step++;
        }

        break;
    default:
        if (!battle_part_is_finished((BattlePartSet*)self->part_set.parts))
        {
            if (get_motion_marker((BattlePartSet*)self->part_set.parts, (float*)&end_marker) && self->is_section_loop_done == 0)
            {
                self->action_step--;
            }
        }

        break;
    }

    battle_enemy_update_action(self);
}

/**
 * @brief Get a hit window of an action.
 * @param action Action.
 * @param index Number of the window.
 * @return The window, or null when the number is out of range.
 */
static inline BattleActionTiming* get_norton_timing(BattleActionData* action, s32 index)
{
    if (index < 0 || index >= 6)
    {
        return 0;
    }

    return &action->timings[index];
}

/**
 * @brief Run attack 0 of Norton: turn to the target and shoot at the start of each of three hit windows.
 * @param self Enemy that acts.
 */
static inline void update_norton_triple_attack(BattleNortonActor* self)
{
    if (g_battle->status->phase >= 5)
    {
        self->action_step = 100;
    }

    switch (self->action_step)
    {
    case 0:
    case 1:
    case 2:
        BattlePartSet* motion = &self->part_set;
        BattleActionTiming* timing = get_norton_timing(self->action_data[0], self->action_step);
        float frame = battle_get_part_frame(motion);

        if (!(frame < (float)(u32)timing->start_frame - 12.0f))
        {
            turn_norton_to_target(self);

            if (!(frame < (float)(u32)timing->start_frame))
            {
                shoot_norton_bullet(self);
                self->action_step++;
            }
        }

        break;
    }

    battle_enemy_update_action(self);
}

/** @brief Run a normal attack. The character id and the action choose which one. */
void BattleNortonActor::update_attack()
{
    if (action == 0)
    {
        switch (record->character_id)
        {
        case 0x1FA:
        case 0x235:
            update_norton_triple_attack(this);
            break;
        case 0x1FF:
        case 0x237:
        case 0x20D:
        case 0x22D:
        case 0x22E:
        case 0x22F:
            update_norton_burst_attack(this);
            break;
        }
    }
    else
    {
        update_norton_heavy_attack(this);
    }
}

/**
 * @brief Load special ammunition: play the motion with its effect and sounds, then switch to it.
 * @param self Enemy that acts.
 * @param kind 0 for the first special ammunition, 1 for the second.
 */
void load_norton_ammunition(BattleNortonActor* self, s32 kind)
{
    void* effect_record;
    s32 volume;
    s32 sound;

    if (g_battle->status->phase >= 5)
    {
        self->action_step = 100;
    }

    switch (self->action_step)
    {
    case 0:
        if (kind == 0)
        {
            self->set_motion(0xB8, 0.0f, 0, 0);

            if (self->weapon == 1)
            {
                effect_record = D_3DDFB0;
            }
            else
            {
                effect_record = D_3DDFC8;
            }
        }
        else
        {
            self->set_motion(0xBE, 0.0f, 0, 0);

            if (self->weapon == 1)
            {
                effect_record = D_3DDFBC;
            }
            else
            {
                effect_record = D_3DDFD4;
            }
        }

        self->loading_effect.object =
            (BattleEffect*)create_enemy_model_effect(self, (Battle27BD10Object3*)effect_record, (Battle27BD10Object4*)&self->position, 0, (s32)self->model,
                                                     (Battle27BD10Object6*)&self->loading_effect.slot, 0.0f);

        if (self->weapon == 1)
        {
            battle_enemy_play_voice(self, battle_random() % 100 < 50 ? 0x111E : 0x1120);
        }

        self->action_step++;
        break;
    case 1:
        BattleActionTiming* timing = &self->action_data[self->action]->timings[0];

        if (!(battle_get_part_frame(&self->part_set) < (float)(u32)timing->start_frame - 60.0f))
        {
            BattleEffect* effect = self->loading_effect.get();

            if (is_other_object(effect, 0) != 0)
            {
                if (kind == 0)
                {
                    volume = 0x7F;
                    sound = 0x19D;
                }
                else
                {
                    volume = 90;
                    sound = 0x1AA;
                }

                allocate_sound_slots((Battle3B5AC0Object2*)((u8*)effect + 0x290), 1);
                s32 sound_handle = resident_sound_play_at(g_sound, sound, self->loading_effect.object->sound_emitter, 0, 0, volume, 0);
                set_effect_sound(*(BattleGeneralAttack*)self->loading_effect.object, 0, sound_handle);
            }

            self->action_step++;
        }

        break;
    case 2:
        BattleActionTiming* timing2 = &self->action_data[self->action]->timings[0];

        if (!(battle_get_part_frame(&self->part_set) < (float)(u32)timing2->start_frame))
        {
            resident_sound_play_at(g_sound, kind == 0 ? 0x19C : 0x1A7, self->sound_emitter, 0, 0, 0x7F, 0);
            self->action_step++;
        }

        break;
    default:
        if (battle_part_is_finished(&self->part_set))
        {
            self->ammunition = kind + 1;
            self->loading_effect.object = 0;
        }

        break;
    }

    battle_enemy_update_action(self);
}

struct Battle357630Object8
{
    u8 unk00[0xB8];
    s32 unkb8;
    u8 unkbc[0x68];
    BattleNortonActor* unk124;
    s32 unk128;
    s32 unk12c;
    u8 unk130[0x30];
};

struct Battle357630Object4
{
    u8 unk00[0x17C];
    s8 unk17c;
    s8 unk17d;
};

/**
 * @brief Run skill 1 of Norton: hold a beam on the characters while the hit window is open. One version of him sweeps it to a side.
 * @param self Enemy that acts.
 * TODO: My guess is that the breath object is a beam here.
 */
void update_norton_random_shot(BattleNortonActor* self)
{
    Battle357630Object8 settings;

    if (g_battle->status->phase >= 5)
    {
        BattleBreathObject* breath = self->breath;

        if (breath != 0)
        {
            breath->stop();
            self->breath = 0;
        }

        self->muzzle_effect.object = 0;
        self->action_step = 100;
    }

    switch (self->action_step)
    {
    case 0:
        BattleActionTiming* timing = &self->action_data[18]->timings[0];

        if (!(battle_get_part_frame(&self->part_set) < (float)(u32)timing->start_frame))
        {
            self->action_step++;
            BattleIndexedData* records = &self->effect_records;
            ResidentSoundEmitter* node = get_muzzle_joint(self);

            if (node == 0)
            {
                func_115C20(385, D_3E7C58, 0x18A89, 0, 0, 0, 0);
            }

            memcpy(&settings, (void*)battle_get_indexed_entry(records, 0x17), 0x160);
            settings.unkb8 = get_effect_texture(g_battle->app->clut_changer);
            settings.unk124 = self;
            settings.unk128 = 1;
            settings.unk12c = 0x12;
            self->breath = battle_create_breath(self, &settings, (s32)node, 1, 0, 500.0f);

            if (self->breath == 0)
            {
                battle_show_debug_text(new (401, D_3E7C58) BattleDebugText, D_3E7C70);
            }

            if (self->breath != 0)
            {
                Battle357630Object4* emitter = (Battle357630Object4*)self->breath->grid;
                emitter->unk17c = 1;
                emitter->unk17d = 0;
            }

            self->beam_sound = resident_sound_play_at(g_sound, 0x170, node, 0, 0, 0x68, 0);
            battle_enemy_play_voice(self, battle_random() % 100 < 50 ? 0x10F5 : 0x10F6);
            create_norton_muzzle_effect(self, -1.0f);
        }

        break;
    case 1:
        BattleActionTiming* timing2 = &self->action_data[18]->timings[0];

        if (!(battle_get_part_frame(&self->part_set) < (float)(u32)timing2->end_frame))
        {
            self->action_step++;
            BattleBreathObject* breath2 = self->breath;

            if (breath2 != 0)
            {
                breath2->stop();
                self->breath = 0;
            }

            BattleEffect* effect = self->muzzle_effect.get();

            if (is_other_object(effect, 0) != 0)
            {
                effect->release();
                self->muzzle_effect.object = 0;
            }

            s32 sound = self->beam_sound;

            if (sound >= 0)
            {
                func_001114E0(D_1B6624, sound, 0);
                self->beam_sound = -1;
            }
        }

        break;
    }

    battle_enemy_update_action(self);
}

/** @brief Run skill 2: load the second special ammunition. Only some shooters have it. */
void BattleNortonActor::update_skill_2()
{
    s16 character_id = record->character_id;

    switch (character_id)
    {
    case 0x1FF:
    case 0x237:
    case 0x20D:
    case 0x22D:
    case 0x22E:
    case 0x22F:
        load_norton_ammunition(this, 1);
        break;
    }
}

/** @brief Run skill 1: Norton fires his beam, all others load the first special ammunition. */
void BattleNortonActor::update_skill_1()
{
    switch (record->character_id)
    {
    case 0x1FA:
    case 0x235:
        update_norton_random_shot(this);
        break;
    case 0x1FF:
    case 0x237:
    case 0x20D:
    case 0x22D:
    case 0x22E:
    case 0x22F:
        load_norton_ammunition(this, 0);
        break;
    }
}

struct Battle357B70Object5
{
    u8 unk00[0x10];
};

struct Battle357B70Object
{
    Battle357B70Object5 unk00[1];
};

/**
 * @brief Run the special attack of the shooters: make a close attack and play its sound when the hit window opens.
 * @param self Enemy that acts.
 */
void update_norton_close_attack(BattleNortonActor* self)
{
    if (g_battle->status->phase >= 5)
    {
        self->attack.object = 0;
        self->action_step = 100;
    }

    u8 step = self->action_step;

    switch (step)
    {
    case 0:
        self->action_step = step + 1;
        self->attack.object = (BattleGeneralAttack*)battle_enemy_create_attack(
            self, (Battle27BF90Object6*)((void*)((s32)((Battle357B70Object*)D_3DDF70) + self->weapon * 0x10)), 4, (Battle27BF90Object7*)&self->position,
            (Battle27BF90Object8*)&self->rotation, (s32)self->model, (Battle27BF90Object9*)&self->attack.slot, 15.0f);

        if (is_same_object(self->attack.get(), 0) != 0)
        {
            battle_show_debug_text(new (285, D_3E7C58) BattleDebugText, D_3E7C90);
        }

        break;
    case 1:
        BattleActionTiming* timing = &self->action_data[15]->timings[0];
        float frame = battle_get_part_frame(&self->part_set);
        u16 start_frame = timing->start_frame;
        float start_time = (float)(u32)start_frame;

        if (!(frame < start_time))
        {
            BattleGeneralAttack* attack = self->attack.get();

            if (is_other_object(attack, 0) != 0)
            {
                resident_sound_play_at(g_sound, 0x1CF, attack->sound_emitter, 0, 0, 0x7F, 0);
                self->attack.object = 0;
            }

            self->action_step++;
        }

        break;
    }

    battle_enemy_update_action(self);
}

/** @brief Run the special attack. Only some shooters have it. */
void BattleNortonActor::update_special_attack_1()
{
    s16 character_id = record->character_id;

    switch (character_id)
    {
    case 0x1FF:
    case 0x237:
    case 0x20D:
    case 0x22D:
    case 0x22E:
    case 0x22F:
        update_norton_close_attack(this);
        break;
    }
}

/**
 * @brief Handle a state change: stop the beam, let the effects fade and release the shared trail effect.
 * @param new_state State it enters.
 * @param previous_state State it leaves.
 */
void BattleNortonActor::on_state_change(u8 new_state, u8 previous_state)
{
    switch (record->character_id)
    {
    case 0x1FA:
    case 0x235:
    {
        if (previous_state == 0xC)
        {
            BattleBreathObject* breath = this->breath;

            if (breath != 0)
            {
                breath->stop();
                this->breath = 0;
            }
        }

        BattleEffect* effect = muzzle_effect.get();

        if (is_other_object(effect, 0) != 0)
        {
            effect->release();
            muzzle_effect.object = 0;
        }
    }

    break;
    case 0x1FF:
    case 0x237:
    case 0x20D:
    case 0x22D:
    case 0x22E:
    case 0x22F:
    {
        if (previous_state == 0xD)
        {
            BattleGeneralAttack* attack = this->attack.get();

            if (is_other_object(attack, 0) != 0)
            {
                attack->is_fading = 1;
                attack->fade_rate = 0.035714287f;
                this->attack.object = 0;
            }
        }
        else if (previous_state == 0xC)
        {
            BattleEffect* loading_effect = this->loading_effect.get();

            if (is_other_object(loading_effect, 0) != 0)
            {
                loading_effect->is_fading = 1;
                loading_effect->fade_rate = 0.035714287f;
                this->loading_effect.object = 0;
            }
        }

        BattleEffect* effect2 = muzzle_effect.get();

        if (is_other_object(effect2, 0) != 0)
        {
            effect2->release();
            muzzle_effect.object = 0;
        }
    }

    break;
    }

    s32 sound = beam_sound;

    if (sound >= 0)
    {
        func_001114E0(D_1B6624, sound, 0);
        beam_sound = -1;
    }

    reset_enemy_plan_on_state_change(this, new_state, previous_state);
}

/**
 * @brief Look up the joints and the weapon node, and pick the weapon from the character id. It starts with normal ammunition.
 */
void BattleNortonActor::on_model_created()
{
    find_model_joints((Battle2A1390Object4*)this);
    muzzle_node = (s32)lib_find_named_entry((LibEntryManager*)model, (char*)D_3E7AF8);

    switch (record->character_id)
    {
    case 0x1FA:
    case 0x235:
        weapon = 0;
        break;
    case 0x1FF:
    case 0x237:
        weapon = 1;
        break;
    case 0x20D:
    case 0x22D:
    case 0x22E:
    case 0x22F:
        weapon = 2;
        break;
    }

    ammunition = 0;
}
