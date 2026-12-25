#include "overlays/3454-00/characters/boss_dying_effect.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_records.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_item_effects.h"
#include "overlays/3454-00/characters/base_polygon.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/frame_filter.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/effect_owner.h"
#include "overlays/3454-00/interface/camera_motion.h"
#include "overlays/3454-00/magic/item_effect_base.h"
#include "overlays/3454-00/system/battle_setup.h"

struct Battle26E1D0Object2
{
    Battle26E1D0Object5* unk00;
    Battle26E1D0Object6* unk04;
    s32 unk08;
    Battle26E1D0Object7* unk0c;
    s32 unk10;
};

struct Battle26E1D0Object5
{
    u8 unk00[0x50];
    s32 unk50;

    s32 get_unk50() const
    {
    return unk50;
    }

    u8 unk54[0x1C];
    FieldVec4A unk70;
};

struct Battle26E1D0Object3
{
    FieldVec4A unk00;
};

class Battle26E1D0Object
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

struct Battle26E1D0Object6
{
    Battle26E1D0Object8* unk00[1];
};

struct Battle26E1D0Object8
{
    u8 unk00[0x3E4];
    Battle26E1D0Object4* unk3e4;
};

class Battle26E1D0Object4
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

struct Battle26E1D0Object7
{
    Battle26E1D0Object9* unk00[1];
};

class Battle26E1D0Object9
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

    virtual void func_slot44(void* value0);
};

s32 func_00473940(void* object0, const char* name);

/**
 * @brief Multiply x, y and z of a vector by another one.
 * @param v Vector to change; w is kept.
 * @param s Factors.
 */
static inline void multiply_xyz(FieldVec4A* v, const FieldVec4A* s)
{
    v->x *= s->x;
    v->y *= s->y;
    v->z *= s->z;
}

/**
 * @brief Scale the model of a dying boss, and fade its parts and emitters along with it.
 * @param self Lists of the model's emitters and eyes.
 * @param model_scale New scale.
 */
void scale_dying_model(Battle26E1D0Object2* self, Battle26E1D0Object3* model_scale)
{
    float width;
    float emitter_width;
    Battle26E1D0Object* part;
    s32 j;
    s32 model;
    s32 i;
    Battle26E1D0Object4* emitter_model;
    FieldVec4A color;
    FieldVec4A emitter_color;
    FieldVec4A eye_scale;
    FieldVec4A scale_copy;
    FieldVec4A scale_copy2;
    FieldVec4A squared_scale;
    self->unk00->unk70 = model_scale->unk00;
    model = self->unk00->get_unk50();
    part = (Battle26E1D0Object*)func_00473940((void*)model, 0);

    while (part != 0)
    {
        color = part->unk570;
        width = model_scale->unk00.x;
        color.w = width * width;
        part->unk570 = color;
        part->func_slot8C();
        part = (Battle26E1D0Object*)lib_find_next_renderable_entry((LibEntryManager*)model, part);
    }

    for (j = 0; j < self->unk08; j++)
    {
        emitter_model = self->unk04->unk00[j]->unk3e4;
        emitter_color = emitter_model->unk570;
        emitter_width = model_scale->unk00.x;
        emitter_color.w = emitter_width * emitter_width;
        emitter_model->unk570 = emitter_color;
        emitter_model->func_slot8C();
    }

    squared_scale = model_scale->unk00;
    multiply_xyz(&squared_scale, &model_scale->unk00);
    scale_copy2 = squared_scale;
    eye_scale = squared_scale;
    scale_copy = squared_scale;

    for (i = 0; i < self->unk10; i++)
    {
        self->unk0c->unk00[i]->func_slot44(&eye_scale);
    }
}

struct Battle26E380Object2
{
    Battle26E380Object3* unk00;
    Battle26E380Object* unk04;
    s32 unk08;
};

struct Battle26E380Object
{
    s32 unk00[1];
};

struct Battle26E380Object3
{
    u8 unk00[0x50];
    s32 unk50;
};

/**
 * @brief List the particle emitters of a dying boss.
 * @param self Receives the list.
 * @return 1 on success, 0 without memory.
 */
