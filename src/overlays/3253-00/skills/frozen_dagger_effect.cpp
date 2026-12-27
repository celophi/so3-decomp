#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3253-00/system/battle_setup.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3454-00/battle_effect_body.h"
#include "overlays/3253-00/skills/skill_inlines.h"
#include "overlays/3253-00/skills/frozen_dagger_object.h"
#include "overlays/3454-00/battle_root_particle.h"
#include "overlays/lib/vector.h"

struct BattleIndexedData;
class LibTransform;

class BattleActor;

struct Battle2B8150Object8
{
    BattleFrozenDagger* unk00;
    s16 unk04;
    s16 unk06;
};

class Battle2B8150Object7
{
    public:
        virtual void func_slot08();

        virtual void func_slot0C();

        virtual void func_slot10();

        virtual void func_slot14();

        virtual void func_slot18();

        virtual void func_slot1C();

        virtual float func_slot20();

        u8 unk04[0x30];
        Battle2B8150Object8 unk34[4];
        BattleRootParticleObject* unk54;
        s16 unk58;
        s16 unk5a;
        s32 unk5c;
        s16 unk60;
        s16 unk62;
        s32 unk64;
        s16 unk68;
        s16 unk6a;
        LibTransform* unk6c[4];
        s32 unk7c[4];
        float unk90;
        u8 unk94;
        u8 unk95;
};

/**
 * @brief Update the group of four daggers.
 *
 * A dagger that has burst gives off splinters and a sound. When all four are gone the group waits two seconds and removes itself.
 *
 * @param self Group to work on.
 */
void update_frozen_dagger_group(Battle2B8150Object7* self)
{
    FieldVec4A position;
    BattleStatus* status = g_battle->status;

    if (status->pause_flags != 0 || status->phase >= 9)
    {
        return;
    }

    switch (self->unk94)
    {
    case 0:
        s32 are_all_gone = 1;
        are_all_gone &= 0xFF;
        s32 silent_index = -1;

        for (s32 i = 0; i < 4; i++)
        {
            BattleFrozenDagger* dagger = self->unk34[i].unk00;

            if (dagger != 0)
            {
                if (dagger->is_finished != 0)
                {
                    g_battle->app->effects->remove(self->unk34[i].unk06, self->unk34[i].unk04);
                    self->unk34[i].unk00 = 0;

                    if (dagger->has_burst != 0)
                    {
                        BattleRootParticleObject* splinters = self->unk54;

                        if (splinters != 0)
                        {
                            if (self->unk95 != 0)
                            {
                                LibParticleEmitter* emitter = splinters->emitter;

                                if (emitter != 0)
                                {
                                    LibImageModel* model = emitter->source;

                                    if (model != 0)
                                    {
                                        LibGrid* grid = model->reference;

                                        if (grid != 0)
                                        {
                                            static_cast<LibGridEmitter<LibMovingCell>*>(grid)->end_condition = LIB_PARTICLE_END_AGE;
                                            static_cast<LibGridEmitter<LibMovingCell>*>(grid)->end_limit = 0;
                                        }
                                    }
                                }
                            }

                            splinters->queue_particle_request(&dagger->target_position, 4);
                        }

                        if (dagger->has_quiet_burst == 0)
                        {
                            LibTransform* sound_place = new (328, g_frozen_dagger_effect_cpp_name) LibTransform;

                            if (sound_place != 0)
                            {
                                sound_place->set_translation_vector((const LibVector4*)&dagger->target_position);
                                self->unk7c[i] = resident_sound_play_at(g_sound, 0x1A8, sound_place, 0, 0, 0x7F, 0);
                                self->unk6c[i] = sound_place;
                            }
                        }
                        else
                        {
                            silent_index = i;
                            position = dagger->target_position;
                        }
                    }
                }
                else
                {
                    are_all_gone = 0;
                }
            }
        }

        if (silent_index >= 0)
        {
            LibTransform* sound_place2 = new (350, g_frozen_dagger_effect_cpp_name) LibTransform;

            if (sound_place2 != 0)
            {
                sound_place2->set_translation_vector((const LibVector4*)&position);
                self->unk7c[silent_index] = resident_sound_play_at(g_sound, 0x1A8, sound_place2, 0, 0, 0x7F, 0);
                self->unk6c[silent_index] = sound_place2;
            }
        }

        if (are_all_gone != 0)
        {
            self->unk94++;
        }

        break;
    case 1:
        if (!(self->unk90 < 120.0f))
        {
            g_battle->app->effects->remove(self->unk62, self->unk60);
            self->unk5c = 0;
            g_battle->app->effects->remove(self->unk5a, self->unk58);
            self->unk54 = 0;
            g_battle->app->effects->remove(self->unk6a, self->unk68);
            self->unk64 = 0;
            self->func_slot20();
        }

        self->unk90 += g_frame_ticks;
        break;
    }
}

