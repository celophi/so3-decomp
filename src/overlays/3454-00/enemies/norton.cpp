#include "overlays/3454-00/enemies/norton.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/character_voice.h"
#include "overlays/3454-00/characters/enemy_character.h"
#include "overlays/3454-00/characters/enemy_character_common.h"
#include "overlays/3454-00/characters/enemy_plan.h"
#include "overlays/3454-00/effects/breath_object.h"
#include "overlays/3454-00/effects/change_clut_object.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/effect_owner.h"
#include "overlays/3454-00/system/battle_setup.h"

class BattleActor;
class BattleEffect;
class BattleGeneralAttack;
struct BattleIndexedData;
struct ResidentSoundEmitter;

class BattleEnemyActor;
struct BattlePartSet;

class Battle3564A0Object4;
struct Battle3564A0Object8;
class Battle356760Object3;
class Battle356A40Object4;
struct Battle357040Action;
struct Battle357270Object;
struct Battle357270Object4;
struct Battle357630Object4;
struct Battle357630Object6;

extern float D_3DD6B0[];
extern u8 D_3DD900[];
extern u8 D_3DD930[];
extern u8 D_3DD970[];
extern u8 D_3DD97C[];
extern u8 D_3DD988[];
extern u8 D_3DD994[];
extern u8 D_3E1780[];
extern u8 D_3E1790[];
extern s32 D_3E17A0[];

u32 func_0010CF80();

float func_004CCBE0(void* object0, void* object1);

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

struct Battle3564A0Object3
{
    u8 unk00[0x3E4];
    Battle3564A0Object4* unk3e4;
};

class Battle3564A0Object4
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

    virtual void func_slot88();

    virtual void func_slot8C();

    u8 unk04[0x56C];
    FieldVec4A unk570;
};

struct Battle3564A0Object6
{
    u8 unk00[0x10];
};

/**
 * @brief Show the muzzle effect of the gun and tint it by the ammunition that is loaded.
 * @param self Enemy that acts.
 * @param duration Time it lasts. A negative number keeps it until it is released.
 */
void create_norton_muzzle_effect(BattleNortonActor* self, float duration)
{
    FieldVec4A position;
    FieldVec4A angles;
    Battle3564A0Object6 rotation;
    FieldVec4A red_color;
    FieldVec4A blue_color;
    BattleEffect* effect;

    if (!(is_other_object(self->muzzle_effect.get(), 0) != 0) && g_battle->status->phase <= 4)
    {
        clear_vector((LibVector4*)&position);
        clear_vector((LibVector4*)&angles);

        if (self->weapon == 0)
        {
            angles.y = 1.5707964f;
        }
        else
        {
            angles.y = 4.712389f;
        }

        lib_quaternion_from_euler((FieldVec4B*)&rotation, (float*)&angles);

        if (duration < 0.0f)
        {
            effect = (BattleEffect*)create_enemy_model_effect(self, (Battle27BD10Object3*)((void*)((s32)((Battle3564A0Object*)D_3DD900) + self->weapon * 0xC)),
                                                              (Battle27BD10Object4*)&position, (Battle27BD10Object5*)&rotation, (s32)self->model,
                                                              (Battle27BD10Object6*)&self->muzzle_effect.slot, duration);
            self->muzzle_effect.object = effect;
        }
        else
        {
            effect = (BattleEffect*)create_enemy_model_effect(self, (Battle27BD10Object3*)((void*)((s32)((Battle3564A0Object*)D_3DD900) + self->weapon * 0xC)),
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

                    if (light != 0)
                    {
                        if (self->ammunition == 1)
                        {
                            red_color.x = 1.0f;
                            red_color.y = 0.2f;
                            red_color.z = 0.2f;
                            red_color.w = 1.0f;
                            light->unk570 = red_color;
                            light->func_slot8C();
                        }
                        else
                        {
                            blue_color.x = 0.05f;
                            blue_color.y = 0.15f;
                            blue_color.z = 1.0f;
                            blue_color.w = 1.0f;
                            light->unk570 = blue_color;
                            light->func_slot8C();
                        }
                    }

                    renderable = (Battle3564A0Object3*)((LibScene*)effect->model)->func_00472DA0(renderable);
                }
            }
        }
    }
}

