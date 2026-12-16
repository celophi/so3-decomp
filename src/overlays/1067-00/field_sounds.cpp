#include "include_asm.h"
#include "overlays/1067-00/attached_actor.h"
#include "overlays/1067-00/field_camera.h"
#include "overlays/1067-00/field_change.h"
#include "overlays/1067-00/music_loader.h"
#include "main/resident_data.h"
#include "main/sound.h"
#include "ee.h"
#include "main/entry_table.h"
#include "main/system.h"
#include "main/utility.h"
#include "overlays/1067-00/segment_clamp_vu0.h"
#include "overlays/1067-00/field_settings.h"
#include "overlays/1067-00/field_sounds_inlines.h"
#include "overlays/1067-00/field_sounds.h"

typedef struct FieldLookupNode2BF70
{
    u8 unk00[8];
    struct FieldLookupNode2BF70* next;
    u8 unk0c[8];
    u32 unk14;
} FieldLookupNode2BF70;

typedef struct FieldLookupList2BF70
{
    u8 unk00[0x14];
    FieldLookupNode2BF70 head;
} FieldLookupList2BF70;

typedef struct FieldState2BAF0
{
    u8 unk00[0x1CC];
    u32 unk1cc;
    u8 unk1d0[0x18];
    u8 unk1e8;
} FieldState2BAF0;

typedef struct FieldQword27A9A0
{
    unsigned __int128 value;
} FieldQword27A9A0;

typedef struct FieldState27B2A0
{
    u8 unk00[0x14];
    u32 unk14;
    u32 unk18;
    u8 unk1c[0x0C];
    u32 unk28;
    u32 unk2c;
    u32 unk30;
    u32 unk34;
} FieldState27B2A0;

typedef struct FieldSource2A550
{
    u8 unk00[0x70];
    u32 unk70;
} FieldSource2A550;

typedef struct FieldState2A550
{
    u8 unk00[0x14];
    u32 unk14;
    u32 unk18;
    u8 unk1c[0x0C];
    u32 unk28;
    u32 unk2c;
    u32 unk30;
    u8 unk34[0x1C];
    u32 unk50;
    u32 unk54;
    u8 unk58[0x10];
    u8 unk68;
    u8 unk69_0 : 1;
    u8 unk69_1_7 : 7;
} FieldState2A550;

typedef struct FieldState27A9A0
{
    u8 unk00[0x14];
    u32 unk14;
    u32 unk18;
    u8 unk1c[0x0C];
    u32 unk28;
    u32 unk2c;
    u32 unk30;
    u8 unk34[0x24C];
    FieldQword27A9A0 unk280;
    FieldQword27A9A0 unk290;
} FieldState27A9A0;

/** @brief Clear state bit 3 and the bit at offset 0x69, and set the handle to -3. */
void FieldClass155690::func_slot24()
{
    unk4c_3 = 0;
    unk24 = -3;
    unk69_1 = 0;
}

/** @brief Attach to the actor's named entry or transform once it is ready, then update the sound. */
void FieldClass155690::update()
{
    if (!unk69_1 && !unk4c_0)
    {
        FieldClass150F90* actor = reinterpret_cast<FieldClass150F90*>(
            func_001DEE30(static_cast<FieldFlaggedListObject*>(g_field_context_ref->context->unk04), unk54, -1));

        if (!actor)
        {
            lib_object_detach_owner(this);
            func_001DD7B0();
            return;
        }

        if (!actor->func_00204420())
        {
            return;
        }

        if (unk58[0])
        {
            if (!actor->unk7c)
            {
                return;
            }

            unk50 = lib_find_named_entry(static_cast<const LibEntryManager*>(actor->unk7c), unk58);

            if (!unk50)
            {
                return;
            }
        }
        else if (actor->unk78 & 0x100)
        {
            unk50 = static_cast<FieldClass1535B0*>(actor)->unk310;
        }
        else
        {
            unk50 = actor->unk80;
        }

        unk69_1 = 1;
    }

    FieldClass155780::update();
}

void func_0027A550(FieldState2A550* object, u32 value14, const FieldSource2A550* source,
                   const void* data, u32 value18, u32 value28, u32 value2c, u32 value30)
{
    object->unk14 = value14;
    object->unk54 = source->unk70;
    object->unk18 = value18;
    object->unk28 = value28;
    object->unk2c = value2c;
    object->unk30 = value30;

    if (data != 0)
    {
        memcpy_guess(object->unk58, data, 0x10);
    }
    else
    {
        memset_guess(object->unk58, 0, 0x10);
    }

    object->unk68 = 0;
    object->unk69_0 = 1;
}

/** @brief Look up the named entry once the scene has a model, then run the base update. */
void FieldClass1556C0::update()
{
    if (!unk69_1)
    {
        if (!unk50 && unk58[0])
        {
            FieldClass150F90* current = g_field_context_ref->context->unk08->current_object;

            if (!current)
            {
                return;
            }

            if (!current->unk7c)
            {
                return;
            }

            unk50 = lib_find_named_entry(static_cast<const LibEntryManager*>(current->unk7c), unk58);

            if (!unk50)
            {
                lib_object_detach_owner(this);
                func_001DD7B0();
                return;
            }
        }

        unk69_1 = 1;
    }

    FieldClass155780::update();
}

/** @brief Stop the sound: clear bit 3 at 0x4C, set the state to -3 and clear the lookup flag. */
void FieldClass1556C0::func_slot24()
{
    unk4c_3 = 0;
    unk24 = -3;
    unk69_1 = 0;
}