s32 collect_model_emitters(Battle26E380Object2* self)
{
    self->unk04 = (Battle26E380Object*)operator new[](0x30, 0);

    if (self->unk04 == 0)
    {
        return 0;
    }

    self->unk08 = 0;
    void* model = (void*)self->unk00->unk50;
    void* emitter = ((LibScene*)model)->func_00473040(0);
    s32 count = 0;

    if (emitter != 0)
    {
    loop_4:
        count++;

        if (count < 0xD)
        {
            self->unk04->unk00[self->unk08] = (s32)emitter;
            self->unk08++;
            emitter = ((LibScene*)model)->func_00472DA0(emitter);

            if (emitter != 0)
            {
                goto loop_4;
            }
        }
    }

    return 1;
}

struct Battle26E450Object6
{
    Battle26E450Object5* unk00;
    u8 unk04[0x8];
    Battle26E450Object4* unk0c;
    s32 unk10;
};

struct Battle26E450Object5
{
    u8 unk00[0x50];
    Battle26E450Object* unk50;
    u8 unk54[0xB30];
    Battle26E450Object7* unkb84;
};

struct Battle26E450Object
{
    u8 unk00[0x18];
    Battle26E450Object2* unk18;
    u8 unk1c[0x4];
    Battle26E450Object8* unk20;
};

struct Battle26E450Object8
{
    u8 unk00[0x4];
    s32 unk04;
};

struct Battle26E450Object2
{
    u8 unk00;
    u8 unk01[0x7];
    Battle26E450Object3* unk08;
    u8 unk0c[4];
};

struct Battle26E450Object3
{
    u8 unk00[0x20C];
    u16 unk20c;
};

struct Battle26E450Object4
{
    s32 unk00[1];
};

struct Battle26E450Object7
{
    s16 unk00;
};

s32 func_00473940(void* object0, const char* name);

/**
 * @brief Collect the parts of a boss that have to shrink with its model.
 * @param self Receives the boss and the lists.
 * @param actor Dying boss.
 * @return 1 on success, 0 without memory.
 */
s32 prepare_dying_model(Battle26E450Object6* self, Battle26E450Object5* actor)
{
    bool is_ready;
    self->unk00 = actor;
    Battle26E450Object* model = actor->unk50;
    s32 entry_count = model->unk20->unk04;
    s32 index = 0;

    if (0 < entry_count)
    {
        do
        {
            Battle26E450Object2* entry = &model->unk18[index];

            if (entry->unk00 == 0)
            {
                Battle26E450Object3* part = entry->unk08;
                u16 flags = part->unk20c;

                if (!(flags & 0x1C0))
                {
                    part->unk20c = flags | 0x1C0;
                }
            }

            index++;
        } while (index < entry_count);
    }

    if (collect_model_emitters((Battle26E380Object2*)self) == 0)
    {
        return 0;
    }

    self->unk0c = (Battle26E450Object4*)operator new[](4, 0);

    if (self->unk0c == 0)
    {
        is_ready = 0;
    }
    else
    {
        self->unk10 = 0;
        Battle26E450Object5* boss = self->unk00;
        s16 enemy_kind = boss->unkb84->unk00;

        switch (enemy_kind)
        {
        case 0x55:
        case 0x1DE:
        case 0x1DF:
        case 480:
        case 0x1E1:
            self->unk0c->unk00[self->unk10] = func_00473940(boss->unk50, (const char*)D_3DFEA0);
            s32 eye_count = self->unk10;

            if (self->unk0c->unk00[eye_count] != 0)
            {
                self->unk10 = eye_count + 1;
            }

            break;
        }

        is_ready = 1;
    }

    if (!is_ready)
    {
        return 0;
    }

    return 1;
}

struct Battle26E5D0List
{
    u8 unk00[0x14];
    Battle26E5D0Object4* unk14[0x24];
};

struct Battle26E5D0Object6
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x78];
    s8 unke8;
    s8 unke9;
    u8 unkea[0x2];
    s8 unkec;
    u8 unked[0x1A3];
    u8 unk290[281];
    u8 unk3a9;
    u8 unk3aa[0xD6];
    BattleActor* unk480;
    u8 unk484[24];
    Battle26E5D0Object2* unk49c;
    u8 unk4a0;
    u8 unk4a1;
    u8 unk4a2;
    u8 unk4a3;
    u8 unk4a4;
    u8 unk4a5[0x3];
    float unk4a8;
    Battle2631D0Object3* unk4ac;
    Battle26E5D0Object4* unk4b0;
};

