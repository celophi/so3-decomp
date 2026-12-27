#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_sequencer.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/effect_owner.h"
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3454-00/system/battle_setup.h"

class Battle388630Object3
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

/**
 * @brief Apply Healing to the first target and show the particles around it, scaled to its size.
 */
void BattleMagicScript::create_healing_effect()
{
    FieldVec4A position;
    FieldVec4A particle_size;
    FieldVec4A spread;
    FieldVec4A color;
    BattleActor* target_actor = (BattleActor*)targets[0];
    bool has_failed;
    Battle3773A0Object* emitter;
    BattleModelEffect* effect;
    position = target_actor->position;
    battle_apply_attack_hit((void*)caster, target_actor, &position, 0, 0x12, 0, 0x100, 0, 0);
    effect = (BattleModelEffect*)new (0) BattleModelEffect;

    if (effect != 0)
    {
        effect->target = target_actor;
        effect->attacker = target_actor;
        ((Battle388630Object3*)&effect->pool)->func_slot2C();
        effect->attack_kind = 0;
        effect->attack_index = 20;
        effect->position = position;
        has_failed = 1;
        effect->follows_owner_position = 1;
        effect->follows_owner_rotation = 0;
        effect->follows_owner_direction = 0;

        if (effect->load((void*)(battle_get_indexed_entry(&data, (s32)0)), 0, 0) & 0xFF)
        {
            s32 slot = g_battle->app->effects->add(effect, 1, 2);

            if (slot >= 0)
            {
                effect->ends_itself = 1;
                effect->waits_for_particles = 1;
                has_failed = 0;
                effect->end_mode = 1;
                effect->end_limit = 1.0f;
                effect->pool = 2;
                effect->slot = slot;
                emitter = (Battle3773A0Object*)get_effect_emitter((u8*)&effect->pool, 0);

                if (emitter != 0)
                {
                    float size_rate = 0.028571429f * target_actor->radius;
                    clear_vector((LibVector4*)&spread);
                    particle_size.x = 10.0f * size_rate;
                    particle_size.y = 5.0f * size_rate;
                    particle_size.z = particle_size.x;
                    float scale = 60.0f * size_rate;
                    spread.x = scale;
                    spread.z = scale;
                    color.x = 128.0f;
                    color.y = 128.0f;
                    color.z = 24.0f;
                    color.w = 64.0f;
                    func_0043AEA0(emitter, &particle_size, 0.0f);
                    emitter->unk2e0 = spread;
                    emitter->unk270 = color;
                }
            }
        }

        if (has_failed)
        {
            delete effect;

            FlushCache(0);
        }
    }

    sequencer = (BattleSequencer*)(int)battle_start_sequencer(caster, (void*)battle_get_indexed_entry(&data, (s32)1));
}

/**
 * @brief Run the spell Healing. The caster is free after 60 ticks and the spell ends after 240.
 */
void BattleMagicScript::update_healing_spell()
{
    BattleStatus* status = g_battle->status;

    if (status->pause_flags == 0)
    {
        switch (step)
        {
        case 0:
            create_magic_start_rings(0, 1.0f);
            create_healing_effect();
            step = 1;
            break;
        case 1:
            if (!(timer < 60.0f) || status->phase >= 6)
            {
                state.is_caster_free = 1;
                step = 2;
            }

            break;
        case 2:
            if (!(timer < 240.0f))
            {
                state.is_finished = 1;
                file_data = 0;
                state.is_running = 0;
            }

            break;
        default:
            step = 2;
            break;
        }

        timer += g_frame_ticks;
    }
}
