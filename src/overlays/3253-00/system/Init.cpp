#include "overlays/3253-00/system/Init.h"
#include "align.h"
#include "sdk/main/libc_0013C6D0.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_records.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_effect_body.h"
#include "overlays/3454-00/battle_voice_queue.h"
#include "overlays/3253-00/characters/battle_field.h"
#include "overlays/3253-00/characters/character_element.h"
#include "overlays/3253-00/characters/character_element2.h"
#include "overlays/3253-00/characters/character_element3.h"
#include "overlays/3454-00/battle_magic_manager.h"
#include "overlays/3253-00/effects/change_clut_object.h"
#include "overlays/3253-00/effects/status_effect.h"
#include "overlays/3454-00/battle_decompressor.h"
#include "overlays/3253-00/interface/camera_motion.h"
#include "overlays/3253-00/interface/camp.h"
#include "overlays/3454-00/battle_data_read_manager.h"
#include "overlays/3253-00/interface/encounter_banner.h"
#include "overlays/3454-00/battle_resident_entries.h"
#include "overlays/3253-00/system/battle_init.h"
#include "overlays/3253-00/system/character_records.h"
#include "overlays/3253-00/system/inline_methods.h"
#include "overlays/3253-00/system/packet_helpers.h"
#include "overlays/3454-00/battle_tail_line_grid.h"
#include "overlays/3454-00/character_stat_setters.h"
#include "overlays/lib/battle_setup.h"
#include "overlays/lib/field_runtime.h"

struct Battle2439A0Object2;
struct Battle265BD0Object5;
struct ObjAAAA0;

enum
{
    BATTLE_START_SOUND = 0x179,
    TUTORIAL_FILE = 0xEE4,
    START_VOICE_SIZE = 0x20000,
    ARENA_MAP = 0xF7
};

/** The sheet that the faces of the party are copied to, in pixels of one byte. */
enum
{
    FACE_SIZE = 72,
    FACE_ROW_WORDS = FACE_SIZE / 4,
    FACE_SHEET_WIDTH = 0x100,
    FACE_SHEET_SIZE = FACE_SHEET_WIDTH * FACE_SIZE
};

/** Entries of the pack that is the common file's first entry. */
enum
{
    ARCHIVE_IMAGES = 6,
    ARCHIVE_FACE_IMAGES = 7,
    ARCHIVE_FALLEN_PALETTE = 10,
    ARCHIVE_MODELS = 13,
    ARCHIVE_MAGIC = 15,
    ARCHIVE_ITEM_EFFECTS = 63
};

extern s16 g_transition_modes[2];
extern u8 g_common_file_slots[2];
extern ResidentSoundBankSet* g_sound_banks;
extern BootTrackPool<BootPooledFloatCurveTrack>* g_float_curve_track_pool;
extern BootTrackPool<BootPooledFloatQuaternionTrack>* g_float_quaternion_track_pool;
extern BootTrackPool<BootPooledFloatTrack>* g_float_track_pool;
extern BootTrackPool<BootPooledQuaternionCurveTrack>* g_quaternion_curve_track_pool;
extern BootTrackPool<BootPooledQuaternionTrack>* g_quaternion_track_pool;
extern BootTrackPool<BootPooledSlerpQuaternionTrack>* g_slerp_quaternion_track_pool;
extern BootTrackPool<BootPooledVectorCurveTrack>* g_vector_curve_track_pool;
extern BootTrackPool<BootPooledVectorTrack>* g_vector_track_pool;

/** Names of the steps that a battle file goes through. */
struct BattleFileStateNames
{
    char names[5][16];
};

extern const BattleFileStateNames g_none_text;
extern const char g_no_bin_format[];
extern const char g_hex_byte_format[];

s32 lib_pick_start_voice(s32 character_id, s32 party_level, s32 enemy_level, s32 speaker, s32 has_special_start);

s32 lib_load_resource_copy(void* runtime, void* data);

/** @brief Set up the next member of the party once its files are loaded. After the last one, start the party's actors. */
void BattleSetup::set_up_next_party_member()
{
    s32 member = loading_member;

    if (member_file_counts[member] - 1 < loaded_member_file_counts[member])
    {
        s32 first_file = member * FILES_PER_MEMBER + LibBattleSetup::FILE_FIRST_MEMBER;
        set_up_actor((BattleIndexedDataBlock*)unpacked_files[first_file], unpacked_allocations[first_file], 0,
                     finished_member_count, app->party_records[member]->character_id, member, 0);
        finished_member_count++;

        if (finished_member_count >= member_count)
        {
            BattleCharacterManager* characters = app->characters;

            for (s32 index = 0; index < BattleCharacterManager::ACTOR_COUNT; index++)
            {
                BattleActor* actor = characters->actors[index];

                if (actor != 0 && actor->is_enemy == 0)
                {
                    actor->start_downed();
                }
            }

            g_battle->status->phase = BATTLE_PHASE_ACTORS_SET_UP;
            resident_sound_bank_set_upload(sound_banks);
            step++;
            loading_member = 0;
            return;
        }

        for (s32 next_member = member + 1; next_member < MEMBER_COUNT; next_member++)
        {
            if (member_file_counts[next_member] > 0)
            {
                loading_member = next_member;
                return;
            }
        }
    }
}

/**
 * @brief Move a bonus rate into its stored range, which hides the plain number.
 * @param rate Rate in percent, a multiple of ten.
 * @return The stored rate.
 */
static inline s32 encode_bonus_rate(s32 rate)
{
    rate += BONUS_RATE_OFFSET;

    if (rate > BONUS_RATE_OFFSET + MAX_BONUS_RATE)
    {
        rate = BONUS_RATE_OFFSET + MAX_BONUS_RATE;
    }
    else if (rate < BONUS_RATE_OFFSET)
    {
        rate = BONUS_RATE_OFFSET;
    }

    return rate;
}

/**
 * @brief Set a point.
 * @param point Receives the coordinates.
 * @param x X coordinate.
 * @param y Y coordinate.
 * @param z Z coordinate.
 */
static inline void set_point(FieldVec4A& point, float x, float y, float z)
{
    point.y = y;
    point.x = x;
    point.z = z;
    point.w = 1.0f;
}

/** @brief Show the banner for a battle that starts with an advantage or a disadvantage. */
inline void BattleSetup::show_encounter_banner()
{
    BattleEncounterBanner* banner = new (3451, g_init_cpp_name) BattleEncounterBanner;

    if (banner != 0 && init_encounter_banner((Battle2439A0Object2*)banner) != 0)
    {
        ((LibRenderer*)g_renderer)->append_node(banner, -1);
    }

    g_battle->app->unk1e4_bits.has_advantage_banner = 1;
}

/**
 * @brief Set up the next enemy once the enemy files are loaded. After the last one, place the party, choose up to two
 *        members that speak at the start and work out the bonus rate from the average levels.
 */
void BattleSetup::set_up_next_enemy()
{
    if (are_enemy_files_ready)
    {
        s32 enemy_index = finished_enemy_count;

        if (enemy_index == 0 && g_battle->status->encounter_kind != BATTLE_ENCOUNTER_NORMAL && !only_some_enemies_drop)
        {
            show_encounter_banner();
        }

        s16 enemy_id = app->enemy_records[enemy_index]->character_id;

        for (s32 kind = 0; kind < ENEMY_KIND_COUNT; kind++)
        {
            if (formation_kinds[kind] == enemy_id && enemy_id != 0)
            {
                void* enemy_file = (void*)unpacked_files[FILE_ENEMY_KINDS + kind];
                set_up_actor((BattleIndexedDataBlock*)enemy_file, (s32)enemy_file, 1, enemy_index, (s16)enemy_id, -1, 1);
                break;
            }
        }

        enemy_index++;

        if (enemy_index >= enemy_count)
        {
            party_level = 0;
            enemy_level = 0;
            can_start_transition = 1;
            BattleCharacterManager* characters = app->characters;

            for (s32 index = 0; index < BattleCharacterManager::ACTOR_COUNT; index++)
            {
                BattleActor* actor = characters->actors[index];

                if (actor != 0 && actor->is_enemy == 1)
                {
                    actor->start_downed();
                    enemy_level += lib_character_level(actor->record);
                }
            }

            for (s32 place = 0; place < MEMBER_COUNT; place++)
            {
                float x;
                float z;

                lib_get_formation_place(g_battle->settings->party_formation, place, &x, &z);

                switch (g_battle->status->encounter_kind)
                {
                case BATTLE_ENCOUNTER_REAR_ATTACK:
                    x -= 4000.0f;
                    break;
                case BATTLE_ENCOUNTER_AMBUSH:
                case BATTLE_ENCOUNTER_SURROUNDED:
                    x -= 3000.0f;
                    break;
                }

                float place_x = field_left + field_width / 10000.0f * x;
                float place_z = field_front - field_depth / 10000.0f * z;
                set_point(member_positions[place], place_x, 0.0f, place_z);
            }

            s32 standing_members[MEMBER_COUNT];
            s32 standing_count = 0;

            for (s32 index = 0; index < BattleCharacterManager::ACTOR_COUNT; index++)
            {
                BattleActor* actor = characters->actors[index];

                if (actor != 0 && actor->is_enemy == 0)
                {
                    party_level += lib_character_level(actor->record);

                    if (!actor->is_down())
                    {
                        standing_members[standing_count++] = index;
                    }
                }
            }

            if (member_count != 0)
            {
                party_level /= member_count;
            }

            if (enemy_count != 0)
            {
                enemy_level /= enemy_count;
            }

            if (standing_count >= SPEAKER_COUNT)
            {
                for (s32 shuffle = 0; shuffle < 18; shuffle++)
                {
                    s32 other = resident_random_below(standing_count);
                    s32 swapped = standing_members[0];
                    standing_members[0] = standing_members[other];
                    standing_members[other] = swapped;
                }

                standing_count = SPEAKER_COUNT;
            }

            s32 level_rate = enemy_level - party_level;

            if (level_rate <= 0)
            {
                level_rate *= 250;
            }
            else if (level_rate < 40)
            {
                level_rate *= 65;
            }
            else
            {
                level_rate = (level_rate - 40) * 30 + 40 * 65;
            }

            level_rate = level_rate / 25 + 100;

            if (level_rate < 0)
            {
                level_rate = 0;
            }

            if (level_rate > MAX_BONUS_RATE)
            {
                level_rate = MAX_BONUS_RATE;
            }

            s32 bonus_rate;
            BattleState* battle = g_battle;

            if (!battle->status->unk08_bits.has_bonus_gauge)
            {
                level_rate = 0;
            }

            bonus_rate = encode_bonus_rate(level_rate / 10 * 10);
            u16 rate_key = ((bonus_rate & 0xFF) << 8) + ((u8)resident_next_random_word() & 0xFF);
            battle->status->encoded_bonus_rate = bonus_rate ^ rate_key;
            battle->status->bonus_rate_key = rate_key;

            for (s32 speaker = 0; speaker < standing_count; speaker++)
            {
                speakers[speaker] = characters->actors[standing_members[speaker]];
            }

            speaker_count = standing_count;
            are_speakers_chosen = 1;

            for (s32 member = 0; member < MEMBER_COUNT; member++)
            {
                if (member_file_counts[member] > 0)
                {
                    loading_member = member;
                    step++;
                    return;
                }
            }

            return;
        }

        finished_enemy_count = enemy_index;
    }
}