struct Battle356760Object2
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0c;
    s32 unk10;
};

extern Battle356760Object2 D_3DD810[];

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
    u8 unk290[600];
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
    u8 unkd0[472];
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
        Battle356760Object2* record = &D_3DD810[shot_index];

        if (record->unk04 >= 0)
        {
            Battle356760Object3* node = (Battle356760Object3*)self->control_joint3;

            if (node->unk61 == 0)
            {
                node->func_slot60();
            }

            start.x = node->unk9c;
            start.y = node->unkac;
            start.z = node->unkbc;
            start.w = 1.0f;
            rotation = self->rotation;
            resident_sound_play_at(g_sound, self->weapon == 0 ? 0x1A9 : 0x1A8, (ResidentSoundEmitter*)node, 0, 0, 0x7F, 0);
            Battle356760Object4* flight =
                (Battle356760Object4*)battle_enemy_create_flight((Battle27B490Object5*)self, (Battle27B490Object6*)record, D_3DD6B0[self->weapon],
                                                                 (Battle27B490Object7*)&start, (Battle27B490Object8*)&rotation, (const FieldVec4A*)D_3E1790, 0);

            if (flight != 0)
            {
                flight->unk4e8 = 30.0f;
                flight->unk4f9 = 1;
                set_hit_flash((Battle3B4160Object*)flight->unk290, (D_3E17A0[shot_index] | 0x10) & 0xFF, 0);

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

            if (node2->unk61 == 0)
            {
                node2->func_slot60();
            }

            start2.x = node2->unk9c;
            start2.y = node2->unkac;
            start2.z = node2->unkbc;
            start2.w = 1.0f;
            rotation2 = self->rotation;
            resident_sound_play_at(g_sound, self->weapon == 0 ? 0x1A9 : 0x1A8, (ResidentSoundEmitter*)node2, 0, 0, 0x7F, 0);
            model_record.unk00 = record->unk00;
            model_record.unk04 = record->unk08;
            model_record.unk08 = record->unk0c;
            model_record.unk0c = record->unk10;
            Battle356760Object5* flight_model = (Battle356760Object5*)battle_enemy_create_flight_model(
                (Battle27B870Object5*)self, (Battle27B870Object6*)&model_record, D_3DD6B0[self->weapon], (Battle27B870Object7*)&start2,
                (Battle27B870Object8*)&rotation2, (Battle27B870Object9*)D_3E1790, 0);

            if (flight_model != 0)
            {
                flight_model->unk2a8 = 30.0f;
                flight_model->unk2b9 = 1;
                set_hit_flash((Battle3B4160Object*)flight_model->unkd0, (D_3E17A0[shot_index] | 0x10) & 0xFF, 0);

                if (self->weapon == 0)
                {
                    flight_model->unk2bb = 1;
                }

                create_norton_muzzle_effect(self, 0.1f);
            }
        }
    }
}

struct Battle356A40Object3
{
    s32 unk00;
    u8 unk04[0x8C];
    FieldVec4A unk90;
    u8 unka0[0x1C8];
    Battle356A40Object4* unk268;
    u8 unk26c[0x2D5C];
    s32 unk2fc8;
    s32 unk2fcc;
    s32 unk2fd0;
};

struct Battle356A40Object11
{
    u8 unk00[0x10];
};

struct Battle356A40Object2
{
    Battle356A40Object11 unk00[1];
};

extern Battle356A40Object2 D_3DD6C0[];

