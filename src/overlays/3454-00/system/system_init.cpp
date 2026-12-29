#include "overlays/3454-00/battle_script.h"
#include "align.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_magic_manager.h"
#include "overlays/3454-00/system/battle_setup.h"
#include "overlays/3454-00/system/disc_error.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/battle_data.h"
#include "overlays/3454-00/battle_data_read_manager.h"
#include "overlays/3454-00/battle_decompressor.h"
#include "overlays/3454-00/battle_occlusion_fader.h"
#include "overlays/3454-00/battle_resident_entries.h"
#include "overlays/3454-00/battle_setup.h"
#include "overlays/3454-00/characters/actor_path.h"

struct Battle1EE070Object8;

/** Memory that a block keeps in front of its data for the heap's header and the alignment. */
enum
{
    PACKET_HEAP_HEADER_SIZE = 0x830,
    PACKET_HEAP_ALIGNMENT = 0x80
};

extern u8 D_174610[];
extern u8 D_174684[];
extern u8 D_1B6090[8];
extern s8 D_1B646C[8];
extern u8 g_system_message_resource[];
extern s32 D_3DC480[];
extern u8 D_3DC490[8][4];

enum
{
    MAX_PACKET_MEMORY = 0x6C0000,
    MAX_COPY_SIZE = 0x100000,
    MUSIC_BUFFER_SIZE = 0x9C000
};

/** @brief Load the system messages, then create the disc error panel and the object that sets the battle up. */
void BattleSystemSetup::start_battle_setup()
{
    s32 random_bits;
    BattleApp* app = this->app;
    void* spare_block = 0;

    if (TIMER0_COUNT & 1)
    {
        spare_block = operator new[](30, 0);
    }
    else if (resident_input_get_seconds(g_input_system) & 1)
    {
        spare_block = operator new[](0xC3, 0);
    }
    else if (random_bits & 1)
    {
        spare_block = operator new[](0x76, 0);
    }

    BattleStatus* status = g_battle->status;
    status->system_messages = lib_bind_resource_slot(g_field_runtime, g_system_message_resource);
    app->disc_error = new (0) BattleDiscError;
    g_update_list->append_node(app->disc_error, -1);
    BattleStatus* padded_status = g_battle->status;
    s32 seconds = resident_input_get_seconds(g_input_system);
    padded_status->random_padding = operator new[](((seconds + resident_next_random_word()) & 0x7F) << 5, 0);
    void* setup = operator new(0x4E0, 0);

    if (setup != 0)
    {
        setup = construct_battle_setup((Battle1EE070Object8*)setup, app);
    }

    g_update_list->append_node(setup, -1);
    operator delete(spare_block);
}

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
/**
 * @brief Get how much memory a heap needs, with its header and the space to align it.
 * @param offset Extra bytes in front of it.
 * @param size Size of the heap.
 * @return The number of bytes.
 */
static inline s32 get_block_size(s32 offset, s32 size)
{
    return (s32)((u8*)(size + PACKET_HEAP_HEADER_SIZE + offset) + PACKET_HEAP_ALIGNMENT);
}

/**
 * @brief Get the address of the 0x20 bytes in front of the aligned data that follows a header.
 * @param address Address of the header.
 * @return The address.
 */
static inline void* get_header(s32 address)
{
    return (void*)((((s32)((u8*)address + 0x20) + 0xF) & ~0xF) - 0x20);
}

/**
 * @brief Give the packet heap its memory, trying up to eight layouts of one to four blocks, and give the field's
 *        heap a block of its own. When no layout fits, the battle runs without a packet heap.
 */