void func_0027A6F0(FieldState2A550* object, u32 value14, u32 value50,
                   const void* data, u32 value18, u32 value28, u32 value2c, u32 value30)
{
    object->unk14 = value14;
    object->unk18 = value18;
    object->unk28 = value28;
    object->unk2c = value2c;
    object->unk30 = value30;

    if (data != 0)
    {
        memcpy_guess(object->unk58, data, 0x10);
    }
    else
    {
        memset_guess(object->unk58, 0, 0x10);
    }

    object->unk68 = 0;
    object->unk50 = value50;
    object->unk69_0 = 1;
}

/**
 * @brief Keep the object on its segment at the point nearest the camera's target, clamped to 300 units from the camera.
 */
void FieldClass1556F0::update()
{
    const FieldVec4A* point;
    FieldClass152410* camera = static_cast<FieldClass152410*>(g_field_context_ref->context->unk14);
    FieldClass1514D0& eye = camera->unk30;
    FieldClass151460& focus = camera->unk250;
    point = &eye.unk10;
    const FieldVec4A* target = &focus.unk10;
    FieldVec4A offset;
    FieldVec4A closest;
    FieldVec4A axis;
    FieldVec4A from_start;
    FieldVec4A from_end;
    offset.x = target->x - point->x;
    offset.y = target->y - point->y;
    offset.z = target->z - point->z;
    offset.w = target->w;
    FieldVec4A length;
    FieldVec4A dot;
    FieldVec4A end_dot;
    vu0_length_xyz(&length, &offset);
    float distance = length.x;

    if (distance < 300.0f)
    {
        point = target;
    }
    else
    {
        vu0_add_scaled_xyz(&offset, &offset, point, 300.0f / distance);
    }

    vu0_project_on_segment(&unk280[0], &unk280[1], point);
    vu0_store_segment_projection(&closest, &axis, &from_start, &from_end);
    vu0_dot_xyz(&dot, &axis, &from_start);

    if (dot.x < 0.0f)
    {
        closest = reinterpret_cast<const FieldVec4A&>(unk280[0]);
    }
    else
    {
        vu0_dot_xyz(&end_dot, &axis, &from_end);

        if (end_dot.x > 0.0f)
        {
            closest = reinterpret_cast<const FieldVec4A&>(unk280[1]);
        }
    }

    closest.w = 1.0f;
    unk60.set_translation_vector(reinterpret_cast<const LibVector4*>(&closest));
    unk60.update_transform_matrix();
    FieldClass155780::update();
}

void func_0027A9A0(FieldState27A9A0* object, u32 value14,
                   const FieldQword27A9A0* first, const FieldQword27A9A0* second,
                   u32 value18, u32 value28, u32 value2c, u32 value30)
{
    object->unk28 = value28;
    object->unk2c = value2c;
    object->unk30 = value30;
    object->unk14 = value14;
    object->unk18 = value18;
    object->unk280 = *first;
    object->unk290 = *second;
}

/**
 * @brief Place the sound object's transform and store its operand words.
 * @param object Sound object to initialize.
 * @param value14 Word stored at offset 0x14.
 * @param position Position passed to the embedded transform.
 * @param value18 Word stored at offset 0x18.
 * @param value28 Word stored at offset 0x28.
 * @param value2c Word stored at offset 0x2C.
 * @param value30 Word stored at offset 0x30.
 */
void func_0027A9D0(FieldClass152740* object, u32 value14, const FieldVec4A* position, u32 value18, u32 value28,
                   u32 value2c, u32 value30)
{
    object->unk60.set_translation_vector(reinterpret_cast<const LibVector4*>(position));
    object->unk28 = value28;
    object->unk2c = value2c;
    object->unk30 = value30;
    object->unk14 = value14;
    object->unk18 = value18;
}

/** Resource section 4 viewed for the sound effect volume percentage. */
struct FieldSoundVolumeSection
{
    u8 unk00[0xC7E2];
    s16 unkC7E2;
};

/**
 * @brief Start the sound selected by offset 0x18 on the object at offset 0x50.
 * @return True when a sound was started.
 */
bool FieldClass155750::func_slot1c()
{
    s32 level = unk28;
    s32 volume =
        level * reinterpret_cast<FieldSoundVolumeSection*>(resident_find_entry(resident_get_entry_table(resident_get_system()), 4))->unkC7E2 /
        100;
    LibTransform* transform = static_cast<LibTransform*>(unk50);

    if (transform && !transform->matrix_ready)
    {
        transform->update_transform_matrix();
    }

    if (unk18 & 0xFF000000)
    {
        s32 kind;
        s32 number;
        u8* data;

        if (!find_sound_data(&kind, &number, &data))
        {
            return 0;
        }

        if (kind == 1)
        {
            if (reinterpret_cast<FieldClass1557B0*>(g_field_context_ref->context->unk58)->test_unk1e8())
            {
                return 0;
            }

            unk24 = resident_sound_play_at(g_sound, number, static_cast<ResidentSoundEmitter*>(unk50), 7, unk30, volume, unk2c);
        }
        else
        {
            unk24 = resident_sound_play_data_at(g_sound, data, static_cast<ResidentSoundEmitter*>(unk50), unk30, volume, unk2c, 0);
        }
    }
    else
    {
        unk24 = resident_sound_play_at(g_sound, unk18, static_cast<ResidentSoundEmitter*>(unk50), 0, unk30, volume, unk2c);
    }

    return 1;
}

/** @brief Release the object at offset 0x50 and update the state bits at offset 0x4C. */
void FieldClass155750::func_slot20()
{
    if (unk50 != 0)
    {
        resident_sound_iclear_target(g_sound, reinterpret_cast<ResidentSoundEmitter*>(unk50));
        unk50 = 0;
    }

    if (unk4c_5 == 0)
    {
        unk4c_0 = 1;
    }
    else
    {
        unk4c_3 = 1;
    }
}