struct Battle2B8480Object9
{
    BattleFrozenDagger* unk00;
    s16 unk04;
    s16 unk06;
};

struct Battle2B8480Object7
{
    u8 unk00[0x28];
    BattleActor* unk28;
    s32 unk2c;
    BattleIndexedData* unk30;
    Battle2B8480Object9 unk34[1];
    u8 unk3c[0x18];
    BattleRootParticleObject* unk54;
    s16 unk58;
    s16 unk5a;
    BattleRootParticle* unk5c;
    s16 unk60;
    s16 unk62;
    BattleRootParticle* unk64;
    s16 unk68;
    s16 unk6a;
    u8 unk6c[0x20];
    float unk8c;
};

/**
 * @brief Create the particle effects and the four daggers around a point in front of the attacker. They start one after the other.
 * @param self Group to set up.
 * @return Always 1.
 */
s32 create_frozen_daggers(Battle2B8480Object7* self)
{
    FieldVec4A color;
    FieldVec4A position;
    FieldVec4A forward;
    FieldVec4A dagger_position;
    FieldVec4A* rotation;
    s32 shape_data;
    s32 shape_size;
    BattleRootParticle* mist = new (108, g_frozen_dagger_effect_cpp_name) BattleRootParticle;

    if (mist != 0)
    {
        bool has_failed = 1;

        if (mist->load((void*)battle_get_indexed_entry(self->unk30, 7), 0, 0) & 0xFF)
        {
            s32 mist_slot = g_battle->app->effects->add(mist, 1, 2);

            if (mist_slot >= 0)
            {
                self->unk60 = mist_slot;
                has_failed = 0;
                self->unk62 = 2;
            }
        }

        if (has_failed)
        {
            mist->destroy();
            mist = 0;
            FlushCache(0);
        }
    }

    self->unk5c = mist;

    if (mist == 0)
    {
        battle_show_debug_text(new (127, g_frozen_dagger_effect_cpp_name) BattleDebugText, g_frozen_dagger_ice_smoke_text);
    }

    BattleRootParticle* trail = new (132, g_frozen_dagger_effect_cpp_name) BattleRootParticle;

    if (trail != 0)
    {
        bool has_failed2 = 1;

        if (trail->load((void*)battle_get_indexed_entry(self->unk30, 6), 0, 0) & 0xFF)
        {
            s32 trail_slot = g_battle->app->effects->add(trail, 1, 2);

            if (trail_slot >= 0)
            {
                self->unk68 = trail_slot;
                has_failed2 = 0;
                self->unk6a = 2;
            }
        }

        if (has_failed2)
        {
            trail->destroy();
            trail = 0;
            FlushCache(0);
        }
    }

    self->unk64 = trail;

    if (trail == 0)
    {
        battle_show_debug_text(new (151, g_frozen_dagger_effect_cpp_name) BattleDebugText, g_frozen_dagger_ice_tail_text);
    }

    BattleRootParticleObject* splinters = new (156, g_frozen_dagger_effect_cpp_name) BattleRootParticleObject(4);

    if (splinters != 0)
    {
        bool has_failed3 = 1;

        if (splinters->load((void*)battle_get_indexed_entry(self->unk30, 8), 0, 0) & 0xFF)
        {
            s32 splinter_slot = g_battle->app->effects->add(splinters, 1, 0);

            if (splinter_slot >= 0)
            {
                self->unk58 = splinter_slot;
                self->unk5a = 0;
                color.x = 0.6f;
                color.y = 0.9f;
                color.z = 1.0f;
                color.w = 1.0f;
                has_failed3 = 0;
                splinters->light_color = color;
                splinters->light_brightness = 0.8f;
                splinters->light_fade_rate = 0.04f;
                splinters->light_radius = 200.0f;
            }
        }

        if (has_failed3)
        {
            splinters->destroy();
            splinters = 0;
            FlushCache(0);
        }
    }

    self->unk54 = splinters;

    if (splinters == 0)
    {
        battle_show_debug_text(new (178, g_frozen_dagger_effect_cpp_name) BattleDebugText, g_frozen_dagger_ice_hit_text);
    }

    position = self->unk28->position;
    position.y -= 150.0f;
    rotation = &self->unk28->rotation;
    ((FieldVec4B*)rotation)->lib_quaternion_inverse_z_direction(&forward);
    float side = forward.z;
    float front = -forward.x;
    shape_data = battle_get_indexed_entry(self->unk30, 2);
    shape_size = battle_get_indexed_entry(self->unk30, 3) - shape_data;
    float offset_x = 100.0f * side;
    float offset_z = 100.0f * front;

    for (s32 i = 0; i < 4; i++)
    {
        BattleFrozenDagger* dagger = new (195, g_frozen_dagger_effect_cpp_name) BattleFrozenDagger;

        if (dagger != 0)
        {
            dagger->target = (void*)self->unk2c;
            dagger->attacker = self->unk28;
            static_cast<BattleEffectOwner&>(*dagger).link_owner();
            dagger->set_attack(2, 0x60);
            dagger_position = position;

            switch (i)
            {
            case 0:
                dagger_position.y -= 100.0f;
                break;
            case 1:
                dagger_position.x -= offset_x;
                dagger_position.z -= offset_z;
                break;
            case 2:
                dagger_position.x += offset_x;
                dagger_position.z += offset_z;
                break;
            case 3:
                dagger_position.y += 100.0f;
                break;
            }

            dagger_position.x += 150.0f * forward.x;
            dagger_position.z += 150.0f * forward.z;
            dagger->position = dagger_position;
            dagger->rotation = *rotation;

            switch (i)
            {
            case 0:
                dagger->launch_time = 60.0f;
                break;
            case 1:
                dagger->launch_time = 99.0f;
                break;
            case 2:
                dagger->launch_time = 128.0f;
                break;
            case 3:
                dagger->launch_time = 169.0f;
                break;
            }

            s32 copy = battle_copy_aligned(shape_data, shape_size);
            bool has_failed4 = 1;

            if (copy != 0)
            {
                if (dagger->load((void*)battle_get_indexed_entry(self->unk30, 0), battle_get_indexed_entry(self->unk30, 1), copy, 1) & 0xFF)
                {
                    s32 dagger_slot = g_battle->app->effects->add(dagger, 1, 2);

                    if (dagger_slot >= 0)
                    {
                        dagger->mist_particles = mist;
                        dagger->trail_particles = trail;
                        has_failed4 = 0;
                        self->unk34[i].unk04 = dagger_slot;
                        self->unk34[i].unk06 = 2;
                    }
                }
            }

            if (has_failed4)
            {
                dagger->destroy();
                dagger = 0;
                FlushCache(0);
            }
        }

        self->unk34[i].unk00 = dagger;

        if (dagger == 0)
        {
            battle_show_debug_text(new (269, g_frozen_dagger_effect_cpp_name) BattleDebugText, g_frozen_dagger_object_text);
        }
    }

    return 1;
}
