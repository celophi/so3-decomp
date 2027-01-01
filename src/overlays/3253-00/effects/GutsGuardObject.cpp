#include "overlays/3454-00/effects/GutsGuardObject.h"
#include "align.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_records.h"
#include "overlays/3454-00/battle_effect_body.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3253-00/effects/change_clut_object.h"
#include "overlays/3253-00/characters/debug_label.h"
#include "overlays/3253-00/effects/effect_owner.h"
#include "overlays/3253-00/effects/shape_lines.h"
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3253-00/system/Init.h"
#include "overlays/3454-00/battle_root_particle.h"

/** Color in a palette of the sphere. */
struct BattleCellColor
{
    u8 red;
    u8 green;
    u8 blue;
    u8 alpha;
};

/** Palettes inside the sphere's model file. */
enum
{
    PALETTES_OFFSET = 0x14100,
    PALETTES_SIZE = 0x1F50,
    PALETTE_IMAGE_OFFSET = 0x10,
    PALETTE_COLORS_OFFSET = 0x100,
    PALETTE_COLORS_SIZE = 256 * sizeof(BattleCellColor),
    FIRST_TEXTURE_ID = 100
};

/** Every cell draws with two colors of its sector's palette. */
enum
{
    CELL_COLORS_SIZE = 2 * sizeof(BattleCellColor)
};

extern u8 g_guard_cell_direction_indices[BattleGutsGuardModel::SECTOR_COUNT * BattleGutsGuardModel::CELL_COUNT];
extern s32 g_guard_palette_offsets[BattleGutsGuardModel::SECTOR_COUNT];
extern BattleCellColor g_guard_cell_flash_colors[];
extern BattleCellColor g_guard_cell_colors[];
extern BattleCellColor g_guard_cell_breaking_colors[];
extern u8 g_guard_cell_palette_indices[BattleGutsGuardModel::CELL_COUNT];
extern const char g_root_text_2[];
extern const char g_gg01_text[];

/**
 * @brief Create the particles for the fragments of a breaking guard, as large as the sphere.
 * @return The particles, or null.
 */
inline BattleRootParticle* BattleGutsGuardModel::create_fragments()
{
    BattleIndexedData archive;
    FieldVec4A scale;
    BattleRootParticle* fragments = new (620, g_guts_guard_object_cpp_name) BattleRootParticle(0);

    if (fragments != 0)
    {
        set_indexed_data(&archive, (BattleIndexedDataBlock*)g_battle->status->common_file);
        bool has_failed = true;

        if (fragments->load((void*)battle_get_indexed_entry(&archive, ARCHIVE_GUARD_FRAGMENTS), 0, 0) & 0xFF)
        {
            s32 slot = g_battle->app->effects->add(fragments, BattleEffectManager::LIST_UPDATE, 2);

            if (slot >= 0)
            {
                fragments->pool = 2;
                fragments->slot = slot;
                scale = model_scale;
                LibParticleEmitter* emitter = fragments->emitter;
                has_failed = false;

                if (emitter != 0)
                {
                    float size = 2.0f * scale.x;
                    emitter->unk380.x = size;
                    emitter->unk380.y = size;
                    float size_spread = 2.5f * scale.x;
                    emitter->unk390.x = size_spread;
                    emitter->unk390.y = size_spread;
                }
            }
        }

        if (has_failed)
        {
            fragments->destroy();
            fragments = 0;
            FlushCache(0);
        }
    }

    return fragments;
}

/**
 * @brief Light one cell, and make the fragments when the first cell of a breaking guard lights.
 * @param sector Sector of the cell.
 * @param cell Number of the cell in its sector.
 * @param is_breaking Nonzero when the guard breaks.
 */
