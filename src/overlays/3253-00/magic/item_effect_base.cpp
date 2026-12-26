#include "overlays/3253-00/magic/item_effect_base.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_item_effects.h"
#include "overlays/3253-00/effects/base_polygon_object.h"
#include "overlays/3253-00/effects/effect_owner.h"
#include "overlays/3253-00/interface/effect_manager.h"

class BattleEffect;

struct Battle3772A0Object;
struct Battle3772A0Object2;
struct Battle377550Object2;
struct Battle377630Object;
class Battle377630Object3;
struct Battle377630Object4;
struct Battle377630Object5;
struct Battle377630Object6;
struct Battle3776F0Object;
class Battle3B31B0Object2;
class Battle3B3710Object4;
struct Battle3B3C00Object2;

extern u8 D_3DE340[];

float func_0043ACA0(void* object0, void* object1);

void func_0043AE80(void* object0, void* object1, float value2);

union Battle376C90Color
{
    u32 whole;
    struct
    {
        u8 blue;
        u8 green;
        u8 red;
        u8 alpha;
    } part;
};

struct Battle376C90Object2Base
{
    u8 unk00[0xD0];
};

struct Battle376C90Object2Based0
{
    u8 unkd0[216];
    float unk1a8;
    u8 unk1ac[0x30];
    u8 unk1e9;
    u8 unk1ea[0x33];
    u8 unk220[32];
    Battle376C90Color unk240;
    float unk244;
};

struct Battle376C90Object2 : public Battle376C90Object2Base, public Battle376C90Object2Based0
{
};

struct Battle376C90Object3
{
    u8 unk00[0x3EC];
    float unk3ec;
};

/**
 * @brief Update the item effect and fade the color and strength of its first emitter out between tick 33 and tick 54.
 * @param self Address of the effect.
 */
void update_fading_item_effect(s32 self)
{
    Battle376C90Object2* effect = (Battle376C90Object2*)self;
    func_003AE4E0((Battle3B3710Object4*)effect);

    if (g_battle->status->pause_flags == 0 && effect->unk1e9 == 0)
    {
        update_item_light((Battle377550Object3*)effect->unk220, (Battle377550Object4*)((Battle376C90Object2Based0*)effect));
    }

    if (g_battle->status->pause_flags == 0 && effect->unk1e9 == 0 && !(effect->unk1a8 < 33.0f))
    {
        float fade = (54.0f - effect->unk1a8) / 21.0f;
        fade = ee_max(fade, 0.0f);
        Battle376C90Color color = effect->unk240;
        color.part.red = (u32)((float)color.part.red * fade);
        color.part.green = (u32)((float)color.part.green * fade);
        color.part.blue = (u32)((float)color.part.blue * fade);
        Battle376C90Object3* emitter = (Battle376C90Object3*)get_effect_emitter(effect->unkd0, 0);

        if (emitter != 0)
        {
            FieldVec4A emitter_color;
            emitter_color.x = (float)((color.whole >> 16) & 0xFF);
            emitter_color.y = (float)((color.whole >> 8) & 0xFF);
            emitter_color.z = (float)color.part.blue;
            emitter_color.w = (float)((color.whole >> 24) & 0xFF);
            func_0043ACA0(emitter, &emitter_color);
            emitter->unk3ec = effect->unk244 * fade;
        }
    }
}

struct Battle376FF0Object2
{
    u8 unk00[0xD0];
    u8 unkd0[8];
    s32 unkd8;
    s32 unkdc;
    u8 unke0[0x150];
    s32 unk240;
    float unk244;
};

/**
 * @brief Start the item effect on an actor for 0.9 seconds and keep the color that will be faded.
 * @param self Item effect to work on.
 * @param model_data Model file.
 * @param actor Actor that receives the effect.
 * @param color Color of the first emitter.
 * @return One if the effect started, zero otherwise.
 */