class Battle356A40Object4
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
    u8 unk28c[0x1C];
    float unk2a8;
    u8 unk2ac[0xD];
    s8 unk2b9;
    u8 unk2ba[0x1];
    s8 unk2bb;
};

struct Battle356A40Object6
{
    u8 unk00;
    u8 unk01[0x3];
};

struct Battle356A40Object7
{
    float unk00;
    float unk04;
    float unk08;
};

extern Battle356A40Object7 D_3DD780[];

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

struct Battle356A40Object8
{
    u8 unk00[0x8];
    s32 unk08;
    s32 unk0c;
};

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
 * @brief Put a new user in front of a shared effect: the flags take over the old index and the index takes the effect.
 * @param flags Flags with the index.
 * @param index Index or effect in use.
 * @param handle Effect to share, or zero to only mark the flags.
 */
static inline void attach(s32* flags, s32* index, const s32& handle)
{
    if (*flags >= 0)
    {
        if (handle != 0)
        {
            *flags = *index | 0x40000000;
            *index = handle;
        }
        else
        {
            *flags |= 0x20000000;
        }
    }
}

/**
 * @brief Shoot the bullet of attack 0 from the muzzle. All bullets of one burst share a trail effect.
 * @param self Enemy that acts.
 */
void shoot_norton_bullet(Battle356A40Object3* self)
{
    FieldVec4A start;
    FieldVec4A rotation;
    Battle356A40Object8 record;
    Battle356A40Object9 tail_settings;

    if (g_battle->status->phase <= 4)
    {
        s32 weapon = self->unk2fd0;
        s32 shot_index = self->unk2fcc + weapon * 3;
        memcpy(&record, &D_3DD6C0[shot_index], 0x10);
        attach(&record.unk08, &record.unk0c, self->unk2fc8);

        Battle356A40Object4* node = self->unk268;

        if (node->unk61 == 0)
        {
            node->func_slot60();
        }

        start.x = node->unk9c;
        start.y = node->unkac;
        start.z = node->unkbc;
        start.w = 1.0f;
        rotation = self->unk90;
        resident_sound_play_at(g_sound, self->unk2fd0 == 0 ? 0x1A9 : 0x1A8, (ResidentSoundEmitter*)node, 0, 0, 0x7F, 0);
        Battle356A40Object5* flight = (Battle356A40Object5*)battle_enemy_create_flight_model(
            (Battle27B870Object5*)self, (Battle27B870Object6*)&record, D_3DD6B0[self->unk2fd0], (Battle27B870Object7*)&start, (Battle27B870Object8*)&rotation,
            (Battle27B870Object9*)D_3E1780, 0);

        if (flight != 0)
        {
            flight->unk2a8 = 20.0f;
            flight->unk2b9 = 1;
            set_hit_flash((Battle3B4160Object*)flight->unkd0, ((Battle356A40Object6*)D_3E17A0)[shot_index].unk00, 0);

            if (self->unk2fd0 == 0)
            {
                flight->unk2bb = 1;
            }

            Battle356A40Object7* tail_color = &D_3DD780[shot_index];
            place(&tail_settings.unk00, tail_color->unk00, tail_color->unk04, tail_color->unk08, 96.0f);
            place(&tail_settings.unk10, tail_color->unk00, tail_color->unk04, tail_color->unk08, 0.0f);
            tail_settings.unk20 = 8.0f;
            tail_settings.unk24 = 2.0f;
            tail_settings.unk28 = 6;
            tail_settings.unk2c = 1;
            flight->func_slot70(&tail_settings);

            if (self->unk2fc8 == 0)
            {
                self->unk2fc8 = flight->unk288;
            }

            create_norton_muzzle_effect((BattleNortonActor*)self, 0.1f);
        }
    }
}

struct Battle356CB0Object4
{
    u8 unk00[0x4];
    s32 unk04;
    u8 unk08[0x8];
};

/**
 * @brief Run attack 6: turn to the target, then shoot one heavy shot.
 * @param self Enemy that acts.
 */
