#ifndef SO3_OVERLAYS_LIB_PARTICLE_TRAILS_H
#define SO3_OVERLAYS_LIB_PARTICLE_TRAILS_H

#include "overlays/lib/particle_grid.h"

/**
 * @brief Give a trail element the color, or only the alpha, of what comes before it.
 * @param color Color of the element.
 * @param newer Element before it, or the particle.
 */
template <s32 COLOR_MODE> static inline void lib_shift_trail_color(FieldVec4A* color, const LibParticleCell* newer)
{
    if (COLOR_MODE == LIB_TRAIL_COLOR_OWN_FADING)
    {
        color->w = newer->get_color().w;
    }
    else if (COLOR_MODE != LIB_TRAIL_COLOR_OWN)
    {
        *color = newer->get_color();
    }
}

/**
 * @brief Fade a trail element by its distance from the particle.
 * @param out Vertex of the element.
 * @param alpha_step Alpha every column loses.
 * @param column Column of the element.
 */
static inline void lib_fade_trail_element(LibParticleVertex* out, const float& alpha_step, s32 column)
{
    float alpha = out->color.w;
    alpha -= alpha_step * column;
    alpha = ee_max(alpha, 0.0f);
    out->color.w = alpha;
}

/**
 * @brief Move the trails of the next live cells on and write them, for one combination of the grid's trail settings.
 * @param grid Grid that owns the trails.
 * @param size_bits Bits of the particle size, only used with WRITE_SIZE.
 * @param capacity Number of vertices that fit.
 * @param output First vertex; every cell starts a row of the grid's columns.
 * @param column_count Columns of the grid: the particle and its trail elements.
 * @param cursor First cell to look at.
 * @param cell_limit Number of cells.
 * @param words Bits of the live cells.
 * @param mask Bit of the first cell in its word.
 * @param word_index Word after the first cell's.
 * @param written Number of vertices written so far.
 * @param live_word Word with the first cell's bit.
 * @see LibTrailMode and LibTrailColorMode for the template's constants.
 */
