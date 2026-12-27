#include "overlays/3253-00/skills/touga_object.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/characters/base_polygon.h"
#include "overlays/3253-00/effects/effect_owner.h"
#include "overlays/3253-00/skills/skill_inlines.h"

class LibTransform;
class Battle2D1AA0Object3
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

        virtual void func_slot5C(void* value0, s32 value1);

        u8 unk04[0x1CD];
        s8 unk1dd;
        u8 unk1de[0x42];
        LibParticleEmitter* unk224;
        u8 unk228[0x4];
        s32 unk22c;
};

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
            Battle2D1AA0Object3* burst = (Battle2D1AA0Object3*)particles;

            if (burst != 0)
            {
                LibParticleEmitter* particle_emitter = burst->unk224;

                if (stops_particles && particle_emitter != 0)
                {
                    LibGrid* grid = particle_emitter->source->reference;
                    static_cast<LibGridEmitter<LibMovingCell>*>(grid)->end_condition = LIB_PARTICLE_END_AGE;
                    static_cast<LibGridEmitter<LibMovingCell>*>(grid)->end_limit = 0;
                }

                burst->func_slot5C(&last_position, 4);
                burst->unk22c--;

                if (burst->unk22c <= 0)
                {
                    burst->unk1dd = 1;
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
                battle_effect_body_set_color((Battle270810Object6*)this, &new_color);
            }

            has_burst = 1;
        }
    }
}