void update_norton_heavy_attack(BattleNortonActor* self)
{
    Battle356CB0Object4 direction;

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
            get_direction_between_nodes(self, (Battle27C5C0Object*)self->control_joint3, (Battle27C5C0Object2*)self->target->body_joint,
                                        (FieldVec4A*)&direction);
            direction.unk04 = 0;
            battle_actor_turn_to(self, &direction, 0.2f);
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

struct Battle356E20Object4
{
    u8 unk00[0x4];
    s32 unk04;
    u8 unk08[0x10];
};

struct Battle356E20Object2
{
    u8 unk00[0x1DD];
    s8 unk1dd;
};

/**
 * @brief Run attack 0 for most shooters: turn to the target and shoot once in each pass of the motion loop, up to two times.
 * @param self Enemy that acts.
 */
void update_norton_burst_attack(BattleNortonActor* self)
{
    float marker;
    s32 end_marker;
    Battle356E20Object4 direction;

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
            get_direction_between_nodes(self, (Battle27C5C0Object*)self->control_joint3, (Battle27C5C0Object2*)self->target->body_joint,
                                        (FieldVec4A*)&direction);
            direction.unk04 = 0;
            battle_actor_turn_to(self, &direction, 0.2f);
            self->action_step++;
        }

        break;
    case 2:
        if (!(battle_get_part_frame((BattlePartSet*)self->part_set.parts) < (float)(u32)action_data->timings[0].start_frame))
        {
            shoot_norton_bullet((Battle356A40Object3*)self);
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
        else
        {
            Battle356E20Object2* trail_effect = self->trail_effect;

            if (trail_effect != 0)
            {
                trail_effect->unk1dd = 1;
                self->trail_effect = 0;
            }
        }

        break;
    }

    battle_enemy_update_action(self);
}

struct Battle357040Object3
{
    u8 unk00[0x1F0];
    u8 unk1f0[120];
    Battle27C5C0Object* unk268;
    u8 unk26c[0x304];
    u8 unk570;
    u8 unk571[0x617];
    BattleActor* unkb88;
    u8 unkb8c[0x6C];
    Battle357040Action* unkbf8;
    u8 unkbfc[0x23CC];
    Battle356E20Object2* unk2fc8;
};

struct Battle357040Object4
{
    u8 unk00[0x4];
    s32 unk04;
    u8 unk08[0x8];
};

struct Battle357040Action
{
    u8 unk00[0x20];
    Battle340870Event events[6];
};

/** @brief Get an event of an action, or null when the index is out of range. */
static inline Battle340870Event* get_event(Battle357040Action* action, s32 index)
{
    if (index < 0 || index >= 6)
    {
        return 0;
    }

    return &action->events[index];
}

/**
 * @brief Run attack 0 of Norton: turn to the target and shoot at the start of each of three hit windows.
 * @param self Enemy that acts.
 */
void update_norton_triple_attack(Battle357040Object3* self)
{
    Battle357040Object4 direction;
    Battle340870Event* timing;

    if (g_battle->status->phase >= 5)
    {
        self->unk570 = 100;
    }

    switch (self->unk570)
    {
    case 0:
    case 1:
    case 2:
        void* motion = self->unk1f0;
        timing = get_event(self->unkbf8, self->unk570);

        float frame = battle_get_part_frame((BattlePartSet*)motion);

        if (!(frame < (float)(u32)timing->unk02 - 12.0f))
        {
            get_direction_between_nodes(self, self->unk268, (Battle27C5C0Object2*)self->unkb88->body_joint, (FieldVec4A*)&direction);
            direction.unk04 = 0;
            battle_actor_turn_to((BattleActor*)self, &direction, 0.2f);

            if (!(frame < (float)(u32)timing->unk02))
            {
                shoot_norton_bullet((Battle356A40Object3*)self);

                if (self->unk570 == 2)
                {
                    Battle356E20Object2* trail_effect = self->unk2fc8;

                    if (trail_effect != 0)
                    {
                        trail_effect->unk1dd = 1;
                        self->unk2fc8 = 0;
                    }
                }

                self->unk570++;
            }
        }

        break;
    }

    battle_enemy_update_action((BattleEnemyActor*)self);
}

