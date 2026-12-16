#include "include_asm.h"
#include "overlays/1067-00/battle_start.h"
#include "overlays/1067-00/battle_resource_preloader.h"
#include "overlays/1067-00/character_actor.h"
#include "overlays/1067-00/field_camera.h"
#include "overlays/1067-00/field_change.h"
#include "overlays/1067-00/script_object.h"
#include "overlays/1067-00/shutdown_sequence.h"
#include "main/resident_data.h"
#include "main/sound.h"
#include "main/sound_set.h"
#include "main/heap.h"
#include "main/resource_queue.h"
#include "main/entry_table.h"
#include "main/system.h"
#include "main/utility.h"
#include "angle.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "sdk/main/libc_guess_00137290.h"
#include "overlays/lib/depth_of_field.h"
#include "overlays/lib/link_system.h"
#include "overlays/lib/renderer.h"
#include "overlays/lib/save_data.h"
#include "overlays/lib/transitions.h"
#include "overlays/1067-00/field_loader_storage.h"

s32 FieldClass15ACF0::get_default_list_kind()
{
    return 9;
}

void FieldClass15ACF0::func_001DD7B0()
{
    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

u32 func_002CBAE0()
{
    return ((resident_get_resource_size(g_resource_archive, 0xD7E) + 0x7FF) & ~0x7FF)
        + ((resident_get_resource_size(g_resource_archive, 0xD7F) + 0x7FF) & ~0x7FF);
}

#define FIELD_BATTLE_HEAP_SIZE 0x100000

#define FIELD_BATTLE_RESOURCE_MAIN 0xD7E
#define FIELD_BATTLE_RESOURCE_DATA 0xD7F

/**
 * @brief Read a resource's size rounded up to a 2,048-byte boundary.
 * @param key Resource key.
 * @return Aligned size.
 */
static inline u32 aligned_resource_size(s32 key)
{
    return (resident_get_resource_size(g_resource_archive, key) + 0x7FF) & ~0x7FF;
}

/**
 * @brief Round an address up to 16 bytes.
 * @param address Address.
 * @return Aligned address.
 */
static inline u32 align16(void* address)
{
    return (reinterpret_cast<u32>(address) + 0xF) & ~0xF;
}

/**
 * @brief Read the resident resource queue.
 * @return Resource queue.
 */
static inline ResidentResourceQueue* resource_queue()
{
    return g_resource_queue;
}

/**
 * @brief Sum the aligned sizes of the two battle program resources.
 * @return Combined aligned size.
 */
static inline u32 battle_resource_size()
{
    return ((resident_get_resource_size(g_resource_archive, FIELD_BATTLE_RESOURCE_MAIN) + 0x7FF) & ~0x7FF) +
           ((resident_get_resource_size(g_resource_archive, FIELD_BATTLE_RESOURCE_DATA) + 0x7FF) & ~0x7FF);
}

/**
 * @brief Choose whether the transition also runs its held glare, creating the glare when it does.
 * @param transition Screen transition.
 * @param mode One to use the glare.
 */
static inline void set_transition_mode(LibClass172120* transition, u8 mode)
{
    transition->unkf9 = mode;

    if (transition->unkf9 == 1 && !transition->held)
    {
        LibClass172080* glare = new (0) LibClass172080;

        if (glare)
        {
            transition->held = glare;
        }
    }
}

/**
 * @brief Set how far the transition and its held glare advance each frame.
 * @param transition Screen transition.
 * @param step Frame ticks.
 */
static inline void set_transition_step(LibClass172120* transition, float step)
{
    transition->unke8 = step;

    if (transition->held)
    {
        static_cast<LibClass172080*>(transition->held)->unk2b8 = step;
    }
}

/**
 * @brief Read the sound system's byte at offset 0x452.
 * @param sound Sound system.
 * @return The byte, or zero when music is disabled.
 */
static inline s32 music_waiting(ResidentSound* sound)
{
    if (sound->music_disabled)
    {
        return 0;
    }

    return sound->unk452;
}

/**
 * @brief Clear the retained commands and positions, and the battle setup when asked.
 * @param storage Resident entry 6.
 * @param reset_setup Whether to reset the battle setup too.
 */
static inline void reset_storage(FieldLoaderStorage* storage, bool reset_setup)
{
    memset_guess(storage->commands, 0, sizeof(storage->commands));
    memset_guess(storage->positions, 0, sizeof(storage->positions));
    storage->position_count = 0;
    storage->command_count = 0;
    storage->unk17e4 = 0;

    if (reset_setup)
    {
        storage->buffer.func_003F5AC0();
    }
}

/**
 * @brief Append a position while there is room.
 * @param storage Resident entry 6.
 * @param position Position to append.
 */
static inline void add_position(FieldLoaderStorage* storage, const FieldVec4A& position)
{
    if (storage->position_count < 0x100)
    {
        storage->positions[storage->position_count] = position;
        storage->position_count++;
    }
}

/**
 * @brief Test whether the preloader holds a battle mode.
 * @param preloader Battle preloader.
 * @return True for a mode of zero or more.
 */
static inline bool has_battle_mode(const FieldBattleResourcePreloader* preloader)
{
    if (preloader->unk7d5 < 0)
    {
        return false;
    }

    return true;
}

/**
 * @brief Build the LibClass3F5B80 option bits from the field context's word at offset 0xD0.
 * @return Bits 0, 1, 2, 4 and 3 for context bits 1, 2, 3, 4 and 5.
 */
static inline u8 settings_option_flags()
{
    u32 options = g_field_context_ref->context->unkd0;
    u32 bits = 0;
    bits |= (options & 0x2) ? 0x1 : 0;
    bits |= (options & 0x4) ? 0x2 : 0;
    bits |= (options & 0x8) ? 0x4 : 0;
    bits |= (options & 0x10) ? 0x10 : 0;
    bits |= (options & 0x20) ? 0x8 : 0;
    return bits;
}

/**
 * @brief Read the checked counter at offset 0x30 of the system settings.
 * @param settings System settings.
 * @return The counter, or zero when the checksum is wrong.
 */
static inline u32 checked_counter(LibSystemSettings* settings)
{
    u16 checksum = settings->checksum;

    if (checksum != lib_compute_checksum(settings->key, &settings->checksum_start, (u8*)&settings->checksum - &settings->checksum_start))
    {
        return 0;
    }

    return settings->unk30 ^ LIB_RECORD_XOR_WORD;
}

/**
 * @brief Store the checked counter, limited to 0 through 99999, when the checksum is valid, and reseal it.
 * @param settings System settings.
 * @param value Counter to store.
 */
static inline void set_checked_counter(LibSystemSettings* settings, s32 value)
{
    u16 checksum = settings->checksum;

    if (checksum == lib_compute_checksum(settings->key, &settings->checksum_start, (u8*)&settings->checksum - &settings->checksum_start))
    {
        value += 40597;
        value = clamp(value, 40597, 140596);
        value -= 40597;
        settings->unk30 = value ^ LIB_RECORD_XOR_WORD;
        settings->key = resident_next_random_word();
        settings->checksum = lib_compute_checksum(settings->key, &settings->checksum_start, (u8*)&settings->checksum - &settings->checksum_start);
    }
}

/**
 * @brief Read the request's flag at bit 1 of offset 0x16.
 * @param request Preload request.
 * @return The flag.
 */
static inline u8 owns_buffer(const FieldPreloadRequest& request)
{
    return request.unk16_1;
}

/** @brief Start the battle: set up the transition, load the battle program, put the field away and hand over. */
void FieldClass15ACF0::update()
{
    void* directory = resident_get_entry_table(resident_get_system());
    FieldClass150DB0* saved = reinterpret_cast<FieldClass150DB0*>(resident_find_entry(directory, 5));

    if (!buffers_created)
    {
        FieldBattleResourcePreloader* preloader = static_cast<FieldBattleResourcePreloader*>(g_field_context_ref->context->unk1c);
        void* block = func_00433880(FIELD_BATTLE_HEAP_SIZE, 0x80);

        if (!block && preloader)
        {
            do
            {
                if (!func_00279440(preloader))
                {
                    break;
                }

                block = func_00433880(FIELD_BATTLE_HEAP_SIZE, 0x80);
            } while (!block);
        }

        if (!block)
        {
            block = func_00433880(FIELD_BATTLE_HEAP_SIZE, 0x80);
        }

        if (block)
        {
            saved->unk8b8 = reinterpret_cast<u32>(block);
            ResidentHeap* heap = g_field_context_ref->context->unk74;
            resident_heap_set_range(heap, reinterpret_cast<void*>(align16(static_cast<u8*>(block) + 0x20) - 0x20), FIELD_BATTLE_HEAP_SIZE);
            resident_exchange_allocation_heap(heap);
            transition = new (0) LibClass172120;
            transition->unk9c = new (0) u8[transition->unk100 * transition->unkfc + 0x80];

            if (preloader && (preloader->current_request >= 4 || preloader->request_state == 5))
            {
                set_transition_mode(transition, 0);
            }
            else
            {
                set_transition_mode(transition, 1);
            }

            static_cast<LibRenderer*>(g_renderer)->append_node(transition, -1);
            buffers_created = true;
        }
    }

    if (g_resource_queue->unk30)
    {
        return;
    }

    if (resources_missing)
    {
        u32 size = battle_resource_size();
        resource_buffer = memalign(0x40, size);

        if (resource_buffer)
        {
            resident_queue_resource_request(g_resource_queue, FIELD_BATTLE_RESOURCE_MAIN, resource_buffer, 0x80000001, 0x34BC1, &receiver, size, 0, 1);
            resources_missing = false;
            return;
        }
    }

    if (resource_buffer)
    {
        if (!resident_find_resource_request(resource_queue(), FIELD_BATTLE_RESOURCE_MAIN, reinterpret_cast<u32>(resource_buffer), 0x80000001,
                                            battle_resource_size(), 0))
        {
            receiver.func_001DDB30(0);
        }
    }

    if (transition)
    {
        if (transition->unkf8 == 1)
        {
            g_field_context_ref->context->skip_render = 1;
        }

        set_transition_step(transition, g_frame_ticks);
    }

    ResidentContext* context = g_field_context_ref->context;
    FieldClass1522C0* manager = static_cast<FieldClass1522C0*>(context->unk34);
    ResidentContextB0* info = &context->unkb0;

    switch (step)
    {
    case 1:
    {
        func_00428B90(1);
        func_004288C0(1);
        resident_sound_free_read_ahead(g_sound);
        func_0027C020(g_field_context_ref->context->unk58);
        func_00217D20(reinterpret_cast<FieldClass151D40*>(g_field_context_ref->context->unk38));
        reinterpret_cast<FieldClass151D40*>(g_field_context_ref->context->unk38)->clear_field_requests(-1, 1);
        func_001DEF00(reinterpret_cast<FieldFlaggedListObject*>(g_field_context_ref->context->unk04));
        static_cast<FieldClass154E90*>(g_field_context_ref->context->unk54)->release_objects();
        func_002721B0(g_field_context_ref->context->unk4c);
        FieldClass152410* owner = static_cast<FieldClass152410*>(g_field_context_ref->context->unk14);

        if (owner->depth_of_field)
        {
            lib_object_detach_owner(owner->depth_of_field);
            owner->depth_of_field->destroy();
            owner->depth_of_field = 0;
        }

        FieldHeldObject20* held = D_001B645C;

        if (held)
        {
            func_0027E7D0(held);
            held->unk250 = 0;
        }

        func_001DE470(reinterpret_cast<FieldFlaggedListObject*>(g_field_context_ref->context->unk04), 0);
        FieldClass1530A0* loader = new FieldClass1530A0(-1, (info->unk02 != -1 ? 2 : 0) | 1);
        g_update_list->append_node(loader, -1);
        loader->unk18 = this;
        step++;
        break;
    }
    case 3:
        if (func_0027B5F0(reinterpret_cast<const FieldList27B5F0*>(context->unk58)))
        {
            return;
        }

        if (resident_sound_bank_set_get_pending(g_field_context_ref->context->unk24))
        {
            return;
        }

        if (rings_pending(static_cast<FieldClass153590*>(g_field_context_ref->context->unk40)))
        {
            return;
        }

        func_00258860(reinterpret_cast<FieldClass153CD0*>(g_field_context_ref->context->unk08), 0, 0);

        if (info->unk02 != -1)
        {
            reinterpret_cast<FieldClass1557B0*>(g_field_context_ref->context->unk58)->func_001DD730();
            static_cast<FieldClass154E90*>(g_field_context_ref->context->unk54)->func_001DD730();
            static_cast<FieldClass1505F0*>(g_field_context_ref->context->unk3c)->func_001DD730();
            g_field_context_ref->context->unk4c->func_001DD730();
            g_field_context_ref->context->unk68->func_001DD730();
            saved->list4.func_001DD730();
            field_clear_object_slots(g_field_context_ref->context->object_slots);
            func_001DEF70(static_cast<FieldClass150060*>(g_field_context_ref->context->unk04), 1);
        }
        else
        {
            func_0021F760(manager);
            func_002D4A30(reinterpret_cast<FieldClass150A20*>(g_field_context_ref->context->unk68));
            func_00200970(saved);
        }

        {
            static_cast<LibRenderer*>(g_renderer)->unk4464->unkaf = 0;
            static_cast<LibRenderer*>(g_renderer)->unk4468->unkaf = 0;
            LibRendererExtra* extra = static_cast<LibRenderer*>(g_renderer)->extra;
            extra->enabled = 0;
            extra->display = 0;
            D_001B6550 = 0;
        }

        step++;
        break;
    default:
        step++;
        break;
    }

    if (step > 10 && stop_requested && receiver.done)
    {
        if ((flags & 0x200) && step < 0xF0)
        {
            if (music_position(g_sound) <= 0 || music_waiting(g_sound))
            {
                return;
            }
        }

        resident_clear_resource_requests(g_resource_queue);
        FieldClass152410* camera = static_cast<FieldClass152410*>(g_field_context_ref->context->unk14);
        FieldLoaderStorage* storage = reinterpret_cast<FieldLoaderStorage*>(resident_find_entry(directory, 6));
        reset_storage(storage, (flags & 0x8000) ? false : true);
        storage->transition = transition;
        FieldBattleResourcePreloader* preloader = static_cast<FieldBattleResourcePreloader*>(g_field_context_ref->context->unk1c);
        u32 buffer = reinterpret_cast<u32>(func_00433880(aligned_resource_size(FIELD_BATTLE_RESOURCE_DATA), 0));
        u32 source = reinterpret_cast<u32>(resource_buffer);
        source = source ? source : preloader->requests->buffer_base;
        FlushCache(0);
        u32 data = source + aligned_resource_size(FIELD_BATTLE_RESOURCE_MAIN);
        memcpy_guess(reinterpret_cast<void*>(buffer), reinterpret_cast<const void*>(data), aligned_resource_size(FIELD_BATTLE_RESOURCE_DATA));
        u32 options = flags >> 8;
        LibClass3F5B80* setup = &storage->buffer;

        if (!(flags & 0x8000))
        {
            setup->func_003F5AC0();

            if (preloader && has_battle_mode(preloader))
            {
                setup->buffer->unk66A = preloader->unk7d5;
            }

            setup->func_003F4EB0(id, formation, level, settings_option_flags());
            setup->func_003F4B90(g_field_context_ref->context->unka8);
            options |= (g_field_context_ref->context->unkd0 & 0x40) ? 0x400 : 0;
            options |= (g_field_context_ref->context->unkd0 & 0x80) ? 0x200 : 0;
            options |= (g_field_context_ref->context->unkd0 & 0x100) ? 0x800 : 0;
            options |= (g_field_context_ref->context->unkd0 & 0x200) ? 0x100 : 0;
        }

        setup->buffer->unk0DC = options;
        setup->buffer->unk66E = flags;
        setup->func_003F4BC0(0, buffer, 1);

        if (preloader)
        {
            for (s32 i = 1; i < preloader->request_count; i++)
            {
                if (preloader->requests[i].read_complete)
                {
                    setup->func_003F4BC0(i, preloader->requests[i].buffer_base, owns_buffer(preloader->requests[i]));
                    preloader->requests[i].unk16_1 = false;
                }
                else
                {
                    setup->func_003F4BC0(i, 0, 0);
                    preloader->requests[i].unk16_1 = true;

                    if (preloader->requests[i].release_buffer())
                    {
                        preloader->requests[i].reset_request();
                    }
                }
            }
        }

        s32 index = g_field_context_ref->context->unk08->unkb8;

        if (info->unk02 != -1)
        {
            saved->resource_index = info->unk02;
            FieldClass152430* player = static_cast<FieldClass152430*>(g_field_context_ref->context->unk18);
            player->func_00205710(reinterpret_cast<const FieldVec4A*>(&info->unk10));
            func_00227610(player, TWO_PI * info->unk06 / 360.0f, 0.0f);
            FieldClass1514D0* motion = &camera->unk30;
            func_0020A470(motion, TWO_PI * info->unk04 / 360.0f, 0.0f);
            camera->unk370_1 = 0;
            index = info->unk02;
            saved->script.unk4c8_0 = 0;
            saved->unk8d4 = -1;
            storage->state = 3;
        }
        else
        {
            storage->state = 2;
        }

        saved->unk8c8 = flags;
        saved->unk8cc = g_field_context_ref->context->unkd0;
        FieldVec4A position(0.0f, 0.0f, 0.0f, 0.0f);

        if ((s32)resident_get_resource_size(g_resource_archive, D_303CB0[index].file_key) > 0x800)
        {
            position.x = D_303CB0[index].file_key;
            position.y = aligned_resource_size(D_303CB0[index].file_key);
            position.z = 0.0f;
            add_position(storage, position);
        }

        position.x = D_303CB0[index].file_key + 1;
        position.y = (D_303CB0[index].byte_count + 0x7FF) & ~0x7FF;
        position.z = 1.0f;
        add_position(storage, position);
        position.x = func_002D4B30(index, 0);
        position.y = aligned_resource_size(func_002D4B30(index, 0));
        position.z = 2.0f;
        add_position(storage, position);
        g_field_context_ref->context->unk7c = reinterpret_cast<void*>(source);
        bool counted = true;

        if (preloader && preloader->unk7d5 >= 0)
        {
            counted = false;
        }

        if (flags & 0x8000)
        {
            counted = false;
        }

        if (counted)
        {
            LibSystemSettings* settings = reinterpret_cast<LibSystemSettings*>(resident_find_entry(resident_get_entry_table(resident_get_system()), 1));
            set_checked_counter(settings, checked_counter(settings) + 1);
        }

        if (preloader)
        {
            if (id == preloader->selected_id() && level == preloader->selected_level() && preloader->requests)
            {
                delete[] preloader->requests;
                preloader->requests = 0;
                preloader->requests = 0;
            }

            preloader->func_001DD7B0();
        }

        g_field_context_ref->context->unk1c = 0;
        g_update_list->append_node(new (0) FieldShutdownSequence, -1);
        lib_object_detach_owner(this);
        func_001DD7B0();
        FlushCache(0);
    }
}

void FieldClass15AD20::func_001DDB30(void* arg)
{
    done = 1;
}

void FieldClass15ACF0::func_001DDB30(void* arg)
{
    stop_requested = 1;
}

FieldClass15ACF0::~FieldClass15ACF0()
{
}

/**
 * @brief Stop the field music unless it is already the battle's track or the flags keep it.
 * @param track Battle music track.
 * @param flags Battle flags.
 */
static inline void fade_field_music(s16 track, u32 flags)
{
    ResidentContextObject58* music = g_field_context_ref->context->unk58;

    if (music->unk1b4 != -1 && track != music->unk1b4 && !(flags & 0x200))
    {
        func_0027CB50(reinterpret_cast<FieldClass1557B0*>(music), -1, 180, 0);
    }
}

/**
 * @brief Set up a battle start: reset the field's effects, pick the battle resources and fade the field music.
 * @param position Unused.
 * @param id Battle id.
 * @param formation Enemy formation.
 * @param level Battle level.
 * @param flags Battle flags; bit 9 keeps the field music playing.
 */
FieldClass15ACF0::FieldClass15ACF0(const LibVector4* position, s32 id, u8 formation, s32 level, u32 flags)
{
    receiver.done = false;
    this->id = id;
    this->formation = formation;
    this->level = level;
    this->flags = flags;
    unk39_0 = false;
    stop_requested = false;
    resources_missing = false;
    buffers_created = false;
    transition = 0;
    resource_buffer = 0;
    step = 0;

    ResidentContext* context = g_field_context_ref->context;

    if (context->wait_skip_count < 5)
    {
        context->wait_skip_count = 5;
    }

    g_field_context_ref->context->unkdd.unk4 = 1;
    ResidentContextB0* info = &g_field_context_ref->context->unkb0;

    if (info->unk02 != -1)
    {
        reinterpret_cast<FieldClass1516A0*>(g_field_context_ref->context->unk38)->func_00217AD0(0, 0, 0);
    }

    s32 i;
    FieldClass1516A0* field = reinterpret_cast<FieldClass1516A0*>(g_field_context_ref->context->unk38);

    for (i = 0; i < 8; i++)
    {
        if (field->effects.objects[i])
        {
            field->effects.objects[i]->func_001DD7B0();
            field->effects.objects[i] = 0;
        }
    }

    if (field->unk5c4)
    {
        field->unk5c4->func_001DD7B0();
        field->unk5c4 = 0;
    }

    FieldClass150DB0* saved = new FieldClass150DB0;
    saved->context74 = g_field_context_ref->context->unk74;
    FieldBattleResourcePreloader* preloader =
        static_cast<FieldBattleResourcePreloader*>(g_field_context_ref->context->unk1c);

    if (!preloader)
    {
        resources_missing = true;
    }
    else
    {
        preloader->set_resource_selection(id, level, formation, preloader->unk7d5, preloader->include_optional_resource);

        if (preloader->current_request > 0 && !preloader->requests->buffer_address())
        {
            resources_missing = true;
        }
        else
        {
            receiver.done = true;
        }
    }

    func_0027C180(g_field_context_ref->context->unk58, 100.0f, 10.0f);
    s16 track = g_field_context_ref->context->unka8 == -1 ? 0x37 : g_field_context_ref->context->unka8;
    ResidentContextObject58* music = g_field_context_ref->context->unk58;

    switch (info->unk00)
    {
    case -2:
        fade_field_music(track, flags);
        music->unk1bc = -1;
        break;
    case -1:
        if (music->unk1b4 >= 0)
        {
            resident_sound_flush_command_18(g_sound);
        }

        music->unk1b8 = music->unk1b4;
        fade_field_music(track, flags);
        break;
    default:
        music->unk1bc = info->unk00;
        fade_field_music(track, flags);
        break;
    }
}