void BattleSystemSetup::create_packet_heap()
{
    BattleApp* app = this->app;
    probe_largest_free_block();
    probe_block(0x6000);
    bool is_created = false;

    for (u32 layout = 0; layout < 8; layout++)
    {
        s32 allocations[4];
        s32 headers[4];
        s32 sizes[4];

        for (s32 i = 3; i >= 0; i--)
        {
            allocations[i] = 0;
            headers[i] = 0;
        }

        bool has_failed = false;

        for (s32 i = 0; i < 4; i++)
        {
            s32 megabytes = D_3DC490[layout][i];

            if (megabytes == 0)
            {
                break;
            }

            sizes[i] = megabytes << 20;

            if (i == 0)
            {
                sizes[i] += 0x140000;

                if (has_large_enemy_file != 0)
                {
                    sizes[i] += 0x120000;
                }
            }

            s32 size;

            if ((s32)resident_random_below(2) != 0)
            {
                size = get_block_size(((resident_input_get_seconds(g_input_system) + resident_next_random_word()) & 0x7F) << 6, sizes[i]);
            }
            else
            {
                size = get_block_size(((TIMER0_COUNT + battle_random()) & 0x7F) << 6, sizes[i]);
            }

            s32 allocation = app->allocate_low_block(size, 0x80);

            if (allocation != 0)
            {
                allocations[i] = allocation;
                headers[i] = allocation + ((s32)resident_random_below(0x40) << 5);
            }
            else
            {
                has_failed = true;
                break;
            }
        }

        if (!has_failed)
        {
            bool is_first = true;

            for (s32 i = 3; i >= 0; i--)
            {
                if (allocations[i] != 0)
                {
                    if (is_first)
                    {
                        resident_heap_set_range(packet_heap, get_header(headers[i]), sizes[i]);
                        is_first = false;
                    }
                    else
                    {
                        resident_heap_add_child_range(packet_heap, get_header(headers[i]), sizes[i]);
                    }

                    g_battle->status->packet_heap_allocations[i] = allocations[i];
                }
            }

            resident_exchange_allocation_heap(packet_heap);
            g_payload_heap = packet_heap;
            is_created = true;
            g_override_packet_heap = packet_heap;
            app->packet_heap = packet_heap;
            break;
        }

        for (s32 i = 0; i < 4; i++)
        {
            if (allocations[i] != 0)
            {
                free((void*)allocations[i]);
                allocations[i] = 0;
            }
        }
    }

    if (!is_created)
    {
        delete packet_heap;
        packet_heap = 0;
        g_payload_heap = 0;
        g_override_packet_heap = 0;
    }

    app->field_heap = get_saved_field()->battle_heap;
    ResidentHeap* field_heap = app->field_heap;
    s32 size;

    if (needs_small_field_heap != 0)
    {
        size = 0x60000;
    }
    else if (has_large_enemy_file != 0)
    {
        size = 0xA8000;
    }
    else
    {
        size = 0x180000;
    }

    s32 allocation = app->allocate_low_block(get_block_size((s32)resident_random_below(0x80) << 6, size + 0x50000), 0x80);

    if (allocation != 0)
    {
        resident_heap_add_child_range(field_heap, get_header(allocation + ((s32)resident_random_below(0x40) << 5)), size + 0x50000);
        g_field_allocation_heap = field_heap;
    }
    else
    {
        if (packet_heap != 0)
        {
            g_field_allocation_heap = packet_heap;
        }
        else
        {
            g_field_allocation_heap = 0;
        }

        app->field_heap = 0;
    }

    g_battle->status->field_heap_allocation = allocation;
    probe_largest_free_block();
}
#pragma pop

/**
 * @brief Run the current step of the copy into the packet heap.
 * @param files Loaded battle files.
 * @param is_done Set when all files are copied or the heap has taken as much as it may.
 */
inline void BattleSystemSetup::copy_files_step(BattleApp* app, LibBattleSetup* files, bool& is_done)
{
    switch (file_step)
    {
    case 0:
        file_index = LibBattleSetup::FILE_STAGE;
        file_step++;
    case 1:
        u32 copied_bytes = 0;
        bool is_first = true;

        do
        {
            s32 file;

            for (file = file_index; file < LibBattleSetup::FILE_COUNT; file++)
            {
                void* source = (void*)files->get_file_buffer(file);

                if (source == 0)
                {
                    continue;
                }

                u32 size;

                if (file == LibBattleSetup::FILE_MUSIC)
                {
                    size = MUSIC_BUFFER_SIZE;
                }
                else
                {
                    size = resident_get_resource_size(g_resource_archive, files->get_file_key(file));
                }

                if (app->used_packet_memory + size > MAX_PACKET_MEMORY)
                {
                    is_done = true;
                    return;
                }

                copied_bytes += size;

                if (!is_first && copied_bytes > MAX_COPY_SIZE)
                {
                    break;
                }

                s32 block = (s32)resident_heap_allocate_top(packet_heap, size + 0x80);
                FlushCache(0);

                if (block != 0)
                {
                    memcpy((void*)align_128(block), source, size);
                    files->set_file_buffer(file, block, 1);
                    operator delete(source);
                    is_first = false;
                    app->used_packet_memory += size;
                }

                file_index = file + 1;
            }

            if (file >= LibBattleSetup::FILE_COUNT)
            {
                is_done = true;
                break;
            }
        } while (copied_bytes <= MAX_COPY_SIZE);

        break;
    }
}

