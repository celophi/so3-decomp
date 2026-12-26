#include "overlays/3253-00/magic/healing.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_sequencer.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/effects/effect_owner.h"
#include "overlays/3253-00/interface/effect_manager.h"
#include "overlays/3253-00/magic/magic_start_effect.h"
#include "overlays/3253-00/system/battle_setup.h"

/**
 * @brief Apply Healing to the first target and show the particles around it, scaled to its size.
 * @param self Spell script.
 */
void create_healing_effect(BattleMagicScript* self)
{
    FieldVec4A position;
    FieldVec4A particle_size;
    FieldVec4A spread;
    FieldVec4A color;
    BattleActorBody* target_actor = (BattleActorBody*)self->targets[0];
    position = target_actor->position;
    battle_apply_attack_hit((void*)self->caster, target_actor, &position, 0, 18, 0, 0x100, 0, 0);
    BattleModelEffect* effect = new (118, D_3E8AB0) BattleModelEffect;

    if (effect != 0)
    {
        effect->target = target_actor;
        effect->unk338 = target_actor;
        static_cast<BattleEffectOwner&>(*effect).link_owner();
        effect->attack_kind = 0;
        effect->attack_index = 20;
        effect->position = position;
        bool has_failed = true;
        effect->follows_owner_position = 1;
        effect->follows_owner_rotation = 0;

        if (effect->load((void*)battle_get_indexed_entry(&self->data, 0), 0, 0) & 0xFF)
        {
            s32 slot = battle_add_effect((Battle243E90Object3*)(g_battle->app->effects), effect, 1, 2);

            if (slot >= 0)
            {
                effect->ends_itself = 1;
                effect->waits_for_particles = 1;
                has_failed = false;
                effect->unk298 = 1;
                effect->unk29c = 1.0f;
                effect->unk290 = 2;
                effect->unk294 = slot;
                Battle3773A0Object* emitter = (Battle3773A0Object*)get_effect_emitter((u8*)&effect->unk290, 0);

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
        battle_show_debug_text(new (165, D_3E8AB0) BattleDebugText, D_3E8AC0);
    }

    self->sequencer = battle_start_sequencer(self->caster, (void*)battle_get_indexed_entry(&self->data, 1));

    if (self->sequencer == 0)
    {
        battle_show_debug_text(new (169, D_3E8AB0) BattleDebugText, D_3E8AE0);
    }
}

void create_healing_effect(BattleMagicScript* self);

/**
 * @brief Run the spell Healing. The caster is free after 60 ticks and the spell ends after 240.
 * @param self Spell script.
 */
void update_healing_spell(BattleMagicScript* self)
{
    BattleStatus* status = g_battle->status;

    if (status->pause_flags == 0)
    {
        switch (self->step)
        {
        case 0:
            create_magic_start_rings(self, 1.0f);
            create_healing_effect(self);
            self->step = 1;
            break;
        case 1:
            if (self->timer < 60.0f)
            {
                if (status->phase >= 6)
                {
                    goto block_10;
                }
            }
            else
            {
            block_10:
                self->unkd6_bits.overrides_silent_hit = 1;
                self->step = 2;
            }

            break;
        case 2:
            if (!(self->timer < 240.0f))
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

        self->timer += g_frame_ticks;
    }
}
