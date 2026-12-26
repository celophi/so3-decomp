#include "overlays/3253-00/system/battle_setup.h"
#include "sdk/main/libc_0013C6D0.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_records.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_voice_queue.h"
#include "overlays/3253-00/characters/battle_field.h"
#include "overlays/3253-00/characters/character_element.h"
#include "overlays/3253-00/characters/character_element2.h"
#include "overlays/3253-00/characters/character_element3.h"
#include "overlays/3253-00/characters/magic_manager.h"
#include "overlays/3253-00/effects/change_clut_object.h"
#include "overlays/3253-00/effects/hit_mark_effect.h"
#include "overlays/3253-00/effects/status_effect.h"
#include "overlays/3253-00/effects/tail_line_object.h"
#include "overlays/3253-00/interface/background_decompress.h"
#include "overlays/3253-00/interface/camera_motion.h"
#include "overlays/3253-00/interface/camp.h"
#include "overlays/3253-00/interface/data_read_manager.h"
#include "overlays/3253-00/interface/encounter_banner.h"
#include "overlays/3253-00/magic/item_effects.h"
#include "overlays/3253-00/system/battle_app.h"
#include "overlays/3253-00/system/battle_init.h"
#include "overlays/3253-00/system/character_records.h"
#include "overlays/3253-00/system/data_utility.h"
#include "overlays/3253-00/system/field_classes_create.h"
#include "overlays/3253-00/system/inline_methods.h"
#include "overlays/3253-00/system/packet_helpers.h"

class BattleActor;
struct Battle249640Object;
struct ObjAAAA0;

extern u8 D_1574A0[];
extern s16 D_1B604C[2];
extern u8 D_1B6050[2];
extern s32 D_1B6538;
extern s32 D_1B6650;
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

extern const BattleFileStateNames D_3D8300;
extern const char D_3DFA90[];
extern const char D_3DFAB0[];
extern const char D_3DFAB8[];

s32 func_00123390(s32 value0);

void func_00123A50(ResidentSoundBankSet* set);

void func_003F1160(void* object0, u8 value1, float value2, float value3);

s32 func_0041E9A0(s32 value0, s32 value1, s32 value2, s32 value3, s32 value4);

s32 func_004609B0(void* object0, void* object1);

void upload_battle_texture(s32 texture, s32 allocation, s16 palette_format, s32 palette_address, s32 image_address);

/** Screen effect that plays while the field changes into the battle. */
struct BattleScreenWarp
{
    u8 unk00[0xA4];
    struct BattleScreenWarpVoice* voice;
    u8 unka8[0x40];
    float volume;
    u8 unkec[0xD];
    u8 unkf9;
};

struct BattleScreenWarpVoice
{
    u8 unk00[0x2B8];
    float volume;
};

/** Resident entry that carries the battle's files over from the field. */
struct BattleFieldFiles
{
    s32 unk00;
    LibBattleSetup setup;
    BattleScreenWarp* screen_warp;
};

/** Resident entry that carries the field's other settings over. */
struct BattleFieldSettings
{
    u8 unk00[0x874];
    s32 unk874;
    u8 unk878[0x2C];
    s32 sound_banks;
};

/** Gets each party member's record and equipment before the battle. */
class BattlePartyObserverInterface
{
public:
    virtual void func_slot08(LibCharacterRecord* record, void* equipment);
};

struct BattlePartyObserver
{
    s32 vtable;

    /** @brief Point the object at its virtual table. */
    BattlePartyObserver()
    {
        vtable = (s32)D_1574A0;
    }

    ~BattlePartyObserver();
};

/** Battle camera as the setup sees it. */
struct BattleOpeningCamera
{
    u8 unk00[0x1D4];
    float distance;
    u8 unk1d8[0x1C];
    float opening_speed;
    u8 unk1f8[0x10];
    s8 opening_kind;
    u8 is_opening_finished;
};

/**
 * @brief Set up the next member of the party once its files are loaded. After the last one, start the party's
 *        actors and upload the sound banks.
 * @param self Battle setup.
 */
void set_up_next_party_member(BattleSetup* self)
{
    s32 member = self->loading_member;

    if (self->member_file_counts[member] - 1 < self->loaded_member_file_counts[member])
    {
        BattlePartyRecords* party = (BattlePartyRecords*)self->app;
        s32 first_file = member * 7 + 3;
        set_up_actor((Battle1E7F00Object12*)self, (Battle1E7F00Object7*)self->unpacked_files[first_file], self->unpacked_allocations[first_file], 0,
                     self->finished_member_count, party->records[member]->character_id, member, 0);
        self->finished_member_count++;

        if (self->finished_member_count >= self->member_count)
        {
            BattleCharacterManager* characters = self->app->characters;

            for (s32 index = 0; index < 11; index++)
            {
                BattleActor* actor = characters->actors[index];

                if (actor != 0 && actor->is_enemy == 0)
                {
                    actor->start_downed();
                }
            }

            g_battle->status->phase = 2;
            resident_sound_bank_set_upload(self->sound_banks);
            self->step++;
            self->loading_member = 0;
            return;
        }

        for (s32 next_member = member + 1; next_member < 3; next_member++)
        {
            if (self->member_file_counts[next_member] > 0)
            {
                self->loading_member = next_member;
                return;
            }
        }
    }
}

/**
 * @brief Move a rate into the range that the game uses.
 * @param rate Rate, a multiple of ten.
 * @return Rate from 0x48 to 0x174.
 */