/** @brief Run a normal attack. The character id and the action choose which one. */
void BattleNortonActor::update_attack()
{
    if (action == 0)
    {
        s32 character_id = record->character_id;

        switch (character_id)
        {
        case 0x1FA:
        case 0x235:
            update_norton_triple_attack((Battle357040Object3*)this);
            break;
        default:
            update_norton_burst_attack(this);
            break;
        }
    }
    else
    {
        update_norton_heavy_attack(this);
    }
}

class Battle357270Object3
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
    u8 unk54[0x4];
    ResidentSoundEmitter* unk58;
    u8 unk5c[0x4];
    u8 unk60[400];
    u8 unk1f0[881];
    u8 unk561;
    u8 unk562[0xE];
    u8 unk570;
    u8 unk571[0x687];
    s32 unkbf8[2284];
    s32 unk2fa8;
    s32 unk2fac;
    s32 unk2fb0;
    Battle357270Object* unk2fb4;
    u8 unk2fb8[0x14];
    s32 unk2fcc;
    s32 unk2fd0;
};

struct Battle357270Object
{
    u8 unk00[0x58];
    ResidentSoundEmitter* unk58;
    u8 unk5c[0x234];
    u8 unk290[180];
    Battle357270Object4* unk344;
};

struct Battle357270Object2
{
    u8 unk00[0x2];
    u16 unk02;
};

struct Battle357270Object4
{
    s32 unk00;
};

struct Battle357270Object5
{
    u8 unk00[0x2];
    u16 unk02;
};

/**
 * @brief Load special ammunition: play the motion with its effect and sounds, then switch to it.
 * @param self Enemy that acts.
 * @param kind 0 for the first special ammunition, 1 for the second.
 */
void load_norton_ammunition(Battle357270Object3* self, s32 kind)
{
    void* effect_record;
    s32 volume;
    s32 sound;

    if (g_battle->status->phase >= 5)
    {
        self->unk570 = 100;
    }

    switch (self->unk570)
    {
    case 0:
        if (kind == 0)
        {
            self->func_slot20(0xB8, 0.0f, 0, 0);

            if (self->unk2fd0 == 1)
            {
                effect_record = D_3DD970;
            }
            else
            {
                effect_record = D_3DD988;
            }
        }
        else
        {
            self->func_slot20(190, 0.0f, 0, 0);

            if (self->unk2fd0 == 1)
            {
                effect_record = D_3DD97C;
            }
            else
            {
                effect_record = D_3DD994;
            }
        }

        self->unk2fb4 =
            (Battle357270Object*)create_enemy_model_effect((BattleEnemyActor*)self, (Battle27BD10Object3*)effect_record, (Battle27BD10Object4*)self->unk60, 0,
                                                           self->unk50, (Battle27BD10Object6*)&self->unk2fa8, 0.0f);

        if (self->unk2fd0 == 1)
        {
            u32 roll = battle_random();
            s32 voice = 0x15C3;

            if ((roll & 0xFF) <= 0x7F)
            {
                voice = 0x15C1;
            }

            battle_enemy_play_voice((BattleEnemyActor*)self, voice);
        }

        self->unk570++;
        break;
    case 1:
        Battle357270Object2* timing = (Battle357270Object2*)(self->unkbf8[self->unk561] + 0x20);

        if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < (float)(u32)timing->unk02 - 60.0f))
        {
            if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, self->unk2fb0, self->unk2fa8, self->unk2fac) == 0)
            {
                self->unk2fa8 = -1;
                self->unk2fac = -1;
                self->unk2fb0 = -1;
                self->unk2fb4 = 0;
            }

            Battle357270Object* effect = self->unk2fb4;

            if (is_other_object(effect, 0) != 0)
            {

                if (kind == 0)
                {
                    volume = 0x7F;
                    sound = 0x1D7;
                }
                else
                {
                    volume = 90;
                    sound = 0x1E4;
                }

                allocate_sound_slots((Battle3B5AC0Object2*)effect->unk290, 1);
                s32 sound_handle = resident_sound_play_at(g_sound, sound, self->unk2fb4->unk58, 0, 0, volume, 0);
                Battle357270Object4* sounds = self->unk2fb4->unk344;

                if (sounds != 0)
                {
                    sounds->unk00 = sound_handle;
                }
            }

            self->unk570++;
        }

        break;
    case 2:
        Battle357270Object5* timing2 = (Battle357270Object5*)(self->unkbf8[self->unk561] + 0x20);

        if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < (float)(u32)timing2->unk02))
        {
            resident_sound_play_at(g_sound, kind == 0 ? 0x1D6 : 0x1E1, self->unk58, 0, 0, 0x7F, 0);
            self->unk570++;
        }

        break;
    default:
        if (battle_part_is_finished((BattlePartSet*)self->unk1f0))
        {
            self->unk2fcc = kind + 1;
            self->unk2fb4 = 0;
        }

        break;
    }

    battle_enemy_update_action((BattleEnemyActor*)self);
}