/** @brief Set up the stage once its file is loaded, keep its limits and create the dust of its ground. */
void BattleSetup::set_up_stage()
{
    FieldVec4A dust_color;

    if (file_states[LibBattleSetup::FILE_STAGE] == FILE_STATE_COMPLETE)
    {
        app->effect_textures = new (1828, g_init_cpp_name) BattleEffectTextures;
        BattleApp* app = this->app;
        BattleIndexedDataBlock* stage_file = (BattleIndexedDataBlock*)unpacked_files[LibBattleSetup::FILE_STAGE];
        BattleStage* stage = app->stage_holder->stage;
        build_stage((Battle265BD0Object5*)stage, (s32)stage_file, (s32)app->display, (s32)g_update_list, (s32)g_light_list, (s32)g_display_manager,
                      (LibUpdateList*)g_renderer);
        stage->on_set_up();
        stage->is_ready = 1;
        field_left = stage->min_x;
        field_front = stage->max_z;
        field_width = stage->max_x - stage->min_x;
        field_depth = stage->max_z - stage->min_z;
        announce_battle_bonus();
        u32 packed_color = entry_type(stage_file, count_entries(stage_file), 1);
        dust_color.x = (float)(packed_color & 0xFF);
        dust_color.y = (float)((packed_color >> 8) & 0xFF);
        dust_color.z = (float)((packed_color >> 16) & 0xFF);
        dust_color.w = (float)((packed_color >> 24) & 0xFF);
        BattleGroundDust* ground_dust = new (1857, g_init_cpp_name) BattleGroundDust;

        this->app->dust_bursts = ground_dust;
        start_ground_dust((Battle3BD070Object2*)this->app->dust_bursts, &dust_color);
        step++;
    }
}

/** @brief Do nothing; most stages need no more setup than what their file holds. */
void BattleStage::on_set_up()
{
}

/** Reads the entries of a pack. */
struct BattlePackReader
{
    BattleIndexedDataBlock* data;
    s32 count;

    /**
     * @brief Read from a pack.
     * @param pack Pack.
     */
    void set(BattleIndexedDataBlock* pack)
    {
        check_pack(pack);
        data = pack;
        count = pack->entry_count;
    }

    /**
     * @brief Find an entry.
     * @param index Entry.
     * @return The entry, or null.
     */
    void* find(s32 index)
    {
        return find_entry(data, count, index);
    }

    /**
     * @brief Get the type of an entry.
     * @param index Entry.
     * @return The type, or -1.
     */
    s32 type(s32 index)
    {
        return entry_type(data, count, index);
    }
};

/** The reader that the battle keeps for its common models. */
struct BattleModelTable : public BattlePackReader
{
    /** @brief Start without a file. */
    BattleModelTable()
    {
        data = 0;
        count = 0;
    }

    ~BattleModelTable();
};

/**
 * @brief Find the texture's pixels inside an image file.
 * @param image Image file.
 * @return The pixels.
 */
static inline u8* texture_pixels(BattleDataFile* image)
{
    u8* base = image->unk10;
    return base + ((BattleImageHeader*)(base + image->unk1c))->pixels;
}

/**
 * @brief Allocate a block from the packet heap, or from the top of the memory when there is none.
 * @param heap Packet heap, or null.
 * @param size Size in bytes.
 * @return The block, or zero.
 */
inline s32 BattleSetup::allocate_block(ResidentHeap* heap, u32 size)
{
    if (heap != 0)
    {
        return (s32)heap->allocate_top(size, 0);
    }

    return app->allocate_high_block(size, 0x80);
}

/**
 * @brief Upload the battle's common sounds and unpack the common file: images, item effects, magic data, messages
 *        and the faces of the three party members, which are put together into one texture.
 */