template <s32 TRAIL_MODE, s32 COLOR_MODE, bool WRITE_SIZE, class Cell>
static inline void lib_advance_trail_rows(LibGridEmitter<Cell>* grid, u32 size_bits, s32 capacity, LibParticleVertex*& output, s32& column_count,
                                          s32& cursor, s32& cell_limit, const u64*& words, u64& mask, s32& word_index, s32& written, u64& live_word)
{
    while (written < capacity && cursor < cell_limit)
    {
        u64 live = lib_take_next_bit(live_word, mask, word_index, words);

        cursor++;

        if (live)
        {
            // TODO: One combination looks up the cell before the index, like it was typed in by hand. I don't see why it would
            // differ, so there's probably a shape that gives both.
            const bool cell_first = TRAIL_MODE == LIB_TRAIL_ON_SPHERE && COLOR_MODE == LIB_TRAIL_COLOR_FOLLOW_FADING && !WRITE_SIZE;
            Cell* first_cell;

            if (cell_first)
            {
                first_cell = &grid->cells[cursor - 1];
            }

            s32 element_index = cursor * (column_count - 1) - 1;
            Cell* cell;
            FieldVec4B sphere_position;

            if (TRAIL_MODE == LIB_TRAIL_ON_SPHERE)
            {
                cell = cell_first ? first_cell : &grid->cells[cursor - 1];
                sphere_position.set(cell->position);
                lib_normalize_vector3(&sphere_position.x);
                sphere_position.x *= grid->trail_scale;
                sphere_position.y *= grid->trail_scale;
                sphere_position.z *= grid->trail_scale;
            }

            for (s32 column = column_count - 1; column >= 2; column--)
            {
                LibParticleVertex* out = &output[column];
                LibTrailElement* element = &grid->trails[element_index--];
                LibTrailElement* newer = element - 1;
                FieldVec4B* position;

                if (TRAIL_MODE != LIB_TRAIL_ON_SPHERE)
                {
                    position = &element->position;
                }

                FieldVec4A* color = &element->color;

                if (TRAIL_MODE == LIB_TRAIL_FOLLOW)
                {
                    position->set(newer->get_position());
                }

                out->position.set(TRAIL_MODE == LIB_TRAIL_ON_SPHERE ? sphere_position : *position);

                vu0_load_vf1(&out->position);

                lib_shift_trail_color<COLOR_MODE>(color, newer);

                out->set_color(*color);

                if (COLOR_MODE == LIB_TRAIL_COLOR_FOLLOW_FADING)
                {
                    lib_fade_trail_element(out, grid->trail_alpha_step, column);
                }

                LibParticleShape* shape = &element->shape;
                shape->packed = newer->get_shape().packed;
                out->shape.packed = shape->packed;

                if (COLOR_MODE == LIB_TRAIL_COLOR_OWN_FADING)
                {
                    lib_fade_trail_element(out, grid->trail_alpha_step, column);
                }

                ee_prefetch(newer - 1);
                vu0_extend_bounds_vf1();
            }

            LibParticleVertex* out = &output[1];
            LibTrailElement* element = &grid->trails[element_index];
            Cell* source = TRAIL_MODE == LIB_TRAIL_ON_SPHERE ? cell : &grid->cells[cursor - 1];
            FieldVec4B* position;

            if (TRAIL_MODE != LIB_TRAIL_ON_SPHERE)
            {
                position = &element->position;
            }

            FieldVec4A* color = &element->color;

            if (TRAIL_MODE == LIB_TRAIL_FOLLOW)
            {
                position->set(source->get_position());
            }

            out->position.set(TRAIL_MODE == LIB_TRAIL_ON_SPHERE ? sphere_position : *position);

            vu0_load_vf1(&out->position);

            lib_shift_trail_color<COLOR_MODE>(color, source);

            out->set_color(*color);

            if (COLOR_MODE == LIB_TRAIL_COLOR_FOLLOW_FADING || COLOR_MODE == LIB_TRAIL_COLOR_OWN_FADING)
            {
                out->color.w = ee_max(out->color.w - grid->trail_alpha_step, 0.0f);
            }

            LibParticleShape* shape = &element->shape;
            out->shape.packed = shape->packed;

            if (WRITE_SIZE)
            {
                out->shape.size_bits = size_bits;
                shape->size_bits = size_bits;
            }

            ee_prefetch(source - 1);
            vu0_extend_bounds_vf1();

            if (WRITE_SIZE)
            {
                output->shape.size_bits = size_bits;
            }

            written += column_count;
            output += column_count;
        }
    }
}

/**
 * @brief Move the trails of the next live cells on and write them.
 * @param capacity Number of vertices that fit.
 * @param vertices First vertex; every cell starts a row of the grid's columns.
 * @param write_size Whether to write the particle size too.
 */
