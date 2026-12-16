#include "include_asm.h"
#include "overlays/1067-00/field_runtime.h"
#include "overlays/1067-00/text_00212560.h"
#include "overlays/1067-00/text_0020E4B0.h"
#include "overlays/1067-00/text_0027E520.h"
#include "overlays/1067-00/text_001ED7E0.h"
#include "overlays/lib/panel.h"
#include "main/utility.h"
#include "overlays/lib/movie_player.h"

typedef struct FieldAttached217CE0
{
    u8 unk00[0xCD];
    u8 flag;
} FieldAttached217CE0;

struct FieldObject217CE0
{
    u8 unk00[0x554];
    FieldAttached217CE0* slots[16];
    FieldAttached217CE0* special;
};

extern "C" u32 D_001B65B4;

/**
 * @brief Set the command flag from the next script word when its low nibble is below two, otherwise store the flag as
 * the script result.
 * @param object Script command receiver.
 * @param count Number of command operand words.
 * @return Always 1.
 */
s32 func_00212560(FieldScriptObject151D40* object, u32 count)
{
    s32 word = *object->unk548;

    if ((word & 0xF) < 2)
    {
        reinterpret_cast<FieldClass151D40*>(object)->func_slot3B8(word);
    }
    else
    {
        object->unk424 = object->unk4C8_0;
    }

    return 1;
}

void func_002125C0(FieldScriptObject151D40* object, u32 value)
{
    object->unk4C8_0 = (value & 1) != 0;
}

/**
 * @brief Read a key, a mode, five parameters, a position and a colour, and start them on the script's effect object,
 * creating it first; nothing happens when the object already exists.
 * @param object Script command receiver.
 * @param count Number of command operand words.
 * @return Always 1.
 */
s32 func_002125E0(FieldScriptObject151D40* object, u32 count)
{
    FieldClass1516A0* script = reinterpret_cast<FieldClass1516A0*>(object);
    FieldVec4A position;
    FieldVec4A colour;
    s32 key = *object->unk548++;
    s32 mode = *object->unk548++;
    float a = *reinterpret_cast<const float*>(object->unk548++);
    float b = *reinterpret_cast<const float*>(object->unk548++);
    float c = *reinterpret_cast<const float*>(object->unk548++);
    float d = *reinterpret_cast<const float*>(object->unk548++);
    float e = *reinterpret_cast<const float*>(object->unk548++);
    position.x = *reinterpret_cast<const float*>(object->unk548++);
    position.y = *reinterpret_cast<const float*>(object->unk548++);
    position.z = *reinterpret_cast<const float*>(object->unk548++);
    position.w = 1.0f;
    colour.x = *reinterpret_cast<const float*>(object->unk548++);
    colour.y = *reinterpret_cast<const float*>(object->unk548++);
    colour.z = *reinterpret_cast<const float*>(object->unk548++);
    colour.w = *reinterpret_cast<const float*>(object->unk548++);

    if (!script->unk5d0)
    {
        script->unk5d0 = new (0) FieldClass157020;

        if (script->unk5d0)
        {
            g_update_list->append_node(script->unk5d0, -1);
            func_0028CD10(script->unk5d0, key, mode, a, d, e, b, c, &position, &colour);
        }
    }

    return 1;
}

s32 func_002127C0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_002127D0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

/** Partial view of the script's FieldClass157020 movie slot. */
struct FieldMovieSlot157020
{
    u8 unk00[0x18];
    LibMoviePlayer* movie;
    u8 unk1c[8];
    u8 unk24_0 : 1;
    u8 unk24_1 : 1;
    u8 unk24_2_7 : 6;
};

/**
 * @brief Read a movie's current frame.
 * @param movie Playing movie.
 * @return Frame number.
 */
static inline s32 movie_frame(const LibMoviePlayer* movie)
{
    return movie->decoder.state->current_frame;
}

/**
 * @brief Read the movie slot's frame, counting a started movie as at least frame one.
 * @param slot Movie slot.
 * @param movie Slot's movie.
 * @return Zero before the slot starts, otherwise the frame, at least one.
 */
static inline s32 slot_frame(const FieldMovieSlot157020* slot, const LibMoviePlayer* movie)
{
    if (!slot->unk24_1)
    {
        return 0;
    }

    if (!movie)
    {
        return 1;
    }

    s32 frame = movie_frame(movie);

    if (frame == 0)
    {
        return 1;
    }

    return frame;
}

/**
 * @brief Read the movie player's frame once it has started.
 * @param player Movie player object.
 * @param movie Player's movie.
 * @return Zero before the player starts, otherwise the frame.
 */