void BattleSetup::load_common_file()
{
    if (file_states[LibBattleSetup::FILE_COMMON] == FILE_STATE_COMPLETE)
    {
        LibBattleSetup* files = this->files;
        BattleDecompressor* decompressor = app->decompressor;
        BattlePackReader common_file;
        common_file.set((BattleIndexedDataBlock*)files->get_file_buffer(LibBattleSetup::FILE_COMMON));

        if (common_sound_step == SOUND_START_UPLOAD)
        {
            void* sound_file;

            if (file_allocations[LibBattleSetup::FILE_SOUND_BANK] != 0 && file_states[LibBattleSetup::FILE_SOUND_BANK] == FILE_STATE_COMPLETE &&
                sound_bank_step == SOUND_START_UPLOAD)
            {
                sound_file = (void*)files->get_file_buffer(LibBattleSetup::FILE_SOUND_BANK);
                sound_bank_step = SOUND_DONE;
                has_uploaded_sound_bank = 1;
            }
            else
            {
                sound_file = common_file.find(COMMON_ENTRY_SOUNDS);
            }

            if (resident_sound_upload_file(g_sound, sound_file, SOUND_STREAM_SLOT, 0) != 0)
            {
                common_sound_step++;
            }
        }
        else if (common_sound_step == SOUND_WAIT_FOR_UPLOAD)
        {
            ResidentSound* sound = g_sound;
            resident_sound_update(sound, 0);

            if (sound->state == 0)
            {
                g_battle->sound_bank_voice_id = this->files->buffer->sound_bank_voice_id;
                common_sound_step++;
            }
        }

        s32 unpacked_entries[COMMON_ENTRY_COUNT];

        switch (common_file_step)
        {
        case COMMON_FILE_QUEUE_ENTRIES:
            for (s32 entry = 0; entry < COMMON_ENTRY_COUNT; entry++)
            {
                if ((common_file.type(entry) & PACK_ENTRY_KIND_MASK) == PACK_ENTRY_COMPRESSED)
                {
                    BattleDataFile* packed_file = (BattleDataFile*)common_file.find(entry);
                    s32 allocation = (s32)operator new[](packed_file->unk08 + 0x80, 1557, g_init_cpp_name);
                    FlushCache(0);

                    if (allocation == 0)
                    {
                        debug_report_error(1563, g_init_cpp_name, 0x186A5, (s32)packed_file, 0, 0, 0);
                        debug_show_errors(g_display);
                    }

                    common_allocations[entry] = allocation;
                    unpacked_entries[entry] = align_128(allocation);
                    common_requests[entry] = decompressor->queue_request((s32)common_file.find(entry),
                                                                       unpacked_entries[entry], 0, 0);
                }
            }

            common_file_step++;
            break;
        case COMMON_FILE_WAIT_FOR_ENTRIES:
        {
            s32 finished_count = 0;

            for (s32 entry = 0; entry < COMMON_ENTRY_COUNT; entry++)
            {
                if ((common_file.type(entry) & PACK_ENTRY_KIND_MASK) != PACK_ENTRY_COMPRESSED ||
                    decompressor->get_request_state(common_requests[entry]) == BattleDecompressor::REQUEST_READY)
                {
                    finished_count++;
                }
            }

            if (finished_count >= COMMON_ENTRY_COUNT && common_sound_step >= SOUND_DONE)
            {
                for (s32 entry = 0; entry < COMMON_ENTRY_COUNT; entry++)
                {
                    if ((common_file.type(entry) & PACK_ENTRY_KIND_MASK) == PACK_ENTRY_COMPRESSED)
                    {
                        unpacked_entries[entry] = decompressor->take_data(common_requests[entry]);
                    }
                }

                common_file_step = COMMON_FILE_DONE;
            }

            break;
        }
        }

        if (common_file_step == COMMON_FILE_DONE)
        {
            for (s32 index = 0; index < 2; index++)
            {
                if (files->file_buffer_owned(g_common_file_slots[index]) && file_allocations[g_common_file_slots[index]] != 0 && (index != 1 || has_uploaded_sound_bank))
                {
                    operator delete((void*)file_allocations[g_common_file_slots[index]]);
                    file_allocations[g_common_file_slots[index]] = 0;
                    files->set_file_buffer(g_common_file_slots[index], 0, files->file_buffer_owned(g_common_file_slots[index]));
                }
            }

            ResidentHeap* packet_heap = g_battle->app->packet_heap;

            for (s32 entry = 0; entry < COMMON_ENTRY_COUNT; entry++)
            {
                switch (entry)
                {
                case COMMON_ENTRY_ARCHIVE:
                {
                    BattleStatus* status = g_battle->status;
                    status->common_file_allocation = (void*)common_allocations[entry];
                    status->common_file = (BattleDataFile*)unpacked_entries[entry];
                    BattlePackReader archive;
                    archive.set((BattleIndexedDataBlock*)unpacked_entries[entry]);
                    func_00456D60(status->image_table, archive.find(ARCHIVE_IMAGES));
                    func_00456D60(status->face_image_table, archive.find(ARCHIVE_FACE_IMAGES));
                    status->common_models = (BattleIndexedData*)new (1640, g_init_cpp_name) BattleModelTable;
                    ((BattleModelTable*)status->common_models)->set((BattleIndexedDataBlock*)archive.find(ARCHIVE_MODELS));
                    BattleMagicManager* magic = app->magic;

                    for (s32 spell = 0; spell < SPELL_COUNT; spell++)
                    {
                        magic->set_file_table(spell, (BattleDataFile*)archive.find(spell + ARCHIVE_MAGIC));
                    }

                    app->item_effects->set_item_effect_data(archive.find(ARCHIVE_ITEM_EFFECTS));
                    break;
                }
                case COMMON_ENTRY_ITEM_NAMES:
                {
                    s32 resource = lib_load_resource_slot(g_field_runtime, (void*)unpacked_entries[entry]);
                    g_battle->status->item_names = resource;
                    create_menu_windows(app->menu, resource);
                    break;
                }
                case COMMON_ENTRY_TECHNIQUE_NAMES:
                {
                    BattleStatus* status = g_battle->status;
                    status->technique_names = lib_load_resource_slot(g_field_runtime, (void*)unpacked_entries[entry]);
                    break;
                }
                case COMMON_ENTRY_CHARACTER_NAMES:
                {
                    BattleStatus* status = g_battle->status;
                    status->character_names = lib_load_resource_slot(g_field_runtime, (void*)unpacked_entries[entry]);
                    break;
                }
                case COMMON_ENTRY_MESSAGES:
                {
                    BattleStatus* status = g_battle->status;
                    status->battle_messages = lib_load_resource_copy(g_field_runtime, (void*)unpacked_entries[entry]);
                    break;
                }
                case COMMON_ENTRY_TEXTURE:
                {
                    BattleStatus* status = g_battle->status;
                    upload_battle_texture(unpacked_entries[entry], common_allocations[entry], GS_PSMT4HH, (u16)status->image_address,
                                          (u16)status->palette_address);
                    break;
                }
                case COMMON_ENTRY_FACES:
                {
                    BattlePackReader archive;
                    archive.set((BattleIndexedDataBlock*)unpacked_entries[entry]);
                    BattleDataFile* image_file = (BattleDataFile*)archive.find(0);
                    BattleImageHeader* header;
                    BattleImageHeader* picture_header;
                    s32 image_size = (s32)texture_pixels(image_file) - (s32)image_file + 0x80;
                    s32 allocation;

                    if (packet_heap != 0)
                    {
                        allocation = (s32)packet_heap->allocate_top(image_size + FACE_SHEET_SIZE + 0x80, 0);
                    }
                    else
                    {
                        allocation = app->allocate_high_block(image_size + FACE_SHEET_SIZE + 0x80, 0x80);
                    }

                    BattleDataFile* image_copy = (BattleDataFile*)align_128(allocation);
                    FlushCache(0);
                    memcpy(image_copy, image_file, image_size);
                    u8* image_base = image_copy->unk10;
                    header = (BattleImageHeader*)(image_base + image_copy->unk1c);
                    picture_header = (BattleImageHeader*)(image_base + header->pixels);

                    for (s32 member = 0; member < MEMBER_COUNT; member++)
                    {
                        s32 character_id = app->party_records[member]->character_id;

                        if (character_id != 0)
                        {
                            BattleDataFile* face_file = (BattleDataFile*)archive.find(character_id - 1);
                            u8* face_pixels = texture_pixels(face_file);
                            s32 face_allocation = allocate_block(packet_heap, image_size + 0x80);
                            s32 face_copy = align_128(face_allocation);
                            FlushCache(0);
                            memcpy((void*)face_copy, face_file, image_size);
                            upload_battle_texture(face_copy, face_allocation, GS_PSMT8H, 0,
                                                  (u16)((u16)g_battle->status->face_palette_address + member * 0x100 / 64));
                            u32* source = (u32*)(face_pixels + 0x80);
                            u32* target_row = (u32*)((u8*)image_copy + image_size) + member * FACE_ROW_WORDS;

                            for (s32 y = 0; y < FACE_SIZE; y++)
                            {
                                for (s32 x = 0; x < FACE_ROW_WORDS; x++)
                                {
                                    target_row[x] = *source++;
                                }

                                target_row += FACE_SHEET_WIDTH / 4;
                            }
                        }
                    }

                    picture_header->buffer = (picture_header->buffer & ~(0x3FLL << 48)) | (s64)(FACE_SHEET_WIDTH / 64) << 48;
                    header->width = FACE_SHEET_WIDTH;
                    header->height = FACE_SIZE;
                    u16 palette_address = g_battle->status->face_palette_address;
                    upload_battle_texture((s32)image_copy, allocation, GS_PSMT8H, g_battle->status->face_image_address, 0);
                    s32 fallen_palette_allocation;
                    s32 fallen_palette_copy;
                    BattleDataFile* fallen_palette_file = (BattleDataFile*)archive.find(ARCHIVE_FALLEN_PALETTE);
                    s32 fallen_palette_size = (s32)texture_pixels(fallen_palette_file) - (s32)fallen_palette_file + 0x80;

                    if (packet_heap != 0)
                    {
                        fallen_palette_allocation = (s32)packet_heap->allocate_top(fallen_palette_size + 0x80, 0);
                    }
                    else
                    {
                        fallen_palette_allocation = app->allocate_high_block(fallen_palette_size + 0x80, 0x80);
                    }

                    fallen_palette_copy = align_128((u32)fallen_palette_allocation);
                    FlushCache(0);
                    memcpy((void*)fallen_palette_copy, fallen_palette_file, fallen_palette_size);
                    upload_battle_texture(fallen_palette_copy, fallen_palette_allocation, GS_PSMT8H, 0, (u16)(palette_address + 12));
                    break;
                }
                }

                if (entry != COMMON_ENTRY_ARCHIVE && entry != COMMON_ENTRY_TEXTURE && entry != COMMON_ENTRY_SOUNDS)
                {
                    operator delete((void*)common_allocations[entry]);
                    common_allocations[entry] = 0;
                }
            }

            step++;
        }
    }
}

/**
 * @brief Free a file's block, and forget the file.
 * @param files Battle files that the field keeps.
 * @param slot File whose block is freed.
 * @param entry File that is forgotten.
 */
inline void BattleSetup::release_file(LibBattleSetup* files, s32 slot, s32 entry)
{
    if (files->file_buffer_owned(slot))
    {
        ResidentHeapBlock* block = (ResidentHeapBlock*)file_allocations[slot] - 1;

        if (block->marker == RESIDENT_HEAP_BLOCK_MARKER && block->tag >> 24 == 0x37)
        {
            s32 size = resident_get_resource_size(g_resource_archive, files->get_file_key(slot));
            size -= 0x80;
            app->used_packet_memory -= size;
        }

        operator delete((void*)file_allocations[slot]);
        file_allocations[slot] = 0;
        files->set_file_buffer(entry, 0, files->file_buffer_owned(slot));
    }
}

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
/**
 * @brief Move every file of the battle on by one FileState when it's ready for it. The encounter file also decides which
 *        enemies are created and which of its entries are unpacked.
 */