struct Battle357630Object7
{
    u8 unk00[0x90];
    u8 unk90[352];
    u8 unk1f0[120];
    s32 unk268;
    u8 unk26c[0x304];
    u8 unk570;
    u8 unk571;
    u8 unk572[0x612];
    LibCharacterRecord* unkb84;
    BattleActor* unkb88;
    u8 unkb8c[0xB4];
    s32 unkc40;
    u8 unkc44[0x7C];
    u8 unkcc0[8916];
    BattleBreathObject* unk2f94;
    s32 unk2f98;
    s32 unk2f9c;
    s32 unk2fa0;
    Battle357630Object6* unk2fa4;
    u8 unk2fa8[0x2C];
    s32 unk2fd4;
};

struct Battle357630Object3
{
    u8 unk00[0x2];
    u16 unk02;
};

struct Battle357630Object8
{
    u8 unk00[0xB8];
    s32 unkb8;
    u8 unkbc[0x68];
    Battle357630Object7* unk124;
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

struct Battle357630Object9
{
    u8 unk00[0x8];
    float unk08;
    float unk0c;
};

struct Battle357630Object5
{
    u8 unk00[0x4];
    u16 unk04;
};

struct Battle357630Object6
{
    u8 unk00[0x360];
    s32 unk360;
    u8 unk364[0x45];
    s8 unk3a9;
};

float func_004CE4C0(void* object0, const void* object1);

/**
 * @brief Run skill 1 of Norton: hold a beam on the characters while the hit window is open. One version of him sweeps it to a side.
 * @param self Enemy that acts.
 * TODO: My guess is that the breath object is a beam here.
 */
void func_00357630(Battle357630Object7* self)
{
    Battle357630Object8 settings;
    FieldVec4A direction;
    FieldVec4A forward;
    Battle357630Object9 turned_direction;
    FieldVec4A angles;
    float length;
    s32 unused;
    float new_angle;

    if (g_battle->status->phase >= 5)
    {
        BattleBreathObject* beam = self->unk2f94;

        if (beam != 0)
        {
            beam->stop();
            self->unk2f94 = 0;
        }

        self->unk2fa4 = 0;
        self->unk570 = 100;
    }

    switch (self->unk570)
    {
    case 0:
        if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < 90.0f))
        {
            battle_actor_turn_to_actor((BattleActor*)self, self->unkb88, 0.1f);
            self->unk570++;
        }