struct Battle26E5D0Object2
{
    u8 unk00[0x120];
    s8 unk120;
};

class Battle26E5D0Object3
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

    virtual s32 func_slot9C(s32 value0);
};

class Battle26E5D0Object4
{
public:
    u8 unk00[0x8];
    BattleActor* unk08;
    u8 unk0c[0x4];
    s32 unk10;
    u8 unk14[0x1EC];

    virtual void func_slot08();

    virtual float func_slot0C(s32 value0);
};

void set_model_render_mode(Battle270480Object4* self, u8 value);

void* func_00100AC0(s32 value0, s32 value1);

/**
 * @brief Put an object into the first free entry of a list.
 * @param list List.
 * @param object Object.
 * @return True when there was a free entry.
 */
static inline bool add_to_list(Battle26E5D0List* list, Battle26E5D0Object4* object)
{
    if (object == 0)
    {
        return false;
    }

    Battle26E5D0Object4** entry = list->unk14;

    for (s32 i = 0; i < 0x24; i++, entry++)
    {
        if (*entry == 0)
        {
            object->unk10 = i;
            *entry = object;
            return true;
        }
    }

    return false;
}

/**
 * @brief Set the owner of an object.
 * @param object Object to change.
 * @param owner New owner.
 */
static inline void set_owner(Battle26E5D0Object4* object, BattleActor* owner)
{
    object->unk08 = owner;
}

/**
 * @brief Tint the scene for a while.
 * @param scene Scene effect.
 * @param x First component of the tint.
 * @param y Second component of the tint.
 * @param z Third component of the tint.
 */
static inline void tint_scene(void* scene, float x, float y, float z)
{
    FieldVec4A tint;
    tint.x = x;
    tint.y = y;
    tint.z = z;
    tint.w = 1.0f;
    start_battle_camera_shake_at(scene, &tint, 0, 70.0f, 1.0f);
}

/**
 * @brief Follow the dying boss with the effect and, once started, shrink the boss until it is gone.
 *
 * The start shakes the camera, plays the sequencer of the effect and lays a filter over the screen.
 *
 */
void BattleBossDyingEffect::update()
{
    Battle26E5D0Object6* self = (Battle26E5D0Object6*)this;
    FieldVec4A position;
    FieldVec4A shrink_scale;
    FieldVec4A normal_scale;

    if (self->unk4a3 != 0 && self->unk4a4 != 0)
    {
        release_effect((BattleModelSettingsData*)self->unk290);
        return;
    }

    update_item_effect((BattleItemEffect*)self);

    if (g_battle->status->pause_flags == 0 && self->unk3a9 == 0)
    {
        position = self->unk480->position;
        position.y = get_ground_height(&position);
        self->unk60 = position;

        if (self->unk4a1 == 0 && self->unk4a0 != 0)
        {
            self->unke8 = 0;
            self->unke9 = 0;
            self->unkec = 0;

            if (self->unk4a2 != 0)
            {
                self->unk4a8 = 100.0f;
            }

            self->unk4a1 = 1;
            set_model_render_mode((Battle270480Object4*)self->unk480, 2);

            if (get_dying_effect_kind(self->unk480) == 4)
            {
                tint_scene(g_battle->app->camera, 5.0f, 40.0f, 15.0f);
                Battle26E5D0Object2* noise_filter = self->unk49c;

                if (noise_filter != 0)
                {
                    noise_filter->unk120 = 1;
                }
            }

            void* memory = func_00100AC0(0x120, 0);

            if (memory != 0)
            {
                memory = construct_frame_filter((Battle26E060Object*)memory);
            }

            Battle26E5D0Object3* screen_filter = (Battle26E5D0Object3*)memory;

            if (screen_filter != 0)
            {
                if (screen_filter->func_slot9C((s32)g_battle->app->display) == 0)
                {
                    if (screen_filter != 0)
                    {
                        screen_filter->func_slot08(1);
                    }
                }
            }

            Battle26E5D0Object4* new_sequencer = (Battle26E5D0Object4*)func_00100AC0(0x204, 0);

            if (0 != new_sequencer)
            {
                *(s32*)((u8*)new_sequencer + 0x200) = (s32)D_15EF20;
                clear_sequencer((Battle263400Object4*)new_sequencer);
            }

            self->unk4b0 = new_sequencer;
            Battle26E5D0Object4* sequencer = self->unk4b0;

            if (sequencer != 0)
            {
                set_sequencer_data((Battle2631D0Object2*)sequencer, self->unk4ac);
                set_owner(self->unk4b0, self->unk480);

                if (!add_to_list((Battle26E5D0List*)g_battle->app->sequencers, self->unk4b0))
                {
                    if (self->unk4b0 != 0)
                    {
                        self->unk4b0->func_slot0C(1);
                    }

                    self->unk4b0 = 0;
                }
            }
        }

        if (self->unk4a1 != 0)
        {
            if (!(self->unk4a8 < 0.0f))
            {
                self->unk4a8 -= D_1B6688;
                float width = ee_max_tied(0.01f * self->unk4a8, 0.08f);
                shrink_scale.x = shrink_scale.z = width;
                shrink_scale.y = 1.0f + 0.5f * (1.0f - width);
                shrink_scale.w = 1.0f;
                scale_dying_model((Battle26E1D0Object2*)self->unk484, (Battle26E1D0Object3*)&shrink_scale);
                return;
            }

            normal_scale.x = 1.0f;
            normal_scale.y = 1.0f;
            normal_scale.z = 1.0f;
            normal_scale.w = 1.0f;
            scale_dying_model((Battle26E1D0Object2*)self->unk484, (Battle26E1D0Object3*)&normal_scale);
            set_model_render_mode((Battle270480Object4*)self->unk480, 0);
            battle_effect_body_set_visible(self->unk480, 0);
        }
    }
}