void BattleSetup::update_file_loading()
{
    s32 read_count = 0;
    s32 ready_count = 0;
    s32 started_count = 0;

    for (s32 file_index = 0; file_index < FILE_SLOT_COUNT; file_index++)
    {
        BattleApp* app = this->app;
        u8& file_state = file_states[file_index];
        LibBattleSetup* files = this->files;
        BattleDataReadManager* file_reader = app->file_reader;
        BattleDecompressor* decompressor = app->decompressor;

        switch (file_state)
        {
        case FILE_STATE_NONE:
            break;
        case FILE_STATE_READ_WAIT:
            if (file_reader->get_request_state(read_requests[file_index]) == BattleDataReadManager::REQUEST_READY)
            {
                files->set_file_buffer(file_index, file_reader->take_data(read_requests[file_index]), 1);
                unread_file_size -= resident_get_resource_size(g_resource_archive, files->get_file_key(file_index));
                unread_file_count--;
                file_state++;
                const u8* file = (const u8*)files->get_file_buffer(file_index);

                for (s32 index = 0; index < FILE_HEADER_SIZE; index++)
                {
                    file_headers[file_index][index] = file[index];
                }
            }

            break;
        case FILE_STATE_DEC_INIT:
            if (file_index == LibBattleSetup::FILE_COMMON || file_index == LibBattleSetup::FILE_SOUND_BANK)
            {
                file_state = FILE_STATE_COMPLETE;
            }
            else if (file_index == LibBattleSetup::FILE_ENEMIES)
            {
                BattleIndexedDataBlock* encounter_file = (BattleIndexedDataBlock*)files->get_file_buffer(LibBattleSetup::FILE_ENEMIES);
                s32 entry_count = count_entries(encounter_file);
                choose_formation((BattleFormationList*)find_entry(encounter_file, entry_count, 0));
                s32 kind_count = 0;
                file_states[FILE_ENEMY_KINDS] = FILE_STATE_COMPLETE;
                file_states[FILE_ENEMY_KINDS + 1] = FILE_STATE_COMPLETE;
                file_states[FILE_ENEMY_KINDS + 2] = FILE_STATE_COMPLETE;
                file_states[FILE_ENEMY_KINDS + 3] = FILE_STATE_COMPLETE;

                for (s32 kind = 0; kind < enemy_kind_count; kind++)
                {
                    for (s32 index = 0; index < ENEMY_KIND_COUNT; index++)
                    {
                        if (formation_kinds[index] != 0 && enemy_kinds[kind] == formation_kinds[index])
                        {
                            if (find_entry(encounter_file, entry_count, index + 1) != 0)
                            {
                                kind_count++;
                                file_states[FILE_ENEMY_KINDS + index] = FILE_STATE_DEC_INIT;
                            }
                            else
                            {
                                enemy_kinds[kind] = 0;
                                this->app->unk1e4_bits.lacks_enemy_file = 1;
                            }

                            break;
                        }
                    }
                }

                enemy_kind_count = kind_count;

                if (kind_count <= 0)
                {
                    file_state = FILE_STATE_COMPLETE;
                    are_enemy_files_ready = 1;
                    operator delete((void*)file_allocations[LibBattleSetup::FILE_ENEMIES]);
                    file_allocations[LibBattleSetup::FILE_ENEMIES] = 0;
                    files->set_file_buffer(file_index, 0, files->file_buffer_owned(LibBattleSetup::FILE_ENEMIES));
                }
                else
                {
                    create_enemies();
                    file_state = FILE_STATE_COMPLETE;
                }
            }
            else
            {
                if (started_count > 4)
                {
                    continue;
                }

                started_count++;
                BattleDataFile* packed_file;

                if (file_index >= FILE_ENEMY_KINDS)
                {
                    BattleIndexedDataBlock* encounter_file = (BattleIndexedDataBlock*)files->get_file_buffer(LibBattleSetup::FILE_ENEMIES);
                    s32 entry_count = count_entries(encounter_file);
                    packed_file = (BattleDataFile*)find_entry(encounter_file, entry_count, file_index - FILE_ENEMY_KINDS + 1);
                }
                else
                {
                    packed_file = (BattleDataFile*)files->get_file_buffer(file_index);
                }

                s32 unpacked_block = g_battle->app->allocate_low_block(packed_file->unk08, 0x80);

                if (unpacked_block == 0)
                {
                    if ((allocation_tries[file_index] >= 30 && file_index >= FILE_ENEMY_KINDS) ||
                        (allocation_tries[file_index] >= 75 && (file_index == LibBattleSetup::FILE_FIRST_MEMBER || file_index == LibBattleSetup::FILE_FIRST_MEMBER + FILES_PER_MEMBER ||
                          file_index == LibBattleSetup::FILE_FIRST_MEMBER + FILES_PER_MEMBER * 2)))
                    {
                        ResidentHeap* packet_heap = g_battle->app->packet_heap;

                        if (packet_heap != 0)
                        {
                            unpacked_block = (s32)packet_heap->allocate(packed_file->unk08 + 0x80, 0);
                        }
                    }
                }

                if (unpacked_block != 0)
                {
                    FlushCache(0);
                    decompression_requests[file_index] =
                        decompressor->queue_request((s32)packed_file, align_128(unpacked_block), 0, 1);
                    file_state++;

                    if (file_index >= FILE_ENEMY_KINDS)
                    {
                        g_battle->status->enemy_file_allocations[file_index - FILE_ENEMY_KINDS] = unpacked_block;
                    }
                    else if (file_index == LibBattleSetup::FILE_FIRST_MEMBER || file_index == LibBattleSetup::FILE_FIRST_MEMBER + FILES_PER_MEMBER ||
                             file_index == LibBattleSetup::FILE_FIRST_MEMBER + FILES_PER_MEMBER * 2)
                    {
                        unpacked_allocations[file_index] = unpacked_block;
                    }
                }
                else
                {
                    allocation_tries[file_index]++;

                    if (file_index < FILE_ENEMY_KINDS && allocation_tries[file_index] >= 60)
                    {
                        are_files_queued = 0;
                        file_state = FILE_STATE_NONE;
                        release_file(files, file_index, file_index);
                    }
                }
            }

            break;
        case FILE_STATE_DEC_WAIT:
            if (decompressor->get_request_state(decompression_requests[file_index]) == BattleDecompressor::REQUEST_READY)
            {
                unpacked_files[file_index] = decompressor->take_data(decompression_requests[file_index]);
                s32 released_slot = -1;

                if (file_index >= FILE_ENEMY_KINDS)
                {
                    s32 unpacked_count = 0;

                    for (s32 index = 0; index < ENEMY_KIND_COUNT; index++)
                    {
                        if (unpacked_files[FILE_ENEMY_KINDS + index] != 0)
                        {
                            unpacked_count++;
                            g_battle->status->enemy_files[index] = unpacked_files[FILE_ENEMY_KINDS + index];
                        }
                    }

                    if (unpacked_count >= enemy_kind_count)
                    {
                        released_slot = LibBattleSetup::FILE_ENEMIES;
                        are_enemy_files_ready = 1;
                    }
                }
                else
                {
                    released_slot = file_index;
                }

                if (released_slot >= 0)
                {
                    release_file(files, released_slot, file_index);

                    if (file_index >= LibBattleSetup::FILE_FIRST_MEMBER && file_index < LibBattleSetup::FILE_SOUND_BANK)
                    {
                        loaded_member_file_counts[(file_index - LibBattleSetup::FILE_FIRST_MEMBER) / FILES_PER_MEMBER]++;
                    }
                }

                file_state = FILE_STATE_COMPLETE;
            }

            break;
        default:
            ready_count++;
            break;
        }

        if (file_state >= FILE_STATE_DEC_INIT)
        {
            read_count++;
        }
    }

    if (read_count >= FILE_ENEMY_KINDS)
    {
        are_files_read = 1;
    }

    if (ready_count >= FILE_SLOT_COUNT && common_file_step == COMMON_FILE_DONE)
    {
        are_files_ready = 1;
    }
}
#pragma pop

/**
 * @brief Queue the reads of the battle files that are not in memory yet, at most five per call.
 */
void BattleSetup::queue_battle_files()
{
    LibBattleSetup* files = this->files;
    BattleDataReadManager* file_reader = app->file_reader;
    s32 handled_count = 0;
    s32 queued_count = 0;

    for (s32 file_index = 0; file_index < LibBattleSetup::FILE_COUNT; file_index++)
    {
        u8& file_state = file_states[file_index];

        if (file_state > FILE_STATE_NONE)
        {
            handled_count++;
        }
        else
        {
            s32 file_key = files->get_file_key(file_index);

            if (file_key != -1)
            {
                if (files->get_file_buffer(file_index) == 0 && file_index != LibBattleSetup::FILE_MUSIC)
                {
                    if (queued_count <= 4)
                    {
                        queued_count++;
                        ResidentHeap* packet_heap = g_battle->app->packet_heap;
                        s32 buffer = 0;

                        if (packet_heap != 0)
                        {
                            u32 block_size = resident_get_resource_size(g_resource_archive, file_key) + 0x80;

                            if (app->used_packet_memory + block_size < MAX_PACKET_MEMORY)
                            {
                                s32 block = (s32)packet_heap->allocate_top(block_size, 0);

                                if (block != 0)
                                {
                                    FlushCache(0);
                                    file_allocations[file_index] = block;
                                    buffer = align_128(block);
                                    app->used_packet_memory += block_size;
                                }
                            }
                        }

                        if (buffer == 0)
                        {
                            probe_largest_free_block();
                            buffer = app->allocate_high_block(resident_get_resource_size(g_resource_archive, file_key), 0x80);
                            file_allocations[file_index] = buffer;
                        }

                        if (buffer != 0)
                        {
                            read_requests[file_index] =
                                file_reader->queue_request(file_key, buffer, 0, 0, 0, 0, 1, 1);
                            file_state = FILE_STATE_READ_WAIT;
                            handled_count++;
                        }
                    }
                }
                else
                {
                    const u8* file = (const u8*)files->get_file_buffer(file_index);

                    if (file != 0)
                    {
                        for (s32 index = 0; index < FILE_HEADER_SIZE; index++)
                        {
                            file_headers[file_index][index] = file[index];
                        }
                    }

                    if (file_index == LibBattleSetup::FILE_MUSIC)
                    {
                        file_state = FILE_STATE_COMPLETE;
                    }
                    else
                    {
                        file_state = FILE_STATE_DEC_INIT;
                    }

                    handled_count++;
                }
            }
            else
            {
                file_state = FILE_STATE_COMPLETE;
                handled_count++;
            }
        }
    }

    if (handled_count >= LibBattleSetup::FILE_COUNT)
    {
        is_starting_music = 1;
        are_files_queued = 1;
    }
}