static inline s32 player_frame(const FieldClass157040* player, const LibMoviePlayer* movie)
{
    if (!player->unk30_1)
    {
        return 0;
    }

    return movie_frame(movie);
}

/**
 * @brief Wait on the script's movie: a negative operand stores its frame as the result, zero waits for it to end,
 * and a positive operand waits until it reaches that frame unless skipping is flagged.
 * @param object Script command receiver.
 * @param count Number of command operand words.
 * @return Zero to run the command again, otherwise one.
 */
s32 func_002127E0(FieldScriptObject151D40* object, u32 count)
{
    FieldClass1516A0* script = reinterpret_cast<FieldClass1516A0*>(object);
    s32 target = 0;
    s32 frame;
    LibMoviePlayer* movie;

    if (count)
    {
        target = *object->unk548;
    }

    FieldMovieSlot157020* slot = reinterpret_cast<FieldMovieSlot157020*>(script->unk5d0);
    movie = 0;

    if (slot)
    {
        movie = slot->movie;

        if (!movie)
        {
            object->unk14 = 1.0f;
            return 0;
        }

        frame = slot_frame(slot, movie);
    }

    FieldClass157040* other = reinterpret_cast<FieldClass157040*>(script->unk5cc);

    if (other)
    {
        movie = other->player;

        if (!movie)
        {
            object->unk14 = 1.0f;
            return 0;
        }

        frame = player_frame(other, movie);
    }

    if (target < 0)
    {
        if (movie)
        {
            object->unk424 = frame;
        }
        else
        {
            object->unk424 = 0;
        }
    }
    else if (target == 0)
    {
        if (movie)
        {
            object->unk14 = 1.0f;
            return 0;
        }

        g_field_context_ref->context->unkdf_2 = false;
    }
    else if (movie && !g_field_context_ref->context->unkdf_2 && movie_frame(movie) < target)
    {
        object->unk14 = 1.0f;
        return 0;
    }

    return 1;
}

/**
 * @brief Create the script's FieldClass157040 once, add it to the update list and give it the next two script words.
 * @param object Script command receiver.
 * @param count Number of command operand words.
 * @return Always 1.
 */
s32 func_002129A0(FieldScriptObject151D40* object, u32 count)
{
    FieldClass1516A0* script = reinterpret_cast<FieldClass1516A0*>(object);

    if (script->unk5cc)
    {
        return 1;
    }

    script->unk5cc = (LibListObject*)new (0) FieldClass157040;

    if (!script->unk5cc)
    {
        object->unk14 = 1.0f;
        return 1;
    }

    g_update_list->append_node(script->unk5cc, -1);
    s32 first = *object->unk548++;
    func_0028DF10((FieldClass157040*)script->unk5cc, first, *object->unk548);
    object->unk14 = 2.0f;
    return 1;
}