        break;
    case 1:
        Battle357630Object3* timing = (Battle357630Object3*)(self->unkc40 + 0x20);

        if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < (float)(u32)timing->unk02))
        {
            self->unk570++;
            s32 node = self->unk268;
            memcpy(&settings, (void*)battle_get_indexed_entry((BattleIndexedData*)self->unkcc0, (s32)0x17), 0x160);
            settings.unkb8 = get_effect_texture(g_battle->app->clut_changer);
            settings.unk124 = self;
            settings.unk128 = 1;
            settings.unk12c = 0x12;

            if (self->unkb84->character_id == 0x1FA)
            {
                length = 500.0f;
            }
            else
            {
                length = 10.0f;
            }

            self->unk2f94 = battle_create_breath(self, &settings, node, 1, 0, length);
            BattleBreathObject* beam2 = self->unk2f94;

            if (beam2 != 0)
            {
                Battle357630Object4* beam_emitter = (Battle357630Object4*)beam2->grid;
                beam_emitter->unk17c = 1;
                beam_emitter->unk17d = 0;
            }

            self->unk2fd4 = resident_sound_play_at(g_sound, 0x1AA, (ResidentSoundEmitter*)node, 0, 0, 0x68, 0);
            u32 roll = battle_random();

            battle_enemy_play_voice((BattleEnemyActor*)self, ((roll & 0xFF) <= 0x7F ? 0x1598 : 0x1599));
            create_norton_muzzle_effect((BattleNortonActor*)self, -1.0f);

            if (self->unkb84->character_id == 0x235)
            {
                self->unk571 = func_0010CF80() & 1;
            }
        }

        break;
    case 2:
        if (self->unkb84->character_id == 0x235)
        {
            func_004CCBE0(self->unk90, &direction);
            clear_vector((LibVector4*)&forward);
            float angle = battle_get_angle_between(&forward, &direction, 0);
            float turn_step = 0.057820722f * D_1B6688;

            if (self->unk571 == 0)
            {
                new_angle = turn_step;
                new_angle += angle;
            }
            else
            {
                new_angle = angle - turn_step;
            }

            func_004CC2D0(new_angle, &turned_direction);
            clear_vector((LibVector4*)&direction);
            direction.x = turned_direction.unk08;
            direction.z = turned_direction.unk0c;
            func_004CF5E0(&direction);
            clear_vector((LibVector4*)&angles);
            func_004CEE30(&angles, &direction, 0.0f);
            func_004CE4C0(self->unk90, &angles);
        }

        Battle357630Object5* timing2 = (Battle357630Object5*)(self->unkc40 + 0x20);

        if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < (float)(u32)timing2->unk04))
        {
            self->unk570++;
            BattleBreathObject* beam3 = self->unk2f94;

            if (beam3 != 0)
            {
                beam3->stop();
                self->unk2f94 = 0;
            }

            if (battle_is_effect_loaded((Battle243D50Object*)(g_battle->app->effects), self->unk2fa0, self->unk2f98, self->unk2f9c) == 0)
            {
                self->unk2f98 = -1;
                self->unk2f9c = -1;
                self->unk2fa0 = -1;
                self->unk2fa4 = 0;
            }

            Battle357630Object6* effect = self->unk2fa4;

            if (is_other_object(effect, 0) != 0)
            {
                effect->unk3a9 = 1;
                effect->unk360 = 0x3EAAAAAB;
                self->unk2fa4 = 0;
            }

            s32 sound = self->unk2fd4;

            if (sound >= 0)
            {
                func_00110920(D_1B65F8, sound, 0);
                self->unk2fd4 = -1;
            }
        }

        break;
    }

    battle_enemy_update_action((BattleEnemyActor*)self);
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
        load_norton_ammunition((Battle357270Object3*)this, 1);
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
        func_00357630((Battle357630Object7*)this);
        break;
    default:
        load_norton_ammunition((Battle357270Object3*)this, 0);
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
            self, (Battle27BF90Object6*)((void*)((s32)((Battle357B70Object*)D_3DD930) + self->weapon * 0x10)), 4, (Battle27BF90Object7*)&self->position,
            (Battle27BF90Object8*)&self->rotation, (s32)self->model, (Battle27BF90Object9*)&self->attack.slot, 15.0f);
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
                resident_sound_play_at(g_sound, 0x209, attack->sound_emitter, 0, 0, 0x7F, 0);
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

