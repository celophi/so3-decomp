#include "overlays/3253-00/magic/silence.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_sequencer.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_records.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/effects/base_polygon_object.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/effects/effect_owner.h"
#include "overlays/3253-00/interface/effect_manager.h"
#include "overlays/3253-00/magic/magic_start_effect.h"
#include "overlays/3253-00/system/battle_setup.h"

struct Battle381180Object;

struct Battle381180Object2
{
    u8 unk00[0xEB];
    s8 unkeb;
    u8 unkec[0x1A4];
    u8 unk290[212];
    float unk364;
    float unk368;
    u8 unk36c[0x25];
    s8 unk39d;
    u8 unk39e[0xBE];
    Battle381180Object* unk460;
};

struct Battle381180Object
{
    u8 unk00[0x28C];
    s32 unk28c;

    s32 get_unk28c() const
    {
        return unk28c;
    }
};

/**
 * @brief Fade the wave filter out over 28 ticks and finish once the particles are gone. A filter that is past tick 71 is left alone.
 * @param self Effect to work on.
 */
void fade_out_silence(Battle381180Object2* self)
{
    if (self->unk368 < 71.0f)
    {
        self->unk368 = 0.0f;
        self->unk364 += D_1B66B4;
        float opacity = 1.0f - 0.035714287f * self->unk364;
        opacity = ee_max(opacity, 0.0f);
        Battle381180Object* wave_filter = self->unk460;
        s32 alpha = (s32)(128.0f * opacity) << 0x18;
        wave_filter->unk28c = (wave_filter->unk28c & 0xFFFFFF) | alpha;

        if (opacity <= 0.5f)
        {
            stop_effect_emitters(self->unk290);

            if (opacity <= 0.0f)
            {
                self->unkeb = 0;

                if (!has_live_particles((Battle3B5CC0Object7*)self->unk290))
                {
                    self->unk39d = 1;
                }
            }
        }
    }
}

class BattleActor;
class BattleEffect;

class Battle3812C0Object2;

extern const u8 D_3E8480[];

/** @brief Find the wave filter in the model of the effect. */
void BattleSilenceEffect::on_model_created()
{
    wave_filter = func_4A0B70((u32)model, D_3E8480);
}

class Battle3812C0Object2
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

    virtual void func_slot60(s32 value0);

    u8 unk04[0x5D];
    u8 unk61;
    u8 unk62[0x3A];
    float unk9c;
    u8 unka0[0xC];
    float unkac;
    u8 unkb0[0xC];
    float unkbc;
};

/** @brief Keep the effect at the head of its target and finish it when its animation and particles are over. */
void BattleSilenceEffect::update()
{
    FieldVec4A position;
    FieldVec4A fallback_position;
    u8 pause_mask = unk2a4;
    BattleStatus* status = g_battle->status;

    if (has_missing_bits(status->pause_flags, pause_mask) || status->phase >= 9)
    {
        return;
    }

    BattleActor* actor = (BattleActor*)this->target;
    Battle3812C0Object2* node = (Battle3812C0Object2*)actor->head_joint;

    if (node != 0)
    {
        if (node->unk61 == 0)
        {
            node->func_slot60((s32)status);
        }

        position.x = node->unk9c;
        position.y = node->unkac;
        position.z = node->unkbc;
        position.w = 1.0f;
        this->position = position;
    }
    else
    {
        fallback_position = actor->position;
        fallback_position.y -= 0.85f * ((BattleActor*)this->target)->height;
        this->position = fallback_position;
    }

    if (battle_part_is_finished(&part_set))
    {
        if ((bool)!has_live_particles((Battle3B5CC0Object7*)&unk290))
        {
            is_finished = 1;
        }
    }
    else
    {
        func_003AD2A0((Battle3B2750Object11*)this);

        if (battle_part_is_finished(&part_set))
        {
            stop_effect_emitters(&unk290);
        }
    }

    timer += g_frame_ticks;
}

/**
 * @brief Load the effect.
 * @param effect Effect to work on.
 * @param model_data Model file.
 * @param animation_data Animation file.
 * @param shape_data Hit shape file, or zero.
 * @param owns_shape_data Nonzero if the effect frees the hit shape.
 * @return One if the effect was loaded, zero otherwise.
 */