/** @brief Update the object's sound. */
void FieldClass155780::update()
{
    if (unk4c_0)
    {
        if (unk24 > -1)
        {
            if (!unk4c_1)
            {
                resident_sound_stop(g_sound, unk24, 0);
                unk4c_1 = 1;
            }

            if (resident_sound_is_active(g_sound, unk24))
            {
                return;
            }
        }

        unk24 = -1;
        unk4c_0 = false;
        unk4c_1 = false;
        lib_object_detach_owner(this);
        func_001DD7B0();
        return;
    }

    if (unk4c_3)
    {
        if (unk24 > -1)
        {
            if (resident_sound_stop(g_sound, unk24, 0))
            {
                unk24 = -1;
            }
            else if (!resident_sound_is_active(g_sound, unk24))
            {
                unk24 = -1;
                lib_object_detach_owner(this);
                func_001DD7B0();
                return;
            }
        }

        return;
    }

    if (unk4c_4)
    {
        if (unk24 == -2 || (unk24 > -1 && !resident_sound_is_active(g_sound, unk24)))
        {
            unk24 = -1;
            lib_object_detach_owner(this);
            func_001DD7B0();
            return;
        }
    }

    if ((unk24 == -1 || unk24 == -3) && !unk4c_0)
    {
        if (unk20 <= 0.0f)
        {
            s32 saved = unk30;

            if (unk24 == -3)
            {
                unk30 = 0x78;
            }

            bool started = func_slot1c();
            unk30 = saved;

            if (!started)
            {
                unk24 = -1;
                return;
            }

            if (unk24 <= 0)
            {
                lib_object_detach_owner(this);
                func_001DD7B0();
                return;
            }

            unk4c_4 = 1;
        }
        else
        {
            unk20 -= g_frame_ticks;
        }
    }

    if (unk4c_2)
    {
        if (unk48 > 0)
        {
            unk48--;
            return;
        }

        if (unk24 > -1)
        {
            resident_sound_set_voice_volume(g_sound, unk24, unk38, unk40, 0);
            resident_sound_voice_command_1(g_sound, unk24, unk44, unk40);
            resident_sound_voice_command_5(g_sound, unk24, unk3c, unk40);
            unk4c_2 = false;
        }
    }
}

/** Sound number and data offset in a field sound bank. */
struct FieldSoundBankEntry
{
    u32 number;
    u32 offset;
};

/** Field sound bank ("ESP" resource), sorted by sound number. */
struct FieldSoundBank
{
    u32 count;
    u8 unk04[4];
    FieldSoundBankEntry entries[1];
};

// TODO: Only level 4 keeps the entry offset from the search for the data lookup after it, like the game does.
#pragma push
#pragma optimization_level 4
/**
 * @brief Split offset 0x18 into a sound kind and number, and find the field's data for kind other than 1.
 * @param kind Receives the kind from the top byte.
 * @param number Receives the number from the low 24 bits, then the found entry's index.
 * @param data Receives the found entry's sound data.
 * @return 1 when the sound can be played, otherwise 0.
 */
s32 FieldClass155780::find_sound_data(s32* kind, s32* number, u8** data)
{
    *kind = (unk18 & 0xFF000000) >> 24;
    *number = unk18 & 0xFFFFFF;

    if (*kind == 1)
    {
        return 1;
    }

    ResidentContext* context = g_field_context_ref->context;

    if (!context->unk08)
    {
        return 0;
    }

    if (!context->unk08->unkf5_5)
    {
        return 0;
    }

    FieldResourceList14* list = context->unk2c;
    FieldResourceListNode* node = &list->unk14;

    for (;;)
    {
        node = node->next;

        if (&list->unk14 == node)
        {
            break;
        }

        FieldResourceListEntry* entry = reinterpret_cast<FieldResourceListEntry*>(node);

        if (entry->unk1c != 0x505345)
        {
            continue;
        }

        // The game aligns the entry's data twice.
        FieldSoundBank* bank = reinterpret_cast<FieldSoundBank*>((((entry->unk14 + 0x7F) & ~0x7F) + 0x7F) & ~0x7F);

        if (!bank)
        {
            continue;
        }

        s32 step = bank->count >> 1;
        s32 index = step;
        s32 tries = 0;
        u32 target = *number;

        for (;;)
        {
            u32 key = bank->entries[index].number;

            if (target == key)
            {
                break;
            }

            step /= 2;

            if (step == 0)
            {
                tries++;
                step = 1;

                if (tries >= 9)
                {
                    break;
                }
            }

            if (key < target)
            {
                index += step;
            }
            else
            {
                index -= step;
            }
        }

        if (tries < 9)
        {
            *number = index;
            *data = reinterpret_cast<u8*>(bank) + bank->entries[index].offset;
            return 1;
        }
    }

    return 0;
}
#pragma pop

/**
 * @brief Start the sound selected by offset 0x18 at the volume at offset 0x28.
 * @return True when a sound was started.
 */
bool FieldClass155780::func_slot1c()
{
    s32 level = unk28;
    s32 volume =
        level * reinterpret_cast<FieldSoundVolumeSection*>(resident_find_entry(resident_get_entry_table(resident_get_system()), 4))->unkC7E2 /
        100;

    if (unk18 & 0xFF000000)
    {
        s32 kind;
        s32 number;
        u8* data;

        if (!find_sound_data(&kind, &number, &data))
        {
            return 0;
        }

        if (kind == 1)
        {
            if (reinterpret_cast<FieldClass1557B0*>(g_field_context_ref->context->unk58)->test_unk1e8())
            {
                return 0;
            }

            unk24 = resident_sound_play(g_sound, number, 7, unk30, volume, unk34, unk2c);
        }
        else
        {
            unk24 = resident_sound_play_data(g_sound, data, unk30, volume, unk34, unk2c, 0);
        }
    }
    else
    {
        unk24 = resident_sound_play(g_sound, unk18, 0, unk30, volume, unk34, unk2c);
    }

    return 1;
}