void BattleGutsGuardModel::light_cell(u8 sector, u8 cell, u8 is_breaking)
{
    if (g_battle->status->phase <= BATTLE_PHASE_DECIDED)
    {
        BattleGuardCell* lit_cell = &cells[sector][cell];

        if (lit_cell->is_lit)
        {
            lit_cell->time = 0;
            lit_cell->step = BattleGuardCell::STEP_BRIGHTEN;
        }
        else
        {
            lit_cell->is_lit = 1;
        }

        lit_cell->is_breaking = is_breaking;

        if (is_breaking && fragments == 0)
        {
            BattleRootParticle* fragments = create_fragments();
            this->fragments = fragments;

            if (fragments == 0)
            {
                battle_show_debug_text(new (650, g_guts_guard_object_cpp_name) BattleDebugText, g_guts_guard_break_particle_text);
            }
        }
    }
}

/**
 * @brief Give both colors of a cell the same value.
 * @param color First color of the cell.
 * @param value New color.
 */
static inline void fill_cell(BattleCellColor* color, u32 value)
{
    *(u32*)color = value;
    color++;
    *(u32*)color = value;
}

/**
 * @brief Take some red, blue and alpha from both colors of a cell.
 * @param color First color of the cell.
 */
static inline void cool_cell(BattleCellColor* color)
{
    color->red -= 3.0f;
    color->blue -= 7.0f;
    color->alpha -= 5.08f;
    color++;
    color->red -= 3.0f;
    color->blue -= 7.0f;
    color->alpha -= 2.2f;
}

/**
 * @brief Fade a color with the time.
 * @param color Color to change.
 * @param start Alpha at the start.
 * @param rate Alpha that is lost per tick.
 * @param time Time since the start in ticks.
 */
static inline void fade_color(BattleCellColor* color, float start, float rate, float time)
{
    float alpha = color->alpha;
    alpha = start - rate * time;
    alpha = ee_max(alpha, 0.0f);
    color->alpha = alpha;
}

/**
 * @brief Throw two fragments from a cell.
 * @param sector Sector of the cell.
 * @param cell Number of the cell in its sector.
 * @param center Middle of the sphere.
 */
inline void BattleGutsGuardModel::throw_fragments(s32 sector, s32 cell, const FieldVec4A* center)
{
    FieldVec4A fragment_position;
    s32 direction_index = g_guard_cell_direction_indices[sector * CELL_COUNT + cell];
    vu0_move_along_xyz(&fragment_position, center, &g_guard_cell_directions[direction_index], radius);
    fragments->queue_particle_request(&fragment_position, 2);
}

/**
 * @brief Animate the lit cells and keep the sphere at its actor. Cells of a breaking guard are red, run faster and end in a fragment.
 */