/** Gets each party member's record and equipment before the battle. */
class BattlePartyObserver
{
public:
    virtual void observe_member(LibCharacterRecord* record, LibCharacterEquipment* equipment);

    ~BattlePartyObserver();
};

/**
 * @brief Store the experience of the battle, limited to its range and masked with a random key.
 * @param battle Battle data.
 * @param value Experience.
 */
static inline void set_experience(BattleState* battle, s32 value)
{
    value += EXPERIENCE_OFFSET;

    if (value > EXPERIENCE_OFFSET + MAX_REWARD)
    {
        value = EXPERIENCE_OFFSET + MAX_REWARD;
    }
    else if (value < EXPERIENCE_OFFSET)
    {
        value = EXPERIENCE_OFFSET;
    }

    s32 key = (resident_next_random_word() & 0xFFFF) + (resident_random_below(0x18) << 16);
    battle->status->encoded_experience = value ^ key;
    battle->status->experience_key = key;
}

/**
 * @brief Store the money of the battle, limited to its range and masked with a fixed key.
 * @param battle Battle data.
 * @param value Money.
 */
static inline void set_money(BattleState* battle, s32 value)
{
    value += MONEY_OFFSET;

    if (value > MONEY_OFFSET + MAX_REWARD)
    {
        value = MONEY_OFFSET + MAX_REWARD;
    }
    else if (value < MONEY_OFFSET)
    {
        value = MONEY_OFFSET;
    }

    value ^= MONEY_KEY;
    battle->status->encoded_money = value;
    battle->status->money_check = value ^ MONEY_CHECK_KEY;
}

/**
 * @brief Take over the battle's settings, prepare a tutorial battle, and create the records of the party and the
 *        enemies.
 */
void BattleSetup::read_battle_settings()
{
    LibBattleSetup* files = this->files;
    BattleStatus* status = g_battle->status;
    status->stage_id = files->buffer->area;
    status->encounter_kind = files->buffer->encounter_kind;
    status->setup_flags = files->buffer->setup_flags;
    status->battle_id = files->buffer->battle_id;
    status->formation = files->buffer->formation;
    status->music_id = files->buffer->music;
    status->unk09_bits.locks_sophia_weapon = files->buffer->has_sophia_story_outfit;
    status->unk09_bits.has_alternate_fayt_weapon = files->buffer->has_fayt_story_outfit;
    status->unk09_bits.has_alternate_fayt_steps = files->buffer->has_fayt_holiday_outfit;
    status->unk09_bits.locks_fayt_weapon = files->buffer->has_fayt_simulator_outfit;
    lib_update_party_auras();
    status->unk08_bits.has_bonus_gauge = 1;

    if (files->buffer->tutorial_id >= 0)
    {
        status->tutorial_id = files->buffer->tutorial_id;
        g_battle->unk2c_bits.is_tutorial = 1;
        app->tutorial = new (1032, g_init_cpp_name) BattleTutorial;
        tutorial_step = TUTORIAL_QUEUE_FILE;
        void* saved_values = operator new[](sizeof(LibProtectedRecord), 1035, g_init_cpp_name);
        memcpy(saved_values, g_battle->bonus_values->record(), sizeof(LibProtectedRecord));
        app->saved_bonus_values = saved_values;
        g_battle->bonus_values->reset();
        status->unk08_bits.has_bonus_gauge = 1;
    }
    else
    {
        is_tutorial_ready = 1;
    }

    if (status->setup_flags & BATTLE_SETUP_KEEP_FIELD_MUSIC)
    {
        music_step = MUSIC_DONE;
    }

    if (get_saved_field()->map_index == ARENA_MAP)
    {
        status->unk08_bits.is_escape_disabled = 1;
        g_battle->unk2c_bits.is_arena_battle = 1;
    }
    else if (status->setup_flags & BATTLE_SETUP_NO_ESCAPE)
    {
        status->unk08_bits.is_escape_disabled = 1;
    }

    copy_party_records();
    create_enemy_records();

    for (s32 member = 0; member < MEMBER_COUNT; member++)
    {
        LibCharacterRecord* record = app->party_records[member];
        LibCharacterEquipment* equipment = app->party_equipment[member];

        if (record != 0 && equipment != 0 && record->character_id != 0)
        {
            if (party_observer != 0)
            {
                party_observer->observe_member(record, equipment);
            }

            set_character_fury(record, 100.0f);
        }
    }

    status->controlled_member = 0;
    resident_sound_bank_set_clear_lists(sound_banks);
    set_experience(g_battle, 0);
    set_money(g_battle, 0);
    app->stops_enemies = 0;
    app->stops_camera = 0;
    app->has_quick_attacks = 0;
    app->motion_blend_frames = 8.0f;
    app->attack_space = 180.0f;
    app->levitation_height = 0.0f;
    app->damage_mode = 0;
}

/**
 * @brief Do nothing with a party member.
 * @param record Record of the member; unused.
 * @param equipment Equipment of the member; unused.
 */
void BattlePartyObserver::observe_member(LibCharacterRecord* record, LibCharacterEquipment* equipment)
{
}

/**
 * @brief Queue a line in a voice queue when fewer than four are queued.
 * @param queue Voice queue.
 * @param file Voice file.
 * @param data The file's data.
 * @param actor Actor that speaks.
 */
static inline void add_line(BattleVoiceQueue* queue, s32 file, s32 data, BattleActor* actor)
{
    if (queue->line_count <= 3)
    {
        queue->files[queue->line_count] = file;
        queue->data[queue->line_count] = data;
        queue->actors[queue->line_count] = actor;
        queue->delays[queue->line_count] = 0.0f;
        queue->line_count++;
    }
}

/**
 * @brief Check whether the party comments on how the battle started.
 * @return False for a normal start, and for an ambush where only some enemies drop in.
 */
inline bool BattleSetup::has_special_start()
{
    if (g_battle->status->encounter_kind != BATTLE_ENCOUNTER_NORMAL)
    {
        if (only_some_enemies_drop && g_battle->status->encounter_kind == BATTLE_ENCOUNTER_AMBUSH)
        {
            return false;
        }

        return true;
    }

    return false;
}

/**
 * @brief Load the lines that up to two party members say at the start of the battle, and start their queue when the
 *        camera is ready.
 */
void BattleSetup::load_start_voices()
{
    u8 is_requested[SPEAKER_COUNT];
    BattleDataReadManager* file_reader = app->file_reader;

    switch (voice_step)
    {
    case VOICE_QUEUE_FILES:
        if (are_speakers_chosen)
        {
            s32 requested_count = 0;
            is_requested[0] = 0;
            is_requested[1] = 0;

            for (s32 index = 0; index < speaker_count; index++)
            {
                s32 file_key = lib_pick_start_voice(speakers[index]->record->character_id, party_level, enemy_level, index,
                                            !!has_special_start());

                if ((s32)resident_get_resource_size(g_resource_archive, file_key) > START_VOICE_SIZE)
                {
                    debug_report_error(894, g_init_cpp_name, 0x186D7, resident_get_resource_size(g_resource_archive, file_key), 0, 0, 0);
                    debug_show_errors(g_display);
                }

                s32 buffer = app->start_voice_buffers[index];

                if (buffer != 0)
                {
                    is_requested[index] = 1;
                    voice_requests[index] = file_reader->queue_request(file_key, buffer, 0, 0, 0, 0, 1, 1);
                    voice_buffers[index] = buffer;
                    requested_count++;
                    are_voices_requested = 1;
                }
                else
                {
                    loaded_voice_count++;
                }
            }

            if (requested_count > 0)
            {
                voice_queue = new (913, g_init_cpp_name) BattleStartVoiceQueue;
                g_update_list->append_node(voice_queue, -1);
                voice_step++;
            }
            else
            {
                voice_step = VOICE_DONE;
            }

            for (s32 index = 0; index < SPEAKER_COUNT; index++)
            {
                if (is_requested[index] == 0)
                {
                    operator delete((void*)app->start_voice_buffers[index]);
                    app->start_voice_buffers[index] = 0;
                }
            }
        }

        break;
    case VOICE_WAIT_FOR_FILES:
    {
        for (s32 index = 0; index < speaker_count; index++)
        {
            if (voice_buffers[index] != 0)
            {
                s32 request = voice_requests[index];

                if (file_reader->get_request_state(request) == BattleDataReadManager::REQUEST_READY)
                {
                    s32 buffer = voice_buffers[index];
                    s32 file = file_reader->take_data(request);
                    add_line(voice_queue, file, buffer, speakers[index]);
                    loaded_voice_count++;
                    voice_buffers[index] = 0;
                }
            }
        }

        BattleCamera* camera = app->camera;

        if (speaker_count <= loaded_voice_count)
        {
            if (!has_introduced_enemy || camera->is_intro_over != 0)
            {
                voice_queue->is_started = 1;
                voice_step++;
            }
        }

        break;
    }
    default:
        are_voices_requested = 1;
        break;
    }
}

