#include "overlays/3253-00/magic/lightning_blast_object.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3253-00/characters/character_element.h"
#include "overlays/3253-00/characters/character_element3.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/effects/thunder_object.h"
#include "overlays/3454-00/battle_thunder_grid.h"
#include "overlays/lib/shape.h"

class BattleActor;

struct Battle3871B0Object2;

struct Battle386D60Length
{
    u8 unk00[0x5C];
    float unk5c;
};

class Battle386D60Line
{
public:
    s32 unk00;
    Battle386D60Length* unk04;
    s32 unk08;

    virtual ~Battle386D60Line();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual s32 func_slot18();
};

/**
 * @brief Hit every living actor that the lightning goes through, every six ticks, and end when the lightning is over.
 */
void BattleLightningBlast::update_lightning_blast()
{
    BattleStatus* status = g_battle->status;

    if (status->pause_flags != 0 || status->phase >= 9)
    {
        return;
    }

    if (thunder != 0)
    {
        if ((thunder)->func_slot18() != 0)
        {
            if (g_battle->status->phase < 6)
            {
                hit_timer += g_frame_ticks;

                if (!(hit_timer < 6.0f))
                {
                    hit_timer = 0.0f;
                    FieldVec4A start = position;
                    FieldVec4A end;
                    float length = (thunder)->unk04->unk5c;

                    if (length <= 0.0f)
                    {
                        length = 10.0f;
                    }

                    vu0_move_along_xyzw(&end, &start, &direction, length);
                    g_ground_test_radius = 50.0f;
                    g_shape_test_mask = 1;
                    g_second_shape_test_mask = 1;
                    BattleCharacterManager* actors = g_battle->app->characters;
                    u8 side = (s32)target->is_enemy;

                    for (s32 actor_index = 0; actor_index < 11; actor_index++)
                    {
                        BattleActor* actor = (actors->actors)[actor_index];

                        if (actor != 0)
                        {
                            u8 actor_side = actor->is_enemy;

                            if (side == actor_side && !actor->is_down() && !is_out_of_battle((const BattleObjectB84*)actor))
                            {
                                FieldVec4A hits[2];

                                if (collision_hits_segment((u8*)actor + 0x294, &start, &end))
                                {
                                    s32 index = find_nearest_point(&start, hits, shape_hit_contact_points((LibVector4*)hits), 0);

                                    if (caster == 0)
                                    {
                                        debug_report_error(193, g_lightning_blast_object_cpp_name, 0x18A97, 0, 0, 0, 0);
                                    }

                                    if (attack_kind == -1)
                                    {
                                        debug_report_error(194, g_lightning_blast_object_cpp_name, 0x18A98, 0, 0, 0, 0);
                                    }

                                    if (attack_index == -1)
                                    {
                                        debug_report_error(195, g_lightning_blast_object_cpp_name, 0x18A98, 0, 0, 0, 0);
                                    }

                                    battle_apply_attack_hit(caster, actor, &hits[index], attack_kind, attack_index, &start, 0x100, 0, 0);
                                }
                            }
                        }
                    }

                    g_ground_test_radius = 0.0f;
                }
            }
        }
        else
        {
            is_finished = 1;
            delete thunder;
            thunder = 0;
            FlushCache(0);
        }
    }
}

/**
 * @brief Make the visible lightning along the line. If that fails, the blast counts as over.
 * @return Always one.
 */
s32 BattleLightningBlast::start_lightning_blast()
{
    BattleThunderEmitter* thunder = new (78, g_lightning_blast_object_cpp_name) BattleThunderEmitter;

    if (thunder != 0)
    {
        BattleThunderSettings settings;
        thunder->set_default_settings(&settings);
        settings.position = position;
        settings.direction = direction;
        settings.color.x = 128.0f;
        settings.color.y = 255.0f;
        settings.color.z = 92.0f;
        settings.color.w = 128.0f;
        settings.emission_flags = 1;
        settings.emission_rate = 5.0f;
        settings.start_radius = -15.0f;
        settings.image_file = texture;
        settings.image_index = 1;
        settings.length = 1000.0f;
        settings.growth_speed = 5000.0f;
        settings.alpha_speed = -100.0f;
        settings.alpha_acceleration = -180.0f;
        settings.tip_alpha = 70.0f;
        settings.width = 15.0f;
        settings.width_spread = 5.0f;
        settings.smallest_offset = 10.0f;
        settings.largest_offset = 25.0f;
        settings.jitter_interval = 5.0f;
        settings.jitter_interval_spread = 4.0f;
        settings.segment_count = 15;
        settings.cell_count = 75;

        if (thunder->create_model(&settings) != 0)
        {
            this->thunder = (Battle386D60Line*)thunder;
            ((BattleThunderModel*)thunder->model)->update_emission();
        }
        else
        {
            is_finished = 1;

            delete thunder;

            thunder = 0;
            FlushCache(0);
        }
    }
    else
    {
        is_finished = 1;
    }

    if (thunder == 0)
    {
        battle_show_debug_text(new (116, g_lightning_blast_object_cpp_name) BattleDebugText, g_lightning_blast_thunder_text);
    }

    return 1;
}

struct Battle3871B0Object
{
    s32 unk00;
    u8 unk04[0x18];
    Battle3871B0Object2* unk1c;
    s32 unk20;
};

struct Battle3871B0Object2
{
    s32 unk00[1];
};

/**
 * @brief Destroy the lightning and stop its sounds.
 * @param self Lightning to destroy.
 * @param flags Above zero to free the memory too.
 * @return The lightning.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_0037D850(Battle3871B0Object* self, s16 flags)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_166190;

        if (self != 0)
        {
            self->unk00 = (s32)D_15ED70;

            if (self->unk1c != 0)
            {
                for (s32 index = 0; index < self->unk20; index++)
                {
                    s32 sound = self->unk1c->unk00[index];

                    if (sound >= 0 && resident_sound_is_active(g_sound, sound) != 0)
                    {
                        resident_sound_stop(g_sound, sound, 0);
                        self->unk1c->unk00[index] = -1;
                    }
                }

                operator delete[](self->unk1c);
                self->unk1c = 0;
            }

            if (self != 0)
            {
                self->unk00 = (s32)D_157610;
                lib_object_detach_owner(self);

                if (self != 0)
                {
                    self->unk00 = (s32)D_157600;

                    if (self != 0)
                    {
                        self->unk00 = (s32)D_1575F0;
                    }
                }
            }
        }

        if (flags > 0)
        {
            operator delete(self);
        }
    }

    return self;
}