/**
 * @brief Copy the battle files that are already loaded into the packet heap, about one megabyte per call.
 * @return Whether all files are copied or the heap has taken as much as it may.
 */
u8 BattleSystemSetup::move_files_to_packet_heap()
{
    if (packet_heap == 0 || are_files_moved != 0)
    {
        file_step = 0;
        file_index = 0;
        return 1;
    }

    BattleApp* app = this->app;
    LibBattleSetup* files = &get_loader_storage()->battle_setup;
    bool is_done = false;
    probe_largest_free_block();
    copy_files_step(app, files, is_done);

    if (is_done)
    {
        are_files_moved = 1;
        file_step = 0;
        file_index = 0;
    }

    probe_largest_free_block();
    return is_done;
}

/**
 * @brief Move the battle files that are already loaded out of the way: first all to low memory, then all to high
 *        memory, about one megabyte per call. This leaves the free memory in one piece.
 * @return Whether all files have been moved.
 */
bool BattleSystemSetup::compact_loaded_files()
{
    BattleApp* app = this->app;
    LibBattleSetup* files = &get_loader_storage()->battle_setup;
    bool is_done = false;
    probe_largest_free_block();

    switch (file_step)
    {
    case 0:
        files->sort_files();
        s32 battle_id = files->buffer->battle_id;

        if ((s32)resident_get_resource_size(g_resource_archive, files->get_file_key(LibBattleSetup::FILE_ENEMIES)) >= 0x139000 || battle_id == 0x56)
        {
            if (battle_id == 0x162)
            {
                needs_small_field_heap = 1;
            }

            has_large_enemy_file = 1;
        }

        file_step++;
    case 1:
    {
        u32 copied_bytes = 0;
        bool is_first = true;

        do
        {
            s32 file;

            for (file = file_index; file < LibBattleSetup::FILE_COUNT; file++)
            {
                void* source = (void*)files->get_file_buffer(file);

                if (source == 0)
                {
                    continue;
                }

                u32 size;

                if (file == LibBattleSetup::FILE_MUSIC)
                {
                    size = MUSIC_BUFFER_SIZE;
                }
                else
                {
                    size = resident_get_resource_size(g_resource_archive, files->get_file_key(file));
                }

                copied_bytes += size;

                if (!is_first && copied_bytes > MAX_COPY_SIZE)
                {
                    break;
                }

                probe_largest_free_block();
                s32 block = app->allocate_low_block(size, 0x80);
                memcpy((void*)block, source, size);
                files->set_file_buffer(file, block, 1);
                operator delete(source);

                if (file == LibBattleSetup::FILE_COMMON)
                {
                    has_common_file = 1;
                    common_file_key = files->get_file_key(file);
                }
                else if (file == LibBattleSetup::FILE_SOUND_BANK)
                {
                    has_sound_bank = 1;
                    sound_bank_key = files->get_file_key(file);
                }

                is_first = false;
                file_index = file + 1;
            }

            if (file >= LibBattleSetup::FILE_COUNT)
            {
                file_step++;
                break;
            }
        } while (copied_bytes <= MAX_COPY_SIZE);

        break;
    }
    case 2:
        file_step++;
    case 3:
        if (has_common_file != 0)
        {
            common_file_block = app->allocate_high_block(resident_get_resource_size(g_resource_archive, common_file_key), 0x80);
        }

        if (has_sound_bank != 0)
        {
            sound_bank_block = app->allocate_high_block(resident_get_resource_size(g_resource_archive, sound_bank_key), 0x80);
        }

        for (s32 i = 0; i < 2; i++)
        {
            app->start_voice_buffers[i] = app->allocate_high_block(0x21000, 0x80);
        }

        file_index = LibBattleSetup::FILE_MUSIC;
        file_step++;
        break;
    case 4:
    {
        u32 copied_bytes = 0;
        bool is_first = true;

        do
        {
            s32 file;

            for (file = file_index; file >= 0; file--)
            {
                void* source = (void*)files->get_file_buffer(file);

                if (source == 0)
                {
                    continue;
                }

                u32 size;

                if (file == LibBattleSetup::FILE_MUSIC)
                {
                    size = MUSIC_BUFFER_SIZE;
                }
                else
                {
                    size = resident_get_resource_size(g_resource_archive, files->get_file_key(file));
                }

                copied_bytes += size;

                if (!is_first && copied_bytes > MAX_COPY_SIZE)
                {
                    break;
                }

                s32 block;

                if (has_common_file != 0 && file == LibBattleSetup::FILE_COMMON)
                {
                    block = common_file_block;
                }
                else if (has_sound_bank != 0 && file == LibBattleSetup::FILE_SOUND_BANK)
                {
                    block = sound_bank_block;
                }
                else
                {
                    block = app->allocate_high_block(size, 0x80);
                }

                memcpy((void*)block, source, size);
                files->set_file_buffer(file, block, 1);
                free(source);
                is_first = false;
                file_index = file - 1;
            }

            if (file <= -1)
            {
                file_step = 0;
                is_done = true;
                file_index = 0;
                break;
            }
        } while (copied_bytes <= MAX_COPY_SIZE);

        break;
    }
    }

    probe_largest_free_block();
    return is_done;
}