s32 start_fading_item_effect(Battle376FF0Object2* self, void* model_data, void* actor, s32 color)
{
    if (!(start_item_effect_model_on_actor((Battle3772A0Object*)self, model_data, (Battle3772A0Object2*)actor) & 0xFF))
    {
        return 0;
    }

    self->unkd8 = 1;
    self->unkdc = 0x3F666666;
    self->unk240 = color;
    Battle376C90Object3* emitter = (Battle376C90Object3*)get_effect_emitter(self->unkd0, 0);

    if (emitter != 0)
    {
        self->unk244 = emitter->unk3ec;
    }

    return 1;
}

/**
 * @brief Start the item effect on an actor and let it end after 0.8 seconds.
 * @param self Item effect to work on.
 * @param model_data Model file.
 * @param actor Actor that receives the effect.
 * @return One if the effect started, zero otherwise.
 */
s32 start_timed_item_effect(BattleEffect* self, void* model_data, void* actor)
{
    if (!(start_item_effect_model_on_actor((Battle3772A0Object*)self, model_data, (Battle3772A0Object2*)actor) & 0xFF))
    {
        return 0;
    }

    self->part_count = 1;
    self->section_loop_count = 0x3F4CCCCD;
    return 1;
}

struct Battle3770D0Object2
{
    u8 unk00;
};

/**
 * @brief Update the item effect and let its light follow the first emitter until the effect fades.
 * @param self Item effect to work on.
 */
void update_item_effect(BattleItemEffect* self)
{
    func_003AD2A0((Battle3B2750Object11*)self);

    if (g_battle->status->pause_flags == 0)
    {
        void* links = self;
        Battle3770D0Object2* is_fading = (Battle3770D0Object2*)&self->is_fading;

        if (is_fading->unk00 == 0)
        {
            if (self != 0)
            {
                links = (BattleItemEffect*)((u8*)links + 0x290);
            }

            update_item_light((Battle377550Object3*)self->unk460, (Battle377550Object4*)links);
        }
    }
}

/** @brief Update the model of an item effect, and its light unless the effect is already fading. Nothing happens while the battle is paused. */
void BattleItemEffectModel::update()
{
    func_003AE4E0((Battle3B3710Object4*)this);

    if (g_battle->status->pause_flags == 0)
    {
        void* state = this;
        Battle3770D0Object2* target = (Battle3770D0Object2*)&is_fading;

        if (target->unk00 == 0)
        {
            if (this != 0)
            {
                state = (u8*)state + 0xD0;
            }

            update_item_light((Battle377550Object3*)unk460, (Battle377550Object4*)state);
        }
    }
}

struct Battle377190ObjectBase
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x220];
};

struct Battle377190ObjectBase290
{
    s32 unk290;
    s32 unk294;
    s32 unk298;
    s32 unk29c;
    u8 unk2a0[0x94];
    Battle377190Object2* unk334;
    Battle377190Object2* unk338;
    u8 unk33c[0x57];
    s8 unk39f;
    u8 unk3a0[0x1];
    s8 unk3a1;
    u8 unk3a2[0x3];
    s8 unk3a5;
    s8 unk3a6;
    u8 unk3a8[0xAD];
    s8 unk458;
    u8 unk459[0x7];
    u8 unk460[0x4];
};

struct Battle377190Object : public Battle377190ObjectBase, public Battle377190ObjectBase290
{
};

struct Battle377190Object2
{
    u8 unk00[0x60];
    FieldVec4A unk60;
};

/**
 * @brief Load an item effect and let it follow an actor.
 * @param self Item effect to work on.
 * @param model_data Model file.
 * @param animation_data Animation file.
 * @param actor Actor that receives the effect.
 * @return One if the effect started, zero otherwise.
 */