struct Battle26E960Object2
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x7C];
    s8 unkec;
    u8 unked[0x2B8];
    s8 unk3a5;
    s8 unk3a6;
    s8 unk3a7;
    u8 unk3a8[0xD0];
    s8 unk478;
    s8 unk479;
    u8 unk47a[0x6];
    Battle26E960Object3* unk480;
    u8 unk484[20];
    s32 unk498;
    Battle26E960Object* unk49c;
    u8 unk4a0[0xC];
    s32 unk4ac;
};

struct Battle26E960Object3
{
    u8 unk00[0x60];
    FieldVec4A unk60;
};

class Battle26E960Object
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

    virtual s32 func_slotA0(s32 value0, s32 value1);

    u8 unk04[0x8C];
    s32 unk90;
    u8 unk94[0x18];
    s32 unkac;
    u8 unkb0[0x70];
    s8 unk120;
    u8 unk121[0x13];
    s32 unk134;
    s32 unk138;
};

struct Battle26E960ObjectLayout
{
    s32 unk00;
    u8 unk04[0x8C];
    s32 unk90;
    u8 unk94[0x18];
    s32 unkac;
    u8 unkb0[0x70];
    s8 unk120;
    u8 unk121[0x13];
    s32 unk134;
    s32 unk138;
    u8 unk13c[0x4];
};

struct Battle26E960ObjectLayoutInit : Battle26E960ObjectLayout
{
    Battle26E960ObjectLayoutInit()
    {
    construct_frame_filter((Battle26E060Object*)this);
    }

    ~Battle26E960ObjectLayoutInit();
};

struct Battle26E960ObjectLayoutMade : Battle26E960ObjectLayoutInit
{
    Battle26E960ObjectLayoutMade()
    {
    unk00 = (s32)D_15F3E0;
    unk90 = (s32)D_15F454;
    unkac = (s32)D_15F464;
    unk120 = 0;
    unk134 = 0;
    unk138 = 0;
    }
};