s32 load_silence(void* effect, s32 model_data, s32 animation_data, s32 shape_data, s32 owns_shape_data)
{
    return load_effect((Battle3B31B0Object2*)effect, (void*)model_data, animation_data, shape_data, owns_shape_data) != 0;
}

/** @brief Destroy the object. */
BattleSilenceEffect::~BattleSilenceEffect()
{
}

/**
 * @brief Start the effect of Silence on every target and apply the spell to it.
 * @param self Spell script.
 */
void create_silence_effects(BattleMagicScript* self)
{
    for (s32 index = 0; index < self->target_count; index++)
    {
        BattleActorBody* target_actor = (BattleActorBody*)self->targets[index];
        BattleSilenceEffect* effect = new (128, D_3E8490) BattleSilenceEffect;

        if (effect != 0)
        {
            effect->target = target_actor;
            effect->unk338 = self->caster;
            static_cast<BattleEffectOwner&>(*effect).link_owner();
            effect->attack_kind = 0;
            effect->attack_index = 0x19;
            bool has_failed = 1;

            if (effect->load((void*)battle_get_indexed_entry(&self->data, (s32)0), battle_get_indexed_entry(&self->data, (s32)1), 0, 0) & 0xFF)
            {
                s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, effect, 1, 2);

                if (slot >= 0)
                {
                    self->effects[index].slot = slot;
                    has_failed = 0;
                    self->effects[index].pool = 2;
                }
            }

            if (has_failed)
            {
                effect->destroy();
                effect = 0;
                func_0013DAA0(0);
            }
        }

        self->effects[index].effect = effect;

        if (effect == 0)
        {
            battle_show_debug_text(new (152, D_3E8490) BattleDebugText, D_3E84A0);
        }

        FieldVec4A hit_position = target_actor->position;
        hit_position.y -= 0.75f * target_actor->height;
        battle_apply_attack_hit((void*)self->caster, target_actor, &hit_position, 0, 0x19, 0, 0x100, 0, 0);
    }

    self->sequencer = (BattleSequencer*)(int)battle_start_sequencer(self->caster, (void*)battle_get_indexed_entry(&self->data, (s32)2));

    if (self->sequencer == 0)
    {
        battle_show_debug_text(new (164, D_3E8490) BattleDebugText, D_3E84C0);
    }
}

/**
 * @brief Run the spell Silence. It ends when the effects of all targets are over; the caster is free after 60 ticks.
 * @param self Spell script.
 */
void update_silence_spell(BattleMagicScript* self)
{
    if (g_battle->status->pause_flags == 0)
    {
        switch (self->step)
        {
        case 0:
            create_magic_start_rings(self, 1.0f);
            create_silence_effects(self);
            self->step = 1;
            break;
        case 1:
            s32 all_finished = 1;
            all_finished &= 0xFF;

            for (s32 index = 0; index < self->target_count; index++)
            {
                BattleEffect* effect = self->effects[index].effect;

                if (effect != 0)
                {
                    if (effect->is_finished != 0)
                    {
                        battle_remove_effect((Battle2440D0Object3*)g_battle->app->effects, self->effects[index].pool, self->effects[index].slot);
                        self->effects[index].effect = 0;
                    }
                    else
                    {
                        all_finished = 0;
                    }
                }
            }

            if (all_finished != 0)
            {
                self->step = 2;
            }

            break;
        case 2:
            if (self->unkd6_bits.overrides_silent_hit != 0)
            {
                self->unkd6_bits.slows_in_air = 1;
                self->file_index = 0;
                self->unkd6_bits.ignores_invincibility = 0;
            }

            break;
        default:
            self->step = 2;
            break;
        }

        if (self->unkd6_bits.overrides_silent_hit == 0)
        {
            float time = self->timer;
            time += g_frame_ticks;

            if (!(time < 60.0f))
            {
                self->unkd6_bits.overrides_silent_hit = 1;
            }

            self->timer = time;
        }
    }
}