template <class Cell> void LibGridEmitter<Cell>::advance_trails(s32 capacity, void* vertices, bool write_size)
{
    LibParticleVertex* output = static_cast<LibParticleVertex*>(vertices);
    s32 column_count = columns;
    s32 cursor = this->cursor;
    s32 cell_limit = cell_count;
    const u64* words = live_cells->bits;
    u64 mask = (u64)1 << (cursor & 63);
    s32 word_index = cursor / 64;
    s32 written = 0;
    u64 live_word = words[word_index++];

    switch (trail_mode)
    {
    case LIB_TRAIL_FOLLOW:
        if (write_size)
        {
            u32 size_bits = *reinterpret_cast<u32*>(&particle_size);

            switch (trail_color_mode)
            {
            case LIB_TRAIL_COLOR_OWN_FADING:
                lib_advance_trail_rows<LIB_TRAIL_FOLLOW, LIB_TRAIL_COLOR_OWN_FADING, true>(this, size_bits, capacity, output, column_count, cursor, cell_limit, words, mask, word_index, written, live_word);
                break;
            case LIB_TRAIL_COLOR_FOLLOW_FADING:
                lib_advance_trail_rows<LIB_TRAIL_FOLLOW, LIB_TRAIL_COLOR_FOLLOW_FADING, true>(this, size_bits, capacity, output, column_count, cursor, cell_limit, words, mask, word_index, written, live_word);
                break;
            case LIB_TRAIL_COLOR_OWN:
                lib_advance_trail_rows<LIB_TRAIL_FOLLOW, LIB_TRAIL_COLOR_OWN, true>(this, size_bits, capacity, output, column_count, cursor, cell_limit, words, mask, word_index, written, live_word);
                break;
            case LIB_TRAIL_COLOR_FOLLOW:
                lib_advance_trail_rows<LIB_TRAIL_FOLLOW, LIB_TRAIL_COLOR_FOLLOW, true>(this, size_bits, capacity, output, column_count, cursor, cell_limit, words, mask, word_index, written, live_word);
                break;
            }
        }
        else
        {
            switch (trail_color_mode)
            {
            case LIB_TRAIL_COLOR_OWN_FADING:
                lib_advance_trail_rows<LIB_TRAIL_FOLLOW, LIB_TRAIL_COLOR_OWN_FADING, false>(this, 0, capacity, output, column_count, cursor, cell_limit, words, mask, word_index, written, live_word);
                break;
            case LIB_TRAIL_COLOR_FOLLOW_FADING:
                lib_advance_trail_rows<LIB_TRAIL_FOLLOW, LIB_TRAIL_COLOR_FOLLOW_FADING, false>(this, 0, capacity, output, column_count, cursor, cell_limit, words, mask, word_index, written, live_word);
                break;
            case LIB_TRAIL_COLOR_OWN:
                lib_advance_trail_rows<LIB_TRAIL_FOLLOW, LIB_TRAIL_COLOR_OWN, false>(this, 0, capacity, output, column_count, cursor, cell_limit, words, mask, word_index, written, live_word);
                break;
            case LIB_TRAIL_COLOR_FOLLOW:
                lib_advance_trail_rows<LIB_TRAIL_FOLLOW, LIB_TRAIL_COLOR_FOLLOW, false>(this, 0, capacity, output, column_count, cursor, cell_limit, words, mask, word_index, written, live_word);
                break;
            }
        }

        break;
    case LIB_TRAIL_STAY:
        if (write_size)
        {
            u32 size_bits = *reinterpret_cast<u32*>(&particle_size);

            switch (trail_color_mode)
            {
            case LIB_TRAIL_COLOR_OWN_FADING:
                lib_advance_trail_rows<LIB_TRAIL_STAY, LIB_TRAIL_COLOR_OWN_FADING, true>(this, size_bits, capacity, output, column_count, cursor, cell_limit, words, mask, word_index, written, live_word);
                break;
            case LIB_TRAIL_COLOR_FOLLOW_FADING:
                lib_advance_trail_rows<LIB_TRAIL_STAY, LIB_TRAIL_COLOR_FOLLOW_FADING, true>(this, size_bits, capacity, output, column_count, cursor, cell_limit, words, mask, word_index, written, live_word);
                break;
            case LIB_TRAIL_COLOR_OWN:
                lib_advance_trail_rows<LIB_TRAIL_STAY, LIB_TRAIL_COLOR_OWN, true>(this, size_bits, capacity, output, column_count, cursor, cell_limit, words, mask, word_index, written, live_word);
                break;
            case LIB_TRAIL_COLOR_FOLLOW:
                lib_advance_trail_rows<LIB_TRAIL_STAY, LIB_TRAIL_COLOR_FOLLOW, true>(this, size_bits, capacity, output, column_count, cursor, cell_limit, words, mask, word_index, written, live_word);
                break;
            }
        }
        else
        {
            switch (trail_color_mode)
            {
            case LIB_TRAIL_COLOR_OWN_FADING:
                lib_advance_trail_rows<LIB_TRAIL_STAY, LIB_TRAIL_COLOR_OWN_FADING, false>(this, 0, capacity, output, column_count, cursor, cell_limit, words, mask, word_index, written, live_word);
                break;
            case LIB_TRAIL_COLOR_FOLLOW_FADING:
                lib_advance_trail_rows<LIB_TRAIL_STAY, LIB_TRAIL_COLOR_FOLLOW_FADING, false>(this, 0, capacity, output, column_count, cursor, cell_limit, words, mask, word_index, written, live_word);
                break;
            case LIB_TRAIL_COLOR_OWN:
                lib_advance_trail_rows<LIB_TRAIL_STAY, LIB_TRAIL_COLOR_OWN, false>(this, 0, capacity, output, column_count, cursor, cell_limit, words, mask, word_index, written, live_word);
                break;
            case LIB_TRAIL_COLOR_FOLLOW:
                lib_advance_trail_rows<LIB_TRAIL_STAY, LIB_TRAIL_COLOR_FOLLOW, false>(this, 0, capacity, output, column_count, cursor, cell_limit, words, mask, word_index, written, live_word);
                break;
            }
        }

        break;
    case LIB_TRAIL_ON_SPHERE:
        if (write_size)
        {
            u32 size_bits = *reinterpret_cast<u32*>(&particle_size);

            switch (trail_color_mode)
            {
            case LIB_TRAIL_COLOR_OWN_FADING:
                lib_advance_trail_rows<LIB_TRAIL_ON_SPHERE, LIB_TRAIL_COLOR_OWN_FADING, true>(this, size_bits, capacity, output, column_count, cursor, cell_limit, words, mask, word_index, written, live_word);
                break;
            case LIB_TRAIL_COLOR_FOLLOW_FADING:
                lib_advance_trail_rows<LIB_TRAIL_ON_SPHERE, LIB_TRAIL_COLOR_FOLLOW_FADING, true>(this, size_bits, capacity, output, column_count, cursor, cell_limit, words, mask, word_index, written, live_word);
                break;
            case LIB_TRAIL_COLOR_OWN:
                lib_advance_trail_rows<LIB_TRAIL_ON_SPHERE, LIB_TRAIL_COLOR_OWN, true>(this, size_bits, capacity, output, column_count, cursor, cell_limit, words, mask, word_index, written, live_word);
                break;
            case LIB_TRAIL_COLOR_FOLLOW:
                lib_advance_trail_rows<LIB_TRAIL_ON_SPHERE, LIB_TRAIL_COLOR_FOLLOW, true>(this, size_bits, capacity, output, column_count, cursor, cell_limit, words, mask, word_index, written, live_word);
                break;
            }
        }
        else
        {
            switch (trail_color_mode)
            {
            case LIB_TRAIL_COLOR_OWN_FADING:
                lib_advance_trail_rows<LIB_TRAIL_ON_SPHERE, LIB_TRAIL_COLOR_OWN_FADING, false>(this, 0, capacity, output, column_count, cursor, cell_limit, words, mask, word_index, written, live_word);
                break;
            case LIB_TRAIL_COLOR_FOLLOW_FADING:
                lib_advance_trail_rows<LIB_TRAIL_ON_SPHERE, LIB_TRAIL_COLOR_FOLLOW_FADING, false>(this, 0, capacity, output, column_count, cursor, cell_limit, words, mask, word_index, written, live_word);
                break;
            case LIB_TRAIL_COLOR_OWN:
                lib_advance_trail_rows<LIB_TRAIL_ON_SPHERE, LIB_TRAIL_COLOR_OWN, false>(this, 0, capacity, output, column_count, cursor, cell_limit, words, mask, word_index, written, live_word);
                break;
            case LIB_TRAIL_COLOR_FOLLOW:
                lib_advance_trail_rows<LIB_TRAIL_ON_SPHERE, LIB_TRAIL_COLOR_FOLLOW, false>(this, 0, capacity, output, column_count, cursor, cell_limit, words, mask, word_index, written, live_word);
                break;
            }
        }

        break;
    }
}

#endif