void func_0027B2A0(FieldState27B2A0* object, u32 value14, u32 value18,
                   u32 value28, u32 value34, u32 value2c, u32 value30)
{
    object->unk14 = value14;
    object->unk18 = value18;
    object->unk28 = value28;
    object->unk34 = value34;
    object->unk2c = value2c;
    object->unk30 = value30;
}

/** Owner of a FieldClass155780 list whose sentinel starts at offset 0x14. */
struct FieldSoundList27B2C0
{
    u8 unk00[0x14];
    FieldClass150060 head;
};

/**
 * @brief Run slot 0x24 on every listed object.
 * @param object Owner of the list.
 */
extern "C" void func_0027B2C0(ResidentContextObject58* object)
{
    FieldSoundList27B2C0* list = reinterpret_cast<FieldSoundList27B2C0*>(object);
    FieldClass150060* node = &list->head;

    for (;;)
    {
        node = node->unk08;

        if (&list->head == node)
        {
            break;
        }

        static_cast<FieldClass155780*>(node)->func_slot24();
    }
}

/** @brief Clear state bit 3 and set the handle to -3. */
void FieldClass155780::func_slot24()
{
    unk4c_3 = 0;
    unk24 = -3;
}

/** Partial list node with a flag byte at offset 0x4C. */
struct FieldNode27B350
{
    u8 unk00[8];
    FieldNode27B350* next;
    u8 unk0c[0x40];
    u8 unk4c_0 : 1;
    u8 unk4c_1_2 : 2;
    u8 unk4c_3 : 1;
    u8 unk4c_4_7 : 4;
};

/** Partial owner of a node list whose sentinel starts at offset 0x14. */
struct FieldList27B350
{
    u8 unk00[0x14];
    FieldNode27B350 head;
};

/**
 * @brief Set bit 3 of the flag byte on every listed node.
 * @param object Owner of the list.
 */
extern "C" void func_0027B350(FieldList27B350* object)
{
    FieldNode27B350* node = &object->head;

    while (1)
    {
        node = node->next;

        if (&object->head == node)
        {
            break;
        }

        node->unk4c_3 = 1;
    }
}

void func_0027B390(ResidentContextObject58* object, u32 value, s32 force)
{
    if (value != object->unk1e4 || force != 0)
    {
        object->unk1ea_4 = 1;
        object->unk1e4 = value;
    }
}

/** Music number paired with the sound bank it plays from. */
struct FieldMusicBank
{
    s32 music;
    s32 bank;
};

extern FieldMusicBank D_30DF00[];

/**
 * @brief Find the sound bank a music number plays from.
 * @param music Music number.
 * @return The bank, or -1 when the number isn't listed.
 */
static inline s32 find_music_bank(s32 music)
{
    FieldMusicBank* entry = 0;

    for (s32 i = 0; (i < D_30DF00[i].music) != -1; i++)
    {
        if (music == D_30DF00[i].music)
        {
            entry = &D_30DF00[i];
            break;
        }
    }

    return entry == 0 ? -1 : entry->bank;
}

/**
 * @brief Request a music track and switch to the sound bank the track needs.
 * @param list List holding the music state.
 * @param music Music number; negative values are ignored.
 * @param second Second request value; negative values are ignored.
 */
void func_0027B3D0(FieldClass1557B0* list, s32 music, s32 second)
{
    if (music < 0 || second < 0)
    {
        return;
    }

    list->cue_count = 1;
    list->cues[0].music = music;
    list->cues[0].second = second;
    s32 bank = find_music_bank(list->cues[0].music);

    if (bank != -1)
    {
        resident_sound_switch_bank(g_sound, bank);
        list->unk1ea_5 = 1;
    }
}

/**
 * @brief Read a text's music cues and switch to the sound bank of the first valid one.
 * @param list List receiving the cues and their count.
 * @param slot Resource slot of the text.
 * @param key Key of the text in the slot.
 */
void func_0027B4C0(FieldClass1557B0* list, s32 slot, u32 key)
{
    list->cue_count = func_465100(g_field_runtime, slot, key, reinterpret_cast<u8*>(list->cues));
    s32 bank = -1;

    for (s32 i = 0; i < list->cue_count; i++)
    {
        if (list->cues[i].music < 0 || list->cues[i].second < 0)
        {
            continue;
        }

        bank = find_music_bank(list->cues[i].music);
        break;
    }

    if (bank != -1)
    {
        resident_sound_switch_bank(g_sound, bank);
        list->unk1ea_5 = 1;
    }
}

/** Partial list node with a signed word at offset 0x24. */
struct FieldNode27B5F0
{
    u8 unk00[8];
    FieldNode27B5F0* next;
    u8 unk0c[0x18];
    s32 unk24;
};

/** Partial owner of a node list whose sentinel starts at offset 0x14. */
struct FieldList27B5F0
{
    u8 unk00[0x14];
    FieldNode27B5F0 head;
};

/**
 * @brief Test whether any listed node has a non-negative word at offset 0x24.
 * @param object Owner of the list.
 * @return One when such a node exists, otherwise zero.
 */
