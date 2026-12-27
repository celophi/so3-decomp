#include "overlays/3253-00/characters/counter_aura_hit_mark.h"
#include "overlays/3253-00/effects/change_clut_object.h"
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3253-00/system/battle_setup.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3454-00/battle_records.h"
#include "overlays/3454-00/battle_effect_body.h"
#include "overlays/3454-00/battle_emitters.h"
#include "overlays/3454-00/battle_spark_settings.h"

struct BattleIndexedData;

struct BattleIndexedDataBlock;

class Battle2735B0Emitter
{
public:
    u8 unk00[0xC];

    virtual void func_slot08();

    virtual s32 func_slot0C(BattleSparkSettings* params);

    virtual void func_slot10(BattleSparkSettings* params);
};

struct Battle2735B0Colors
{
    u8 unk00[0x20];
    FieldVec4A unk20;
    u8 unk30[0x60];
    FieldVec4A unk90;
    u8 unka0[0x80];
    FieldVec4A unk120;
    u8 unk130[0x20];
    FieldVec4A unk150;
    u8 unk160[0x60];
    FieldVec4A unk1c0;
    u8 unk1d0[0x60];
    FieldVec4A unk230;
};

// TODO: this one only matches with a deeper inline limit; I haven't worked out what the original did. The limit is read after the next definition starts, so it
// ends there.
#pragma push
#pragma inline_depth(6)
/**
 * @brief Show sparks in the color of an element at a position.
 * @param self Object that was hit; unused.
 * @param element Element bit; other values give yellow sparks.
 * @param position Where to show the sparks.
 * TODO: My guess is that the bits are elements, as each one has a color of its own.
 */
void create_element_hit_mark(void* self, s32 element, const FieldVec4A* position)
{
    BattleIndexedData files;
    FieldVec4A color;
    set_indexed_data(&files, (BattleIndexedDataBlock*)(g_battle->status->common_file));
    Battle2735B0Colors* colors = (Battle2735B0Colors*)battle_get_indexed_entry(&files, 0x2C);

    switch (element)
    {
    case 1:
        color = colors->unk20;
        break;
    case 2:
        color = colors->unk90;
        break;
    case 4:
        color = colors->unk120;
        break;
    case 8:
        color = colors->unk150;
        break;
    case 0x10:
        color = colors->unk1c0;
        break;
    case 0x20:
        color = colors->unk230;
        break;
    default:
        color.x = 180.0f;
        color.y = 180.0f;
        color.z = 60.0f;
        color.w = 255.0f;
        break;
    }

    if (element != 0x20)
    {
        BattleTimedSparkEmitter* task = new (96, g_counter_aura_hit_mark_cpp_name) BattleTimedSparkEmitter;

        if (task != 0)
        {
            BattleSparkSettings params;
            ((Battle2735B0Emitter*)&task->model)->func_slot10(&params);
            params.position = *position;
            params.color = color;
            params.emission_flags = 3;
            params.emission_rate = 10.0f;
            params.offscreen_emission_rate = 5.0f;
            params.primitive = 3;
            params.start_radius = 10.0f;
            params.image_file = g_battle->app->effect_textures->get_texture();
            params.image_index = 0x24;
            params.velocity_spread = 0.2f;
            params.velocity.x = 300.0f;
            params.velocity.y = 300.0f;
            params.velocity.z = 300.0f;
            params.acceleration.x = -120.0f;
            params.acceleration.y = -120.0f;
            params.acceleration.z = -120.0f;
            params.alpha_speed = -30.0f;
            params.alpha_acceleration = -500.0f;
            params.width = 1.2f;
            params.height = 1.2f;
            params.size_spread = 0.7f;
            params.trail_kind = 3;
            params.trail_step = 1.0f;
            params.spark_count = 50;
            params.trail_length = 1;
            task->lifetime = 5.0f;
            bool failed = true;

            if (((Battle2735B0Emitter*)&task->model)->func_slot0C(&params) != 0)
            {
                s32 slot = g_battle->app->effects->add(task, 1, 2);

                if (slot >= 0)
                {
                    failed = false;
                    task->pool = 2;
                    task->slot = slot;
                }
            }

            if (failed)
            {
                task->destroy();
                task = 0;
                FlushCache(0);
            }
        }

        if (task == 0)
        {
            battle_show_debug_text(new (138, g_counter_aura_hit_mark_cpp_name) BattleDebugText, g_counter_aura_hit_mark_text);
        }
    }
    else
    {
        BattleTimedSparkEmitter* task = new (142, g_counter_aura_hit_mark_cpp_name) BattleTimedSparkEmitter;

        if (task != 0)
        {
            BattleSparkSettings params;
            ((Battle2735B0Emitter*)&task->model)->func_slot10(&params);
            params.position = *position;
            params.position_range.x = 0.0f;
            params.position_range.y = -1.0f;
            params.position_range.z = 0.0f;
            params.color = color;
            params.emission_flags = 3;
            params.emission_rate = 8.0f;
            params.offscreen_emission_rate = 4.0f;
            params.primitive = 3;
            params.start_radius = 10.0f;
            params.image_file = g_battle->app->effect_textures->get_texture();
            params.image_index = 0x24;
            params.velocity_spread = 0.75f;
            params.velocity.x = 200.0f;
            params.velocity.y = 100.0f;
            params.velocity.z = 200.0f;
            params.acceleration.x = -80.0f;
            params.acceleration.y = -20.0f;
            params.acceleration.z = -80.0f;
            params.alpha_speed = -100.0f;
            params.alpha_acceleration = -50.0f;
            params.width = 1.2f;
            params.height = 1.2f;
            params.size_spread = 0.5f;
            params.trail_kind = 3;
            params.trail_step = 1.0f;
            params.spark_count = 40;
            params.trail_length = 1;
            task->lifetime = 5.0f;
            bool failed = true;

            if (((Battle2735B0Emitter*)&task->model)->func_slot0C(&params) != 0)
            {
                s32 slot = g_battle->app->effects->add(task, 1, 2);

                if (slot >= 0)
                {
                    failed = false;
                    task->pool = 2;
                    task->slot = slot;
                }
            }

            if (failed)
            {
                task->destroy();
                task = 0;
                FlushCache(0);
            }
        }

        if (task == 0)
        {
            battle_show_debug_text(new (185, g_counter_aura_hit_mark_cpp_name) BattleDebugText, g_counter_aura_hit_mark_text);
        }
    }
}

#pragma pop