void BattleGutsGuardModel::update()
{
    if (has_missing_bits(g_battle->status->pause_flags, effect_pause_mask))
    {
        return;
    }

    FieldVec4A center;
    FieldVec4A actor_position = ((BattleActor*)target)->position;
    position = actor_position;

    if (fragments != 0)
    {
        center = actor_position;
        center.y -= 0.5f * radius;
        fragments->position = center;
    }

    bool has_lit_cell = false;
    float frame_time = g_frame_ticks;
    bool is_breaking = false;

    for (s32 sector = 0; sector < SECTOR_COUNT; sector++)
    {
        BattleGuardCell* cell = cells[sector];
        BattleCellColor* colors = (BattleCellColor*)palette_colors[sector];

        for (s32 i = 0; i < CELL_COUNT; i++)
        {
            if (cell->is_lit)
            {
                has_lit_cell = true;

                if (cell->is_breaking)
                {
                    is_breaking = true;
                }

                float time = cell->time;

                switch (cell->step)
                {
                case BattleGuardCell::STEP_FLASH:
                    memcpy(&colors[g_guard_cell_palette_indices[i]], g_guard_cell_flash_colors, CELL_COLORS_SIZE);
                    cell->step = BattleGuardCell::STEP_BRIGHTEN;
                    break;
                case BattleGuardCell::STEP_BRIGHTEN:
                    if (time >= 3.0f)
                    {
                        u32 value;

                        if (!cell->is_breaking)
                        {
                            value = 0xFFFFFFFF;
                        }
                        else
                        {
                            value = 0xFF4040FF;
                        }

                        fill_cell(&colors[g_guard_cell_palette_indices[i]], value);
                        cell->step = BattleGuardCell::STEP_HOLD;
                    }

                    break;
                case BattleGuardCell::STEP_HOLD:
                    if (13.0f <= time)
                    {
                        cell->step = BattleGuardCell::STEP_COOL;
                    }

                    break;
                case BattleGuardCell::STEP_COOL:
                {
                    const BattleCellColor* source;

                    if (!cell->is_breaking)
                    {
                        source = g_guard_cell_colors;
                    }
                    else
                    {
                        source = g_guard_cell_breaking_colors;
                    }

                    if (time < 38.0f)
                    {
                        cool_cell(&colors[g_guard_cell_palette_indices[i]]);
                    }
                    else
                    {
                        memcpy(&colors[g_guard_cell_palette_indices[i]], source, CELL_COLORS_SIZE);
                        time = 0.0f;
                        cell->step = BattleGuardCell::STEP_DIM;
                    }

                    break;
                }
                case BattleGuardCell::STEP_DIM:
                {
                    BattleCellColor* color = &colors[g_guard_cell_palette_indices[i] + 1];
                    fade_color(color, 200.0f, 20.0f, time);

                    if (time >= 10.0f)
                    {
                        cell->step = BattleGuardCell::STEP_FADE_OUT;
                        time = 0.0f;

                        if (cell->is_breaking && fragments != 0)
                        {
                            throw_fragments(sector, i, &center);
                        }
                    }

                    break;
                }
                case BattleGuardCell::STEP_FADE_OUT:
                {
                    BattleCellColor* color = &colors[g_guard_cell_palette_indices[i]];
                    fade_color(color, 128.0f, 12.8f, time);

                    if (time >= 10.0f)
                    {
                        cell->time = 0.0f;
                        cell->is_lit = 0;
                        cell->step = BattleGuardCell::STEP_FLASH;
                        cell++;
                        continue;
                    }

                    break;
                }
                }

                if (!cell->is_breaking)
                {
                    time += frame_time;
                }
                else
                {
                    time += 10.0f * frame_time;
                }

                cell->time = time;
            }

            cell++;
        }
    }

    if (is_shown != has_lit_cell)
    {
        lib_scene_set_hidden(&scene, (bool)(has_lit_cell ? 0 : 1));
        is_shown = has_lit_cell;

        for (s32 i = 0; i < SECTOR_COUNT; i++)
        {
            palettes[i]->id++;
        }
    }

    if (!is_breaking && fragments != 0)
    {
        fragments->is_finished = 1;
        fragments = 0;
    }

    BattleModelObject::update();
}

/**
 * @brief Set the color of the ambient light; parts below zero become zero.
 * @param red Red.
 * @param green Green.
 * @param blue Blue.
 */
static inline void set_ambient_light(float red, float green, float blue)
{
    LibLightList* lights = g_light_list;

    if (red < 0.0f)
    {
        red = 0.0f;
    }

    if (green < 0.0f)
    {
        green = 0.0f;
    }

    if (blue < 0.0f)
    {
        blue = 0.0f;
    }

    lights->ambient.x = red;
    lights->ambient.y = green;
    lights->ambient.z = blue;
}

/**
 * @brief Give the sphere its own copy of the palettes, all black, with texture IDs that differ for each actor.
 * @param model_data Model file with the palettes.
 */