extern "C" s32 func_0027B5F0(const FieldList27B5F0* object)
{
    const FieldNode27B5F0* node = &object->head;

    while (1)
    {
        node = node->next;

        if (&object->head == node)
        {
            break;
        }

        s32 waiting = node->unk24 <= -1;

        if (!waiting)
        {
            return 1;
        }
    }

    return 0;
}

/** Listed object with kind flags and a key at offset 0x54 or 0x270, depending on its kind. */
struct FieldKeyedNode27B640
{
    u8 unk00[8];
    FieldKeyedNode27B640* next;
    u8 unk0c[0x10];
    u32 kind_flags;
    u8 unk20[0x2C];
    u8 unk4c_0 : 1;
    u8 unk4c_1_7 : 7;
    u8 unk4d[7];
    s32 key54;
    u8 unk58[0x218];
    s32 key270;
};

/** Partial owner of a keyed node list whose sentinel starts at offset 0x14. */
struct FieldKeyedList27B640
{
    u8 unk00[0x14];
    FieldKeyedNode27B640 head;
};

/**
 * @brief Mark every listed object whose key matches.
 * @param object Object table.
 * @param key Key to match.
 */
void func_0027B640(ResidentContextObject58* object, s32 key)
{
    FieldKeyedList27B640* list = reinterpret_cast<FieldKeyedList27B640*>(object);
    FieldKeyedNode27B640* node = &list->head;

    for (;;)
    {
        node = node->next;

        if (&list->head == node)
        {
            break;
        }

        if (node->kind_flags & 2)
        {
            if (key == node->key54)
            {
                node->unk4c_0 = 1;
            }
        }
        else if (node->kind_flags & 8)
        {
            if (key == node->key270)
            {
                node->unk4c_0 = 1;
            }
        }
    }
}

/**
 * @brief Set bit 0 of the flag byte on every listed node.
 * @param object Owner of the list.
 */
extern "C" void func_0027B6D0(FieldList27B350* object)
{
    FieldNode27B350* node = &object->head;

    while (1)
    {
        node = node->next;

        if (&object->head == node)
        {
            break;
        }

        node->unk4c_0 = 1;
    }
}

/**
 * @brief Test the state byte of the receiver's attached object.
 * @param object Field-context object to inspect.
 * @return One when the attachment exists and its byte at +0x15 is 5.
 */
s32 func_0027B710(ResidentContextObject58* object)
{
    ResidentContextAttachment* attachment = object->unk1c8;

    if (attachment == 0)
    {
        return 0;
    }

    if (attachment->unk15 == 5)
    {
        return 1;
    }

    return 0;
}

/**
 * @brief Stop the music if it's playing, then ask the music loader to remove itself and forget it.
 * @param list List holding the loader.
 */
void func_0027B740(FieldClass1557B0* list)
{
    list->release_music_loader();
}

/** Music file table entry. */
struct FieldMusicFile
{
    u16 unk00;
    u16 file_key;
};

extern "C" FieldMusicFile D_143BFC[];

/**
 * @brief Start loading a music track unless it's the one already loaded, replacing the current music loader.
 * @param list Sound list holding the music loader.
 * @param index Music table index, below 90.
 */
void func_0027B7D0(FieldClass1557B0* list, s32 index)
{
    if (index < 90)
    {
        s32 file_key = D_143BFC[index].file_key;
        FieldClass15B040* loader = static_cast<FieldClass15B040*>(list->music_loader);

        if (loader)
        {
            if (file_key == loader->requests->file_key)
            {
                return;
            }

            loader->unk34_0 = 1;
            list->music_loader->request_removal();

            if (list->music_playing)
            {
                list->music_playing = 0;
                list->music_stopped = 1;
                resident_sound_stop_music(g_sound, 0, -1);
            }
        }

        list->music_loader = new FieldClass15B040;
        FieldResourceLoader* created = list->music_loader;

        if (created->unk30_0)
        {
            if (created->requests != 0)
            {
                delete[] created->requests;
            }

            created->requests = new (0) FieldResourceRequest[1];
        }
        else
        {
            void* previous_heap = resident_exchange_allocation_heap(g_field_context_ref->context->unk6c);

            if (created->requests != 0)
            {
                delete[] created->requests;
            }

            created->requests = new (0) FieldResourceRequest[1];
            resident_exchange_allocation_heap(previous_heap);
        }

        created->request_capacity = 1;
        field_append_resource_request(list->music_loader, file_key, 4);
        static_cast<FieldResourceLoaderList*>(g_field_context_ref->context->unk30)->insert(list->music_loader);
    }
}

void func_0027BAF0(FieldState2BAF0* object, u32 value, s32 unused)
{
    object->unk1cc = value;
    object->unk1e8 = 1;
}

/**
 * @brief Report whether a voice request is playing or waiting.
 * @param list List holding the requests.
 * @param index Request slot.
 * @return 1 while playing, 2 while waiting, otherwise 0.
 */
s32 func_0027BB00(FieldClass1557B0* list, s8 index)
{
    FieldVoiceRequest* request = &list->requests[index];

    if (request->unk1c_2)
    {
        return 1;
    }

    return request->unk1c_0 ? 2 : 0;
}

/**
 * @brief Report a voice request's playback state.
 * @param list List holding the requests.
 * @param index Request slot.
 * @return The voice level state while playing, -1 for a free slot, otherwise 0.
 */
