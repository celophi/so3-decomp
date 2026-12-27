#include "overlays/3253-00/skills/touga_object.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/characters/base_polygon.h"
#include "overlays/3253-00/effects/effect_owner.h"
#include "overlays/3253-00/skills/skill_inlines.h"

class LibTransform;

/**
 * @brief Update an ice dagger: it fades after 1000 units of flight. At its end it leaves ice particles and a sound, and turns invisible.
 */
void BattleTougaKunai::update()
{
    FieldVec4A last_position;
    FieldVec4A new_color;
    float opacity;

    if (!has_missing_bits(g_battle->status->pause_flags, effect_pause_mask))
    {
        last_position = position;
        bool stops_particles = 0;

        if (g_battle->status->phase >= 6)
        {
            stops_particles = 1;
            is_ending = 1;
            is_finished = 1;
        }

        BattleGeneralFlightModel::update();

        if (is_ending == 0)
        {
            if (!(distance < 1000.0f))
            {
                is_ending = 1;
                set_model_render_mode(2);
                end_fade_rate = 0.05f;
            }
        }
        else if (is_finished == 0)
        {
            s32 count;
            LibParticleEmitter** emitter_list = (LibParticleEmitter**)emitters;
            count = emitter_count;

            if (emitter_list != 0)
            {
                for (s32 index = 0; index < count; index++)
                {
                    LibParticleEmitter* emitter = emitter_list[index];

                    if (emitter != 0 && (opacity = emitter->unk270.w * this->color.w, emitter->unk270.w = opacity, opacity <= 24.0f))
                    {
                        stop_effect_emitters(&pool);
                        stops_particles = 1;
                        is_finished = 1;
                        break;
                    }
                }
            }
        }

        if (is_finished != 0 && has_burst == 0)
        {
            BattleRootParticle* burst = (BattleRootParticle*)particles;

            if (burst != 0)
            {
                LibParticleEmitter* particle_emitter = burst->emitter;

                if (stops_particles && particle_emitter != 0)
                {
                    LibGrid* grid = particle_emitter->source->reference;
                    static_cast<LibGridEmitter<LibMovingCell>*>(grid)->end_condition = LIB_PARTICLE_END_AGE;
                    static_cast<LibGridEmitter<LibMovingCell>*>(grid)->end_limit = 0;
                }

                burst->queue_particle_request((const FieldVec4A*)&last_position, 4);
                burst->user_count--;

                if (burst->user_count <= 0)
                {
                    burst->is_finished = 1;
                }

                particles = 0;
                LibTransform* sound_place = new (129, g_touga_object_cpp_name) LibTransform;

                if (sound_place != 0)
                {
                    sound_place->set_translation_vector((const LibVector4*)&last_position);
                    sound = resident_sound_play_at(g_sound, 0x1A8, (LibTransform*)sound_place, 0, 0, 0x7F, 0);
                    sound_emitter = (LibTransform*)sound_place;
                }

                new_color = this->color;
                new_color.w = 0.0f;
                battle_effect_body_set_color((BattleModelObject*)this, &new_color);
            }

            has_burst = 1;
        }
    }
}