inline void BattleGutsGuardModel::create_palettes(void* model_data)
{
    palette_memory = new (281, g_guts_guard_object_cpp_name) u8[PALETTES_SIZE + 0x80];
    s32 palette_data = align_128((u32)palette_memory);
    memcpy((void*)palette_data, (void*)((s32)model_data + PALETTES_OFFSET), PALETTES_SIZE);
    s32 texture_id = ((BattleActor*)target)->battle_slot * SECTOR_COUNT + FIRST_TEXTURE_ID;

    for (s32 i = 0; i < SECTOR_COUNT; i++)
    {
        u8* palette = (u8*)(palette_data + g_guard_palette_offsets[i]);
        LibImageHeader* image = (LibImageHeader*)(palette + PALETTE_IMAGE_OFFSET);
        palettes[i] = image;
        *(s32*)image->name = texture_id + i;
        printf(g_guts_guard_texture_user_id_text, texture_id + i);
        image->id = 1;
        palette_colors[i] = (u32*)(palette + PALETTE_COLORS_OFFSET);
        cell_model->images[i] = image;
    }

    for (s32 i = 0; i < SECTOR_COUNT; i++)
    {
        memset(palette_colors[i], 0, PALETTE_COLORS_SIZE);
    }
}

/**
 * @brief Load the sphere, give it its own palettes, and size it to its actor. It starts hidden.
 * @param model_data Model file.
 * @param shape_data Shape file, or zero.
 * @param owns_shape_data Nonzero when the sphere frees the shape file.
 * @return One, or zero when the model could not be made.
 */
u8 BattleGutsGuardModel::load(void* model_data, s32 shape_data, s32 owns_shape_data)
{
    FieldVec4A scale;
    FieldVec4A target_scale;
    this->shape_data = shape_data;
    this->owns_shape_data = owns_shape_data;
    lib_scene_use_data(&scene, (u8*)model_data);
    float ambient_red = g_light_list->ambient.x;
    float ambient_green = g_light_list->ambient.y;
    float ambient_blue = g_light_list->ambient.z;

    bool is_built = lib_scene_build_objects(&scene, g_battle->app->display, g_update_list, g_light_list, g_display_manager, (LibRenderer*)g_renderer, 0);
    scene.skip_static_model_updates(1);
    lib_scene_enable_box_cull(&scene, 1);

    if (!is_built)
    {
        return 0;
    }

    set_ambient_light(ambient_red, ambient_green, ambient_blue);
    sound_emitter = (LibTransform*)lib_find_transform_entry(&scene, g_root_text_2);
    sound_emitter->set_orientation((const LibVector4*)&rotation);
    sound_emitter->set_scale_vector((const LibVector4*)&model_scale);
    sound_emitter->set_translation_vector((const LibVector4*)&position);
    debug_label = new (241, g_guts_guard_object_cpp_name) BattleDebugLabel;
    debug_label->followed = lib_find_renderable_entry(&scene, 0);
    g_update_list->append_node(debug_label, -1);

    if (shape_data != 0)
    {
        bind_shape_resource(&shape, (void*)align_128(shape_data));
        bind_shape_transforms(&shape, &scene);
        shape_lines = new (254, g_guts_guard_object_cpp_name) BattleShapeLines((FieldShapeResource*)&shape);
        battle_show_shape_lines((BattleShapeLines*)shape_lines);
    }

    lib_scene_set_fog(&scene, has_fog != 0, 0);
    LibColorModel* part = (LibColorModel*)lib_find_renderable_entry(&scene, 0);

    while (part != 0)
    {
        part->sets_alpha_bit = 1;
        part->header_dirty = 1;
        part = (LibColorModel*)lib_find_next_renderable_entry(&scene, part);
    }

    cell_model = (BattleReplacedTextureModel*)lib_find_renderable_entry(&scene, g_gg01_text);
    create_palettes(model_data);
    lib_scene_set_hidden(&scene, true);
    get_target_scale(&target_scale, 1);
    scale = model_scale = target_scale;
    radius = 133.0f * scale.x;
    object_kind |= LIB_OBJECT_UPDATES_ON_SCRATCHPAD;
    return 1;
}

/** @brief Free the palettes and let the fragments end. */
BattleGutsGuardModel::~BattleGutsGuardModel()
{
    delete[] palette_memory;
    palette_memory = 0;

    if (fragments != 0)
    {
        fragments->is_finished = 1;
        fragments = 0;
    }

    FlushCache(0);
}