/**
 * @brief Start the screen transition into the battle once the first actors are ready, choose the opening of the
 *        camera, and count the transition's time down.
 */
void BattleSetup::update_battle_transition()
{
    if (can_start_transition && !is_transition_started)
    {
        s32 mode;
        s32 extra_members;
        s32 choice;
        LibScreenWarp* transition = field_files->transition;
        extra_members = member_count - 1;
        choice = 0;
        float duration;
        float rate;

        if (transition->style == SCREEN_WARP_SWIRL)
        {
            if ((u16)resident_next_random_word() > 0x8000)
            {
                choice = 1;
            }

            mode = g_transition_modes[choice];

            if (choice == 0)
            {
                duration = 12.0f + 2.0f * extra_members;
                rate = 16.0f + 2.0f * extra_members;
            }
            else
            {
                duration = 10.0f + 1.5f * extra_members;
                rate = 16.0f + 1.5f * extra_members;
            }
        }
        else
        {
            mode = 0;
            duration = 12.0f + 3.0f * extra_members;
            rate = 16.0f + 3.0f * extra_members;
        }

        BattleCamera* camera = app->camera;
        float intro_scale = unread_file_size / 35000 + 20;
        intro_scale *= 0.01f;
        intro_scale += 0.045f * unread_file_count;

        if (g_resource_archive->uses_hard_disk)
        {
            intro_scale *= 0.65f;
        }

        if (intro_scale < 0.38f)
        {
            intro_scale = 0.38f;
        }

        if (intro_scale > 0.8f)
        {
            intro_scale = 0.8f;
        }

        camera->intro_duration_scale = intro_scale;
        s32 intro_kind;

        switch (g_battle->status->encounter_kind)
        {
        case BATTLE_ENCOUNTER_REAR_ATTACK:
            intro_kind = BattleCamera::INTRO_FLY_IN;
            break;
        case BATTLE_ENCOUNTER_SURROUNDED:
            intro_kind = BattleCamera::INTRO_PULL_BACK;
            break;
        case BATTLE_ENCOUNTER_AMBUSH:
            intro_kind = BattleCamera::INTRO_AMBUSH_SWEEP;
            break;
        default:
            if (has_introduced_enemy)
            {
                intro_kind = BattleCamera::INTRO_ENEMY_SHOT;
            }
            else
            {
                intro_kind = BattleCamera::INTRO_SWEEP;
            }

            break;
        }

        camera->intro_kind = intro_kind;
        transition->start_transition(mode, duration, rate);

        if (duration > rate)
        {
            transition_time = duration;
        }
        else
        {
            transition_time = rate;
        }

        transition_time -= 3.0f;
        g_battle->status->phase = BATTLE_PHASE_TRANSITION;
        resident_sound_play(g_sound, BATTLE_START_SOUND, 0, 0, RESIDENT_SOUND_VOLUME_FULL, RESIDENT_SOUND_PAN_CENTRE, 0);
        is_transition_started = 1;
    }

    if (is_transition_started && !is_transition_finished && !(g_battle->status->pause_flags & BATTLE_PAUSE_DISC_ERROR))
    {
        transition_time -= g_battle->frame_ticks;

        if (transition_time <= 0.0f)
        {
            is_transition_finished = 1;
        }
    }
}

/** @brief Upload the battle's own sound file, if it has one, and free its buffer when the upload is done. */
void BattleSetup::load_battle_sound_bank()
{
    switch (sound_bank_step)
    {
    case SOUND_START_UPLOAD:
        if (files->get_file_key(LibBattleSetup::FILE_SOUND_BANK) != -1)
        {
            if (file_states[LibBattleSetup::FILE_SOUND_BANK] == FILE_STATE_COMPLETE &&
                resident_sound_upload_file(g_sound, (void*)files->get_file_buffer(LibBattleSetup::FILE_SOUND_BANK), SOUND_STREAM_SLOT, 0) != 0)
            {
                sound_bank_step++;
            }
        }
        else
        {
            sound_bank_step = SOUND_DONE;
        }

        break;
    case SOUND_WAIT_FOR_UPLOAD:
        ResidentSound* sound = g_sound;
        resident_sound_update(sound, 0);

        if (sound->state == 0)
        {
            if (files->file_buffer_owned(LibBattleSetup::FILE_SOUND_BANK))
            {
                void* file_allocation = (void*)file_allocations[LibBattleSetup::FILE_SOUND_BANK];

                if (file_allocation != 0)
                {
                    operator delete(file_allocation);
                    file_allocations[LibBattleSetup::FILE_SOUND_BANK] = 0;
                    files->set_file_buffer(LibBattleSetup::FILE_SOUND_BANK, 0, files->file_buffer_owned(LibBattleSetup::FILE_SOUND_BANK));
                }
            }

            g_battle->sound_bank_voice_id = files->buffer->sound_bank_voice_id;
            sound_bank_step++;
        }

        break;
    }
}

/**
 * @brief Read how far the music has got.
 * @param sound Sound system.
 * @param is_disabled Whether music is disabled.
 * @return Music position, zero before it starts, or one when music is disabled.
 */
static inline s32 music_position(ResidentSound* sound, u8 is_disabled)
{
    if (is_disabled)
    {
        return 1;
    }

    return sound->current_music >= 0 ? sound->music_progress : 0;
}

/**
 * @brief Check whether the music still has to start.
 * @param sound Sound system.
 * @param is_disabled Whether music is disabled.
 * @return Nonzero while the start is pending; zero when music is disabled.
 */
static inline u8 is_music_pending(ResidentSound* sound, u8 is_disabled)
{
    if (is_disabled)
    {
        return 0;
    }

    return sound->stream_start_pending;
}

/** @brief Stop the current music, play the battle's own and free its file buffer once it has started. */
void BattleSetup::start_battle_music()
{
    switch (music_step)
    {
    case MUSIC_CHECK_CURRENT:
        if (resident_sound_is_music_playing(g_sound, -1) != 0)
        {
            music_step++;
        }
        else
        {
            music_step += 2;
            goto play;
        }

        break;
    case MUSIC_STOP_CURRENT:
        if (resident_sound_stop_music(g_sound, 0, -1) != 0)
        {
            music_step++;
        }

        break;
    case MUSIC_PLAY:
    play:
        {
            BattleStatus* status = g_battle->status;
            s32 music_buffer = (s32)files->get_file_buffer(LibBattleSetup::FILE_MUSIC);

            if (resident_sound_play_music(g_sound, status->music_id, 1, 0, music_buffer) != 0)
            {
                music_step++;
            }

            break;
        }
    case MUSIC_FREE_FILE:
    {
        ResidentSound* sound = g_sound;
        u8 is_disabled = sound->music_disabled;

        if (music_position(sound, is_disabled) <= 0 || is_music_pending(sound, is_disabled) != 0)
        {
            break;
        }

        operator delete((void*)file_allocations[LibBattleSetup::FILE_MUSIC]);
        file_allocations[LibBattleSetup::FILE_MUSIC] = 0;
        files->set_file_buffer(LibBattleSetup::FILE_MUSIC, 0, files->file_buffer_owned(LibBattleSetup::FILE_MUSIC));
        music_step++;
    }

    break;
    }
}

/**
 * @brief Keep a distance within two limits.
 * @param value Distance.
 * @param low Smallest result.
 * @param high Largest result.
 * @return The limited distance.
 */
static inline float clamp_distance(float value, float low, float high)
{
    if (value < low)
    {
        value = low;
    }
    else if (value > high)
    {
        value = high;
    }

    return value;
}

/** @brief Create the eight pools of animation tracks, and free loaded files when one doesn't fit. */
inline void BattleSetup::create_track_pools()
{
    s32 pool_index = 0;

    do
    {
        s32 is_created;

        switch (pool_index)
        {
        case 0:
            app->track_pool_sizes[4] = 1900;
            is_created = (u8)field_hermite_vector_track_pool_init(g_vector_curve_track_pool, 1900);
            break;
        case 1:
            app->track_pool_sizes[5] = 1100;
            is_created = (u8)init_float_quaternion_track_pool(g_float_quaternion_track_pool, 1100);
            break;
        case 2:
            app->track_pool_sizes[6] = 750;
            is_created = (u8)init_quaternion_curve_track_pool(g_quaternion_curve_track_pool, 750);
            break;
        case 3:
            app->track_pool_sizes[7] = 650;
            is_created = (u8)field_packed_track_pool_init(g_quaternion_track_pool, 650);
            break;
        case 4:
            app->track_pool_sizes[3] = 590;
            is_created = (u8)field_hermite_track_pool_init(g_float_curve_track_pool, 590);
            break;
        case 5:
            app->track_pool_sizes[1] = 500;
            is_created = (u8)field_vector_track_pool_init(g_vector_track_pool, 500);
            break;
        case 6:
            app->track_pool_sizes[2] = 660;
            is_created = (u8)init_slerp_quaternion_track_pool(g_slerp_quaternion_track_pool, 660);
            break;
        default:
            app->track_pool_sizes[0] = 490;
            is_created = (u8)field_scalar_track_pool_init(g_float_track_pool, 490);
            break;
        }

        if (is_created == 0)
        {
            release_packet_heap_file();
        }
        else
        {
            pool_index++;
        }
    } while (pool_index < 8);
}