static inline s32 clamp_rate(s32 rate)
{
    rate += 0x48;

    if (rate > 0x174)
    {
        rate = 0x174;
    }
    else if (rate < 0x48)
    {
        rate = 0x48;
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
static inline void show_encounter_banner()
{
    BattleEncounterBanner* banner = new (3451, D_3DFA28) BattleEncounterBanner;

    if (banner != 0 && init_encounter_banner((Battle2439A0Object2*)banner) != 0)
    {
        ((LibRenderer*)g_renderer)->append_node(banner, -1);
    }

    g_battle->app->unk1e4_bits.has_advantage_banner = 1;
}

/**
 * @brief Set up one enemy once the enemy files are loaded. After the last one, place the party, choose up to two
 *        members that speak at the start and work out the bonus rate from the difference between the average
 *        levels.
 * @param self Battle setup.
 */
void set_up_next_enemy(BattleSetup* self)
{
    if (self->are_enemy_files_ready)
    {
        s32 enemy_index = self->finished_enemy_count;

        if (enemy_index == 0 && g_battle->status->encounter_kind != 0 && !self->only_some_enemies_drop)
        {
            show_encounter_banner();
        }

        s16 enemy_id = self->app->enemy_records[enemy_index]->character_id;

        for (s32 kind_index = 0; kind_index < 4; kind_index++)
        {
            if (self->formation_kinds[kind_index] == enemy_id && enemy_id != 0)
            {
                void* enemy_file = (void*)self->unpacked_files[kind_index + 26];
                set_up_actor((Battle1E7F00Object12*)self, (Battle1E7F00Object7*)enemy_file, (s32)enemy_file, 1, enemy_index, (s16)enemy_id, -1, 1);
                break;
            }
        }

        enemy_index++;

        if (enemy_index >= self->enemy_count)
        {
            self->party_level = 0;
            self->enemy_level = 0;
            self->are_enemies_set_up = 1;
            BattleCharacterManager* characters = self->app->characters;

            for (s32 index = 0; index < 11; index++)
            {
                BattleActor* actor = characters->actors[index];

                if (actor != 0 && actor->is_enemy == 1)
                {
                    actor->start_downed();
                    self->enemy_level += lib_character_level(actor->record);
                }
            }

            for (s32 place = 0; place < 3; place++)
            {
                float x;
                float z;

                func_00408600(g_battle->settings->unk20, place, &x, &z);

                switch (g_battle->status->encounter_kind)
                {
                case 1:
                    x -= 4000.0f;
                    break;
                case 2:
                case 3:
                    x -= 3000.0f;
                    break;
                }

                float place_x = self->field_left + self->field_width / 10000.0f * x;
                float place_z = self->field_front - self->field_depth / 10000.0f * z;
                set_point(self->member_positions[place], place_x, 0.0f, place_z);
            }

            s32 speakers[3];
            s32 speaker_count = 0;

            for (s32 index = 0; index < 11; index++)
            {
                BattleActor* actor = characters->actors[index];

                if (actor != 0 && actor->is_enemy == 0)
                {
                    self->party_level += lib_character_level(actor->record);

                    if (!battle_actor_is_down(actor))
                    {
                        speakers[speaker_count++] = index;
                    }
                }
            }

            if (self->member_count != 0)
            {
                self->party_level /= self->member_count;
            }

            if (self->enemy_count != 0)
            {
                self->enemy_level /= self->enemy_count;
            }

            if (speaker_count >= 2)
            {
                for (s32 shuffle = 0; shuffle < 18; shuffle++)
                {
                    s32 other = resident_random_below(speaker_count);
                    s32 swapped = speakers[0];
                    speakers[0] = speakers[other];
                    speakers[other] = swapped;
                }

                speaker_count = 2;
            }

            s32 level_rate = self->enemy_level - self->party_level;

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
                level_rate = (level_rate - 40) * 30 + 0xA28;
            }

            level_rate = level_rate / 25 + 100;

            if (level_rate < 0)
            {
                level_rate = 0;
            }

            if (level_rate > 300)
            {
                level_rate = 300;
            }

            s32 bonus_rate;
            BattleState* battle = g_battle;

            if (!battle->status->unk08_bits.has_bonus_gauge)
            {
                level_rate = 0;
            }

            bonus_rate = clamp_rate(level_rate / 10 * 10);
            u16 rate_key = ((bonus_rate & 0xFF) << 8) + ((u8)resident_next_random_word() & 0xFF);
            battle->status->encoded_bonus_rate = bonus_rate ^ rate_key;
            battle->status->bonus_rate_key = rate_key;

            for (s32 speaker = 0; speaker < speaker_count; speaker++)
            {
                self->speakers[speaker] = characters->actors[speakers[speaker]];
            }

            self->speaker_count = speaker_count;
            self->are_speakers_chosen = 1;

            for (s32 member = 0; member < 3; member++)
            {
                if (self->member_file_counts[member] > 0)
                {
                    self->loading_member = member;
                    self->step++;
                    return;
                }
            }

            return;
        }

        self->finished_enemy_count = enemy_index;
    }
}

/**
 * @brief Set the stage up once its file is loaded, keep its limits and create the effects that belong to the
 *        ground.
 * @param self Battle setup.
 */
void set_up_stage(BattleSetup* self)
{
    FieldVec4A dust_color;

    if (self->file_states[1] == 4)
    {
        void* clut_changer = operator new(0x14, 1828, D_3DFA28);

        if (clut_changer != 0)
        {
            clut_changer = func_003A9B10((Battle3AF3F0Object2*)clut_changer);
        }

        self->app->clut_changer = (BattleData_18_e4*)clut_changer;
        BattleData_18* app = self->app;
        Battle1E7F00Object7* stage_file = (Battle1E7F00Object7*)self->unpacked_files[1];
        BattleStage* stage = app->stage_holder->stage;
        func_0026D350((Battle265BD0Object5*)stage, (s32)stage_file, (s32)app->display, (s32)g_update_list, D_1B6650, D_1B6654,
                      (Battle265BD0Object6*)g_renderer);
        stage->on_set_up();
        stage->is_ready = 1;
        self->field_left = stage->unk1b4;
        self->field_front = stage->unk1c0;
        self->field_width = stage->unk1b8 - stage->unk1b4;
        self->field_depth = stage->unk1c0 - stage->unk1bc;
        announce_battle_bonus(self);
        u32 packed_color = entry_type(stage_file, count_entries(stage_file), 1);
        dust_color.x = (float)(packed_color & 0xFF);
        dust_color.y = (float)((packed_color >> 8) & 0xFF);
        dust_color.z = (float)((packed_color >> 16) & 0xFF);
        dust_color.w = (float)((packed_color >> 24) & 0xFF);
        BattleGroundDust* ground_dust = new (1857, D_3DFA28) BattleGroundDust;

        self->app->unkf0 = ground_dust;
        start_ground_dust((Battle3BD070Object2*)self->app->unkf0, (Battle3BD070Object3*)&dust_color);
        self->step++;
    }
}

/**
 * @brief Do nothing; the version for sequencers that need nothing here.
 * @param object Sequencer; unused.
 */
void func_001F13B0(void* object)
{
}

/** A texture's or a palette's place inside an image file. */
struct BattleImageHeader
{
    s16 width;
    s16 height;
    u8 unk04[0x4];
    s32 pixels;
    u8 unk0c[0x14];
    s64 buffer;
};

/** Reads the entries of a pack. */
struct BattlePackReader
{
    Battle1E7F00Object7* data;
    s32 count;

    /**
     * @brief Read from a pack.
     * @param value Pack.
     */
    void set(Battle1E7F00Object7* value)
    {
        check_pack(value);
        data = value;
        count = value->unk06;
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
static inline u8* texture_pixels(BattleData_68_84* image)
{
    u8* base = image->unk10;
    return base + ((BattleImageHeader*)(base + image->unk1c))->pixels;
}

/**
 * @brief Round an address up to 128 bytes.
 * @param block Address.
 * @return The rounded address.
 */
static inline s32 align_block(s32 block)
{
    return (block + 0x7F) & ~0x7F;
}

/**
 * @brief Allocate a block from the packet heap, or with allocate_high_block when there is none.
 * @param heap Heap, or null.
 * @param self Battle setup.
 * @param size Size in bytes.
 * @return The block, or zero.
 */
static inline s32 allocate_block(ResidentHeap* heap, BattleSetup* self, u32 size)
{
    if (heap != 0)
    {
        return (s32)heap->allocate_top(size, 0);
    }

    return allocate_high_block((Battle1DF2F0Object*)self->app, size, 0x80);
}

/**
 * @brief Upload the battle's common sounds and unpack the common file: images, item effects, magic data, messages
 *        and the faces of the three party members, which are put together into one texture.
 * @param self Battle setup.
 */
void load_common_file(BattleSetup* self)
{
    if (self->file_states[0] == 4)
    {
        LibBattleSetup* files = self->files;
        void* decompressor = self->app->decompressor;
        BattlePackReader common_file;
        common_file.set((Battle1E7F00Object7*)files->get_file_buffer(0));

        if (self->common_sound_step == 0)
        {
            void* sound_file;

            if (self->file_allocations[24] != 0 && self->file_states[24] == 4 && self->sound_bank_step == 0)
            {
                sound_file = (void*)files->get_file_buffer(24);
                self->sound_bank_step = 2;
                self->has_sound_bank = 1;
            }
            else
            {
                sound_file = common_file.find(6);
            }

            if (resident_sound_upload_file(g_sound, sound_file, 7, 0) != 0)
            {
                self->common_sound_step++;
            }
        }
        else if (self->common_sound_step == 1)
        {
            ResidentSound* sound = g_sound;
            resident_sound_update(sound, 0);

            if (sound->state == 0)
            {
                g_battle->unk2f = self->files->buffer->unk66F;
                self->common_sound_step++;
            }
        }

        s32 unpacked_files[8];

        switch (self->common_file_step)
        {
        case 0:
            for (s32 index = 0; index < 8; index++)
            {
                if ((common_file.type(index) & 0xFF00) == 0x6800)
                {
                    BattleData_68_84* packed_file = (BattleData_68_84*)common_file.find(index);
                    s32 allocation = (s32)operator new[](packed_file->unk08 + 0x80, 1557, D_3DFA28);
                    FlushCache(0);

                    if (allocation == 0)
                    {
                        func_115C20(1563, D_3DFA28, 0x186A5, (s32)packed_file, 0, 0, 0);
                        func_001158F0(g_display);
                    }

                    self->common_allocations[index] = allocation;
                    unpacked_files[index] = align_block(allocation);
                    self->common_requests[index] = queue_decompression((Battle257BE0Object3*)decompressor, (s32)common_file.find(index),
                                                                       unpacked_files[index], 0, 0);
                }
            }

            self->common_file_step++;
            break;
        case 1:
        {
            s32 finished_count = 0;

            for (s32 index = 0; index < 8; index++)
            {
                if ((common_file.type(index) & 0xFF00) != 0x6800 ||
                    get_decompression_state((s32)decompressor, self->common_requests[index]) == 0)
                {
                    finished_count++;
                }
            }

            if (finished_count >= 8 && self->common_sound_step >= 2)
            {
                for (s32 index = 0; index < 8; index++)
                {
                    if ((common_file.type(index) & 0xFF00) == 0x6800)
                    {
                        unpacked_files[index] = take_decompressed_data((s32)decompressor, self->common_requests[index]);
                    }
                }

                self->common_file_step = 0xFF;
            }

            break;
        }
        }

        if (self->common_file_step == 0xFF)
        {
            for (s32 index = 0; index < 2; index++)
            {
                if (!!files->file_buffer_owned(D_1B6050[index]) && self->file_allocations[D_1B6050[index]] != 0 && (index != 1 || self->has_sound_bank))
                {
                    operator delete((void*)self->file_allocations[D_1B6050[index]]);
                    self->file_allocations[D_1B6050[index]] = 0;
                    files->set_file_buffer(D_1B6050[index], 0, files->file_buffer_owned(D_1B6050[index]));
                }
            }

            ResidentHeap* packet_heap = (ResidentHeap*)g_battle->app->packet_heap;

            for (s32 index = 0; index < 8; index++)
            {
                switch (index)
                {
                case 0:
                {
                    BattleStatus* status = g_battle->status;
                    status->common_file_allocation = (void*)self->common_allocations[index];
                    status->common_file = (BattleData_68_84*)unpacked_files[index];
                    BattlePackReader archive;
                    archive.set((Battle1E7F00Object7*)unpacked_files[index]);
                    func_00456D60(status->image_table, archive.find(6));
                    func_00456D60(status->face_image_table, archive.find(7));
                    status->common_models = (BattleIndexedData*)new (1640, D_3DFA28) BattleModelTable;
                    ((BattleModelTable*)status->common_models)->set((Battle1E7F00Object7*)archive.find(13));
                    BattleMagicManager* magic = self->app->magic;

                    for (s32 kind = 0; kind < 29; kind++)
                    {
                        set_magic_file_table((Battle264D20Object*)magic, kind, (Battle264D20Object2*)archive.find(kind + 15));
                    }

                    set_item_effect_data((Battle3779E0Object*)self->app->item_effects, archive.find(63));
                    break;
                }
                case 1:
                {
                    s32 resource = lib_load_resource_slot(g_field_runtime, (void*)unpacked_files[index]);
                    g_battle->status->item_names = resource;
                    create_menu_windows((Battle221250Object2*)self->app->menu, resource);
                    break;
                }
                case 2:
                {
                    BattleStatus* status = g_battle->status;
                    status->technique_names = lib_load_resource_slot(g_field_runtime, (void*)unpacked_files[index]);
                    break;
                }
                case 3:
                {
                    BattleStatus* status = g_battle->status;
                    status->character_names = lib_load_resource_slot(g_field_runtime, (void*)unpacked_files[index]);
                    break;
                }
                case 4:
                {
                    BattleStatus* status = g_battle->status;
                    status->battle_messages = func_004609B0(g_field_runtime, (void*)unpacked_files[index]);
                    break;
                }
                case 5:
                {
                    BattleStatus* status = g_battle->status;
                    upload_battle_texture(unpacked_files[index], self->common_allocations[index], 0x2C, (u16)status->image_address,
                                          (u16)status->palette_address);
                    break;
                }
                case 7:
                {
                    BattlePackReader archive;
                    archive.set((Battle1E7F00Object7*)unpacked_files[index]);
                    BattleData_68_84* image_file = (BattleData_68_84*)archive.find(0);
                    BattleImageHeader* header;
                    BattleImageHeader* picture_header;
                    s32 image_size = (s32)texture_pixels(image_file) - (s32)image_file + 0x80;
                    s32 allocation;

                    if (packet_heap != 0)
                    {
                        allocation = (s32)packet_heap->allocate_top(image_size + 0x4880, 0);
                    }
                    else
                    {
                        allocation = allocate_high_block((Battle1DF2F0Object*)self->app, image_size + 0x4880, 0x80);
                    }

                    BattleData_68_84* image_copy = (BattleData_68_84*)align_block(allocation);
                    FlushCache(0);
                    memcpy(image_copy, image_file, image_size);
                    u8* image_base = image_copy->unk10;
                    header = (BattleImageHeader*)(image_base + image_copy->unk1c);
                    picture_header = (BattleImageHeader*)(image_base + header->pixels);

                    for (s32 member = 0; member < 3; member++)
                    {
                        s32 character_id = ((BattlePartyRecords*)self->app)->records[member]->character_id;

                        if (character_id != 0)
                        {
                            BattleData_68_84* face_file = (BattleData_68_84*)archive.find(character_id - 1);
                            u8* face_pixels = texture_pixels(face_file);
                            s32 face_allocation = allocate_block(packet_heap, self, image_size + 0x80);
                            s32 face_copy = align_block(face_allocation);
                            FlushCache(0);
                            memcpy((void*)face_copy, face_file, image_size);
                            upload_battle_texture(face_copy, face_allocation, 0x1B, 0,
                                                  (u16)((u16)g_battle->status->face_palette_address + member * 0x100 / 64));
                            u32* source = (u32*)(face_pixels + 0x80);
                            u32* target_row = (u32*)((u8*)image_copy + image_size) + member * 18;

                            for (s32 y = 0; y < 72; y++)
                            {
                                for (s32 x = 0; x < 18; x++)
                                {
                                    target_row[x] = *source++;
                                }

                                target_row += 64;
                            }
                        }
                    }

                    picture_header->buffer = (picture_header->buffer & ~(0x3FLL << 48)) | 4LL << 48;
                    header->width = 0x100;
                    header->height = 0x48;
                    u16 palette_address = g_battle->status->face_palette_address;
                    upload_battle_texture((s32)image_copy, allocation, 0x1B, g_battle->status->face_image_address, 0);
                    s32 extra_allocation;
                    s32 extra_copy;
                    BattleData_68_84* extra_file = (BattleData_68_84*)archive.find(10);
                    s32 extra_size = (s32)texture_pixels(extra_file) - (s32)extra_file + 0x80;

                    if (packet_heap != 0)
                    {
                        extra_allocation = (s32)packet_heap->allocate_top(extra_size + 0x80, 0);
                    }
                    else
                    {
                        extra_allocation = allocate_high_block((Battle1DF2F0Object*)self->app, extra_size + 0x80, 0x80);
                    }

                    extra_copy = (extra_allocation + 0x7F) & ~0x7F;
                    FlushCache(0);
                    memcpy((void*)extra_copy, extra_file, extra_size);
                    upload_battle_texture(extra_copy, extra_allocation, 0x1B, 0, (u16)(palette_address + 12));
                    break;
                }
                }

                if (index != 0 && index != 5 && index != 6)
                {
                    operator delete((void*)self->common_allocations[index]);
                    self->common_allocations[index] = 0;
                }
            }

            self->step++;
        }
    }
}

/**
 * @brief Free a file's block.
 * @param self Battle setup.
 * @param files Files of the battle.
 * @param slot File to free.
 * @param entry Entry that gets the result.
 */
static inline void release_file(BattleSetup* self, LibBattleSetup* files, s32 slot, s32 entry)
{
    if (!!files->file_buffer_owned(slot))
    {
        ResidentHeapBlock* block = (ResidentHeapBlock*)(self->file_allocations[slot] - 0x20);

        if (block->marker == 0x4058 && block->tag >> 24 == 0x37)
        {
            s32 size = resident_get_resource_size(g_resource_archive, files->get_file_key(slot));
            size -= 0x80;
            self->app->used_packet_memory -= size;
        }

        operator delete((void*)self->file_allocations[slot]);
        self->file_allocations[slot] = 0;
        files->set_file_buffer(entry, 0, files->file_buffer_owned(slot));
    }
}

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
/**
 * @brief Move every file of the battle one step on: read, unpack, ready. The encounter file also decides which
 *        enemies are created and which of its entries are unpacked.
 * @param self Battle setup.
 */
void update_file_loading(BattleSetup* self)
{
    s32 read_count = 0;
    s32 ready_count = 0;
    s32 started_count = 0;

    for (s32 file_index = 0; file_index < 30; file_index++)
    {
        BattleData_18* app = self->app;
        u8& file_state = self->file_states[file_index];
        LibBattleSetup* files = self->files;
        void* file_reader = app->file_reader;
        void* decompressor = app->decompressor;

        switch (file_state)
        {
        case 0:
            break;
        case 1:
            if (get_file_read_state((Battle258B00Object2*)file_reader, self->read_requests[file_index]) == 0)
            {
                files->set_file_buffer(file_index, take_file_read_data((Battle258A30Object3*)file_reader, self->read_requests[file_index]), 1);
                self->unread_file_size -= resident_get_resource_size(g_resource_archive, files->get_file_key(file_index));
                self->unread_file_count--;
                file_state++;
                const u8* file = (const u8*)files->get_file_buffer(file_index);

                for (s32 index = 0; index < 12; index++)
                {
                    self->file_headers[file_index][index] = file[index];
                }
            }

            break;
        case 2:
            if (file_index == 0 || file_index == 24)
            {
                file_state = 4;
            }
            else if (file_index == 2)
            {
                Battle1E7F00Object7* encounter_file = (Battle1E7F00Object7*)files->get_file_buffer(2);
                s32 entry_count = count_entries(encounter_file);
                choose_formation((Battle1E2240Object3*)self, (Battle1E2240Object*)find_entry(encounter_file, entry_count, 0));
                s32 kind_count = 0;
                self->file_states[26] = 4;
                self->file_states[27] = 4;
                self->file_states[28] = 4;
                self->file_states[29] = 4;

                for (s32 kind = 0; kind < self->enemy_kind_count; kind++)
                {
                    for (s32 index = 0; index < 4; index++)
                    {
                        if (self->formation_kinds[index] != 0 && self->enemy_kinds[kind] == self->formation_kinds[index])
                        {
                            if (find_entry(encounter_file, entry_count, index + 1) != 0)
                            {
                                kind_count++;
                                self->file_states[index + 26] = 2;
                            }
                            else
                            {
                                self->enemy_kinds[kind] = 0;
                                self->app->unk1e4_bits.lacks_enemy_file = 1;
                            }

                            break;
                        }
                    }
                }

                self->enemy_kind_count = kind_count;

                if (kind_count <= 0)
                {
                    file_state = 4;
                    self->are_enemy_files_ready = 1;
                    operator delete((void*)self->file_allocations[2]);
                    self->file_allocations[2] = 0;
                    files->set_file_buffer(file_index, 0, files->file_buffer_owned(2));
                }
                else
                {
                    create_enemies((Battle1E1870Object9*)self);
                    file_state = 4;
                }
            }
            else
            {
                if (started_count > 4)
                {
                    continue;
                }

                started_count++;
                BattleData_68_84* packed_file;

                if (file_index >= 26)
                {
                    Battle1E7F00Object7* encounter_file = (Battle1E7F00Object7*)files->get_file_buffer(2);
                    s32 entry_count = count_entries(encounter_file);
                    packed_file = (BattleData_68_84*)find_entry(encounter_file, entry_count, file_index - 25);
                }
                else
                {
                    packed_file = (BattleData_68_84*)files->get_file_buffer(file_index);
                }

                s32 unpacked_block = allocate_low_block((Battle1DF530Object*)g_battle->app, packed_file->unk08, 0x80);

                if (unpacked_block == 0)
                {
                    if ((self->allocation_tries[file_index] >= 30 && file_index >= 26) ||
                        (self->allocation_tries[file_index] >= 75 && (file_index == 3 || file_index == 10 || file_index == 17)))
                    {
                        ResidentHeap* packet_heap = (ResidentHeap*)g_battle->app->packet_heap;

                        if (packet_heap != 0)
                        {
                            unpacked_block = (s32)packet_heap->allocate(packed_file->unk08 + 0x80, 0);
                        }
                    }
                }

                if (unpacked_block != 0)
                {
                    FlushCache(0);
                    self->decompression_requests[file_index] =
                        queue_decompression((Battle257BE0Object3*)decompressor, (s32)packed_file, (unpacked_block + 0x7F) & ~0x7F, 0, 1);
                    file_state++;

                    if (file_index >= 26)
                    {
                        g_battle->status->enemy_file_allocations[file_index - 26] = unpacked_block;
                    }
                    else if (file_index == 3 || file_index == 10 || file_index == 17)
                    {
                        self->unpacked_allocations[file_index] = unpacked_block;
                    }
                }
                else
                {
                    self->allocation_tries[file_index]++;

                    if (file_index < 26 && self->allocation_tries[file_index] >= 60)
                    {
                        self->are_files_queued = 0;
                        file_state = 0;
                        release_file(self, files, file_index, file_index);
                    }
                }
            }

            break;
        case 3:
            if (get_decompression_state((s32)decompressor, self->decompression_requests[file_index]) == 0)
            {
                self->unpacked_files[file_index] = take_decompressed_data((s32)decompressor, self->decompression_requests[file_index]);
                s32 released_slot = -1;

                if (file_index >= 26)
                {
                    s32 entry_count = 0;

                    for (s32 index = 0; index < 4; index++)
                    {
                        if (self->unpacked_files[index + 26] != 0)
                        {
                            entry_count++;
                            g_battle->status->enemy_files[index] = self->unpacked_files[index + 26];
                        }
                    }

                    if (entry_count >= self->enemy_kind_count)
                    {
                        released_slot = 2;
                        self->are_enemy_files_ready = 1;
                    }
                }
                else
                {
                    released_slot = file_index;
                }

                if (released_slot >= 0)
                {
                    release_file(self, files, released_slot, file_index);

                    if (file_index >= 3 && file_index <= 23)
                    {
                        self->loaded_member_file_counts[(file_index - 3) / 7]++;
                    }
                }

                file_state = 4;
            }

            break;
        default:
            ready_count++;
            break;
        }

        if (file_state >= 2)
        {
            read_count++;
        }
    }

    if (read_count >= 26)
    {
        self->are_files_read = 1;
    }

    if (ready_count >= 30 && self->common_file_step == 0xFF)
    {
        self->are_files_ready = 1;
    }
}
#pragma pop

/**
 * @brief Queue the reads of the battle files that are not in memory yet, at most five per call.
 * @param self Battle setup.
 */
void queue_battle_files(BattleSetup* self)
{
    LibBattleSetup* files = self->files;
    void* file_reader = self->app->file_reader;
    s32 handled_count = 0;
    s32 queued_count = 0;

    for (s32 file_index = 0; file_index < 26; file_index++)
    {
        u8& file_state = self->file_states[file_index];

        if (file_state > 0)
        {
            handled_count++;
        }
        else
        {
            s32 file_key = files->get_file_key(file_index);

            if (file_key != -1)
            {
                if (files->get_file_buffer(file_index) == 0 && file_index != 25)
                {
                    if (queued_count <= 4)
                    {
                        queued_count++;
                        ResidentHeap* packet_heap = (ResidentHeap*)g_battle->app->packet_heap;
                        s32 buffer = 0;

                        if (packet_heap != 0)
                        {
                            u32 block_size = resident_get_resource_size(g_resource_archive, file_key) + 0x80;

                            if (self->app->used_packet_memory + block_size < 0x540000)
                            {
                                s32 block = (s32)packet_heap->allocate_top(block_size, 0);

                                if (block != 0)
                                {
                                    FlushCache(0);
                                    self->file_allocations[file_index] = block;
                                    buffer = (block + 0x7F) & ~0x7F;
                                    self->app->used_packet_memory += block_size;
                                }
                            }
                        }

                        if (buffer == 0)
                        {
                            probe_largest_free_block();
                            buffer = allocate_high_block((Battle1DF2F0Object*)self->app, resident_get_resource_size(g_resource_archive, file_key), 0x80);
                            self->file_allocations[file_index] = buffer;
                        }

                        if (buffer != 0)
                        {
                            self->read_requests[file_index] =
                                queue_file_read((Battle2584D0Object3*)file_reader, file_key, buffer, 0, 0, 0, 0, 1, 1);
                            file_state = 1;
                            handled_count++;
                        }
                    }
                }
                else
                {
                    const u8* file = (const u8*)files->get_file_buffer(file_index);

                    if (file != 0)
                    {
                        for (s32 index = 0; index < 12; index++)
                        {
                            self->file_headers[file_index][index] = file[index];
                        }
                    }

                    if (file_index == 25)
                    {
                        file_state = 4;
                    }
                    else
                    {
                        file_state = 2;
                    }

                    handled_count++;
                }
            }
            else
            {
                file_state = 4;
                handled_count++;
            }
        }
    }

    if (handled_count >= 26)
    {
        self->has_music_file = 1;
        self->are_files_queued = 1;
    }
}

/**
 * @brief Store the experience of the battle, limited to its range and masked with a random key.
 * @param battle Battle data.
 * @param value Experience.
 */
static inline void set_experience(BattleState* battle, s32 value)
{
    value += 0x2657;

    if (value > 0x98BCD6)
    {
        value = 0x98BCD6;
    }
    else if (value < 0x2657)
    {
        value = 0x2657;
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
    value += 0x15F;

    if (value > 0x9897DE)
    {
        value = 0x9897DE;
    }
    else if (value < 0x15F)
    {
        value = 0x15F;
    }

    value ^= 0x101241;
    battle->status->encoded_money = value;
    battle->status->money_check = value ^ 0xE2B1C93;
}

/**
 * @brief Read what kind of battle this is from the battle's files, start tutorial mode, and create the records of
 *        the party and the enemies.
 * @param self Battle setup.
 */
void read_battle_settings(BattleSetup* self)
{
    LibBattleSetup* files = self->files;
    BattleStatus* status = g_battle->status;
    status->stage_id = files->buffer->unk0D8;
    status->encounter_kind = files->buffer->unk66E;
    status->setup_flags = files->buffer->unk0DC;
    status->battle_id = files->buffer->unk0D0;
    status->unk12 = files->buffer->unk0D4;
    status->music_id = files->buffer->music;
    status->unk09_bits.bit2 = files->buffer->unk673_3;
    status->unk09_bits.has_shown_final_hit = files->buffer->unk673_2;
    status->unk09_bits.bit3 = files->buffer->unk673_4;
    status->unk09_bits.bit4 = files->buffer->unk673_0;
    lib_update_party_auras();
    status->unk08_bits.has_bonus_gauge = 1;

    if (files->buffer->unk66A >= 0)
    {
        status->tutorial_id = files->buffer->unk66A;
        g_battle->unk2c_bits.is_tutorial = 1;
        self->app->tutorial = (BattleData_18_108*)new (1032, D_3DFA28) BattleTutorial;
        self->tutorial_step = 1;
        void* saved_values = operator new[](0x18, 1035, D_3DFA28);
        memcpy(saved_values, (void*)(g_battle->bonus_values->unk00 + (g_battle->bonus_values->unk04 ^ 0x67E3)), 0x18);
        *(void**)self->app->saved_bonus_values = saved_values;
        func_00410B20(g_battle->bonus_values);
        status->unk08_bits.has_bonus_gauge = 1;
    }
    else
    {
        self->is_tutorial_ready = 1;
    }

    if (status->setup_flags & 2)
    {
        self->music_step = 4;
    }

    if (((BattleFieldSettings*)resident_find_entry(resident_get_entry_table(resident_get_system()), 5))->unk874 == 0xF7)
    {
        status->unk08_bits.is_escape_disabled = 1;
        g_battle->unk2c_bits.bit6 = 1;
    }
    else if (status->setup_flags & 0x40)
    {
        status->unk08_bits.is_escape_disabled = 1;
    }

    copy_party_records((Battle1E5920Object5*)self);
    create_enemy_records((Battle1E2330Object4*)self);

    for (s32 member = 0; member < 3; member++)
    {
        BattlePartyRecords* party = (BattlePartyRecords*)self->app;
        LibCharacterRecord* record = party->records[member];
        void* equipment = party->equipment[member];

        if (record != 0 && equipment != 0 && record->character_id != 0)
        {
            if (self->party_observer != 0)
            {
                ((BattlePartyObserverInterface*)self->party_observer)->func_slot08(record, equipment);
            }

            set_character_fury(record, 100.0f);
        }
    }

    status->controlled_member = 0;
    func_00123A50(self->sound_banks);
    set_experience(g_battle, 0);
    set_money(g_battle, 0);
    self->app->unk1fc = 0;
    self->app->unk1fd = 0;
    self->app->unk1fe = 0;
    self->app->unk204[0] = 8.0f;
    self->app->unk204[1] = 180.0f;
    self->app->unk204[2] = 0.0f;
    self->app->unk204[3] = 0.0f;
}

/**
 * @brief Do nothing; called for each party member with its record and equipment.
 * @param object Object; unused.
 */
void func_001F3540(void* object)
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
 * @param self Battle setup.
 * @return False for a normal start, and for an ambush where only some enemies drop in.
 */
static inline bool has_special_start(BattleSetup* self)
{
    if (g_battle->status->encounter_kind != 0)
    {
        if (self->only_some_enemies_drop && g_battle->status->encounter_kind == 2)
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
 * @param self Battle setup.
 */
void load_start_voices(BattleSetup* self)
{
    u8 is_requested[2];
    void* file_reader = self->app->file_reader;

    switch (self->voice_step)
    {
    case 0:
        if (self->are_speakers_chosen)
        {
            s32 requested_count = 0;
            is_requested[0] = 0;
            is_requested[1] = 0;

            for (s32 index = 0; index < self->speaker_count; index++)
            {
                s32 file_id = func_0041E9A0(self->speakers[index]->record->character_id, self->party_level, self->enemy_level, index,
                                            !!has_special_start(self));

                if ((s32)resident_get_resource_size(g_resource_archive, file_id) > 0x20000)
                {
                    func_115C20(894, D_3DFA28, 0x186D7, resident_get_resource_size(g_resource_archive, file_id), 0, 0, 0);
                    func_001158F0(g_display);
                }

                s32 buffer = self->app->start_voice_buffers[index];

                if (buffer != 0)
                {
                    is_requested[index] = 1;
                    self->voice_requests[index] = queue_file_read((Battle2584D0Object3*)file_reader, file_id, buffer, 0, 0, 0, 0, 1, 1);
                    self->voice_buffers[index] = buffer;
                    requested_count++;
                    self->are_voices_requested = 1;
                }
                else
                {
                    self->loaded_voice_count++;
                }
            }

            if (requested_count > 0)
            {
                self->voice_queue = new (913, D_3DFA28) BattleStartVoiceQueue;
                g_update_list->append_node(self->voice_queue, -1);
                self->voice_step++;
            }
            else
            {
                self->voice_step = 2;
            }

            for (s32 index = 0; index < 2; index++)
            {
                if (is_requested[index] == 0)
                {
                    operator delete((void*)self->app->start_voice_buffers[index]);
                    self->app->start_voice_buffers[index] = 0;
                }
            }
        }

        break;
    case 1:
    {
        for (s32 index = 0; index < self->speaker_count; index++)
        {
            if (self->voice_buffers[index] != 0)
            {
                s32 request = self->voice_requests[index];

                if (get_file_read_state((Battle258B00Object2*)file_reader, request) == 0)
                {
                    s32 buffer = self->voice_buffers[index];
                    s32 file = take_file_read_data((Battle258A30Object3*)file_reader, request);
                    add_line(self->voice_queue, file, buffer, self->speakers[index]);
                    self->loaded_voice_count++;
                    self->voice_buffers[index] = 0;
                }
            }
        }

        BattleOpeningCamera* camera = (BattleOpeningCamera*)self->app->camera;

        if (self->speaker_count <= self->loaded_voice_count)
        {
            if (!self->has_introduced_enemy || camera->is_opening_finished != 0)
            {
                self->voice_queue->is_started = 1;
                self->voice_step++;
            }
        }

        break;
    }
    default:
        self->are_voices_requested = 1;
        break;
    }
}

/**
 * @brief Start the screen transition into the battle once the first actors are ready, choose the opening of the
 *        camera, and count the transition's time down.
 * @param self Battle setup.
 */
void update_battle_transition(BattleSetup* self)
{
    if (self->are_enemies_set_up && !self->is_transition_started)
    {
        s32 warp_mode;
        s32 extra_members;
        s32 random_choice;
        BattleScreenWarp* screen_warp = self->field_files->screen_warp;
        extra_members = self->member_count - 1;
        random_choice = 0;
        float duration;
        float rate;

        if (screen_warp->unkf9 == 0)
        {
            if ((u16)resident_next_random_word() > 0x8000)
            {
                random_choice = 1;
            }

            warp_mode = D_1B604C[random_choice];

            if (random_choice == 0)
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
            warp_mode = 0;
            duration = 12.0f + 3.0f * extra_members;
            rate = 16.0f + 3.0f * extra_members;
        }

        BattleOpeningCamera* camera = (BattleOpeningCamera*)self->app->camera;
        float opening_speed = self->unread_file_size / 35000 + 20;
        opening_speed *= 0.01f;
        opening_speed += 0.045f * self->unread_file_count;

        if (((u8*)g_resource_archive)[0xF17D] != 0)
        {
            opening_speed *= 0.65f;
        }

        if (opening_speed < 0.38f)
        {
            opening_speed = 0.38f;
        }

        if (opening_speed > 0.8f)
        {
            opening_speed = 0.8f;
        }

        camera->opening_speed = opening_speed;
        s32 opening_kind;

        switch (g_battle->status->encounter_kind)
        {
        case 1:
            opening_kind = 1;
            break;
        case 3:
            opening_kind = 2;
            break;
        case 2:
            opening_kind = 3;
            break;
        default:
            if (self->has_introduced_enemy)
            {
                opening_kind = 4;
            }
            else
            {
                opening_kind = 0;
            }

            break;
        }

        camera->opening_kind = opening_kind;
        func_003F1160(screen_warp, warp_mode, duration, rate);

        if (duration > rate)
        {
            self->transition_time = duration;
        }
        else
        {
            self->transition_time = rate;
        }

        self->transition_time -= 3.0f;
        g_battle->status->phase = 1;
        resident_sound_play(g_sound, 0x179, 0, 0, 0x7F, 0x40, 0);
        self->is_transition_started = 1;
    }

    if (self->is_transition_started && !self->is_transition_finished && !(g_battle->status->pause_flags & 8))
    {
        self->transition_time -= g_battle->frame_ticks;

        if (self->transition_time <= 0.0f)
        {
            self->is_transition_finished = 1;
        }
    }
}

/**
 * @brief Upload the battle's own sound file, if it has one, and free its buffer when the upload is done.
 * @param self Battle setup.
 */
void load_battle_sound_bank(BattleSetup* self)
{
    switch (self->sound_bank_step)
    {
    case 0:
        if (self->files->get_file_key(24) != -1)
        {
            if (self->file_states[24] == 4 && resident_sound_upload_file(g_sound, (void*)(self->files->get_file_buffer(24)), 7, 0) != 0)
            {
                self->sound_bank_step++;
                goto block_15;
            }
        }
        else
        {
            self->sound_bank_step = 2;
        block_15:;
        }

        break;
    case 1:
        ResidentSound* sound = g_sound;
        resident_sound_update(sound, 0);

        if (sound->state == 0)
        {
            if (!!self->files->file_buffer_owned(24))
            {
                void* file_allocation = (void*)self->file_allocations[24];

                if (file_allocation != 0)
                {
                    operator delete(file_allocation);
                    self->file_allocations[24] = 0;
                    self->files->set_file_buffer(24, 0, self->files->file_buffer_owned(24));
                }
            }

            g_battle->unk2f = self->files->buffer->unk66F;
            self->sound_bank_step++;
            goto block_15;
        }

        break;
    }
}

/**
 * @brief Read how far the music has got.
 * @param sound Sound system.
 * @param disabled Whether music is disabled.
 * @return Music position, zero before it starts, or one when music is disabled.
 */
static inline s32 music_position(ResidentSound* sound, u8 disabled)
{
    if (disabled)
    {
        return 1;
    }

    return sound->current_music >= 0 ? sound->music_progress : 0;
}

/**
 * @brief Read the sound system's byte at offset 0x452.
 * @param sound Sound system.
 * @param disabled Whether music is disabled.
 * @return The byte, or zero when music is disabled.
 */
static inline u8 music_waiting(ResidentSound* sound, u8 disabled)
{
    if (disabled)
    {
        return 0;
    }

    return sound->unk452;
}

/**
 * @brief Stop the current music, play the battle's own and free its file buffer once it has started.
 * @param self Battle setup.
 */
void start_battle_music(BattleSetup* self)
{
    switch (self->music_step)
    {
    case 0:
        if (resident_sound_is_music_playing(g_sound, -1) != 0)
        {
            self->music_step++;
        }
        else
        {
            self->music_step += 2;
            goto play;
        }

        break;
    case 1:
        if (resident_sound_stop_music(g_sound, 0, -1) != 0)
        {
            self->music_step++;
        }

        break;
    case 2:
    play:
        {
            BattleStatus* status = g_battle->status;
            s32 music_buffer = (s32)self->files->get_file_buffer(25);

            if (resident_sound_play_music(g_sound, status->music_id, 1, 0, music_buffer) != 0)
            {
                self->music_step++;
            }

            break;
        }
    case 3:
    {
        ResidentSound* sound = g_sound;
        u8 disabled = sound->music_disabled;

        if (music_position(sound, disabled) <= 0 || music_waiting(sound, disabled) != 0)
        {
            break;
        }

        operator delete((void*)self->file_allocations[25]);
        self->file_allocations[25] = 0;
        self->files->set_file_buffer(25, 0, self->files->file_buffer_owned(25));
        self->music_step++;
    }

    break;
    }
}

/**
 * @brief Set the volume of the screen effect and that of its voice.
 * @param warp Screen effect.
 * @param volume New volume.
 */
static inline void set_warp_volume(BattleScreenWarp* warp, float volume)
{
    warp->volume = volume;

    BattleScreenWarpVoice* voice = warp->voice;

    if (voice != 0)
    {
        voice->volume = volume;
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

/**
 * @brief Run the battle's setup for one frame: load files, create the track pools, the stage and the actors, play
 *        the transition, music and voices, then create the HUD. When all is ready the battle kernel starts and the
 *        setup deletes itself.
 * @param self Battle setup.
 */
void update_battle_setup(BattleSetup* self)
{
    if (!self->are_files_queued && self->step >= 2)
    {
        queue_battle_files(self);
    }

    if (!self->are_files_ready && self->step >= 2)
    {
        update_file_loading(self);
    }

    if ((!self->are_files_queued || !self->are_files_ready) && g_battle->app->shows_debug_texts != 0)
    {
        func_004D91E0(g_screen_text, 0x80808080, 16, 11);

        for (s32 index = 0; index < 30; index++)
        {
            char line[256];
            BattleFileStateNames states = D_3D8300;
            char number[32];
            sprintf(line, D_3DFA90, index, states.names[self->file_states[index]], self->is_read_from_disc[index]);

            for (s32 byte = 0; byte < 12; byte++)
            {
                sprintf(number, D_3DFAB0, self->file_headers[index][byte]);
                strcat(line, number);
            }

            strcat(line, D_3DFAB8);
            func_004D9590(g_screen_text, line);
        }

        func_004D91E0(g_screen_text, 0x80808080, 16, 16);
    }

    switch (self->step)
    {
    case 0:
        probe_block(0x6000);
        read_battle_settings(self);
        create_stage_and_party((Battle1E8DE0Object8*)self);
        self->step++;
        break;
    case 1:
    {
        probe_block(0x6000);

        s32 pool_index = 0;

        do
        {
            s32 is_created;

            switch (pool_index)
            {
            case 0:
                self->app->track_pool_sizes[4] = 1900;
                is_created = (u8)field_hermite_vector_track_pool_init(g_vector_curve_track_pool, 1900);
                break;
            case 1:
                self->app->track_pool_sizes[5] = 1100;
                is_created = (u8)init_float_quaternion_track_pool(g_float_quaternion_track_pool, 1100);
                break;
            case 2:
                self->app->track_pool_sizes[6] = 750;
                is_created = (u8)init_quaternion_curve_track_pool(g_quaternion_curve_track_pool, 750);
                break;
            case 3:
                self->app->track_pool_sizes[7] = 650;
                is_created = (u8)field_packed_track_pool_init(g_quaternion_track_pool, 650);
                break;
            case 4:
                self->app->track_pool_sizes[3] = 590;
                is_created = (u8)field_hermite_track_pool_init(g_float_curve_track_pool, 590);
                break;
            case 5:
                self->app->track_pool_sizes[1] = 500;
                is_created = (u8)field_vector_track_pool_init(g_vector_track_pool, 500);
                break;
            case 6:
                self->app->track_pool_sizes[2] = 660;
                is_created = (u8)init_slerp_quaternion_track_pool(g_slerp_quaternion_track_pool, 660);
                break;
            default:
                self->app->track_pool_sizes[0] = 490;
                is_created = (u8)field_scalar_track_pool_init(g_float_track_pool, 490);
                break;
            }

            if (is_created == 0)
            {
                release_packet_heap_file((Battle1E1320Object2*)self);
            }
            else
            {
                pool_index++;
            }
        } while (pool_index < 8);

        self->step++;
        break;
    }
    case 2:
        load_common_file(self);
        break;
    case 3:
        set_up_stage(self);
        break;
    case 4:
        set_up_next_enemy(self);
        break;
    case 5:
        set_up_next_party_member(self);
        break;
    case 6:
    {
        BattleCharacterManager* characters = self->app->characters;
        s32 ready_count = 0;

        for (s32 index = 0; index < 11; index++)
        {
            BattleActor* actor = characters->actors[index];

            if (actor != 0 && actor->unk540_bits.has_experience_bonus)
            {
                ready_count++;
            }
        }

        if (ready_count >= self->member_count + self->enemy_count)
        {
            self->step++;
        }

        break;
    }
    case 7:
    {
        BattleOpeningCamera* opening_camera = (BattleOpeningCamera*)self->app->camera;

        if (self->music_step >= 4 && self->voice_step >= 2 && self->is_transition_finished && opening_camera->is_opening_finished != 0 &&
            func_00123390((s32)self->sound_banks) == 0 && self->sound_bank_step >= 2 && self->is_tutorial_ready)
        {
            g_battle->status->phase = 3;
            BattleOpeningCamera* camera = (BattleOpeningCamera*)self->app->camera;
            follow_actor_with_camera((Battle249640Object*)camera, self->app->characters->actors[g_battle->status->controlled_member]);
            camera->distance = clamp_distance(500.0f + 1.8f * self->tallest_enemy_height, 1000.0f, 2200.0f);
            probe_block(0x6000);
            self->app->radar = (BattleData_18_80*)new (522, D_3DFA28) BattleClass15C5A0;
            ((LibRenderer*)g_renderer)->append_node(self->app->radar, -1);
            *(BattleClass15C630**)self->app->distance_panels = new (525, D_3DFA28) BattleClass15C630;
            ((LibRenderer*)g_renderer)->append_node(*(BattleClass15C630**)self->app->distance_panels, -1);
            self->app->cooldown_icons = new (528, D_3DFA28) BattleCooldownIcons;
            ((LibRenderer*)g_renderer)->append_node(self->app->cooldown_icons, -1);
            g_update_list->append_node(self->app->menu, -1);
            void* hit_marks = operator new(0x10, 533, D_3DFA28);

            if (hit_marks != 0)
            {
                hit_marks = func_003A0290((Battle3A6210Object10*)hit_marks);
            }

            self->app->hit_marks = (BattleData_18_e8*)hit_marks;
            void* tail_lines = operator new(0x10, 535, D_3DFA28);

            if (tail_lines != 0)
            {
                tail_lines = func_003B8CD0((Battle3BD940Object*)tail_lines);
            }

            self->app->tail_lines = (BattleData_18_c0*)tail_lines;

            if (self->is_halted)
            {
                while (1)
                {
                }
            }

            FlushCache(0);
            self->step++;
        }

        break;
    }
    default:
    {
        g_update_list->insert_node_after((void*)(s32)g_update_list, self->app->kernel, -1);

        if (g_battle->status->encounter_kind == 2 && self->only_some_enemies_drop)
        {
            show_encounter_banner();
        }

        if (g_battle->status->encounter_kind == 2)
        {
            BattleCharacterManager* characters = self->app->characters;

            for (s32 index = 0; index < 11; index++)
            {
                BattleActor* actor = characters->actors[index];

                if (actor != 0 && actor->is_enemy == 1)
                {
                    actor->flag548 = 0;
                }
            }
        }

        BattleCharacterManager* characters = self->app->characters;

        for (s32 index = 0; index < 11; index++)
        {
            BattleActor* actor = characters->actors[index];

            if (actor != 0)
            {
                if (actor->is_enemy == 0)
                {
                    if (g_battle->status->encounter_kind != 0)
                    {
                        set_character_fury(actor->record, 0.0f);
                        delay_fury_recovery((ObjAAAA0*)actor, 60.0f);
                    }
                }
                else
                {
                    LibCharacterRecord* record = actor->record;

                    if (g_battle->status->party_effects & 0x200)
                    {
                        set_character_fury(record, character_fury(record) - 5.0f);
                        delay_fury_recovery((ObjAAAA0*)actor, 15.0f);
                    }

                    if (g_battle->status->party_effects & 0x400)
                    {
                        set_character_fury(record, character_fury(record) - 10.0f);
                        delay_fury_recovery((ObjAAAA0*)actor, 15.0f);
                    }
                }
            }
        }

        BattleStatus* status = g_battle->status;
        BattleTrophies* trophies = status->trophies;
        start_battle_trophies(trophies, status->battle_id, status->unk12, ((LibProtectedValues*)g_battle->bonus_values)->get_small_value());
        operator delete(self->party_observer);
        func_004D7EB0(self);
        self->destroy();
        return;
    }
    }

    if (self->has_music_file)
    {
        start_battle_music(self);
    }

    update_battle_transition(self);

    if (self->step >= 2)
    {
        load_battle_sound_bank(self);
        load_start_voices(self);
    }

    void* file_reader = self->app->file_reader;

    switch (self->tutorial_step)
    {
    case 0:
        break;
    case 1:
        if (self->are_voices_requested)
        {
            s32 buffer = allocate_high_block((Battle1DF2F0Object*)self->app, resident_get_resource_size(g_resource_archive, 0xEE4), 0x80);

            if (buffer != 0)
            {
                self->tutorial_request = queue_file_read((Battle2584D0Object3*)file_reader, 0xEE4, buffer, 0, 0, 0, 0, 1, 1);
                self->tutorial_step++;
            }
        }

        break;
    case 2:
        if (get_file_read_state((Battle258B00Object2*)file_reader, self->tutorial_request) == 0)
        {
            g_battle->tutorial_resource = take_file_read_data((Battle258A30Object3*)file_reader, self->tutorial_request);
            self->tutorial_step++;
            self->is_tutorial_ready = 1;
        }

        break;
    }

    if (!self->is_transition_finished)
    {
        if (self->step >= 2 && g_battle->status->pause_flags & 8)
        {
            set_warp_volume(self->field_files->screen_warp, 0.0f);
            return;
        }
        else
        {
            set_warp_volume(self->field_files->screen_warp, g_battle->frame_ticks);
        }
    }
}

/**
 * @brief Construct the battle setup: clear its steps, take over the files that the field has already loaded and
 *        count what is left to read.
 * @param app Battle app.
 */
BattleSetup::BattleSetup(BattleData_18* app)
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
    are_enemies_set_up = 0;
    are_enemy_files_ready = 0;
    has_sound_bank = 0;
    only_some_enemies_drop = 0;
    is_tutorial_ready = 0;
    are_voices_requested = 0;
    has_introduced_enemy = 0;
    is_halted = 0;
    speaker_count = 0;
    loaded_voice_count = 0;

    for (s32 i = 0; i < 2; i++)
    {
        voice_buffers[i] = 0;
        speakers[i] = 0;
    }

    s32* tries = allocation_tries;

    for (s32 i = 0; i < 30; i++)
    {
        *tries++ = 0;
    }

    s32* file = unpacked_files;
    s32* allocation = unpacked_allocations;
    u8* state = file_states;

    for (s32 i = 0; i < 30; i++)
    {
        *allocation++ = 0;
        *file++ = 0;
        *state++ = 0;
    }

    loaded_member_file_counts[0] = 0;
    loaded_member_file_counts[1] = 0;
    loaded_member_file_counts[2] = 0;

    for (s32 i = 0; i < 8; i++)
    {
        common_allocations[i] = 0;
    }

    for (s32 i = 0; i < 4; i++)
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
    field_files = (BattleFieldFiles*)resident_find_entry(resident_get_entry_table(resident_get_system()), 6);
    LibBattleSetup* battle_files = &field_files->setup;
    files = battle_files;
    BattleFieldSettings* settings = (BattleFieldSettings*)resident_find_entry(resident_get_entry_table(resident_get_system()), 5);
    unk636 = 0;
    app->sound_bank_set = settings->sound_banks;
    sound_banks = (ResidentSoundBankSet*)settings->sound_banks;
    D_1B6538 = (s32)sound_banks;

    for (s32 i = 0; i < 26; i++)
    {
        s32 buffer = battle_files->get_file_buffer(i);
        file_allocations[i] = buffer;
        battle_files->set_file_buffer(i, (buffer + 0x7F) & ~0x7F, battle_files->file_buffer_owned(i));
    }

    for (s32 i = 0; i < 26; i++)
    {
        s32 file_key = battle_files->get_file_key(i);

        if (file_key != -1 && battle_files->get_file_buffer(i) == 0 && i != 25)
        {
            unread_file_size += resident_get_resource_size(g_resource_archive, file_key);
            unread_file_count++;
            is_read_from_disc[i] = 1;
        }
    }

    if (battle_files->get_file_buffer(25) != 0)
    {
        has_music_file = 0;
    }
    else
    {
        has_music_file = 1;
    }

    member_slots[0] = 0;
    member_slots[1] = 0;
    member_slots[2] = 0;
    voice_queue = 0;
    formation = 0;
    enemy_kind_count = 0;
    probe_block(0x6000);
    party_observer = new (334, D_3DFA28) BattlePartyObserver;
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
        *packets = new (127, D_3E0770) LibPacketBuffer(quadwords);

        if (*packets == 0)
        {
            return false;
        }
    }

    FlushCache(0);
    return true;
}

struct StateEntryF5E10
{
    u8 unk00[4];
    u8 unk04;
    u8 unk05[7];
};

struct StateF5E10
{
    u8 unk0000[0x3010];
    StateEntryF5E10 entries[4];
};

struct StateF5E60
{
    u8 unk0000[0x2FA0];
    s32 unk2F90;
    s32 unk2F94;
    u8 unk2F98[0xC];
    s32 unk2FA4;
    u8 unk2FA8[0xC];
    s32 unk2FB4;
    u8 unk2FB8[0xC];
    s32 unk2FC4;
    s32 unk2FC8;
    u8 unk2FCC[8];
    s32 unk2FD4;
};

struct Battle1EE5A0Save
{
    u8 unk00[0x25];
    u8 unk25[2];
    u8 unk27;
    u8 unk28[0x78];
    u16 unka0;
    u16 unka2;
};

struct Battle1EE5A0Actor
{
    u8 unk00[0xB84];
    LibCharacterRecord* unkb84;
};

/**
 * @brief Store the base HP; a failed checksum sets the down flag.
 * @param record Record to change.
 * @param value Base HP, limited first.
 */
static inline void set_base_hp(LibCharacterRecord* record, s32 value)
{
    if (record->hp_checksum != (record->checksum_salt ^ (record->encoded_hp ^ (record->encoded_base_hp + record->encoded_max_hp))))
    {
        lib_character_add_flags(record, 1);
        return;
    }

    value = limit_hp_by_type(record, value);

    if (value < 0)
    {
        value = 0;
    }

    record->encoded_base_hp = value ^ LIB_CHARACTER_XOR_WORD;
    record->hp_checksum = record->checksum_salt ^ (record->encoded_hp ^ (record->encoded_base_hp + record->encoded_max_hp));
}

/**
 * @brief Store the maximum HP and lower the current one to it; a failed checksum sets the down flag.
 * @param record Record to change.
 * @param value Maximum HP, limited first.
 */
static inline void set_max_hp(LibCharacterRecord* record, s32 value)
{
    if (record->hp_checksum != (record->checksum_salt ^ (record->encoded_hp ^ (record->encoded_base_hp + record->encoded_max_hp))))
    {
        lib_character_add_flags(record, 1);
        return;
    }

    value = limit_hp_by_type(record, value);

    if (value < 0)
    {
        value = 0;
    }

    record->encoded_max_hp = value ^ LIB_CHARACTER_XOR_WORD;
    record->hp_checksum = record->checksum_salt ^ (record->encoded_hp ^ (record->encoded_base_hp + record->encoded_max_hp));

    if (value < static_cast<s32>(lib_character_get_hp(record)))
    {
        lib_character_set_hp(record, value);
    }
}

/**
 * @brief Store the current HP, limited to the maximum, and update the down flag; a failed checksum sets the down flag.
 * @param record Record to change.
 * @param value Current HP, limited first.
 */
static inline void set_hp(LibCharacterRecord* record, s32 value)
{
    if (record->hp_checksum != (record->checksum_salt ^ (record->encoded_hp ^ (record->encoded_base_hp + record->encoded_max_hp))))
    {
        lib_character_add_flags(record, 1);
        return;
    }

    value = limit_hp_by_type(record, value);

    if (value > decoded_max_hp(record))
    {
        value = decoded_max_hp(record);
    }

    if (value == 0)
    {
        lib_character_add_flags(record, 1);
    }

    if (value != 0 && (record->encoded_mp ^ LIB_CHARACTER_XOR_WORD) != 0)
    {
        lib_character_mask_flags(record, ~1);
    }

    record->encoded_hp = value ^ LIB_CHARACTER_XOR_WORD;
    record->hp_checksum = record->checksum_salt ^ (record->encoded_hp ^ (record->encoded_base_hp + record->encoded_max_hp));
}

/**
 * @brief Store the base MP; a failed checksum sets the down flag.
 * @param record Record to change.
 * @param value Base MP, limited first.
 */
static inline void set_base_mp(LibCharacterRecord* record, s32 value)
{
    if (record->mp_checksum != (record->checksum_salt ^ (record->encoded_mp ^ (record->encoded_base_mp + record->encoded_max_mp))))
    {
        lib_character_add_flags(record, 1);
        return;
    }

    value = func_001EC010(record, value);
    record->encoded_base_mp = value ^ LIB_CHARACTER_XOR_WORD;
    record->mp_checksum = record->checksum_salt ^ (record->encoded_mp ^ (record->encoded_base_mp + record->encoded_max_mp));
}

/**
 * @brief Store the maximum MP and lower the current one to it; a failed checksum sets the down flag.
 * @param record Record to change.
 * @param value Maximum MP, limited first.
 */
static inline void set_max_mp(LibCharacterRecord* record, s32 value)
{
    if (record->mp_checksum != (record->checksum_salt ^ (record->encoded_mp ^ (record->encoded_base_mp + record->encoded_max_mp))))
    {
        lib_character_add_flags(record, 1);
        return;
    }

    value = func_001EC010(record, value);
    record->encoded_max_mp = value ^ LIB_CHARACTER_XOR_WORD;
    record->mp_checksum = record->checksum_salt ^ (record->encoded_mp ^ (record->encoded_base_mp + record->encoded_max_mp));

    if (value < static_cast<s32>(lib_character_get_mp(record)))
    {
        lib_character_set_mp(record, value);
    }
}

/**
 * @brief Store the current MP, limited to the maximum, and update the down flag; a failed checksum sets the down flag.
 * @param record Record to change.
 * @param value Current MP, limited first.
 */
static inline void set_mp(LibCharacterRecord* record, s32 value)
{
    if (record->mp_checksum != (record->checksum_salt ^ (record->encoded_mp ^ (record->encoded_base_mp + record->encoded_max_mp))))
    {
        lib_character_add_flags(record, 1);
        return;
    }

    value = func_001EC010(record, value);

    if (value > decoded_max_mp(record))
    {
        value = decoded_max_mp(record);
    }

    if (value == 0)
    {
        lib_character_add_flags(record, 1);
    }

    if (value != 0 && (record->encoded_hp ^ LIB_CHARACTER_XOR_WORD) != 0)
    {
        lib_character_mask_flags(record, ~1);
    }

    record->encoded_mp = value ^ LIB_CHARACTER_XOR_WORD;
    record->mp_checksum = record->checksum_salt ^ (record->encoded_mp ^ (record->encoded_base_mp + record->encoded_max_mp));
}

/**
 * @brief Store the base attack, when the checksum holds.
 * @param record Record to change.
 * @param value Base attack, limited first.
 */
static inline void set_base_attack(LibCharacterRecord* record, s32 value)
{
    if (record->attack_checksum == (record->checksum_salt ^ (record->encoded_attack ^ (record->encoded_base_attack + record->encoded_effective_attack))))
    {
        value = limit_by_type(record, value, 9999, 99999);
        record->encoded_base_attack = value ^ LIB_CHARACTER_XOR_WORD;
        record->attack_checksum = attack_checksum(record);
    }
}

/**
 * @brief Store the effective attack and lower the current one to it, when the checksum holds.
 * @param record Record to change.
 * @param value Effective attack, limited first.
 */
static inline void set_effective_attack(LibCharacterRecord* record, s32 value)
{
    if (record->attack_checksum == (record->checksum_salt ^ (record->encoded_attack ^ (record->encoded_base_attack + record->encoded_effective_attack))))
    {
        value = lib_character_limit_attack(record, value);
        record->encoded_effective_attack = value ^ LIB_CHARACTER_XOR_WORD;
        record->attack_checksum = attack_checksum(record);

        if (value < lib_character_get_attack(record))
        {
            lib_character_set_attack(record, value);
        }
    }
}

/**
 * @brief Store the current attack, limited to the effective one, when the checksum holds.
 * @param record Record to change.
 * @param value Current attack, limited first.
 */
static inline void set_attack(LibCharacterRecord* record, s32 value)
{
    if (record->attack_checksum == (record->checksum_salt ^ (record->encoded_attack ^ (record->encoded_base_attack + record->encoded_effective_attack))))
    {
        value = limit_by_type(record, value, 9999, 99999);

        if (value > static_cast<s32>(record->encoded_effective_attack ^ LIB_CHARACTER_XOR_WORD))
        {
            value = record->encoded_effective_attack ^ LIB_CHARACTER_XOR_WORD;
        }

        record->encoded_attack = value ^ LIB_CHARACTER_XOR_WORD;
        record->attack_checksum = attack_checksum(record);
    }
}

/**
 * @brief Store the base defense, when the checksum holds.
 * @param record Record to change.
 * @param value Base defense, limited first.
 */
static inline void set_base_defense(LibCharacterRecord* record, s32 value)
{
    if (record->defense_checksum == (record->checksum_salt ^ (record->encoded_defense ^ (record->encoded_base_defense + record->encoded_effective_defense))))
    {
        value = limit_by_type_above(record, value, 9999, 9999, 99999, 99999);
        record->encoded_base_defense = value ^ LIB_CHARACTER_XOR_WORD;
        record->defense_checksum = defense_checksum(record);
    }
}

/**
 * @brief Store the effective defense and lower the current one to it, when the checksum holds.
 * @param record Record to change.
 * @param value Effective defense, limited first.
 */
static inline void set_effective_defense(LibCharacterRecord* record, s32 value)
{
    if (record->defense_checksum == (record->checksum_salt ^ (record->encoded_defense ^ (record->encoded_base_defense + record->encoded_effective_defense))))
    {
        value = lib_character_limit_defense(record, value);
        record->encoded_effective_defense = value ^ LIB_CHARACTER_XOR_WORD;
        record->defense_checksum = defense_checksum(record);

        if (value < lib_character_get_defense(record))
        {
            lib_character_set_defense(record, value);
        }
    }
}

/**
 * @brief Store the current defense, limited to the effective one, when the checksum holds.
 * @param record Record to change.
 * @param value Current defense, limited first.
 */
static inline void set_defense(LibCharacterRecord* record, s32 value)
{
    if (record->defense_checksum == (record->checksum_salt ^ (record->encoded_defense ^ (record->encoded_base_defense + record->encoded_effective_defense))))
    {
        value = lib_character_limit_defense(record, value);

        if (value > static_cast<s32>(record->encoded_effective_defense ^ LIB_CHARACTER_XOR_WORD))
        {
            value = record->encoded_effective_defense ^ LIB_CHARACTER_XOR_WORD;
        }

        record->encoded_defense = value ^ LIB_CHARACTER_XOR_WORD;
        record->defense_checksum = defense_checksum(record);
    }
}

/**
 * @brief Store the base HIT, when the checksum holds.
 * @param record Record to change.
 * @param value Base HIT, limited first.
 */
static inline void set_base_hit(LibCharacterRecord* record, s32 value)
{
    if (record->hit_checksum == (record->checksum_salt ^ (record->encoded_hit ^ (record->encoded_base_hit + record->encoded_effective_hit))))
    {
        value = limit_by_type(record, value, 9999, 9999);
        record->encoded_base_hit = value ^ LIB_CHARACTER_XOR_WORD;
        record->hit_checksum = hit_checksum(record);
    }
}

/**
 * @brief Store the effective HIT and lower the current one to it, when the checksum holds.
 * @param record Record to change.
 * @param value Effective HIT, limited first.
 */
static inline void set_effective_hit(LibCharacterRecord* record, s32 value)
{
    if (record->hit_checksum == (record->checksum_salt ^ (record->encoded_hit ^ (record->encoded_base_hit + record->encoded_effective_hit))))
    {
        value = lib_character_limit_hit(record, value);
        record->encoded_effective_hit = value ^ LIB_CHARACTER_XOR_WORD;
        record->hit_checksum = hit_checksum(record);

        if (value < lib_character_get_hit(record))
        {
            lib_character_set_hit(record, value);
        }
    }
}

/**
 * @brief Store the current HIT, limited to the effective one, when the checksum holds.
 * @param record Record to change.
 * @param value Current HIT, limited first.
 */
static inline void set_hit(LibCharacterRecord* record, s32 value)
{
    if (record->hit_checksum == (record->checksum_salt ^ (record->encoded_hit ^ (record->encoded_base_hit + record->encoded_effective_hit))))
    {
        value = limit_by_type(record, value, 9999, 9999);

        if (value > static_cast<s32>(record->encoded_effective_hit ^ LIB_CHARACTER_XOR_WORD))
        {
            value = record->encoded_effective_hit ^ LIB_CHARACTER_XOR_WORD;
        }

        record->encoded_hit = value ^ LIB_CHARACTER_XOR_WORD;
        record->hit_checksum = hit_checksum(record);
    }
}

/**
 * @brief Store the base agility, when the checksum holds.
 * @param record Record to change.
 * @param value Base agility, limited first.
 */
static inline void set_base_agility(LibCharacterRecord* record, s32 value)
{
    if (record->agility_checksum == (record->checksum_salt ^ (record->encoded_agility ^ (record->encoded_base_agility + record->encoded_effective_agility))))
    {
        value = limit_by_type(record, value, 9999, 9999);
        record->encoded_base_agility = value ^ LIB_CHARACTER_XOR_WORD;
        record->agility_checksum = agility_checksum(record);
    }
}

/**
 * @brief Store the effective agility and lower the current one to it, when the checksum holds.
 * @param record Record to change.
 * @param value Effective agility, limited first.
 */
static inline void set_effective_agility(LibCharacterRecord* record, s32 value)
{
    if (record->agility_checksum == (record->checksum_salt ^ (record->encoded_agility ^ (record->encoded_base_agility + record->encoded_effective_agility))))
    {
        value = func_001EAF30(record, value);
        record->encoded_effective_agility = value ^ LIB_CHARACTER_XOR_WORD;
        record->agility_checksum = agility_checksum(record);

        if (value < lib_character_get_effective_agility(record))
        {
            lib_character_set_effective_agility(record, value);
        }
    }
}

/**
 * @brief Store the current agility, limited to the effective one, when the checksum holds.
 * @param record Record to change.
 * @param value Current agility, limited first.
 */
static inline void set_agility(LibCharacterRecord* record, s32 value)
{
    if (record->agility_checksum == (record->checksum_salt ^ (record->encoded_agility ^ (record->encoded_base_agility + record->encoded_effective_agility))))
    {
        value = limit_by_type(record, value, 9999, 9999);

        if (value > static_cast<s32>(record->encoded_effective_agility ^ LIB_CHARACTER_XOR_WORD))
        {
            value = record->encoded_effective_agility ^ LIB_CHARACTER_XOR_WORD;
        }

        record->encoded_agility = value ^ LIB_CHARACTER_XOR_WORD;
        record->agility_checksum = agility_checksum(record);
    }
}

/**
 * @brief Store the base intelligence, when the checksum holds.
 * @param record Record to change.
 * @param value Base intelligence, limited first.
 */
static inline void set_base_intelligence(LibCharacterRecord* record, s32 value)
{
    if (record->hit_checksum == (record->checksum_salt ^ (record->encoded_hit ^ (record->encoded_base_hit + record->encoded_effective_hit))))
    {
        value = limit_by_type(record, value, 9999, 9999);
        record->encoded_base_intelligence = value ^ LIB_CHARACTER_XOR_WORD;
        record->hit_checksum = hit_checksum(record);
    }
}

/**
 * @brief Store the effective intelligence and lower the current one to it, when the checksum holds.
 * @param record Record to change.
 * @param value Effective intelligence, limited first.
 */
static inline void set_effective_intelligence(LibCharacterRecord* record, s32 value)
{
    if (record->hit_checksum == (record->checksum_salt ^ (record->encoded_hit ^ (record->encoded_base_hit + record->encoded_effective_hit))))
    {
        value = lib_character_limit_intelligence(record, value);
        record->encoded_effective_intelligence = value ^ LIB_CHARACTER_XOR_WORD;
        record->hit_checksum = hit_checksum(record);

        if (value < record->lib_character_get_intelligence())
        {
            lib_character_set_intelligence(record, value);
        }
    }
}

/**
 * @brief Store the current intelligence, limited to the effective one, when the checksum holds.
 * @param record Record to change.
 * @param value Current intelligence, limited first.
 */
static inline void set_intelligence(LibCharacterRecord* record, s32 value)
{
    if (record->hit_checksum == (record->checksum_salt ^ (record->encoded_hit ^ (record->encoded_base_hit + record->encoded_effective_hit))))
    {
        value = limit_by_type(record, value, 9999, 9999);

        if (value > static_cast<s32>(record->encoded_effective_intelligence ^ LIB_CHARACTER_XOR_WORD))
        {
            value = record->encoded_effective_intelligence ^ LIB_CHARACTER_XOR_WORD;
        }

        record->encoded_intelligence = value ^ LIB_CHARACTER_XOR_WORD;
        record->hit_checksum = hit_checksum(record);
    }
}

/**
 * @brief Read the difficulty from the game's option block, after validating its checksum.
 * @param options Option block.
 * @return Difficulty, or zero for a failed checksum.
 */
static inline u8 read_difficulty(const Battle1EE5A0Save* options)
{
    if (options->unka0 != (func_0046BB80(options->unka2, options->unk25, (const u8*)&options->unka0 - options->unk25) & 0xFFFF))
    {
        return 0;
    }

    return options->unk27;
}

/**
 * @brief Change an enemy's battle values for the difficulty of the game. Difficulty 1 leaves them as they are. HP,
 *        MP, attack and defense are at least one afterwards.
 * @param self Battle setup; unused.
 * @param enemy Enemy.
 */
void scale_enemy_for_difficulty(void* self, Battle1EE5A0Actor* enemy)
{
    LibCharacterRecord* record = enemy->unkb84;
    s32 stat;

    switch (read_difficulty((Battle1EE5A0Save*)g_battle->settings))
    {
    case 0:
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

    case 1:
        return;

    case 2:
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

    case 3:
    {
        float rate = 1.8f + 2.5f * (character_max_hp(record) / 5000000.0f);
        rate = ee_min_tied(rate, 3.0f);
        stat = (s32)(rate * character_max_hp(record));
        set_base_hp(record, stat);
        set_max_hp(record, stat);
        set_hp(record, stat);

        rate = 1.8f + 2.5f * (character_max_mp(record) / 500000.0f);
        rate = ee_min_tied(rate, 3.0f);
        stat = (s32)(rate * character_max_mp(record));
        set_base_mp(record, stat);
        set_max_mp(record, stat);
        set_mp(record, stat);

        rate = 1.8f + 2.0f * (character_effective_attack(record) / 3200.0f);
        rate = ee_min_tied(rate, 2.5f);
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

struct Battle1F2470Object3
{
    s32 unk00;
    u8 unk04[0x4];
};

struct Battle1F2470Object
{
    u8 unk00[0xC];
    Battle1F2470Object3 unk0c[1];
};

/**
 * @brief Get the first word that belongs to an entry in the table of a file of indexed data.
 * @param data Indexed data.
 * @param index Entry.
 * @return The word, or -1 when there is no such entry.
 */
s32 get_indexed_entry_header(BattleIndexedData* data, s32 index)
{
    Battle1F2470Object* block = (Battle1F2470Object*)data->block;

    if (block == 0)
    {
        return -1;
    }

    if (index < 0 || index >= data->count)
    {
        return -1;
    }

    return block->unk0c[index].unk00;
}

/**
 * @brief Get an entry's address from a file of indexed data.
 * @param self Indexed data.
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
 * @brief Point indexed data at a loaded block and remember the number of entries.
 * @param data Indexed data to fill.
 * @param block Loaded block.
 */
void set_indexed_data(CachedDescriptorF2520* data, BattleIndexedDataBlock* block)
{
    check_pack((const Battle1E7F00Object7*)block);
    data->descriptor = block;
    data->unk04 = block->unk6;
}

/** @brief Search for the largest block the heap can give, and free every block it tries. */
void probe_largest_free_block()
{
    s32 heap_start = (s32)D_51E080 + ((s32)D_10000 + 0x1000);
    s32 size = 0x2000000 - (heap_start + 0x1000);
    s32 step = size >> 1;

    while (step > 2)
    {
        s32 block = malloc_guess(size);

        if (block != 0)
        {
            free((void*)block);
            size += step;
        }
        else
        {
            size -= step;
            step >>= 1;
        }
    }
}

/**
 * @brief Allocate a block and free it again.
 * @param size Size in bytes.
 */
void probe_block(s32 size)
{
    s32 block = (s32)memalign(0x40, size);

    if (block != 0)
    {
        free((void*)block);
    }
}