s32 func_0027BB50(FieldClass1557B0* list, s8 index)
{
    // TODO: the game narrows each returned state to a signed byte; I think the original kept them as s8 somewhere.
    FieldVoiceRequest* request = &list->requests[index];

    if (request->unk1c_2)
    {
        s32 level = resident_sound_get_voice_level(g_sound, request->voice, 0.0f);

        if (level == 0)
        {
            return 6;
        }

        if (level == 6)
        {
            s32 before = resident_sound_get_voice_level(g_sound, request->voice, -4.0f);
            s32 after = resident_sound_get_voice_level(g_sound, request->voice, 8.0f);

            if (((before > 0 && before <= 5) || before == 7) && ((after > 0 && after <= 5) || after == 7))
            {
                return static_cast<s8>(before);
            }
        }

        return static_cast<s8>(level);
    }

    return -static_cast<s8>(!request->unk1c_0);
}

/**
 * @brief Stop and free one voice request, or all of them.
 * @param list List holding the requests.
 * @param index Request slot, or -1 for all slots.
 */
void func_0027BC80(FieldClass1557B0* list, s8 index)
{
    if (index < 0)
    {
        if (index != -1)
        {
            return;
        }

        for (s32 i = 0; i < 8; i++)
        {
            FieldVoiceRequest* request = &list->requests[i];

            if (request->voice != -1)
            {
                resident_sound_stop(g_sound, request->voice, 0);
            }

            request->unk1c_2 = false;
            request->unk1c_0 = false;
            request->voice = -1;
        }

        resident_sound_free_read_ahead(g_sound);
        return;
    }

    FieldVoiceRequest* request = &list->requests[index];

    if ((request->unk1c_0 || request->unk1c_2) && request->voice != -1)
    {
        resident_sound_stop(g_sound, request->voice, 0);
        resident_sound_free_read_ahead_voice(g_sound, request->unk0c);
    }

    request->unk1c_0 = false;
    request->unk1c_2 = false;
    request->voice = -1;
}

/**
 * @brief Queue a voice request in the next slot of the ring and switch to its sound bank.
 * @param list List holding the requests.
 * @param number Sound number, also the music number whose bank is needed.
 * @param second Value stored at offset 0x0C.
 * @param third Value stored at offset 0x10.
 * @param fourth Value stored at offset 0x1A.
 * @param attachment Attached object, or null.
 * @param flag Nonzero to set bit 1 of the request flags.
 * @return The request slot, or -1 when the number has no sound bank.
 */
s32 func_0027BDD0(FieldClass1557B0* list, s32 number, s32 second, s32 third, s32 fourth, void* attachment, u32 flag)
{
    s32 slot = list->next_request++;
    FieldVoiceRequest* request = &list->requests[slot];

    if (list->next_request >= 8)
    {
        list->next_request = 0;
    }

    s32 bank = find_music_bank(number);

    if (bank == -1)
    {
        return -1;
    }

    resident_sound_switch_bank(g_sound, bank);
    request->unk1c_0 = 1;
    request->unk1c_2 = false;
    request->unk1c_1 = flag != 0;
    request->attachment = attachment;
    request->number = number;
    request->unk0c = second;
    request->unk10 = third;
    request->unk1a = fourth;
    request->unk18 = 0;
    request->unk14 = 0x40;
    return slot;
}

FieldLookupNode2BF70* func_0027BF70(FieldLookupList2BF70* object, u32 key)
{
    FieldLookupNode2BF70* node = &object->head;
    FieldLookupNode2BF70* head = node;

    while (1)
    {
        node = node->next;

        if (node == 0)
        {
            break;
        }

        if (head == node)
        {
            break;
        }

        if (key == node->unk14)
        {
            return node;
        }
    }

    return 0;
}

/**
 * @brief Run slot 0x24 on every listed object, reading each link before the call.
 * @param object Owner of the list.
 */
extern "C" void func_0027BFC0(ResidentContextObject58* object)
{
    FieldSoundList27B2C0* list = reinterpret_cast<FieldSoundList27B2C0*>(object);
    FieldClass150060* node = list->head.unk08;

    for (;;)
    {
        FieldClass150060* current = node;

        if (current == 0)
        {
            break;
        }

        if (&list->head == current)
        {
            break;
        }

        node = node->unk08;
        static_cast<FieldClass155780*>(current)->func_slot24();
    }
}

/**
 * @brief Run the shutdown hook on each object in the retained list.
 * @param object Owner of the list.
 */
void func_0027C020(ResidentContextObject58* object)
{
    FieldSoundList27B2C0* list = reinterpret_cast<FieldSoundList27B2C0*>(object);
    FieldClass150060* node = list->head.unk08;

    for (;;)
    {
        FieldClass150060* current = node;

        if (current == 0)
        {
            break;
        }

        if (&list->head == current)
        {
            break;
        }

        node = node->unk08;
        static_cast<FieldClass155780*>(current)->func_slot20();
    }
}

/** @brief Set state bit 0, or state bit 3 when bit 5 is set. */
void FieldClass155780::func_slot20()
{
    if (!unk4c_5)
    {
        unk4c_0 = 1;
    }
    else
    {
        unk4c_3 = 1;
    }
}

/** Sound list entry with its id, sound handle and play parameters. */
struct FieldSoundNode27C0D0
{
    u8 unk00[8];
    FieldSoundNode27C0D0* next;
    u8 unk0c[8];
    s32 id;
    u8 unk18[0xC];
    s32 sound;
    u8 unk28[0x10];
    u32 first;
    u32 second;
    u32 third;
    u32 mode;
    s32 state;
    u8 unk4c_0_1 : 2;
    u8 unk4c_2 : 1;
    u8 unk4c_3_7 : 5;
};

/** Owner of a sound entry list whose sentinel starts at offset 0x14. */
struct FieldSoundEntries27C0D0
{
    u8 unk00[0x14];
    FieldSoundNode27C0D0 head;
};