/** @brief Hand over to the normal camera and create the HUD. */
inline void BattleSetup::create_hud()
{
    g_battle->status->phase = BATTLE_PHASE_READY;
    BattleCamera* camera = app->camera;
    camera->follow_actor_with_camera(app->characters->actors[g_battle->status->controlled_member]);
    camera->follow_distance = clamp_distance(500.0f + 1.8f * tallest_enemy_height, 1000.0f, 2200.0f);
    probe_block(0x6000);
    app->radar = new (522, g_init_cpp_name) BattleRadar;
    ((LibRenderer*)g_renderer)->append_node(app->radar, -1);
    app->distance_panel = new (525, g_init_cpp_name) BattleDistancePanel;
    ((LibRenderer*)g_renderer)->append_node(app->distance_panel, -1);
    app->cooldown_icons = new (528, g_init_cpp_name) BattleCooldownIcons;
    ((LibRenderer*)g_renderer)->append_node(app->cooldown_icons, -1);
    g_update_list->append_node(app->menu, -1);
    app->hit_marks = new (533, g_init_cpp_name) BattleHitMarks;
    BattleTailLineEmitter* tail_lines = new (535, g_init_cpp_name) BattleTailLineEmitter;
    app->tail_lines = tail_lines;

    if (is_halted)
    {
        while (1)
        {
        }
    }

    FlushCache(0);
}

/** @brief Start the battle: run its kernel, let ambushing enemies drop and set everyone's fury. */
inline void BattleSetup::start_battle()
{
    void* position = g_update_list;
    g_update_list->insert_node_after(position, app->kernel, -1);

    if (g_battle->status->encounter_kind == BATTLE_ENCOUNTER_AMBUSH && only_some_enemies_drop)
    {
        show_encounter_banner();
    }

    if (g_battle->status->encounter_kind == BATTLE_ENCOUNTER_AMBUSH)
    {
        BattleCharacterManager* characters = app->characters;

        for (s32 index = 0; index < BattleCharacterManager::ACTOR_COUNT; index++)
        {
            BattleActor* actor = characters->actors[index];

            if (actor != 0 && actor->is_enemy == 1)
            {
                actor->ignores_gravity = 0;
            }
        }
    }

    BattleCharacterManager* characters = app->characters;

    for (s32 index = 0; index < BattleCharacterManager::ACTOR_COUNT; index++)
    {
        BattleActor* actor = characters->actors[index];

        if (actor != 0)
        {
            if (actor->is_enemy == 0)
            {
                if (g_battle->status->encounter_kind != BATTLE_ENCOUNTER_NORMAL)
                {
                    set_character_fury(actor->record, 0.0f);
                    delay_fury_recovery((ObjAAAA0*)actor, 60.0f);
                }
            }
            else
            {
                LibCharacterRecord* record = actor->record;

                if (g_battle->status->party_effects & PARTY_EFFECT_ENEMY_FURY_5)
                {
                    set_character_fury(record, character_fury(record) - 5.0f);
                    delay_fury_recovery((ObjAAAA0*)actor, 15.0f);
                }

                if (g_battle->status->party_effects & PARTY_EFFECT_ENEMY_FURY_10)
                {
                    set_character_fury(record, character_fury(record) - 10.0f);
                    delay_fury_recovery((ObjAAAA0*)actor, 15.0f);
                }
            }
        }
    }

    BattleStatus* status = g_battle->status;
    BattleTrophies* trophies = status->trophies;
    start_battle_trophies(trophies, status->battle_id, status->formation, g_battle->bonus_values->get_small_value());
}

/** @brief Read the file of a tutorial battle. */
inline void BattleSetup::load_tutorial_file()
{
    BattleDataReadManager* file_reader = app->file_reader;

    switch (tutorial_step)
    {
    case TUTORIAL_NONE:
        break;
    case TUTORIAL_QUEUE_FILE:
        if (are_voices_requested)
        {
            s32 buffer = app->allocate_high_block(resident_get_resource_size(g_resource_archive, TUTORIAL_FILE), 0x80);

            if (buffer != 0)
            {
                tutorial_request = file_reader->queue_request(TUTORIAL_FILE, buffer, 0, 0, 0, 0, 1, 1);
                tutorial_step++;
            }
        }

        break;
    case TUTORIAL_WAIT_FOR_FILE:
        if (file_reader->get_request_state(tutorial_request) == BattleDataReadManager::REQUEST_READY)
        {
            g_battle->tutorial_resource = file_reader->take_data(tutorial_request);
            tutorial_step++;
            is_tutorial_ready = 1;
        }

        break;
    }
}

/** @brief Show what happens to each battle file and the first bytes of it. */
inline void BattleSetup::print_file_states()
{
    g_screen_text->set_style(0x80808080, 16, 11);

    for (s32 index = 0; index < FILE_SLOT_COUNT; index++)
    {
        char line[256];
        BattleFileStateNames states = g_none_text;
        char number[32];
        sprintf(line, g_no_bin_format, index, states.names[file_states[index]], is_read_from_disc[index]);

        for (s32 byte = 0; byte < FILE_HEADER_SIZE; byte++)
        {
            sprintf(number, g_hex_byte_format, file_headers[index][byte]);
            strcat(line, number);
        }

        strcat(line, g_newline_text);
        g_screen_text->print(line);
    }

    g_screen_text->set_style(0x80808080, 16, 16);
}

/**
 * @brief Run the battle's setup for one frame: load files, create the track pools, the stage and the actors, play
 *        the transition, music and voices, then create the HUD. When all is ready the battle kernel starts and the
 *        setup deletes itself.
 */
void BattleSetup::update()
{
    if (!are_files_queued && step >= STEP_LOAD_COMMON_FILE)
    {
        queue_battle_files();
    }

    if (!are_files_ready && step >= STEP_LOAD_COMMON_FILE)
    {
        update_file_loading();
    }

    if ((!are_files_queued || !are_files_ready) && g_battle->app->shows_debug_texts != 0)
    {
        print_file_states();
    }

    switch (step)
    {
    case STEP_READ_SETTINGS:
        probe_block(0x6000);
        read_battle_settings();
        create_stage_and_party();
        step++;
        break;
    case STEP_CREATE_TRACK_POOLS:
        probe_block(0x6000);
        create_track_pools();
        step++;
        break;
    case STEP_LOAD_COMMON_FILE:
        load_common_file();
        break;
    case STEP_SET_UP_STAGE:
        set_up_stage();
        break;
    case STEP_SET_UP_ENEMIES:
        set_up_next_enemy();
        break;
    case STEP_SET_UP_PARTY:
        set_up_next_party_member();
        break;
    case STEP_WAIT_FOR_ACTORS:
    {
        BattleCharacterManager* characters = app->characters;
        s32 ready_count = 0;

        for (s32 index = 0; index < BattleCharacterManager::ACTOR_COUNT; index++)
        {
            BattleActor* actor = characters->actors[index];

            if (actor != 0 && actor->has_appeared)
            {
                ready_count++;
            }
        }

        if (ready_count >= member_count + enemy_count)
        {
            step++;
        }

        break;
    }
    case STEP_CREATE_HUD:
    {
        BattleCamera* camera = app->camera;

        if (music_step >= MUSIC_DONE && voice_step >= VOICE_DONE && is_transition_finished && camera->is_intro_over != 0 &&
            !resident_sound_bank_set_is_loading(sound_banks) && sound_bank_step >= SOUND_DONE && is_tutorial_ready)
        {
            create_hud();
            step++;
        }

        break;
    }
    default:
        start_battle();
        operator delete(party_observer);
        lib_object_detach_owner(this);
        destroy();
        return;
    }

    if (is_starting_music)
    {
        start_battle_music();
    }

    update_battle_transition();

    if (step >= STEP_LOAD_COMMON_FILE)
    {
        load_battle_sound_bank();
        load_start_voices();
    }

    load_tutorial_file();

    if (!is_transition_finished)
    {
        if (step >= STEP_LOAD_COMMON_FILE && g_battle->status->pause_flags & BATTLE_PAUSE_DISC_ERROR)
        {
            field_files->transition->set_frame_step(0.0f);
            return;
        }
        else
        {
            field_files->transition->set_frame_step(g_battle->frame_ticks);
        }
    }
}

/**
 * @brief Construct the battle setup: clear its steps, take over the files that the field has already loaded and
 *        count what is left to read.
 * @param app Battle app.
 */