u8 start_item_effect_on_actor(Battle377190Object* self, void* model_data, s32 animation_data, Battle377190Object2* actor)
{
    s32 slot;
    self->unk334 = actor;
    self->unk338 = actor;
    FieldVec4A position = actor->unk60;
    self->unk60 = position;
    self->unk3a5 = 1;
    self->unk3a6 = 0;

    if (load_effect((Battle3B31B0Object2*)self, model_data, animation_data, 0, 0) == 0)
    {
        return 0;
    }

    slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, self, 1, 2);

    if (slot < 0)
    {
        return 0;
    }

    self->unk290 = 2;
    self->unk294 = slot;
    self->unk458 = 1;
    self->unk39f = 1;
    self->unk3a1 = 1;
    self->unk298 = 3;
    self->unk29c = 0;
    set_up_item_light((Battle377630Object4*)self->unk460, (Battle377630Object5*)(Battle377190ObjectBase290*)self);
    scale_item_effect_to_actor(self->unk460, (s32)(Battle377190ObjectBase290*)self, actor);
    return 1;
}

struct Battle3772A0ObjectBase
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x60];
};

struct Battle3772A0ObjectBased0
{
    s32 unkd0;
    s32 unkd4;
    u8 unkd8[0x9C];
    Battle3772A0Object2* unk174;
    Battle3772A0Object2* unk178;
    u8 unk17c[0x57];
    s8 unk1df;
    u8 unk1e0[0x1];
    s8 unk1e1;
    u8 unk1e2[0x3];
    s8 unk1e5;
    s8 unk1e6;
    u8 unk1e8[0x35];
    u8 unk220[0x4];
};

struct Battle3772A0Object : public Battle3772A0ObjectBase, public Battle3772A0ObjectBased0
{
};

struct Battle3772A0Object2
{
    u8 unk00[0x60];
    FieldVec4A unk60;
};

/**
 * @brief Load an item effect that has no animation file and let it follow an actor.
 * @param self Item effect to work on.
 * @param model_data Model file.
 * @param actor Actor that receives the effect.
 * @return One if the effect started, zero otherwise.
 */
u8 start_item_effect_model_on_actor(Battle3772A0Object* self, void* model_data, Battle3772A0Object2* actor)
{
    self->unk174 = actor;
    self->unk178 = actor;
    FieldVec4A position = actor->unk60;
    self->unk60 = position;
    self->unk1e5 = 1;
    self->unk1e6 = 0;

    if (load_model_effect((Battle3B3C00Object2*)self, model_data, 0, 0) == 0)
    {
        return 0;
    }

    s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, self, 1, 2);

    if (slot < 0)
    {
        return 0;
    }

    self->unkd0 = 2;
    self->unkd4 = slot;
    self->unk1df = 1;
    self->unk1e1 = 1;
    set_up_item_light((Battle377630Object4*)self->unk220, (Battle377630Object5*)(Battle3772A0ObjectBased0*)self);
    scale_item_effect_to_actor(self->unk220, (s32)(Battle3772A0ObjectBased0*)self, actor);
    return 1;
}

struct Battle3773A0Object2
{
    u8 unk00[0x18];
    u8 unk18;
};

struct Battle3773A0Object3
{
    u8 unk00[0x520];
    float unk520;

    float get_unk520() const
    {
        return unk520;
    }
};

struct Battle3773A0Object
{
    u8 unk0[0x24];
    float unk24;
    u8 unk28[0x1F8];
    FieldVec4A unk220;
    u8 unk230[0x40];
    FieldVec4A unk270;
    u8 unk280[0x60];
    FieldVec4A unk2e0;
    u8 unk2f0[0x108];
    float unk3f8;
    u8 unk3fc[0x84];
    u8 unk480;
};

/**
 * @brief Widen the first three emitters of an item effect to fit the actor. The scale stays between 0.5 and 2.5.
 * @param item_part Part with the flag that asks for the scaling.
 * @param links Address of the part that owns the emitters.
 * @param target_actor Actor that receives the effect.
 */
