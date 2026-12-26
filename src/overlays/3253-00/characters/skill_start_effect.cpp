#include "overlays/3253-00/characters/skill_start_effect.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3253-00/effects/change_clut_object.h"
#include "overlays/3253-00/effects/held_sparks_effect.h"
#include "overlays/3253-00/interface/effect_manager.h"

class Battle27AFB0Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual s32 func_slot1C(s32 value0);

    u8 unk04[0x10];
    s32 unk14;
    s32 unk18;
    u8 unk1c[0xC];
    Battle27AFB0Object2* unk28;
    u8 unk2c[0x4];
    u8 unk30[1];
};

struct Battle27AFB0Object2Base
{
    u8 unk00[0xC];
};

class Battle27AFB0Object2 : public Battle27AFB0Object2Base
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10(s32 value0);
};

struct Battle27AFB0Object3
{
    FieldVec4A unk00;
    FieldVec4A unk10;
    FieldVec4A unk20;
    s32 unk30;
    s32 unk34;
    s32 unk38;
    float unk3c;
    float unk40;
    u8 unk44[0x4];
    float unk48;
    float unk4c;
    float unk50;
    float unk54;
    s32 unk58;
    s32 unk5c;
    s32 unk60;
    float unk64;
    float unk68;
    float unk6c;
    float unk70;
    s32 unk74;
    s32 unk78;
    s32 unk7c;
};

/**
 * @brief Create the lines of light around a character that starts an ability, and play their sound.
 * @param self Character.
 */
void create_skill_start_effect(BattlePlayerActor* self)
{
    Battle27AFB0Object* effect;
    bool has_failed;
    Battle27AFB0Object3* settings;
    effect = (Battle27AFB0Object*)operator new(0xB0, 43, D_3E1730);

    if (effect != 0)
    {
        effect = (Battle27AFB0Object*)func_003A5DC0((Battle3AB000Object2*)effect);
    }

    if (effect != 0)
    {
        Battle27AFB0Object2* emitter = effect->unk28;
        has_failed = 1;

        if (emitter != 0)
        {
            emitter->func_slot10((s32)effect->unk30);
            settings = (Battle27AFB0Object3*)effect->unk30;
        }
        else
        {
            settings = 0;
        }

        if (settings != 0)
        {
            FieldVec4A position = self->position;
            position.y -= 0.5f * self->height;
            settings->unk00 = position;
            settings->unk10.x = 96.0f;
            settings->unk10.y = 96.0f;
            settings->unk10.z = 255.0f;
            settings->unk10.w = 128.0f;
            settings->unk20 = settings->unk10;
            settings->unk38 = 3;
            settings->unk3c = 24.0f;
            settings->unk40 = 12.0f;
            settings->unk48 = 500.0f + self->radius;
            get_effect_texture(g_battle->app->clut_changer);
            settings->unk30 = get_effect_texture(g_battle->app->clut_changer);
            settings->unk34 = 30;
            settings->unk4c = 4000.0f;
            settings->unk50 = 8000.0f;
            settings->unk54 = 0.25f;
            settings->unk58 = 1;
            settings->unk5c = 0x3E99999A;
            settings->unk60 = 290;
            settings->unk64 = 6.0f;
            settings->unk68 = 6.0f;
            settings->unk6c = 0.5f;
            settings->unk70 = -120.0f;
            settings->unk74 = 0xC4BB8000;
            settings->unk78 = 30;
            settings->unk7c = 2;

            if (effect->func_slot1C(30) != 0)
            {
                s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, effect, 1, 2);

                if (slot >= 0)
                {
                    has_failed = 0;
                    effect->unk14 = 2;
                    effect->unk18 = slot;
                }
            }
        }

        if (has_failed)
        {
            effect->func_slot10();
            effect = 0;
            FlushCache(0);
        }
    }

    if (effect == 0)
    {
        battle_show_debug_text(new (92, D_3E1730) BattleDebugText, D_3E1750);
    }

    resident_sound_play_at(g_sound, 0x1F3, self->sound_emitter, 0, 0, 0x7F, 0);
}