s32 func_00212A50(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212A60(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212A70(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212A80(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212A90(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212AA0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212AB0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212AC0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212AD0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212AE0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212AF0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212B00(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212B10(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212B20(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212B30(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212B40(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212B50(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212B60(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212B70(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212B80(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212B90(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212BA0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212BB0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212BC0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212BD0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212BE0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212BF0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212C00(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212C10(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212C20(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212C30(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212C40(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212C50(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212C60(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212C70(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212C80(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212C90(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212CA0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212CB0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212CC0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212CD0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212CE0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212CF0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212D00(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212D10(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212D20(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212D30(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212D40(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212D50(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212D60(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212D70(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212D80(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212D90(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212DA0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212DB0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212DC0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212DD0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212DE0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212DF0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212E00(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212E10(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212E20(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212E30(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212E40(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212E50(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212E60(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212E70(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212E80(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212E90(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212EA0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212EB0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212EC0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212ED0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212EE0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212EF0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212F00(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212F10(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212F20(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212F30(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212F40(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212F50(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212F60(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212F70(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212F80(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212F90(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212FA0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212FB0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212FC0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212FD0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212FE0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212FF0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213000(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213010(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213020(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213030(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213040(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213050(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213060(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213070(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213080(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213090(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_002130A0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_002130B0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_002130C0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_002130D0(FieldScriptObject151D40* object, u32 count)
{
    D_001B65B4 = *object->unk548;
    return 1;
}

s32 func_002130F0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213100(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213110(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213120(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213130(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213140(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213150(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213160(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213170(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213180(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213190(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_002131A0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_002131B0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_002131C0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_002131D0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_002131E0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_002131F0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213200(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213210(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213220(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213230(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213240(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213250(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213260(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213270(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213280(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213290(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_002132A0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_002132B0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_002132C0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_002132D0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_002132E0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_002132F0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213300(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213310(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213320(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213330(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213340(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213350(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213360(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213370(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213380(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213390(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_002133A0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_002133B0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_002133C0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_002133D0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_002133E0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_002133F0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213400(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213410(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213420(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213430(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213440(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213450(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213460(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213470(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213480(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213490(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_002134A0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_002134B0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_002134C0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_002134D0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_002134E0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_002134F0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213500(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213510(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213520(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213530(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213540(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213550(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213560(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213570(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213580(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213590(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_002135A0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_002135B0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_002135C0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_002135D0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_002135E0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_002135F0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213600(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213610(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213620(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213630(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213640(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213650(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213660(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213670(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213680(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213690(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_002136A0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_002136B0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_002136C0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_002136D0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

/** Script command handler, called with the number of operand words; returns zero to wait. */
typedef s32 (FieldClass151D40::*FieldScriptHandler)(u32 count);

// TODO: The game assigns member-function constants here; ours are read back from the data they compiled to.
struct FieldScriptHandlerConstant
{
    FieldScriptHandler handler;
} __attribute__((aligned(16)));

extern "C" FieldScriptHandler D_32A900[253];
extern "C" const FieldScriptHandlerConstant D_3015A0[248];

/**
 * @brief Fill the script command handler table.
 * @param script Unused.
 */
extern "C" void func_002136E0(FieldClass151D40* script)
{
    D_32A900[0] = D_3015A0[0].handler;
    D_32A900[1] = D_3015A0[1].handler;
    D_32A900[2] = D_3015A0[2].handler;
    D_32A900[3] = D_3015A0[3].handler;
    D_32A900[4] = D_3015A0[4].handler;
    D_32A900[5] = D_3015A0[5].handler;
    D_32A900[6] = D_3015A0[6].handler;
    D_32A900[7] = D_3015A0[7].handler;
    D_32A900[9] = D_3015A0[8].handler;
    D_32A900[10] = D_3015A0[9].handler;
    D_32A900[11] = D_3015A0[10].handler;
    D_32A900[12] = D_3015A0[11].handler;
    D_32A900[13] = D_3015A0[12].handler;
    D_32A900[14] = D_3015A0[13].handler;
    D_32A900[16] = D_3015A0[14].handler;
    D_32A900[17] = D_3015A0[15].handler;
    D_32A900[18] = D_3015A0[16].handler;
    D_32A900[19] = D_3015A0[17].handler;
    D_32A900[20] = D_3015A0[18].handler;
    D_32A900[21] = D_3015A0[19].handler;
    D_32A900[22] = D_3015A0[20].handler;
    D_32A900[23] = D_3015A0[21].handler;
    D_32A900[24] = D_3015A0[22].handler;
    D_32A900[25] = D_3015A0[23].handler;
    D_32A900[26] = D_3015A0[24].handler;
    D_32A900[27] = D_3015A0[25].handler;
    D_32A900[28] = D_3015A0[26].handler;
    D_32A900[29] = D_3015A0[27].handler;
    D_32A900[30] = D_3015A0[28].handler;
    D_32A900[31] = D_3015A0[29].handler;
    D_32A900[32] = D_3015A0[30].handler;
    D_32A900[33] = D_3015A0[31].handler;
    D_32A900[34] = D_3015A0[32].handler;
    D_32A900[35] = D_3015A0[33].handler;
    D_32A900[36] = D_3015A0[34].handler;
    D_32A900[37] = D_3015A0[35].handler;
    D_32A900[38] = D_3015A0[36].handler;
    D_32A900[39] = D_3015A0[37].handler;
    D_32A900[40] = D_3015A0[38].handler;
    D_32A900[41] = D_3015A0[39].handler;
    D_32A900[42] = D_3015A0[40].handler;
    D_32A900[43] = D_3015A0[41].handler;
    D_32A900[44] = D_3015A0[42].handler;
    D_32A900[45] = D_3015A0[43].handler;
    D_32A900[46] = D_3015A0[44].handler;
    D_32A900[47] = D_3015A0[45].handler;
    D_32A900[48] = D_3015A0[46].handler;
    D_32A900[49] = D_3015A0[47].handler;
    D_32A900[50] = D_3015A0[48].handler;
    D_32A900[51] = D_3015A0[49].handler;
    D_32A900[52] = D_3015A0[50].handler;
    D_32A900[53] = D_3015A0[51].handler;
    D_32A900[54] = D_3015A0[52].handler;
    D_32A900[55] = D_3015A0[53].handler;
    D_32A900[56] = D_3015A0[54].handler;
    D_32A900[57] = D_3015A0[55].handler;
    D_32A900[58] = D_3015A0[56].handler;
    D_32A900[59] = D_3015A0[57].handler;
    D_32A900[60] = D_3015A0[58].handler;
    D_32A900[61] = D_3015A0[59].handler;
    D_32A900[62] = D_3015A0[60].handler;
    D_32A900[63] = D_3015A0[61].handler;
    D_32A900[64] = D_3015A0[62].handler;
    D_32A900[65] = D_3015A0[63].handler;
    D_32A900[66] = D_3015A0[64].handler;
    D_32A900[67] = D_3015A0[65].handler;
    D_32A900[68] = D_3015A0[66].handler;
    D_32A900[69] = D_3015A0[67].handler;
    D_32A900[70] = D_3015A0[68].handler;
    D_32A900[71] = D_3015A0[69].handler;
    D_32A900[72] = D_3015A0[70].handler;
    D_32A900[73] = D_3015A0[71].handler;
    D_32A900[74] = D_3015A0[72].handler;
    D_32A900[75] = D_3015A0[73].handler;
    D_32A900[76] = D_3015A0[74].handler;
    D_32A900[77] = D_3015A0[75].handler;
    D_32A900[78] = D_3015A0[76].handler;
    D_32A900[79] = D_3015A0[77].handler;
    D_32A900[80] = D_3015A0[78].handler;
    D_32A900[81] = D_3015A0[79].handler;
    D_32A900[82] = D_3015A0[80].handler;
    D_32A900[83] = D_3015A0[81].handler;
    D_32A900[84] = D_3015A0[82].handler;
    D_32A900[85] = D_3015A0[83].handler;
    D_32A900[86] = D_3015A0[84].handler;
    D_32A900[87] = D_3015A0[85].handler;
    D_32A900[88] = D_3015A0[86].handler;
    D_32A900[89] = D_3015A0[87].handler;
    D_32A900[90] = D_3015A0[88].handler;
    D_32A900[91] = D_3015A0[89].handler;
    D_32A900[92] = D_3015A0[90].handler;
    D_32A900[94] = D_3015A0[91].handler;
    D_32A900[95] = D_3015A0[92].handler;
    D_32A900[96] = D_3015A0[93].handler;
    D_32A900[97] = D_3015A0[94].handler;
    D_32A900[98] = D_3015A0[95].handler;
    D_32A900[99] = D_3015A0[96].handler;
    D_32A900[100] = D_3015A0[97].handler;
    D_32A900[101] = D_3015A0[98].handler;
    D_32A900[102] = D_3015A0[99].handler;
    D_32A900[103] = D_3015A0[100].handler;
    D_32A900[104] = D_3015A0[101].handler;
    D_32A900[105] = D_3015A0[102].handler;
    D_32A900[106] = D_3015A0[103].handler;
    D_32A900[107] = D_3015A0[104].handler;
    D_32A900[108] = D_3015A0[105].handler;
    D_32A900[109] = D_3015A0[106].handler;
    D_32A900[110] = D_3015A0[107].handler;
    D_32A900[111] = D_3015A0[108].handler;
    D_32A900[112] = D_3015A0[109].handler;
    D_32A900[113] = D_3015A0[110].handler;
    D_32A900[114] = D_3015A0[111].handler;
    D_32A900[115] = D_3015A0[112].handler;
    D_32A900[116] = D_3015A0[113].handler;
    D_32A900[117] = D_3015A0[114].handler;
    D_32A900[118] = D_3015A0[115].handler;
    D_32A900[119] = D_3015A0[116].handler;
    D_32A900[120] = D_3015A0[117].handler;
    D_32A900[121] = D_3015A0[118].handler;
    D_32A900[122] = D_3015A0[119].handler;
    D_32A900[123] = D_3015A0[120].handler;
    D_32A900[124] = D_3015A0[121].handler;
    D_32A900[125] = D_3015A0[122].handler;
    D_32A900[126] = D_3015A0[123].handler;
    D_32A900[127] = D_3015A0[124].handler;
    D_32A900[128] = D_3015A0[125].handler;
    D_32A900[129] = D_3015A0[126].handler;
    D_32A900[131] = D_3015A0[127].handler;
    D_32A900[132] = D_3015A0[128].handler;
    D_32A900[133] = D_3015A0[129].handler;
    D_32A900[134] = D_3015A0[130].handler;
    D_32A900[135] = D_3015A0[131].handler;
    D_32A900[136] = D_3015A0[132].handler;
    D_32A900[137] = D_3015A0[133].handler;
    D_32A900[138] = D_3015A0[134].handler;
    D_32A900[139] = D_3015A0[135].handler;
    D_32A900[140] = D_3015A0[136].handler;
    D_32A900[141] = D_3015A0[137].handler;
    D_32A900[142] = D_3015A0[138].handler;
    D_32A900[143] = D_3015A0[139].handler;
    D_32A900[144] = D_3015A0[140].handler;
    D_32A900[145] = D_3015A0[141].handler;
    D_32A900[146] = D_3015A0[142].handler;
    D_32A900[147] = D_3015A0[143].handler;
    D_32A900[148] = D_3015A0[144].handler;
    D_32A900[149] = D_3015A0[145].handler;
    D_32A900[150] = D_3015A0[146].handler;
    D_32A900[151] = D_3015A0[147].handler;
    D_32A900[152] = D_3015A0[148].handler;
    D_32A900[153] = D_3015A0[149].handler;
    D_32A900[154] = D_3015A0[150].handler;
    D_32A900[155] = D_3015A0[151].handler;
    D_32A900[156] = D_3015A0[152].handler;
    D_32A900[157] = D_3015A0[153].handler;
    D_32A900[158] = D_3015A0[154].handler;
    D_32A900[159] = D_3015A0[155].handler;
    D_32A900[160] = D_3015A0[156].handler;
    D_32A900[161] = D_3015A0[157].handler;
    D_32A900[162] = D_3015A0[158].handler;
    D_32A900[163] = D_3015A0[159].handler;
    D_32A900[164] = D_3015A0[160].handler;
    D_32A900[165] = D_3015A0[161].handler;
    D_32A900[166] = D_3015A0[162].handler;
    D_32A900[167] = D_3015A0[163].handler;
    D_32A900[168] = D_3015A0[164].handler;
    D_32A900[169] = D_3015A0[165].handler;
    D_32A900[170] = D_3015A0[166].handler;
    D_32A900[171] = D_3015A0[167].handler;
    D_32A900[172] = D_3015A0[168].handler;
    D_32A900[173] = D_3015A0[169].handler;
    D_32A900[174] = D_3015A0[170].handler;
    D_32A900[175] = D_3015A0[171].handler;
    D_32A900[177] = D_3015A0[172].handler;
    D_32A900[178] = D_3015A0[173].handler;
    D_32A900[179] = D_3015A0[174].handler;
    D_32A900[180] = D_3015A0[175].handler;
    D_32A900[181] = D_3015A0[176].handler;
    D_32A900[182] = D_3015A0[177].handler;
    D_32A900[183] = D_3015A0[178].handler;
    D_32A900[184] = D_3015A0[179].handler;
    D_32A900[185] = D_3015A0[180].handler;
    D_32A900[186] = D_3015A0[181].handler;
    D_32A900[187] = D_3015A0[182].handler;
    D_32A900[188] = D_3015A0[183].handler;
    D_32A900[189] = D_3015A0[184].handler;
    D_32A900[190] = D_3015A0[185].handler;
    D_32A900[191] = D_3015A0[186].handler;
    D_32A900[192] = D_3015A0[187].handler;
    D_32A900[193] = D_3015A0[188].handler;
    D_32A900[194] = D_3015A0[189].handler;
    D_32A900[195] = D_3015A0[190].handler;
    D_32A900[196] = D_3015A0[191].handler;
    D_32A900[197] = D_3015A0[192].handler;
    D_32A900[198] = D_3015A0[193].handler;
    D_32A900[199] = D_3015A0[194].handler;
    D_32A900[200] = D_3015A0[195].handler;
    D_32A900[201] = D_3015A0[196].handler;
    D_32A900[202] = D_3015A0[197].handler;
    D_32A900[203] = D_3015A0[198].handler;
    D_32A900[204] = D_3015A0[199].handler;
    D_32A900[205] = D_3015A0[200].handler;
    D_32A900[206] = D_3015A0[201].handler;
    D_32A900[207] = D_3015A0[202].handler;
    D_32A900[208] = D_3015A0[203].handler;
    D_32A900[209] = D_3015A0[204].handler;
    D_32A900[210] = D_3015A0[205].handler;
    D_32A900[211] = D_3015A0[206].handler;
    D_32A900[212] = D_3015A0[207].handler;
    D_32A900[213] = D_3015A0[208].handler;
    D_32A900[214] = D_3015A0[209].handler;
    D_32A900[215] = D_3015A0[210].handler;
    D_32A900[216] = D_3015A0[211].handler;
    D_32A900[217] = D_3015A0[212].handler;
    D_32A900[218] = D_3015A0[213].handler;
    D_32A900[219] = D_3015A0[214].handler;
    D_32A900[220] = D_3015A0[215].handler;
    D_32A900[221] = D_3015A0[216].handler;
    D_32A900[222] = D_3015A0[217].handler;
    D_32A900[223] = D_3015A0[218].handler;
    D_32A900[224] = D_3015A0[219].handler;
    D_32A900[225] = D_3015A0[220].handler;
    D_32A900[226] = D_3015A0[221].handler;
    D_32A900[227] = D_3015A0[222].handler;
    D_32A900[228] = D_3015A0[223].handler;
    D_32A900[229] = D_3015A0[224].handler;
    D_32A900[230] = D_3015A0[225].handler;
    D_32A900[231] = D_3015A0[226].handler;
    D_32A900[232] = D_3015A0[227].handler;
    D_32A900[233] = D_3015A0[228].handler;
    D_32A900[234] = D_3015A0[229].handler;
    D_32A900[235] = D_3015A0[230].handler;
    D_32A900[236] = D_3015A0[231].handler;
    D_32A900[237] = D_3015A0[232].handler;
    D_32A900[238] = D_3015A0[233].handler;
    D_32A900[239] = D_3015A0[234].handler;
    D_32A900[240] = D_3015A0[235].handler;
    D_32A900[241] = D_3015A0[236].handler;
    D_32A900[242] = D_3015A0[237].handler;
    D_32A900[243] = D_3015A0[238].handler;
    D_32A900[244] = D_3015A0[239].handler;
    D_32A900[245] = D_3015A0[240].handler;
    D_32A900[246] = D_3015A0[241].handler;
    D_32A900[247] = D_3015A0[242].handler;
    D_32A900[248] = D_3015A0[243].handler;
    D_32A900[249] = D_3015A0[244].handler;
    D_32A900[250] = D_3015A0[245].handler;
    D_32A900[251] = D_3015A0[246].handler;
    D_32A900[252] = D_3015A0[247].handler;
}

extern "C" ResidentObject1B64F8* D_001B64F8;

extern "C" s16 func_40CC70(ResidentObject1B64F8* inventory, u16 item_type, u8 modification_number, u8 creator_id,
                           const u16* factors, bool new_item);

extern "C" s32 func_40C8F0(ResidentObject1B64F8* inventory, u16 item_type);

/**
 * @brief Find an item type's record.
 * @param state Game state holding the item types.
 * @param item_type Item type, 1 to 750.
 * @return The record, or null for an out-of-range type.
 */
static inline ItemCreationCategoryRecord* item_type_record(ResidentObject1B64F8* state, u16 item_type)
{
    u8 valid = item_type > 0 && item_type < 751;

    if (valid)
    {
        return &state->item_types[item_type - 1];
    }

    return 0;
}

/**
 * @brief Set or clear one packed runtime flag.
 * @param values Runtime values holding the flags.
 * @param bit Flag index; 3072 and above are ignored.
 * @param value New flag state.
 */
static inline void write_flag(FieldRuntimeValues* values, s32 bit, bool value)
{
    if (bit < 3072)
    {
        values->unk04[bit / 8] = (values->unk04[bit / 8] & ~(1 << (bit % 8))) | ((value != 0) << (bit % 8));
    }
}

/**
 * @brief Read one packed runtime flag.
 * @param values Runtime values holding the flags.
 * @param bit Flag index; 3072 and above read as clear.
 * @return One when the flag is set, otherwise zero.
 */
static inline u8 read_flag(FieldRuntimeValues* values, s32 bit)
{
    if (bit >= 3072)
    {
        return 0;
    }

    return (values->unk04[bit / 8] & (1 << (bit % 8))) != 0;
}

// TODO: Only matches at optimization level 4; I don't know what the rest of the file does differently.
#pragma push
#pragma optimization_level 4
/**
 * @brief Set, clear and read a game flag, or add or remove items of a type.
 *
 * With bit 31 of first set, the rest of first numbers a flag after the first 1900: a positive second sets it, a
 * negative one clears it. Otherwise second items of type first are added (positive) or removed (negative).
 * @param object Script command receiver; unused.
 * @param first Flag number with bit 31 set, or item type.
 * @param second Signed change.
 * @return The flag's state, or the type's inventory count (-1 when an item can't be added).
 */
s32 func_00217320(FieldScriptObject151D40* object, u32 first, u32 second)
{
    FieldRuntimeValues* values = (FieldRuntimeValues*)resident_find_entry(resident_get_entry_table(resident_get_system()), 4);

    if (first & 0x80000000)
    {
        s32 count = second;
        u32 index = first & 0x7FFFFFFF;

        if (count > 0)
        {
            write_flag(values, index + 1900, true);
        }
        else if (count < 0)
        {
            write_flag(values, index + 1900, false);
        }

        return read_flag(values, index + 1900);
    }

    s32 count = second;

    if (count > 0)
    {
        s16 result;

        for (s32 i = 0; i < count; i++)
        {
            if (!(result = func_40CC70(D_001B64F8, first, 0, 0, 0, true)))
            {
                break;
            }
        }

        if (result == 0)
        {
            return -1;
        }
    }
    else if (count < 0)
    {
        for (s32 i = 0; i > count; i--)
        {
            func_40C8F0(D_001B64F8, first);
        }
    }

    return item_type_record(D_001B64F8, first)->inventory_count;
}
#pragma pop

FieldScriptRecord217590* func_00217590(FieldScriptObject151D40* object, s32 key)
{
    FieldScriptRecord217590* record;
    u32 offset;
    FieldScriptData217590* data;

    data = object->unk544;
    offset = data->unk08;

    if (offset == 0)
    {
        return 0;
    }

    record = (FieldScriptRecord217590*)((u8*)data + offset);

    if (key == -1)
    {
        return record;
    }

    if (record->unk00 != -1)
    {
        do
        {
            if (record->unk00 == key)
            {
                return record;
            }

            record++;
        } while (record->unk00 != -1);
    }

    return 0;
}

/**
 * @brief Read a script variable word or a packed runtime flag.
 * @param object Script receiver containing local variable words.
 * @param key Encoded storage selector and index, or 0xFFFF for the current word.
 * @return Stored word or normalized flag value; zero for an unknown selector.
 */
static inline u32 read_script_value(FieldScriptObject151D40* object, s32 key)
{
    FieldRuntimeValues* values;
    s32 index;

    if (key == 0xFFFF)
    {
        return object->unk424;
    }

    values = (FieldRuntimeValues*)resident_find_entry(resident_get_entry_table(resident_get_system()), 4);

    switch (key & 0xF000)
    {
    case 0:
        return object->unk428[key & 0xFFF];
    case 0x1000:
        return values->unk188[key & 0xFFF];
    case 0x2000:
    case 0x3000:
    case 0x4000:
        index = (key & 0xFFFF) - 0x2000;
        return (values->unk04[index / 8] & (1 << (index % 8))) != 0;
    case 0x5000:
        index = key & 0xFFF;
        return (values->flags_5000[index / 8] & (1 << (index % 8))) != 0;
    default:
        return 0;
    }
}

/**
 * @brief Test the resident state for a key.
 * @param object Resident state receiver.
 * @param key Key tested after conversion to a halfword.
 * @return Nonzero when the key is set.
 */
s32 func_00217600(ResidentContextObject38* object, s32 key)
{
    FieldScriptObject151D40* script = (FieldScriptObject151D40*)object;
    return read_script_value(script, (u16)key + 0x2000) != 0;
}

/**
 * @brief Write a script variable word or packed runtime flag.
 * @param object Script receiver containing local variable words.
 * @param key Encoded storage selector and index, or 0xFFFF for the current word.
 * @param value Value to write; packed flags use its truth value.
 */
void func_00217780(FieldScriptObject151D40* object, s32 key, u32 value)
{
    FieldRuntimeValues* values;
    s32 index;
    s32 flag;

    if (key == 0xFFFF)
    {
        object->unk424 = value;
        return;
    }

    values = (FieldRuntimeValues*)resident_find_entry(resident_get_entry_table(resident_get_system()), 4);

    switch (key & 0xF000)
    {
    case 0:
        object->unk428[key & 0xFFF] = value;
        break;
    case 0x1000:
        values->unk188[key & 0xFFF] = value;
        break;
    case 0x2000:
    case 0x3000:
    case 0x4000:
        index = (key & 0xFFFF) - 0x2000;
        values->unk04[index / 8] = (values->unk04[index / 8] & ~(1 << (index % 8))) | ((value != 0) << (index % 8));
        break;
    case 0x5000:
        flag = key & 0xFFF;
        values->flags_5000[flag / 8] = (values->flags_5000[flag / 8] & ~(1 << (flag % 8))) | ((value != 0) << (flag % 8));
        break;
    }
}

/**
 * @brief Read a script variable word or a packed runtime flag.
 * @param object Script receiver containing local variable words.
 * @param key Encoded storage selector and index, or 0xFFFF for the current word.
 * @return Stored word or normalized flag value; zero for an unknown selector.
 */
u32 func_00217920(FieldScriptObject151D40* object, s32 key)
{
    return read_script_value(object, key);
}

/**
 * @brief Find the script's attached object with a key.
 * @param script Script context whose object list is searched.
 * @param key Key stored in the object.
 * @return The object, or null when none has the key.
 */
FieldClass1507A0* func_00217A90(FieldClass151D40* script, s32 key)
{
    LibListSentinel* node = &script->FieldClass1502A0::sentinel;
    LibListSentinel* head = node;

    for (;;)
    {
        node = node->next;

        if (head != node)
        {
            if (key == reinterpret_cast<FieldClass1507A0*>(node)->unk18)
            {
                break;
            }

            continue;
        }

        node = 0;
        break;
    }

    return reinterpret_cast<FieldClass1507A0*>(node);
}

/**
 * @brief Destroy the script's attachments and its special attachment.
 * @param script Script context.
 */
static inline void release_attachments(FieldClass151D40* script)
{
    for (s32 i = 0; i < 16; i++)
    {
        if (script->attachments[i])
        {
            static_cast<LibContainer*>(script->attachments[i])->destroy();
            script->attachments[i] = 0;
        }
    }

    if (script->special)
    {
        static_cast<LibContainer*>(script->special)->destroy();
        script->special = 0;
    }
}

/**
 * @brief Reset the script to new data: release its resource slot and attachments, take the data and load its
 *        resource slot, and unless kept, clear the script state.
 * @param first_data Script data; its second word is the offset of its resource data, zero for none.
 * @param second_data Fallback resource data.
 * @param mode Nonzero keeps the instruction index, the number and the stack.
 */
void FieldClass151D40::func_00217AD0(void* first_data, void* second_data, s32 mode)
{
    if (static_cast<s32>(unk550) > 0)
    {
        lib_release_resource_slot(g_field_runtime, unk550);
        unk550 = 0;
    }

    release_attachments(this);
    func_001DD730();
    script_data = 0;
    unk54c = 0;
    unk59d_0 = false;
    unk59d_1 = false;
    unk59d_2 = false;

    if (second_data)
    {
        unk54c = second_data;
        unk59d_3 = 1;
    }
    else
    {
        unk59d_3 = false;
    }

    if (first_data)
    {
        script_data = first_data;

        if (script_data && static_cast<s32>(unk550) <= 0)
        {
            u32 offset = static_cast<u32*>(script_data)[1];

            if (offset)
            {
                unk550 = lib_load_resource_slot(g_field_runtime, static_cast<u8*>(script_data) + offset);
            }
            else if (unk59d_3 && unk54c)
            {
                unk550 = lib_load_resource_slot(g_field_runtime, unk54c);
            }
        }
    }

    if (!mode)
    {
        number = 0;
        stack_depth = 0;
        instruction_index = 0;
        unk4c8_0 = false;
        unk420 = 0;
    }
}

void func_00217CE0(FieldObject217CE0* object, u8 value)
{
    s32 i;

    for (i = 0; i < 16; i++)
    {
        FieldAttached217CE0* attached = object->slots[i];

        if (attached != 0)
        {
            attached->flag = value;
        }
    }

    if (object->special != 0)
    {
        object->special->flag = value;
    }
}

/**
 * @brief Destroy the script's attachments and its special attachment.
 * @param script Script context.
 */
void func_00217D20(FieldClass151D40* script)
{
    release_attachments(script);
}

/** @brief Destroy the attachments and the listed objects. */
FieldClass151D40::~FieldClass151D40()
{
    release_attachments(this);
    func_001DD730();
}

/**
 * @brief Set one of the numbers the screen text can print.
 * @param index Number to set.
 * @param value New value.
 */
static inline void set_message_argument(u32 index, u32 value)
{
    g_field_runtime->message_arguments[index] = value;
}

/**
 * @brief Run the script's commands until one waits or a delay is running, then copy its variables to the message
 * arguments and update the node list.
 */
void FieldClass151D40::update()
{
    if (script_data && func_00201520())
    {
        for (;;)
        {
            if (number > 0.0f)
            {
                number -= func_00201530();
                break;
            }

            unk59d_0 = false;
            current = reinterpret_cast<const u32*>(static_cast<u8*>(script_data) + instruction_index * 4 + 0x20);
            u32 word = *current++;

            if ((this->*D_32A900[word >> 8])(word & 0xFF))
            {
                instruction_index++;
                instruction_index += (u8)word;
            }
        }

        for (s32 i = 0; i < 32; i++)
        {
            set_message_argument(i, variables[i]);
        }
    }

    update_nodes();
}