class Battle357D80Object5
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
};

/**
 * @brief Handle a state change: stop the beam, let the effects fade and release the shared trail effect.
 * @param new_state State it enters.
 * @param previous_state State it leaves.
 */
void BattleNortonActor::on_state_change(u8 new_state, u8 previous_state)
{
    s32 character_id = record->character_id;

    switch (character_id)
    {
    case 0x1FA:
    case 0x235:
    {
        if (previous_state == 0xC)
        {
            Battle357D80Object5* beam = breath;

            if (beam != 0)
            {
                beam->func_slot28();
                breath = 0;
            }
        }

        if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, this->muzzle_effect.pool, this->muzzle_effect.slot,
                                    this->muzzle_effect.serial) == 0)
        {
            this->muzzle_effect.slot = -1;
            this->muzzle_effect.serial = -1;
            this->muzzle_effect.pool = -1;
            this->muzzle_effect.object = 0;
        }

        BattleEffect* muzzle_effect2 = this->muzzle_effect.object;

        if (is_other_object(muzzle_effect2, 0) != 0)
        {
            muzzle_effect2->is_fading = 1;
            muzzle_effect2->fade_rate = 0.33333334f;
            this->muzzle_effect.object = 0;
        }
    }

    break;
    default:
    {
        s32 old_state = previous_state;

        if (old_state == 0xD)
        {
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
        }
        else if (old_state == 0xC)
        {
            if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, loading_effect_pool, loading_effect_slot, loading_effect_serial) == 0)
            {
                loading_effect_slot = -1;
                loading_effect_serial = -1;
                loading_effect_pool = -1;
                this->loading_effect = 0;
            }

            BattleEffect* loading_effect = this->loading_effect;

            if (is_other_object(loading_effect, 0) != 0)
            {
                loading_effect->is_fading = 1;
                loading_effect->fade_rate = 0.035714287f;
                this->loading_effect = 0;
            }
        }

        if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, this->muzzle_effect.pool, this->muzzle_effect.slot,
                                    this->muzzle_effect.serial) == 0)
        {
            this->muzzle_effect.slot = -1;
            this->muzzle_effect.serial = -1;
            this->muzzle_effect.pool = -1;
            this->muzzle_effect.object = 0;
        }

        BattleEffect* muzzle_effect = this->muzzle_effect.object;

        if (is_other_object(muzzle_effect, 0) != 0)
        {
            muzzle_effect->is_fading = 1;
            muzzle_effect->fade_rate = 0.33333334f;
            this->muzzle_effect.object = 0;
        }
    }

    break;
    }

    s32 sound = beam_sound;

    if (sound >= 0)
    {
        func_00110920(D_1B65F8, sound, 0);
        beam_sound = -1;
    }

    Battle356E20Object2* trail_effect = this->trail_effect;

    if (trail_effect != 0)
    {
        trail_effect->unk1dd = 1;
        this->trail_effect = 0;
    }

    reset_enemy_plan_on_state_change(this, new_state, previous_state);
}

/**
 * @brief Look up the joints and the weapon node, and pick the weapon from the character id. It starts with normal ammunition.
 */
void BattleNortonActor::on_model_created()
{
    find_model_joints((Battle2A1390Object4*)this);
    muzzle_node = (s32)lib_find_named_entry((LibEntryManager*)model, (char*)D_3E3A30);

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
    default:
        weapon = 2;
        break;
    }

    ammunition = 0;
}