/**
 * @brief Update the selected entry with four caller values.
 * @param context Resident entry collection.
 * @param id Selected entry identifier.
 * @param first First value to store.
 * @param mode Mode value to store.
 * @param second Second value to store.
 * @param third Third value to store.
 */
void func_0027C0D0(void* context, s32 id, u32 first, u32 mode, u32 second, u32 third)
{
    FieldSoundEntries27C0D0* entries = static_cast<FieldSoundEntries27C0D0*>(context);
    FieldSoundNode27C0D0* node = &entries->head;

    for (;;)
    {
        node = node->next;

        if (&entries->head == node)
        {
            break;
        }

        if (id == node->id)
        {
            node->first = first;
            node->mode = mode;
            node->second = second;
            node->third = third;
            node->unk4c_2 = 1;
            node->state = 5;
            break;
        }
    }
}

/**
 * @brief Stop the sound of the selected entry.
 * @param context Resident entry collection.
 * @param id Selected entry identifier.
 * @param extra Passed on to the sound stop.
 */
void func_0027C130(void* context, s32 id, u32 extra)
{
    FieldSoundEntries27C0D0* entries = static_cast<FieldSoundEntries27C0D0*>(context);
    FieldSoundNode27C0D0* node = &entries->head;

    for (;;)
    {
        node = node->next;

        if (&entries->head == node)
        {
            break;
        }

        if (id == node->id)
        {
            resident_sound_stop(g_sound, node->sound, extra);
            break;
        }
    }
}

/**
 * @brief Start moving the receiver's level at offset 0x1D0 toward a target.
 * @param object Field-context object holding the level.
 * @param target Level to reach.
 * @param duration Requested duration; raised to at least one, and lengthened when the rate would pass 2000.
 */
void func_0027C180(ResidentContextObject58* object, float target, float duration)
{
    float rate = target - object->unk1d0;

    rate = ee_abs(rate);

    if (duration < 1.0f)
    {
        duration = 1.0f;
    }

    rate /= duration;

    if (rate > 2000.0f)
    {
        duration *= rate / 2000.0f;
    }

    object->unk1d8 = duration;
    object->unk1dc = target;
    object->unk1d4 = (target - object->unk1d0) / duration;
}

/**
 * @brief Give the object the next order after the last listed object with the same key, then append it.
 * @param object Object to append.
 * @param kind List kind, or DEFAULT_NODE_KIND to use the node's virtual kind.
 */
void FieldClass1557B0::append_node(void* object, s32 kind)
{
    FieldOrderedNode1557B0* added = static_cast<FieldOrderedNode1557B0*>(object);
    float last = -1.0f;
    FieldOrderedNode1557B0* node = reinterpret_cast<FieldOrderedNode1557B0*>(&sentinel);

    for (;;)
    {
        node = node->next;

        if (reinterpret_cast<FieldOrderedNode1557B0*>(&sentinel) == node)
        {
            break;
        }

        if (node->key == added->key && node->unk24 <= -1 && !(node->order <= last))
        {
            last = node->order;
        }
    }

    if (last != -1.0f)
    {
        added->order = last + 1.0f;
    }

    LibUpdateList::append_node(object, kind);
}

