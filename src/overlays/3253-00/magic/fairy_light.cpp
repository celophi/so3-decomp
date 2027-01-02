#include "overlays/3253-00/magic/fairy_light.h"
#include "overlays/3253-00/system/Init.h"
#include "overlays/3253-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3253-00/interface/inline_methods.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/lib/quaternion.h"

class BattleEffect;

class BattleEnemyActor;

class Battle38EF70Object7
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

    virtual void func_slot94();
};

struct Battle38EF70ObjectBase
{
    u8 unk00[0x18];
};

class Battle38EF70Object : public Battle38EF70ObjectBase
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();
};

struct Battle38EF70Object3
{
    u8 unk00[0x820];
    u8 unk820[308];
    s32 unk954;
};

struct Battle38EF70Object4Base
{
    u8 unk00[0x18];
};

class Battle38EF70Object4 : public Battle38EF70Object4Base
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();
};

/** @brief Free the curve of the light and let go of its glow, its light, its hit effect and its sequence. */
BattleFairyLightEffect::~BattleFairyLightEffect()
{
    ((Battle38EF70Object7*)curve)->func_slot94();
    s32 value498 = (s32)glow;

    if (value498 != 0)
    {
        ((Battle38EF70Object*)(value498 + 0x820))->func_slot0C();
        glow = 0;
    }

    BattleModelEffect* target = hit_effect;

    if (target != 0)
    {
        if (target != 0)
        {
            target->destroy();
            hit_effect = 0;
        }

        hit_effect = 0;
    }

    Battle38EF70Object3* target3 = unk4a0;

    if (target3 != 0)
    {
        target3->unk954 = 0;
        ((Battle38EF70Object4*)(unk4a0)->unk820)->func_slot0C();
        unk4a0 = 0;
    }

    LibLight* target2 = light;

    if (target2 != 0)
    {
        target2->destroy();
        light = 0;
    }

    if (light_sequencer != 0)
    {
        g_battle->app->sequencers->schedule_release(light_sequencer, 0);
        light_sequencer = 0;
    }
}

/** @brief Set the effect up without its helpers and make the curve of three points that it flies along. */
BattleFairyLightEffect::BattleFairyLightEffect()
{
    state = 0;
    light_sequencer = 0;
    glow = 0;
    light = 0;
    unk4a0 = 0;
    hit_effect = 0;
    clear_vector((LibVector4*)&goal);
    curve = (LibVectorCurveTrack*)func_00269040(D_1B66A0);
    ((LibVectorCurveTrack*)curve)->allocate_keys(3);
    reset_trail_state((BattleResetFields69020*)curve);
    is_fading_in = 0;
}

/**
 * @brief Set the four parts of a vector.
 * @param out Vector to set.
 * @param x X part.
 * @param y Y part.
 * @param z Z part.
 * @param w W part.
 */
static inline void set_vector(FieldVec4A* out, float x, float y, float z, float w)
{
    out->x = x;
    out->y = y;
    out->z = z;
    out->w = w;
}

/**
 * @brief Start one light for every target, about 800 units away in a random direction above it.
 */
void BattleMagicScript::create_fairy_lights()
{
    FieldVec4A center;
    FieldVec4A direction;
    FieldVec4A start_position;
    FieldVec4A rotation;

    for (s32 index = 0; index < target_count; index++)
    {
        BattleActorBody* target_actor = (BattleActorBody*)targets[index];
        BattleFairyLightEffect* effect = new (128, g_fairy_light_cpp_name) BattleFairyLightEffect;

        if (effect != 0)
        {
            effect->target = (BattleActor*)target_actor;
            effect->attacker = caster;
            static_cast<BattleEffectOwner&>(*effect).link_owner();
            effect->set_attack(0, 3);
            center = *(FieldVec4A*)&target_actor->sound_emitter->translation;
            center.y -= target_actor->height;
            set_vector(&direction, 50.0f + 50.0f * battle_random_fraction(), -50.0f - 50.0f * battle_random_fraction(),
                       50.0f + 50.0f * battle_random_fraction(), 1.0f);

            if ((battle_random() & 0xFF) > 0x80)
            {
                direction.x = -direction.x;
            }

            if ((battle_random() & 0xFF) > 0x80)
            {
                direction.z = -direction.z;
            }

            lib_normalize_vector3((float*)&direction);
            start_position = center;
            float reach;
            start_position.x += 800.0f * direction.x;

            if (!(start_position.x <= 0.0f))
            {
                reach = 120.0f;
                start_position.x += reach;
            }
            else
            {
                reach = 120.0f;
                start_position.x -= reach;
            }

            start_position.y += 800.0f * direction.y;
            start_position.z += 800.0f * direction.z;

            if (!(start_position.z <= 0.0f))
            {
                start_position.z += reach;
            }
            else
            {
                start_position.z -= reach;
            }

            start_position.w = 1.0f;
            effect->position = start_position;
            lib_direction_angles_xz((LibVector4*)&start_position, (const LibVector4*)&center, 0.0f);
            lib_quaternion_from_euler((FieldVec4B*)&rotation, (float*)&start_position);
            bool has_failed = true;
            effect->rotation = rotation;

            if (effect->load((void*)battle_get_indexed_entry(&data, 0), battle_get_indexed_entry(&data, 1), 0, 0) & 0xFF)
            {
                effect->hit_effect_data = battle_get_indexed_entry(&data, 2);
                s32 slot = g_battle->app->effects->add(effect, 1, 2);

                if (slot >= 0)
                {
                    effects[index].slot = slot;
                    effects[index].pool = 2;
                    has_failed = false;
                    BattleSequencer* sequencer =
                        (BattleSequencer*)((BattleEnemyActor*)effect)->start_actor_sequencer((void*)battle_get_indexed_entry(&data, 3));

                    if (sequencer == 0)
                    {
                        battle_show_debug_text(new (195, g_fairy_light_cpp_name) BattleDebugText, g_fairy_light_sequencer_text);
                    }

                    effect->light_sequencer = sequencer;
                }
            }

            if (has_failed)
            {
                effect->destroy();
                effect = 0;
                FlushCache(0);
            }
        }

        effects[index].effect = effect;

        if (effect == 0)
        {
            battle_show_debug_text(new (205, g_fairy_light_cpp_name) BattleDebugText, g_fairy_light_object_text);
        }
    }
}

/**
 * @brief Run the spell Fairy Light. It ends when the lights of all targets are over; the caster is free after 60 ticks.
 */
void BattleMagicScript::update_fairy_light_spell()
{
    if (g_battle->status->pause_flags == 0)
    {
        switch (step)
        {
        case 0:
            create_magic_start_rings(1.0f);
            create_fairy_lights();
            step = 1;
            break;
        case 1:
            s32 all_finished = 1;
            all_finished &= 0xFF;

            for (s32 index = 0; index < target_count; index++)
            {
                BattleEffect* effect = effects[index].effect;

                if (effect != 0)
                {
                    if (effect->is_finished != 0)
                    {
                        g_battle->app->effects->remove(effects[index].pool, effects[index].slot);
                        effects[index].effect = 0;
                    }
                    else
                    {
                        all_finished = 0;
                    }
                }
            }

            if (all_finished != 0)
            {
                step = 2;
            }

            break;
        case 2:
            if (state.is_caster_free != 0)
            {
                state.is_finished = 1;
                file_data = 0;
                state.is_running = 0;
            }

            break;
        }

        if (state.is_caster_free == 0)
        {
            float time = timer + g_frame_ticks;
            timer = time;

            if (!(time < 60.0f))
            {
                state.is_caster_free = 1;
            }
        }
    }
}