// TODO: this one only matches with loop-invariant motion off; I haven't worked out what the original did.
#pragma push
#pragma opt_loop_invariants off
/**
 * @brief Set up the renderer and the scene camera, then create the managers that the battle app holds and the three
 *        layers of the HUD.
 */
void BattleSystemSetup::create_managers()
{
    BattleApp* app = this->app;
    BattleStatus* status = g_battle->status;
    probe_largest_free_block();
    probe_block(0x6000);
    g_battle->app->camera->set_up_camera_filter(g_renderer, g_display);
    status->image_address = 0xC00;
    status->palette_address = 0x3FF0;
    status->banner_image_address = 0x1000;
    status->banner_palette_address = 0x3FEC;
    status->unk62 = 0x1400;
    status->unk64 = 0x3FEC;

    if (resident_get_system()->progressive)
    {
        status->face_image_address = g_field_runtime->unk5fc;
    }
    else
    {
        status->face_image_address = (g_display->screens[0].buffers[0].environment.context1.frame.base_pointer << 11) / 64;
    }

    status->face_palette_address = 0x3FDC;
    s32 half_width = g_display->display_area.width / 2;
    s32 half_height = g_display->display_area.height / 2;
    FieldVec4B position(0.0f, 0.0f, -320.0f, 1.0f);
    g_scene_camera->set_translation_vector((const LibVector4*)&position);
    g_scene_camera->set_screen_bounds(0x800 - half_width, 0x800 - half_height, 100.0f, half_width + 0x800, half_height + 0x800, 1800.0f);
    g_scene_camera->set_depth_range(0xFFEE6B, 0xFFFFFF);
    g_scene_camera->pixel_aspect = 1.3333334f * (1.0714285f * g_display->display_area.height) / g_display->display_area.width;
    g_scene_camera->skip_state_packet = 1;
    g_single_payload_lists = 0;
    g_renderer->unk40ce = 0;
    g_renderer->unk40cc = 1;
    g_renderer->unk40d2 = 2;
    g_light_list->unk382 = 0;
    reset_shape_test_matrix();
    probe_block(0x6000);
    app->characters = new (0) BattleCharacterManager;
    app->actor_limiter = new (0) BattleActorLimits;
    app->stage_holder = new (0) BattleStageHolder;
    FlushCache(0);
    g_renderer->set_next_list(app->characters);
    app->characters->set_next_list(app->stage_holder);
    app->actor_limiter->characters = app->characters;
    g_update_list->append_node(app->actor_limiter, -1);
    app->decompressor = new (0) BattleDecompressor;
    g_update_list->append_node(app->decompressor, -1);
    app->decompressor->object_kind |= 4;
    app->file_reader = new (0) BattleDataReadManager(app->decompressor);
    g_update_list->append_node(app->file_reader, -1);
    status->image_table = (BattleImageTable*)operator new(sizeof(BattleImageTable), 0);
    status->face_image_table = (BattleImageTable*)operator new(sizeof(BattleImageTable), 0);
    status->versus_image_table = (BattleImageTable*)operator new(sizeof(BattleImageTable), 0);
    app->effects = new (0) BattleEffectManager;
    app->sequencers = new (0) BattleSequencerManager;
    g_update_list->append_node(app->sequencers, -1);
    app->magic = new (0) BattleMagicManager(app->file_reader);
    g_update_list->append_node(app->magic, -1);
    app->item_effects = new (0) BattleItemEffectPlayer;
    app->occlusion_fader = new (0) BattleOcclusionFader;
    g_update_list->append_node(app->occlusion_fader, -1);
    app->occlusion_fader->object_kind |= 4;
    packet_heap = new (0) ResidentHeap;
    FlushCache(0);

    for (s32 layer = 0; layer < BattleApp::LAYER_COUNT; layer++)
    {
        LibContainer* container = new (0) LibContainer;
        FlushCache(0);
        u32 draw_order = D_3DC480[layer];
        lib_container_init(container, 320.0f, 224.0f, D_1B646C[layer], D_1B6090[layer], (float)draw_order, draw_order);
        lib_queue_display_object(g_field_runtime, container);
        app->layers[layer] = container;
    }

    probe_largest_free_block();
}
#pragma pop

