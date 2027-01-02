#include "overlays/3253-00/outside_functions.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_sequencer.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/effects/effect_owner.h"
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3253-00/system/Init.h"

/**
 * @brief Apply Healing to the first target and show the particles around it, scaled to its size.
 */
void BattleMagicScript::create_healing_effect()
{
    FieldVec4A position;
    FieldVec4A particle_size;
    FieldVec4A spread;
    FieldVec4A color;
    BattleActorBody* target_actor = (BattleActorBody*)targets[0];
    position = target_actor->position;
    battle_apply_attack_hit((void*)caster, target_actor, &position, 0, 18, 0, 0x100, 0, 0);
    BattleModelEffect* effect = new (118, g_healing_cpp_name) BattleModelEffect;

    if (effect != 0)
    {
        effect->set_actors((BattleActor*)target_actor, (BattleActor*)target_actor);
        effect->set_attack(0, 20);
        effect->position = position;
        bool has_failed = true;
        effect->follows_owner_position = 1;
        effect->follows_owner_rotation = 0;

        if (effect->load((void*)battle_get_indexed_entry(&data, 0), 0, 0) & 0xFF)
        {
            s32 slot = g_battle->app->effects->add(effect, 1, 2);

            if (slot >= 0)
            {
                effect->ends_itself = 1;
                effect->waits_for_particles = 1;
                has_failed = false;
                effect->end_mode = 1;
                effect->end_limit = 1.0f;
                effect->pool = 2;
                effect->slot = slot;
                Battle3773A0Object* emitter = (Battle3773A0Object*)effect->get_effect_emitter(0);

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
            effect = 0;
            FlushCache(0);
        }
    }

    if (effect == 0)
    {
        battle_show_debug_text(new (165, g_healing_cpp_name) BattleDebugText, g_healing_effect_text);
    }

    sequencer = battle_start_sequencer(caster, (void*)battle_get_indexed_entry(&data, 1));

    if (sequencer == 0)
    {
        battle_show_debug_text(new (169, g_healing_cpp_name) BattleDebugText, g_healing_sequencer_text);
    }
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
            create_magic_start_rings(1.0f);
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