void scale_item_effect_to_actor(void* item_part, s32 links, void* target_actor)
{
    FieldVec4A spread;
    FieldVec4A size;
    Battle3773A0Object2* part = (Battle3773A0Object2*)item_part;
    Battle3773A0Object3* actor = (Battle3773A0Object3*)target_actor;

    if (part->unk18 != 0)
    {
        float scale = 0.023255814f * actor->get_unk520();
        scale = ee_max(scale, 0.5f);
        scale = ee_min(scale, 2.5f);
        s32 index = 0;

        while (index < 3)
        {
            Battle3773A0Object* emitter = (Battle3773A0Object*)get_effect_emitter((u8*)((void*)links), index & 0xFF);

            if (emitter != 0)
            {
                float shape_value = emitter->unk3f8;
                size = emitter->unk220;
                size.x *= scale;
                size.z *= scale;

                switch (emitter->unk480)
                {
                case 0:
                    break;
                case 3:
                    func_0043AF60(emitter, &size, shape_value);
                    break;
                case 7:
                    func_0043AEE0(emitter, &size, shape_value);
                    break;
                case 8:
                    func_0043AEC0(emitter, &size, shape_value);
                    break;
                case 9:
                    spread = emitter->unk2e0;
                    spread.x *= scale;
                    spread.z *= scale;
                    emitter->unk2e0 = spread;
                    func_0043AEA0(emitter, &size, shape_value);
                    break;
                case 10:
                    spread = emitter->unk2e0;
                    spread.x *= scale;
                    spread.z *= scale;
                    emitter->unk2e0 = spread;
                    func_0043AE80(emitter, &size, shape_value);
                    break;
                default:
                    func_115C20(189, D_3E81D0, 0x8000, 0, 0, 0, 0);
                    break;
                }
            }

            index++;
        }
    }
}

struct Battle377550Object3
{
    float unk00[4];
    float unk10;
    float unk14;
    u8 unk18[0x1];
    u8 unk19;
};

struct Battle377550Object
{
    u8 unk00[0xAAC];
    s32 unkaac;
};

struct Battle377550Object4
{
    u8 unk00[0x68];
    Battle377550Object2* unk68[1];
};

struct Battle377550Object2
{
    u8 unk00[0x22C];
    float unk22c;
};

/**
 * @brief Make the light of an item effect as strong as the animation of its first emitter is far.
 * @param self Strength and progress of the light.
 * @param links Part that owns the emitter and the light.
 */
void update_item_light(Battle377550Object3* self, Battle377550Object4* links)
{
    if (self->unk19 != 0 && get_effect_emitter((u8*)links, 0) != 0)
    {
        Battle377550Object* image_model = (Battle377550Object*)*(s32*)((u8*)get_effect_emitter((u8*)links, 0) + 0x3E4);
        s32 index = 0;

        while (index <= 0)
        {
            Battle377550Object2* light = links->unk68[index & 0xFF];

            if (light != 0 && image_model != 0)
            {

                float frame = image_model->unkaac;
                float progress = self->unk14 * frame;
                progress = ee_max(progress, 0.0f);
                float average = progress + self->unk10;
                average /= 2.0f;
                light->unk22c = progress * self->unk00[index];
                self->unk10 = progress;
            }

            index++;
        }
    }
}

struct Battle377630Object4
{
    float unk00;
    u8 unk04[0xC];
    s32 unk10;
    float unk14;
    u8 unk18[0x1];
    u8 unk19;
};

struct Battle377630Object5
{
    u8 unk00[0x68];
    Battle377630Object* unk68;
};

struct Battle377630Object
{
    u8 unk00[0x22C];
    float unk22c;
};

struct Battle377630Object2
{
    u8 unk00[0x3E4];
    Battle377630Object6* unk3e4;
};

struct Battle377630Object6
{
    u8 unk00[0xA80];
    Battle377630Object3* unka80;
};

class Battle377630Object3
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

    virtual s32 func_slot34();

    virtual s32 func_slot38();
};