struct Battle1E0B30Object
{
    s32 unk00;
    u8 unk04[0x88];
    s32 unk8c;
    s32 unk90;
};

/**
 * @brief Destroy a transform and take its layers out of the active layer mask.
 * @param self Object, or null.
 * @param should_free Free the storage when positive.
 * @return The object.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* destroy_callback_transform(Battle1E0B30Object* self, s16 should_free)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_174610;
        self->unk90 = (s32)D_174684;

        if (self != 0)
        {
            self->unk00 = (s32)D_15BD30;

            if (self != 0)
            {
                self->unk00 = (s32)D_178A90;
                s32 layer_mask = self->unk8c;
                s32 kept_layers = ~layer_mask;
                s32 previous_mask = g_active_layer_mask;
                self->unk8c = layer_mask & kept_layers;
                g_active_layer_mask &= kept_layers;

                if (previous_mask != g_active_layer_mask)
                {
                    g_layer_mask_changed = 1;
                }

                if (self != 0)
                {
                    self->unk00 = (s32)D_15BCE0;

                    if (self != 0)
                    {
                        self->unk00 = (s32)D_15BCB0;

                        if (self != 0)
                        {
                            self->unk00 = (s32)D_15BE60;
                            lib_object_detach_owner(self);

                            if (self != 0)
                            {
                                self->unk00 = (s32)D_15BE50;

                                if (self != 0)
                                {
                                    self->unk00 = (s32)D_15BE40;
                                }
                            }
                        }
                    }
                }
            }
        }

        if (should_free > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

/** @brief Destroy the list receiver. */
LibListReceiver::~LibListReceiver()
{
}

/**
 * @brief Set a transform's translation and mark it as changed.
 * @param object Transform.
 * @param translation New translation.
 */
void copy_transform_translation(void* object, const unsigned __int128* translation)
{
    QuadwordSetterOwnertext_001DD3C0* transform = (QuadwordSetterOwnertext_001DD3C0*)object;
    transform->ready = 1;
    transform->slots[0] = *translation;
}

/**
 * @brief Run the next step of the system setup and keep the screen transition moving. The last step starts the
 *        battle setup and deletes this object.
 */
void BattleSystemSetup::update()
{
    if (step > 0)
    {
        FieldLoaderStorage* loader = get_loader_storage();

        if (g_battle->status->pause_flags & 8)
        {
            loader->transition->set_frame_step(0.0f);
            return;
        }

        loader->transition->set_frame_step(g_battle->frame_ticks);
    }

    switch (step)
    {
    case 0:
        create_managers();
        step++;
        break;
    case 1:
        if (compact_loaded_files())
        {
            step++;
        }

        break;
    case 2:
        create_packet_heap();
        move_files_to_packet_heap();
        step++;
        break;
    default:
        if (move_files_to_packet_heap())
        {
            start_battle_setup();
            lib_object_detach_owner(this);
            destroy();
        }

        break;
    }
}

/**
 * @brief Start at the first step.
 * @param app Battle app, kept for the setup steps.
 */
BattleSystemSetup::BattleSystemSetup(BattleApp* app)
{
    step = 0;
    file_step = 0;
    file_index = 0;
    unk20 = 0;
    has_common_file = 0;
    has_sound_bank = 0;
    has_large_enemy_file = 0;
    needs_small_field_heap = 0;
    this->app = app;
    packet_heap = 0;
    are_files_moved = 0;
    get_loader_storage()->transition->set_depth_offset(1000);
}