/** @brief Run the music, voice and volume state machines, then update the attached nodes. */
void FieldClass1557B0::update()
{
    if (unk1ea_4)
    {
        if (resident_sound_set_reverb(g_sound, unk1e4))
        {
            unk1ea_4 = 0;
        }
        else
        {
            return;
        }
    }

    if (unk1ea_0 && !unk1e8)
    {
        music_playing = 0;

        if (!music_stopped && resident_sound_is_music_playing(g_sound, -1))
        {
            resident_sound_stop_music(g_sound, unk1c0, -1);
            music_stopped = 1;
        }
        else
        {
            unk1ea_0 = 0;

            if (music >= 0)
            {
                if (!resident_sound_play_music(g_sound, music, 1, unk1c4, 0))
                {
                    unk1ea_0 = 1;
                }
            }
            else if (music == -2 && music_loaded())
            {
                if (!resident_sound_load_bank(g_sound, (const void*)music_loader->requests->buffer_address(), 1, unk1c4))
                {
                    unk1ea_0 = 1;
                }
                else
                {
                    music_playing = 1;
                }
            }
        }
    }
    else if (unk1e0 > 0.0f)
    {
        unk1e0 -= g_frame_ticks;
    }

    if (unk1ea_2 && resident_sound_start_pending_music(g_sound, unk1c4))
    {
        music = unk1b8;
        unk1ea_2 = 0;
    }

    for (s32 i = 0; i < 8; i++)
    {
        FieldVoiceRequest* request = &requests[i];

        if (request->unk1c_0 && !unk1ea_5)
        {
            float delay = 0.0f;
            LibSystemSettings* settings = field_system_settings();

            if (resident_sound_count_bank_entries(g_sound))
            {
                if (field_voice_mode(settings) != 2)
                {
                    s32 volume = field_name_section()->unkC7E4 * 127 / 100;

                    if (request->unk1c_1 && request->attachment)
                    {
                        request->voice = resident_sound_play_voice_at(
                            g_sound, request->unk0c, (ResidentSoundEmitter*)request->attachment, 0, volume, 0);
                    }
                    else
                    {
                        request->voice = resident_sound_play_voice_number(g_sound, request->unk0c, 0, volume, request->unk14, 0);
                    }
                }

                u32 length;
                resident_sound_get_bank_entry(g_sound, request->unk0c, &length);
                length <<= 11;
                float frames = request->unk10 + 3;
                float seconds = (s32)length / 13714.286f;
                request->unk1c_0 = 0;
                request->unk1c_2 = 1;
                request->unk18 = 0;
                delay = seconds / (float)(s32)frames;
            }

            if ((field_voice_mode(settings) == 1 || field_voice_mode(settings) == 3) && request->unk1a != -1 && delay != 0.0f)
            {
                if (!request->unk1c_0)
                {
                    if (delay < 1e-6f)
                    {
                        delay = 1e-6f;
                    }

                    reinterpret_cast<FieldClass151D40*>(g_field_context_ref->context->unk38)->set_window_text_delay(request->unk1a, delay);
                }
                else
                {
                    reinterpret_cast<FieldClass151D40*>(g_field_context_ref->context->unk38)->set_window_text_delay(request->unk1a, 1000000.0f);
                }
            }
        }

        if (request->voice != -1)
        {
            if (request->unk1c_2)
            {
                if (!resident_sound_is_active(g_sound, request->voice))
                {
                    request->unk1c_2 = 0;
                    request->unk1c_0 = 0;
                    request->voice = -1;
                    resident_sound_free_read_ahead_voice(g_sound, request->unk0c);
                }
                else
                {
                    request->unk18++;

                    if (request->unk18 > 0x708)
                    {
                        request->unk1c_2 = 0;
                        request->unk1c_0 = 0;

                        if (request->voice != -1)
                        {
                            resident_sound_stop(g_sound, request->voice, 0);
                        }

                        request->voice = -1;
                    }
                }
            }
        }
        else if (!request->unk1c_0)
        {
            request->unk1c_2 = 0;
        }
    }

    if (unk1e8 && !g_field_context_ref->context->unkde_1)
    {
        switch (unk1e8)
        {
        case 1:
            if (resident_sound_upload_file(g_sound, (const void*)(((u32)unk1cc + 0x7F) & ~0x7F), 7, false))
            {
                unk1e8 = 2;
            }

            break;
        case 2:
        {
            ResidentSound* sound = g_sound;
            resident_sound_update(sound, 0);

            if (!sound->state)
            {
                delete[] unk1cc;
                unk1cc = 0;
                unk1e8 = 0;
            }

            break;
        }
        }
    }

    if (unk1d8 > 0.0f)
    {
        unk1d8 -= g_frame_ticks;

        if (unk1d8 <= 0.0f)
        {
            unk1d0 = unk1dc;
            unk1d8 = 0.0f;
        }
        else
        {
            unk1d0 += unk1d4;
        }

        s32 scale = 0.01f * (unk1d0 * field_name_section()->unkC7E0);

        if (scale < 0)
        {
            scale = 0;
        }

        resident_sound_set_volume_scale(g_sound, scale);
    }

    if (unk1ea_5 && resident_sound_count_bank_entries(g_sound))
    {
        for (s32 i = 0; i < cue_count; i++)
        {
            if (cues[i].second >= 0)
            {
                resident_sound_read_ahead_voice(g_sound, cues[i].second);
            }
        }

        unk1ea_5 = 0;
    }

    static_cast<FieldClass1502A0&>(*this).update_nodes();
}

/**
 * @brief Apply the stored context identifier using the supplied transition value.
 * @param object Field-context object containing the identifier.
 * @param value Second transition value.
 */
void func_0027CB20(ResidentContextObject58* object, s32 value)
{
    func_0027CB50(reinterpret_cast<FieldClass1557B0*>(object), object->unk1bc, 0, value);
}

s32 func_0027CB50(FieldClass1557B0* list, s32 identifier, s32 first, s32 second)
{
    if (list->music == identifier)
    {
        return 0;
    }

    if (identifier != -2 && list->music_loader)
    {
        list->release_music_loader();
    }

    list->previous_music = list->music;
    list->music = identifier;
    FieldNameSection* section = (FieldNameSection*)resident_find_entry(resident_get_entry_table(resident_get_system()), 4);

    if (section->unkC7E0 == 0)
    {
        return 1;
    }

    list->unk1c0 = first;
    list->unk1c4 = second;
    list->unk1ea_0 = 1;
    list->music_stopped = 0;
    list->unk1ea_2 = 0;
    list->unk1e0 = 15.0f;
    return 1;
}

/** @brief Delete the listed objects, release the music loader and free the decode buffer. */
FieldClass1557B0::~FieldClass1557B0()
{
    func_001DD730();
    release_music_loader();

    if (unk1cc)
    {
        delete[] unk1cc;
        unk1cc = 0;
    }
}

FieldClass1557B0::FieldClass1557B0()
{
    music = -1;
    unk1b8 = -1;
    unk1ea_0 = 0;
    music_stopped = 0;
    unk1ea_2 = 0;
    music_playing = 0;
    unk1ea_4 = 0;
    unk1ea_5 = 0;
    unk1e8 = 0;
    unk1e0 = 0.0f;
    music_loader = 0;
    unk1cc = 0;
    unk1d0 = 100.0f;
    unk1d8 = 0.0f;
    unk1e4 = -1;
    cue_count = 0;
    next_request = 0;
}

/** @brief Destroy the object through its base chain. */
FieldClass1556C0::~FieldClass1556C0()
{
}

// TODO: Inlined into FieldClass1556F0's destructor; the out-of-line copy follows it.
/** @brief Destroy the object through its base chain. */
inline FieldClass155720::~FieldClass155720()
{
}

/** @brief Destroy the object through its base chain. */
FieldClass1556F0::~FieldClass1556F0()
{
}

/**
 * @brief Report this object's default list kind.
 * @return Always 2.
 */
s32 FieldClass1557B0::get_default_list_kind()
{
    return 2;
}

/** @brief Delete this object. */
void FieldClass1557B0::func_001DD7B0()
{
    delete this;
}