/**
 * @brief Keep the strength of the light, turn the light off and work out how long the animation of the first emitter is.
 * @param self Strength and progress of the light.
 * @param links Part that owns the emitter and the light.
 */
void set_up_item_light(Battle377630Object4* self, Battle377630Object5* links)
{
    if (self->unk19 != 0)
    {
        Battle377630Object* light = links->unk68;

        if (light != 0)
        {
            self->unk00 = light->unk22c;
            light->unk22c = 0.0f;
            self->unk10 = 0;
        }

        Battle377630Object2* emitter = (Battle377630Object2*)get_effect_emitter((u8*)links, 0);

        if (emitter != 0)
        {
            Battle377630Object3* image = emitter->unk3e4->unka80;
            self->unk14 = 1.0f / (image->func_slot34() * image->func_slot38());
        }
    }
}

struct Battle3776F0Object3
{
    u32 unk00[1];
    s32 unk04;
};

struct Battle3776F0Object2
{
    u8 unk00[0x68];
    Battle3776F0Object* unk68;
};

struct Battle3776F0Object
{
    u8 unk00[0x220];
    float unk220;
    float unk224;
    float unk228;
};

/**
 * @brief Color the first two emitters and the light of an item effect. A color of zero is skipped.
 * @param self Not used.
 * @param owner Effect that owns the emitters.
 * @param first_color Color of the first emitter and of the light.
 * @param second_color Color of the second emitter.
 * @param has_base_color Nonzero to set the emitters with a second fixed color.
 */
void set_item_effect_colors(void* self, Battle3776F0Object2* owner, u32 first_color, void* second_color, u32 has_base_color)
{
    Battle3776F0Object3 colors;
    FieldVec4A color;
    colors.unk04 = (s32)second_color;
    *(u32*)((u8*)&colors) = first_color;

    for (s32 i = 0; i < 2; i++)
    {
        void* emitter = (void*)get_effect_emitter((u8*)owner, i & 0xFF);

        if (emitter != 0)
        {
            u32 state7 = *(u32*)((u8*)&colors + i * 4);

            if (state7 != 0)
            {
                s32 state4 = (state7 >> 0x10) & 0xFF;
                float scale = (float)(u32)state4;
                color.x = scale;
                s32 state5 = (*(u32*)((u8*)&colors + i * 4) >> 8) & 0xFF;
                float scale2 = (float)(u32)state5;
                color.y = scale2;
                u8 state8 = *(u32*)((u8*)&colors + i * 4);
                float scale3 = (float)(u32)state8;
                color.z = scale3;
                s32 state6 = (*(u32*)((u8*)&colors + i * 4) >> 0x18) & 0xFF;
                float scale4 = (float)(u32)state6;
                color.w = scale4;

                if (has_base_color != 0)
                {
                    func_0043AC80(emitter, (unsigned __int128*)&color, (unsigned __int128*)D_3DE340);
                }
                else
                {
                    func_0043ACA0(emitter, (unsigned __int128*)&color);
                }
            }
        }
    }

    if (first_color != 0)
    {
        Battle3776F0Object* light = owner->unk68;
        s32 red = (first_color >> 0x10) & 0xFF;
        s32 green = (first_color >> 8) & 0xFF;
        s32 blue = first_color & 0xFF;

        if (light != 0)
        {
            float scale5 = (float)(u32)red;
            light->unk220 = scale5 / 255.0f;
            float scale6 = (float)(u32)green;
            light->unk224 = scale6 / 255.0f;
            float scale7 = (float)(u32)blue;
            light->unk228 = scale7 / 255.0f;
        }
    }
}

struct Battle3779B0Object
{
    void* unk00;
};

/**
 * @brief Free the index of the file with the item effects.
 * @param self Item effect player.
 */
void release_item_effect_data(Battle3779B0Object* self)
{
    operator delete(self->unk00);
    self->unk00 = 0;
}