/**
 * @brief Create the dying effect at a boss.
 * @param self Dying effect.
 * @param boss Dying boss.
 * @param file Effect file.
 * @return 1 on success, otherwise 0.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
s32 set_up_boss_dying_effect(Battle26E960Object2* self, Battle26E960Object3* boss, void* file)
{
    void* model;
    s32 motion;
    self->unk480 = boss;
    self->unk498 = (s32)file;
    self->unk478 = 0;
    self->unk479 = 0;
    void* archive = operator new(8, 0);

    if (!!archive)
    {
        set_indexed_data((CachedDescriptorF2520*)archive, (BattleIndexedDataBlock*)file);
    }

    if (archive == 0)
    {
        return 0;
    }

    model = (void*)battle_get_indexed_entry((BattleIndexedData*)archive, 0);
    motion = battle_get_indexed_entry((BattleIndexedData*)archive, 1);
    s32 noise_file = battle_get_indexed_entry((BattleIndexedData*)archive, 2);
    operator delete(archive);

    if (start_item_effect_on_actor((Battle377190Object*)self, model, motion, (Battle377190Object2*)boss) == 0)
    {
        return 0;
    }

    if (prepare_dying_model((Battle26E450Object6*)self->unk484, (Battle26E450Object5*)boss) == 0)
    {
        return 0;
    }

    FieldVec4A position = boss->unk60;
    position.y = get_ground_height(&position);
    self->unk60 = position;
    self->unk3a5 = 0;
    self->unk3a6 = 0;
    self->unk3a7 = 0;
    archive = g_battle->status->common_models;

    if (get_dying_effect_kind((BattleActor*)self->unk480) == 4)
    {
        Battle26E960Object* new_filter = (Battle26E960Object*)new (0) Battle26E960ObjectLayoutMade;

        self->unk49c = new_filter;
        Battle26E960Object* filter = self->unk49c;

        if (filter != 0 && filter->func_slotA0((s32)g_battle->app->display, noise_file) == 0)
        {
            Battle26E960Object* failed_filter = self->unk49c;

            if (failed_filter != 0)
            {
                failed_filter->func_slot08(1);
            }

            self->unk49c = 0;
        }

        self->unk4ac = battle_get_indexed_entry((BattleIndexedData*)archive, 2);
    }
    else
    {
        self->unk4ac = battle_get_indexed_entry((BattleIndexedData*)archive, 1);
    }

    loop_motion_section((BattleActor*)self, 0x270F, 1, 1, 0);
    self->unkec = 1;
    return 1;
}

struct Battle26EBB0Object
{
    s32 unk00;
    u8 unk04[0x8C];
    s32 unk90;
    u8 unk94[0x18];
    s32 unkac;
};

/**
 * @brief Destroy the disturbed picture of a dying boss.
 * @param self Screen filter, or null.
 * @param should_free Positive to free the filter as well.
 * @return The filter.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* destroy_dying_noise(Battle26EBB0Object* self, s16 should_free)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_15F3E0;
        self->unk90 = (s32)D_15F454;
        self->unkac = (s32)D_15F464;
        func_0026DD20((Battle26DD20Object2*)self, 0);

        if (should_free > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

/**
 * @brief Choose the dying effect for a boss by its enemy kind, or by its radius.
 * @param self Dying boss.
 * @return Number of the effect file, 0 for the largest boss to 3 for the smallest, or 4 for the effect with noise.
 */
s32 get_dying_effect_kind(BattleActor* self)
{
    s32 enemy_kind;
    float radius;
    s32 size_kind;
    enemy_kind = self->record->character_id;
    radius = self->radius;

    switch (enemy_kind)
    {
    case 0x205:
        return 4;
    case 0x17:
    case 210:
    case 0xD3:
    case 0xD4:
    case 0xD5:
    case 0x23:
    case 0x10A:
    case 0x10B:
    case 0x10C:
    case 0x10D:
        return 3;
    case 0x53:
    case 470:
    case 0x1D7:
    case 0x1D8:
    case 0x1D9:
    case 0x56:
    case 0x1E2:
    case 0x1E3:
    case 0x1E4:
    case 0x1E5:
    case 0x1A:
    case 0xDE:
    case 0xDF:
    case 0xE0:
    case 0xE1:
        return 1;
    default:
        if (!(radius <= 210.0f))
        {
            return 0;
        }

        if (!(radius <= 140.0f))
        {
            return 1;
        }

        if (radius > 66.0f)
        {
            size_kind = 2;
        }
        else
        {
            size_kind = 3;
        }

        return size_kind;
    }
}