BattleSetup::BattleSetup(BattleApp* app)
{
    this->app = app;
    unread_file_count = 0;
    unread_file_size = 0;

    for (s32 i = 0; i < 4; i++)
    {
        (&unk14)[i] = 0;
        (&music_step)[i] = 0;
        (&voice_step)[i] = 0;
    }

    memset(file_headers, 0, sizeof(file_headers));
    memset(is_read_from_disc, 0, sizeof(is_read_from_disc));
    is_transition_started = 0;
    is_transition_finished = 0;
    are_files_read = 0;
    are_files_ready = 0;
    are_files_queued = 0;
    are_speakers_chosen = 0;
    can_start_transition = 0;
    are_enemy_files_ready = 0;
    has_uploaded_sound_bank = 0;
    only_some_enemies_drop = 0;
    is_tutorial_ready = 0;
    are_voices_requested = 0;
    has_introduced_enemy = 0;
    is_halted = 0;
    speaker_count = 0;
    loaded_voice_count = 0;

    for (s32 i = 0; i < SPEAKER_COUNT; i++)
    {
        voice_buffers[i] = 0;
        speakers[i] = 0;
    }

    s32* tries = allocation_tries;

    for (s32 i = 0; i < FILE_SLOT_COUNT; i++)
    {
        *tries++ = 0;
    }

    s32* file = unpacked_files;
    s32* allocation = unpacked_allocations;
    u8* state = file_states;

    for (s32 i = 0; i < FILE_SLOT_COUNT; i++)
    {
        *allocation++ = 0;
        *file++ = 0;
        *state++ = 0;
    }

    loaded_member_file_counts[0] = 0;
    loaded_member_file_counts[1] = 0;
    loaded_member_file_counts[2] = 0;

    for (s32 i = 0; i < COMMON_ENTRY_COUNT; i++)
    {
        common_allocations[i] = 0;
    }

    for (s32 i = 0; i < ENEMY_KIND_COUNT; i++)
    {
        enemy_kinds[i] = 0;
        formation_kinds[i] = 0;
    }

    enemy_count = 0;

    for (s32 i = 0; i < 4; i++)
    {
        (&common_file_step)[i] = 0;
    }

    finished_member_count = 0;
    finished_enemy_count = 0;
    tallest_enemy_height = 0.0f;
    field_files = get_loader_storage();
    LibBattleSetup* files = &field_files->battle_setup;
    this->files = files;
    FieldSavedState* field = get_saved_field();
    unk636 = 0;
    app->sound_bank_set = (s32)field->sound_banks;
    sound_banks = field->sound_banks;
    g_sound_banks = sound_banks;

    for (s32 i = 0; i < LibBattleSetup::FILE_COUNT; i++)
    {
        s32 buffer = files->get_file_buffer(i);
        file_allocations[i] = buffer;
        files->set_file_buffer(i, align_128(buffer), files->file_buffer_owned(i));
    }

    for (s32 i = 0; i < LibBattleSetup::FILE_COUNT; i++)
    {
        s32 file_key = files->get_file_key(i);

        if (file_key != -1 && files->get_file_buffer(i) == 0 && i != LibBattleSetup::FILE_MUSIC)
        {
            unread_file_size += resident_get_resource_size(g_resource_archive, file_key);
            unread_file_count++;
            is_read_from_disc[i] = 1;
        }
    }

    if (files->get_file_buffer(LibBattleSetup::FILE_MUSIC) != 0)
    {
        is_starting_music = 0;
    }
    else
    {
        is_starting_music = 1;
    }

    member_slots[0] = 0;
    member_slots[1] = 0;
    member_slots[2] = 0;
    voice_queue = 0;
    formation = 0;
    enemy_kind_count = 0;
    probe_block(0x6000);
    party_observer = new (334, g_init_cpp_name) BattlePartyObserver;
}

/**
 * @brief Create an object's two draw packets.
 * @param packets Receives the packets.
 * @param quadwords Size of each packet.
 * @return False when one couldn't be allocated.
 */
static inline bool create_packets(LibPacketBuffer** packets, s32 quadwords)
{
    for (s32 i = 0; i < 2; i++, packets++)
    {
        *packets = new (127, g_base2_dobject_cpp_name) LibPacketBuffer(quadwords);

        if (*packets == 0)
        {
            return false;
        }
    }

    FlushCache(0);
    return true;
}

/**
 * @brief Change an enemy's battle values for the difficulty of the game. Galaxy leaves them as they are. HP, MP, attack
 *        and defense are at least one afterwards.
 * @param enemy Enemy.
 */
void BattleSetup::scale_enemy_for_difficulty(BattleActor* enemy)
{
    LibCharacterRecord* record = enemy->record;
    s32 stat;

    switch (read_difficulty(g_battle))
    {
    case LIB_DIFFICULTY_EARTH:
    {
        stat = character_max_hp(record) * 7 / 10;
        set_base_hp(record, stat);
        set_max_hp(record, stat);
        set_hp(record, stat);

        stat = character_max_mp(record) * 7 / 10;
        set_base_mp(record, stat);
        set_max_mp(record, stat);
        set_mp(record, stat);

        stat = character_effective_attack(record) * 75 / 100;
        set_base_attack(record, stat);
        set_effective_attack(record, stat);
        set_attack(record, stat);

        stat = character_effective_defense(record) * 8 / 10;
        set_base_defense(record, stat);
        set_effective_defense(record, stat);
        set_defense(record, stat);

        stat = character_effective_agility(record) * 8 / 10;
        set_base_agility(record, stat);
        set_effective_agility(record, stat);
        set_agility(record, stat);

        stat = character_effective_intelligence(record) * 8 / 10;
        set_base_intelligence(record, stat);
        set_effective_intelligence(record, stat);
        set_intelligence(record, stat);
        break;
    }

    case LIB_DIFFICULTY_GALAXY:
        return;

    case LIB_DIFFICULTY_UNIVERSE:
    {
        stat = character_max_hp(record) * 15 / 10;
        set_base_hp(record, stat);
        set_max_hp(record, stat);
        set_hp(record, stat);

        stat = character_max_mp(record) * 15 / 10;
        set_base_mp(record, stat);
        set_max_mp(record, stat);
        set_mp(record, stat);

        stat = character_effective_attack(record) * 14 / 10;
        set_base_attack(record, stat);
        set_effective_attack(record, stat);
        set_attack(record, stat);

        stat = character_effective_defense(record) * 14 / 10;
        set_base_defense(record, stat);
        set_effective_defense(record, stat);
        set_defense(record, stat);

        stat = character_effective_hit(record) + 80;
        set_base_hit(record, stat);
        set_effective_hit(record, stat);
        set_hit(record, stat);

        stat = character_effective_agility(record) + 90;
        set_base_agility(record, stat);
        set_effective_agility(record, stat);
        set_agility(record, stat);

        stat = character_effective_intelligence(record) * 13 / 10;
        set_base_intelligence(record, stat);
        set_effective_intelligence(record, stat);
        set_intelligence(record, stat);
        break;
    }

    case LIB_DIFFICULTY_FOURTH_DIMENSION:
    {
        float rate = 1.8f + 2.5f * (character_max_hp(record) / 5000000.0f);
        rate = ee_min(rate, 3.0f);
        stat = (s32)(rate * character_max_hp(record));
        set_base_hp(record, stat);
        set_max_hp(record, stat);
        set_hp(record, stat);

        rate = 1.8f + 2.5f * (character_max_mp(record) / 500000.0f);
        rate = ee_min(rate, 3.0f);
        stat = (s32)(rate * character_max_mp(record));
        set_base_mp(record, stat);
        set_max_mp(record, stat);
        set_mp(record, stat);

        rate = 1.8f + 2.0f * (character_effective_attack(record) / 3200.0f);
        rate = ee_min(rate, 2.5f);
        stat = (s32)(rate * character_effective_attack(record));
        set_base_attack(record, stat);
        set_effective_attack(record, stat);
        set_attack(record, stat);

        stat = character_effective_defense(record) * 17 / 10;
        set_base_defense(record, stat);
        set_effective_defense(record, stat);
        set_defense(record, stat);

        stat = character_effective_hit(record) + 128;
        set_base_hit(record, stat);
        set_effective_hit(record, stat);
        set_hit(record, stat);

        stat = character_effective_agility(record) + 135 + (s32)(20.0f * rate);
        set_base_agility(record, stat);
        set_effective_agility(record, stat);
        set_agility(record, stat);

        stat = character_effective_intelligence(record) * 2;
        set_base_intelligence(record, stat);
        set_effective_intelligence(record, stat);
        set_intelligence(record, stat);
        break;
    }
    }

    if (character_hp(record) <= 0)
    {
        set_base_hp(record, 1);
        set_max_hp(record, 1);
        set_hp(record, 1);
    }

    if (character_mp(record) <= 0)
    {
        set_base_mp(record, 1);
        set_max_mp(record, 1);
        set_mp(record, 1);
    }

    if (character_attack(record) <= 0)
    {
        set_base_attack(record, 1);
        set_effective_attack(record, 1);
        set_attack(record, 1);
    }

    if (character_defense(record) <= 0)
    {
        set_base_defense(record, 1);
        set_effective_defense(record, 1);
        set_defense(record, 1);
    }
}

/**
 * @brief Get the type of an entry of a pack.
 * @param data Pack.
 * @param index Entry.
 * @return The type, or -1 when there is no such entry.
 */
s32 get_indexed_entry_type(BattleIndexedData* data, s32 index)
{
    BattleIndexedDataBlock* block = data->block;

    if (block == 0)
    {
        return -1;
    }

    if (index < 0 || index >= data->count)
    {
        return -1;
    }

    return block->entries[index].type;
}

/**
 * @brief Get an entry's address from a pack.
 * @param self Pack.
 * @param index Entry.
 * @return The entry, or zero when there is none.
 */
s32 battle_get_indexed_entry(BattleIndexedData* self, s32 index)
{
    BattleIndexedDataBlock* block = self->block;

    if (block == 0)
    {
        return 0;
    }

    if (index < 0 || index >= self->count)
    {
        return 0;
    }

    s32 offset = block->entries[index].offset;

    if (offset == 0)
    {
        return 0;
    }

    return (s32)block + offset;
}

/**
 * @brief Point at a loaded pack and remember the number of its entries.
 * @param data Receives the pack.
 * @param block Loaded pack.
 */
void set_indexed_data(BattleIndexedData* data, BattleIndexedDataBlock* block)
{
    check_pack(block);
    data->block = block;
    data->count = block->entry_count;
}
