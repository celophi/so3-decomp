#include "overlays/lib/palette_blend_channel.h"
#include "overlays/lib/skin_vu0.h"
#include "overlays/lib/texture_scroll_channel.h"
#include "include_asm.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/lib/entry_list.h"
#include "overlays/lib/renderer.h"
#include "overlays/lib/model_entries.h"
#include "main/resident_data.h"
#include "overlays/lib/model.h"
#include "overlays/lib/model_packet.h"
#include "overlays/lib/transform_owner_inlines.h"
#include "ee.h"
#include "clamp.h"
#include "gs.h"
#include "vu0.h"
#include "sdk/main/libkernl_00121940.h"
#include "sdk/main/libc_guess_00137290.h"
#include "overlays/lib/grid_emission.h"
#include "overlays/lib/grid_frame_vu0.h"
#include "overlays/lib/emission_vu0.h"
#include "overlays/lib/morph_vu0.h"
#include "overlays/lib/bounding_sphere_vu0.h"
#include "overlays/lib/matrix_vu0.h"
#include "main/object_list.h"
#include "overlays/lib/link_vu0.h"
#include "overlays/lib/particle_step_vu0.h"

#define LIB_PAYLOAD_BUFFER_EXTRA 0x80

/** Heap payload buffers come from when set; otherwise they're malloc'd. */
extern "C" void* D_001B65A8;

extern "C" u8 D_001B65A0;

/**
 * @brief Bind a child list to a model and add it to a display list.
 * @param list List to bind.
 * @param model Model the list's payloads are drawn by.
 * @param links Display list the list is added to.
 */
extern "C" void func_004AB360(LibClass177A20* list, LibModel* model, LibUpdateList* links);

/**
 * @brief Return the size of the payload a model draws.
 * @param model Model to measure.
 * @return Size in bytes.
 */
extern "C" u32 func_004D5F50(LibModel* model);

/**
 * @brief Build a packet set's payload in its buffer.
 * @param list List whose payload to build.
 * @param set Packet set.
 */
extern "C" void func_004AAFF0(LibClass177A20* list, s32 set);

/** @brief Destroy the list receiver and its sentinel. */
inline LibListReceiver::~LibListReceiver()
{
}

/**
 * @brief Return the entry's type code.
 * @return Zero for the base entry.
 */
s32 LibClass1779F0::func_slot14()
{
    return 0;
}

/**
 * @brief Add the entry to a model's child list, binding the list to the model first.
 * @param model Model whose children list to join.
 * @param links Display list passed on to the list's binding.
 */
void LibClass1779F0::attach(LibModel* model, LibUpdateList* links)
{
    LibClass177A20* children = &model->children;
    list = children;
    func_004AB360(children, model, links);
    children->append(this);
}

/** @brief Leave the list, then free the data unless it's borrowed. */
LibClass1779F0::~LibClass1779F0()
{
    if (list != 0)
    {
        list->unlink(this);
        list->release_model();
        list = 0;
    }

    if (!data_is_borrowed)
    {
        delete data;
    }
}

/** @brief Start unattached, with no data. */
LibClass1779F0::LibClass1779F0()
{
    data_is_borrowed = 0;
    data = 0;
    list = 0;
    listed = 1;
    unk18 = 1;
    unk19 = 0;
    unk0f = 0;
}

/**
 * @brief Report the list kind used when registration requests the default.
 * @return Eleven.
 */
s32 LibClass177A20::get_default_list_kind()
{
    return 11;
}

// TODO: The target's list walk isn't rotated (it jumps to the test first); this only matches with loop
// rotation off.
#pragma push
#pragma opt_rotateloops off

/**
 * @brief Test whether any entry in the list has type flag 0x40.
 * @param list Entry list.
 * @return 1 when one has.
 */
extern "C" s32 func_004A9000(LibClass177A20* list)
{
    LibListSentinel* node = list->sentinel.next;

    while (&list->sentinel != node)
    {
        if (static_cast<LibClass1779F0*>(node)->func_slot14() & 0x40)
        {
            return 1;
        }

        node = node->next;
    }

    return 0;
}
#pragma pop

/**
 * @brief Make the model draw one packet set's payload.
 * @param set Packet set to select; only set zero when the list has a single payload.
 * @return The previously selected set, or -1 when the set isn't available.
 */
s32 LibClass177A20::select_payload_set(s32 set)
{
    if (set && unk8d_0)
    {
        return -1;
    }

    s32 previous = payload_set;
    payload_set = set;
    model->select_payload(payloads[payload_set], payload_set);
    return previous;
}

// TODO: The target's list walk isn't rotated (it jumps to the test first); this only matches with loop
// rotation off.
#pragma push
#pragma opt_rotateloops off

/**
 * @brief Test whether any entry in the list is listed.
 * @return Nonzero when one is.
 */
u8 LibClass177A20::has_listed_entry()
{
    LibListSentinel* node = sentinel.next;

    while (&sentinel != node)
    {
        if (static_cast<LibClass1779F0*>(node)->listed)
        {
            return 1;
        }

        node = node->next;
    }

    return 0;
}
#pragma pop

/**
 * @brief Hand the list's payload to a model, in one packet set or both.
 * @param model Model to give the payload to.
 * @return Nonzero on success.
 */
s32 LibClass177A20::apply_payload(LibModel* model)
{
    if (unk8d_0)
    {
        if (payload_buffers[0] == 0)
        {
            return 0;
        }

        model->load_payload(payloads[0], 0);
    }
    else
    {
        if (payload_buffers[0] == 0 || payload_buffers[1] == 0)
        {
            return 0;
        }

        for (s32 set = 0; set < LIB_MODEL_PACKET_SET_COUNT; set++)
        {
            model->load_payload(payloads[set], set);
        }
    }

    return 1;
}

/** @brief Queue the list for deferred destruction. */
void LibClass177A20::destroy()
{
    resident_enqueue_object(g_resident_release_queues, static_cast<LibListObject*>(this));
}

/**
 * @brief Complete the queued DMA transfer; the list does nothing.
 * @param channel DMA channel number.
 */
void LibClass177A20::complete_dma(u32 channel)
{
}

/**
 * @brief Start the queued DMA transfer; the list does nothing.
 * @param channel DMA channel number.
 */
void LibClass177A20::submit_dma(u32 channel)
{
}

/** Skinning record of a LibClass177A80 output: per-vertex kinds, then the bone and weight arrays at offsets. */
struct LibSkinRecord
{
    u8 unk00[6];
    u8 single_bone;
    u8 unk07;
    u32 bone_offset;
    u32 weight_offset;
    u8 kinds[1];
};

/**
 * @brief Skin the output's vertices on VU0, each by one to four weighted bones.
 *
 * The microprogram for each vertex runs while the next one loads, and the previous vertex's result is stored then.
 * @param output Output whose positions and values change.
 * @param index Record index.
 */
void LibClass177A80::func_slot10(LibEntryOutput* output, s32 index)
{
    LibSkinRecord* record;
    u8* kinds;
    u8* bones;
    LibVector4* vectors;
    u32* weights;
    LibClass173490Entry* values;
    s32 count;

    record = static_cast<LibSkinRecord*>(output->records[index]);
    vectors = output->vectors;
    values = output->values;
    count = output->count;
    weights = reinterpret_cast<u32*>(reinterpret_cast<u8*>(record) + record->weight_offset);
    kinds = record->kinds;
    bones = reinterpret_cast<u8*>(record) + record->bone_offset;

    if (record->single_bone)
    {
        u32 bone = *bones++;
        vu0_skin_vertex_load_position(vectors);
        vu0_skin_vertex_load_value(values);
        vu0_skin_vertex_set_bone(bone);
        vu0_skin_vertex_run_one_after_two_nops();
        // TODO: The game reads the first kind here although nothing uses it.
        u8 kind = *kinds++;
        bone = *bones++;

        s32 i = 1;
        unsigned __int128 value;

        while (i < count)
        {
            vu0_skin_vertex_wait_set_bone(bone);
            vu0_skin_vertex_load_next_value(values);
            vu0_skin_vertex_load_next_position(vectors);
            value = vu0_skin_vertex_read_value();
            vu0_skin_vertex_store_position(vectors);
            i++;
            vu0_skin_vertex_run_one();
            *reinterpret_cast<unsigned __int128*>(values) = value;
            vectors++;
            bone = *bones++;
            values++;
        }

        value = vu0_skin_vertex_read_value();
        vu0_skin_vertex_store_position(vectors);
        *reinterpret_cast<unsigned __int128*>(values) = value;
        return;
    }

    u32 kind = *kinds++;
    u32 bone = *bones++;

    switch (kind)
    {
        default:
            vu0_skin_vertex_start_four(vectors, values, weights, bone, bones);
            weights += 4;
            bones += 3;
            break;
        case 2:
            vu0_skin_vertex_start_three(vectors, values, weights, bone, bones);
            weights += 3;
            bones += 2;
            break;
        case 1:
            vu0_skin_vertex_start_two(vectors, values, weights, bone, bones);
            weights += 2;
            bones += 1;
            break;
        case 0:
            vu0_skin_vertex_load_position(vectors);
            vu0_skin_vertex_load_value(values);
            vu0_skin_vertex_set_bone(bone);
            weights++;
            vu0_skin_vertex_run_one_after_nop();
            break;
    }

    kind = *kinds++;
    bone = *bones++;

    s32 i = 1;
    unsigned __int128 value;

    while (i < count)
    {
        switch (kind)
        {
            default:
                value = vu0_skin_vertex_restart_four(bone, vectors, values, weights, bones);
                *reinterpret_cast<unsigned __int128*>(values) = value;
                vectors++;
                values++;
                weights += 4;
                i++;
                bones += 3;
                break;
            case 2:
                value = vu0_skin_vertex_restart_three(bone, vectors, values, weights, bones);
                *reinterpret_cast<unsigned __int128*>(values) = value;
                vectors++;
                values++;
                weights += 3;
                i++;
                bones += 2;
                break;
            case 1:
                value = vu0_skin_vertex_restart_two(bone, vectors, values, weights, bones);
                *reinterpret_cast<unsigned __int128*>(values) = value;
                vectors++;
                values++;
                weights += 2;
                i++;
                bones += 1;
                break;
            case 0:
                vu0_skin_vertex_wait_set_bone(bone);
                vu0_skin_vertex_load_next_value(values);
                weights++;
                vu0_skin_vertex_load_next_position(vectors);
                i++;
                value = vu0_skin_vertex_read_value();
                vu0_skin_vertex_store_position(vectors);
                vu0_skin_vertex_run_one_after_nop();
                *reinterpret_cast<unsigned __int128*>(values) = value;
                vectors++;
                values++;
                break;
        }

        kind = *kinds++;
        bone = *bones++;
    }

    value = vu0_skin_vertex_read_value();
    vu0_skin_vertex_store_position(vectors);
    *reinterpret_cast<unsigned __int128*>(values) = value;
}

/** One vertex change of a morph record: two deltas, the second's w holding the vertex index. */
struct LibMorphRecordEntry
{
    LibVector4 delta;
    float delta2[3];
    s32 vertex;
};

/** Morph record: entry count, byte size to the next record, then the entries. */
struct LibMorphRecord
{
    s32 count;
    u8 unk04[4];
    s32 size;
    u8 unk0c[4];
    LibMorphRecordEntry entries[1];
};

/**
 * @brief Run the morph microprogram on each vertex of the current record, writing the outputs' vectors and values
 *        in place, then step to the next record. The loop overlaps each vertex's load with the previous one's result.
 * @param output Output to update.
 * @param index Bit index; unused.
 */
void LibClass1789C0::func_slot10(LibEntryOutput* output, s32 index)
{
    LibMorphRecord* record = (LibMorphRecord*)cursor;
    LibMorphRecordEntry* entry = record->entries;
    LibVector4* vectors = output->vectors;
    ee_prefetch(entry);
    LibClass173490Entry* values = output->values;
    vu0_morph_load_weights(&clamped_weight);
    s32 vertex = entry->vertex;
    LibVector4* vector = &vectors[vertex];
    LibClass173490Entry* value = &values[vertex];
    vu0_morph_load(vector, value, entry);
    vu0_morph_start_after_load();
    s32 count = ((LibMorphRecord*)cursor)->count;

    if (count == 1)
    {
        vu0_morph_wait();
        vu0_morph_start_after_load();
        vu0_morph_store(vector, value);
        cursor += ((LibMorphRecord*)cursor)->size;
        return;
    }

    entry++;
    vertex = entry->vertex;
    LibVector4* next_vector = &vectors[vertex];
    LibClass173490Entry* next_value = &values[vertex];
    LibVector4* last_vector;
    LibClass173490Entry* last_value;
    s32 i = 1;
    vu0_morph_load(next_vector, next_value, entry);
    i++;
    vu0_morph_start();

    while (i < count)
    {
        entry++;
        last_value = next_value;
        last_vector = next_vector;
        vertex = entry->vertex;
        ee_prefetch_ahead(entry);
        next_vector = &vectors[vertex];
        next_value = &values[vertex];
        vu0_morph_load(next_vector, next_value, entry);
        i++;
        vu0_morph_store(vector, value);
        vector = last_vector;
        value = last_value;
        vu0_morph_start();
    }

    vu0_morph_store(vector, value);

    if (count > 1)
    {
        vu0_morph_start();
        vu0_morph_store(next_vector, next_value);
    }

    cursor += ((LibMorphRecord*)cursor)->size;
}

/**
 * @brief Build a payload set's DMA chain from the model's parts.
 * @param list List whose current payload set to build.
 * @param count Child slots per part.
 */
extern "C" void func_004AA420(LibClass177A20* list, s32 count);

/**
 * @brief Build the bone matrices into the next of the two uncached matrix buffers.
 * @param object Skin entry.
 * @param root Model transform the bones are relative to.
 */
extern "C" void func_004ABAC0(LibClass177A80* object, LibTransform* root);

extern "C" u8 D_001B65A4;

// TODO: D_001B664C is the LibClass1791E0 defined in text_004DD440.cpp; this is the part of it read here.
struct LibFrameParityView
{
    u8 unk00[0x14];
    s32 parity;
};

extern "C" LibFrameParityView* D_001B664C;

/**
 * @brief Test whether a child list is listed and has data to contribute.
 * @param child Child list.
 * @return True when it does.
 */
static inline bool lib_payload_child_active(LibClass1779F0* child)
{
    return child->listed && child->unk18;
}

/**
 * @brief Allocate a packet set's payload buffer for the model's payload, then build the payload in it.
 * @param list List to allocate for.
 * @param set Packet set; set one is skipped when the list has a single payload.
 */
static inline void lib_payload_list_allocate(LibClass177A20* list, s32 set)
{
    // TODO: LibClass177A20::update inlines allocate_payload, which is defined after it; this is the same body.
    if (list->unk8d_0 && set == 1)
    {
        return;
    }

    if (D_001B65A8 != 0)
    {
        if (list->payload_buffers[set] != 0)
        {
            resident_heap_release(list->payload_buffers[set]);
        }

        list->payload_buffers[set] = resident_heap_allocate(D_001B65A8, func_004D5F50(list->model) + LIB_PAYLOAD_BUFFER_EXTRA);
    }
    else
    {
        free_guess(list->payload_buffers[set]);
        list->payload_buffers[set] = malloc_guess(func_004D5F50(list->model) + LIB_PAYLOAD_BUFFER_EXTRA);
    }

    if (list->payload_buffers[set] != 0)
    {
        FlushCache(0);
        func_004AAFF0(list, set);
    }
}

/**
 * @brief Clear every word of a bitset.
 * @param bits Bitset to clear.
 */
static inline void lib_bitset_clear(LibResourceBitset* bits)
{
    s32 words = bits->word_count;

    for (s32 i = 0; i < words; i++)
    {
        bits->words[i] = 0;
    }
}

/**
 * @brief Copy a bitset's words over another's.
 * @param bits Bitset to overwrite.
 * @param other Bitset to copy.
 */
static inline void lib_bitset_copy(LibResourceBitset* bits, const LibResourceBitset* other)
{
    s32 words = bits->word_count;

    for (s32 i = 0; i < words; i++)
    {
        bits->words[i] = other->words[i];
    }
}

/**
 * @brief Compare two bitsets.
 * @param bits First bitset.
 * @param other Second bitset.
 * @return Whether their sizes or any word differ.
 */
static inline bool lib_bitset_differs(const LibResourceBitset* bits, const LibResourceBitset* other)
{
    s32 words = bits->word_count;

    if (words != other->word_count)
    {
        return true;
    }

    s32 count = other->word_count;
    words = words < count ? words : count;

    for (s32 i = 0; i < words; i++)
    {
        if (bits->words[i] != other->words[i])
        {
            return true;
        }
    }

    return false;
}

/** @brief Wait for the VIF0 channel object, queue it on channel 0 again and wait once more. */
static inline void lib_payload_list_finish(void)
{
    func_004D99B0(D_001B65FC);
    func_004D9AB0(D_001B65FC, 0);
    func_004D99B0(D_001B65FC);
}

/**
 * @brief Run the list's entries on the model's vertices: collect the active entries and the vertex-stream bits they
 *        touch, rebuild the payload's DMA chain when those changed, then send the chain batch by batch through the
 *        scratchpad ring (channel 9 in, channel 8 out) while the entries fill each batch.
 */
void LibClass177A20::update()
{
    // TODO: plain locals stay in registers; the target keeps the next record's address and tag in memory.
    volatile u32 address;
    volatile u32 tag;
    LibClass1779F0* entries[16];
    LibClass177A80* skin = reinterpret_cast<LibClass177A80*>(model->unk638);

    if (skin != 0 && !lib_payload_child_active(skin))
    {
        if (!(model->draw_flags & 0x59) || unk88 == 2)
        {
            func_004ABAC0(skin, model);
        }
    }

    if (!model->has_packet())
    {
        return;
    }

    if (unk88 == 1)
    {
        return;
    }

    if (D_001B65A4)
    {
        return;
    }

    if (unk88 != 2 && (model->draw_flags & 0x59))
    {
        unk8d_3 = 1;
        return;
    }

    if (unk5c == 0)
    {
        return;
    }

    u32 changed = 0;
    LibListSentinel* node = sentinel.next;
    s32 count = 0;
    bool merged = false;

    lib_bitset_clear(&unk40);

    D_001B660C->wait_idle();

    while (!at_list_end(&sentinel, node))
    {
        entries[count] = static_cast<LibClass1779F0*>(node);
        LibClass1779F0* entry = static_cast<LibClass1779F0*>(node);
        node = node->next;

        if (!lib_payload_child_active(entry))
        {
            continue;
        }

        changed |= entry->func_slot14();

        if (!entry->func_slot1C(model))
        {
            continue;
        }

        u8 all = entry->unk19;
        merged = merged | all;

        if (!all && !merged)
        {
            LibResourceBitset* source = &entry->bits;
            s32 words = unk40.word_count;

            for (s32 i = 0; i < words; i++)
            {
                unk40.set_word_bits(i, source->get_word(i));
            }
        }

        count++;

        if (count >= 16)
        {
            return;
        }
    }

    if (!changed)
    {
        unk8d_3 = 0;
        return;
    }

    func_004D9AB0(D_001B65FC, 1);

    if (unk8d_0)
    {
        // TODO: the target re-reads the flag through a kept pointer on every pass.
        volatile u8* pending = &model->unk63;

        while (*pending && !model->unk62)
        {
        }
    }

    if (payload_buffers[payload_set] == 0)
    {
        lib_payload_list_allocate(this, payload_set);

        if (payload_buffers[payload_set] == 0)
        {
            lib_payload_list_finish();
            return;
        }
    }
    else if (unk89)
    {
        s32 parity = D_001B664C->parity;

        if (parity == 1)
        {
            switch (unk89)
            {
            case 1:
            {
                u32 other = payload_set ^ 1;
                model->select_payload(payloads[other], other);
                lib_payload_list_finish();
                return;
            }
            case 2:
                model->select_payload(payloads[payload_set], payload_set);
                break;
            }
        }
        else
        {
            model->unk5a1 = 1;
        }

        if (unk89 - 1 != parity)
        {
            lib_payload_list_finish();
            return;
        }
    }
    else
    {
        model->select_payload(payloads[payload_set], payload_set);
    }

    if (reinterpret_cast<u32>(unk58) != changed || unk8d_1 || (merged && !unk8d_2) ||
        (!merged && lib_bitset_differs(&unk2c, &unk40)))
    {
        unk8c = 3;
        unk58 = reinterpret_cast<void*>(changed);
        unk8d_1 = 0;
        unk8d_2 = merged;

        lib_bitset_copy(&unk2c, &unk40);
    }

    if (unk8c)
    {
        func_004AA420(this, count);
    }

    if (unk84 > 0)
    {
        unk86 = 0;
        D_001B6604->stop();
        D_001B6608->wait_idle();
        func_004D99B0(D_001B65FC);
        D_001B6608->stop();
        *D9_SADR = reinterpret_cast<u32*>((&unk68)[payload_set])[2];
        *D9_QWC = 0;
        *D8_QWC = 0;
        *D9_TADR = reinterpret_cast<u32*>((&unk68)[payload_set])[1];
        *D_STAT = D_STAT_CIS9;
        *D9_CHCR = DMA_CHCR_START | DMA_CHCR_MODE_CHAIN | DMA_CHCR_DIR_FROM_MEMORY;
        s32 record = 0;
        s32 buffer = 0;
        resident_dma_queue_wait(D_001B660C, 0);
        s32 batches = unk84;

        for (s32 batch = 0; batch < batches; batch++)
        {
            u32* table = reinterpret_cast<u32*>((&unk68)[payload_set]);
            s32 records = reinterpret_cast<s32*>(table)[batch * 4];
            unk86++;

            if (batch + 1 < unk84)
            {
                u32* next = &reinterpret_cast<u32*>((&unk68)[payload_set])[unk86 * 4];
                address = next[2];
                tag = next[1];

                while (!(*D_STAT & D_STAT_CIS9))
                {
                }

                *D9_SADR = address;
                *D9_TADR = tag;
                *D_STAT = D_STAT_CIS9;
                *D9_CHCR = DMA_CHCR_START | DMA_CHCR_MODE_CHAIN | DMA_CHCR_DIR_FROM_MEMORY;
            }
            else
            {
                while (!(*D_STAT & D_STAT_CIS9))
                {
                }
            }

            for (s32 i = 0; i < count; i++)
            {
                LibClass1779F0* entry = entries[i];
                u8 all = entry->unk19;

                for (s32 j = 0; j < records; j++)
                {
                    s32 index = record + j;
                    LibEntryOutput* output = reinterpret_cast<LibEntryOutput*>(reinterpret_cast<u8*>(unk70) + index * 0x58);

                    if (output->count == 0)
                    {
                        continue;
                    }

                    if (!all && !((entry->bits.words[(u32)index >> 5] >> (index & 0x1F)) & 1))
                    {
                        continue;
                    }

                    entry->func_slot10(output, i);
                }
            }

            u32 scratch = buffer * 0x14D0 + 0x70000180;

            if (batch > 0)
            {
                while (!(*D_STAT & D_STAT_CIS8))
                {
                }
            }

            *D8_SADR = scratch;
            record += records;
            *D_STAT = D_STAT_CIS8;
            *D8_CHCR = DMA_CHCR_START | DMA_CHCR_MODE_CHAIN | DMA_CHCR_DIR_FROM_MEMORY;
            buffer++;

            if (buffer > 2)
            {
                buffer = 0;
            }
        }
    }

    func_004D9AB0(D_001B65FC, 0);

    if (!unk8d_0)
    {
        payload_set ^= 1;
    }

    unk8d_3 = 0;
    EnableDmac(D_001B6608->channel);
    EnableDmac(D_001B6604->channel);
    func_004D99B0(D_001B65FC);
}

/**
 * @brief Test whether the model's draw packet has been built; the base has none.
 * @return Zero.
 */
s32 LibModelBase::has_packet()
{
    return 0;
}

/** Part record of a model resource's second record list: vertex count and the offsets of its five streams. */
struct LibPayloadPartRecord
{
    u8 unk00[0x16];
    s16 vertex_count;
    u16 first_offset;
    u16 second_offset;
    u16 third_offset;
    u16 fourth_offset;
    u16 fifth_offset;
    s16 fifth_size;
};

/** One batch of a payload set's DMA chain. */
struct LibPayloadBatch
{
    s32 count;
    u32 tags;
    u32 address;
    u32 children;
};

/** Per-part payload layout: the vertex count, the five stream addresses and each child's stream. */
struct LibPayloadEntry
{
    s32 count;
    u32 streams[5];
    s32 children[16];
};

/** DMA tag pair in a quadword; only the low word is written. */
struct LibPayloadReference
{
    u64 tag;
    u64 unk08;
};

/**
 * @brief Build a payload set's DMA chain from the model's parts: per part, CNT/REF tag pairs for each enabled vertex
 *        stream and the children's streams, split into batches that fit the scratchpad ring.
 * @param list List whose current payload set to build.
 * @param count Child slots per part.
 */
extern "C" void func_004AA420(LibClass177A20* list, s32 count)
{
    u32 length;
    void* records[16];
    s32 sizes[16];
    LibPayloadReference references[64];
    LibResourceBuffer* resource = list->model->resource;
    s32 parts = reinterpret_cast<LibMeshHeader*>(lib_resource_payload(resource))->part_count;
    u32 flags = reinterpret_cast<u32>(list->unk58);
    func_004D5BB0(resource);
    func_004D5C10(resource);

    if (!list->payload_set)
    {
        list->unk8c &= ~1;
    }
    else
    {
        list->unk8c &= ~2;
    }

    if (list->unk8d_0)
    {
        list->unk8c = 0;
    }

    s32 batch_count = 0;
    list->unk84 = -1;
    s32 first = 0;
    LibPayloadReference* reference;
    s32 ring;
    u32 address;
    u64* tags = reinterpret_cast<u64*>((reinterpret_cast<u32>((&list->unk5c)[list->payload_set]) + 0x40) | 0x30000000);
    reference = references;
    ring = 0;
    address = 0x70000180;
    s32 used = 0x4000;
    u8* data;
    LibPayloadPartRecord* part;
    s32 vertex_count;
    s32 fifth_count;
    s32 size;

    for (s32 i = 0; i <= parts; i++)
    {
        if (!list->unk8d_2 && i < parts && !((list->unk40.words[(u32)i >> 5] >> (i & 31)) & 1))
        {
            static_cast<LibPayloadEntry*>(list->unk70)[i].count = 0;
            batch_count++;
            func_004D5A90(resource);
            func_004D5AC0(resource);

            if (flags & 0x20)
            {
                for (s32 k = 0; k < count; k++)
                {
                    static_cast<LibPayloadEntry*>(list->unk70)[i].children[k] = 0;
                }
            }

            continue;
        }

        if (i < parts)
        {
            part = static_cast<LibPayloadPartRecord*>(func_004D5A90(resource));
            data = static_cast<u8*>(func_004D5AC0(resource));
            vertex_count = part->vertex_count;
            size = 0;

            if (flags & 1)
            {
                size += (vertex_count + 1) * 16;
            }

            if (flags & 2)
            {
                size += (vertex_count + 1) * 16;
            }

            if (flags & 8)
            {
                size += ((vertex_count * 4 + 15) & ~15) + 16;
            }

            if (flags & 4)
            {
                size += ((vertex_count * 4 + 15) & ~15) + 16;
            }

            if (flags & 0x10)
            {
                fifth_count = (part->fifth_size + 15) / 16;
                size += fifth_count * 16 + 16;
            }

            if (flags & 0x20)
            {
                LibClass1779F0* child = static_cast<LibClass1779F0*>(list->sentinel.next);
                s32 k = 0;

                for (; !at_list_end(&list->sentinel, child); child = static_cast<LibClass1779F0*>(child->next))
                {
                    if (lib_payload_child_active(child))
                    {
                        if (child->func_slot14() & 0x20)
                        {
                            length = part->vertex_count;
                            void* record = child->read_record(i, &length);
                            records[k] = record;

                            if (record)
                            {
                                length = (length + 15) & ~15;
                                size += length;
                                sizes[k] = length;
                            }
                        }
                        else
                        {
                            records[k] = 0;
                        }

                        k++;
                    }
                }
            }
        }

        if (!(!(used + size >= 0x14C0) && !(i == parts)))
        {
            u32 next = address + 16;

            if (list->unk84 >= 0)
            {
                tags[0] = 0x10000001;
                tags[2] = 0x70000000;
                tags += 4;

                if (flags & 0x20)
                {
                    static_cast<LibPayloadBatch*>((&list->unk68)[list->payload_set])[list->unk84].children = next;

                    for (LibPayloadReference* copy = references; reference != copy; copy++)
                    {
                        *reinterpret_cast<unsigned __int128*>(tags) = *reinterpret_cast<unsigned __int128*>(copy);
                        tags += 2;
                    }

                    *tags = 0x70000000;
                    tags += 2;
                }
                else
                {
                    static_cast<LibPayloadBatch*>((&list->unk68)[list->payload_set])[list->unk84].children = 0;
                    *tags = 0x70000000;
                    tags += 2;
                }

                static_cast<LibPayloadBatch*>((&list->unk68)[list->payload_set])[list->unk84].count = batch_count;
            }

            reference = references;

            if (list->unk84 >= 0)
            {
                batch_count = 0;
            }

            list->unk84++;
            address = ring * 0x14D0 + 0x70000180;

            if (++ring > 2)
            {
                ring = 0;
            }

            static_cast<LibPayloadBatch*>((&list->unk68)[list->payload_set])[list->unk84].tags =
                reinterpret_cast<u32>(tags) & 0x0FFFFFFF;
            used = 0;
            static_cast<LibPayloadBatch*>((&list->unk68)[list->payload_set])[list->unk84].address = address;

            for (; first < i; first++)
            {
                for (s32 k = 0; k < count; k++)
                {
                    s32 qwords = static_cast<LibPayloadEntry*>(list->unk70)[first].children[k];

                    if (qwords)
                    {
                        static_cast<LibPayloadEntry*>(list->unk70)[first].children[k] = next;
                        next += qwords * 16;
                    }
                }
            }

            first = i;
        }

        if (i == parts)
        {
            break;
        }

        used += size;
        batch_count++;
        static_cast<LibPayloadEntry*>(list->unk70)[i].count = part->vertex_count;

        if (flags & 1)
        {
            u32 offset = part->first_offset;
            tags[0] = 0x10000001;
            tags[2] = (s64)vertex_count | 0x10000000 | (u64)(u32)(data + offset) << 32;
            address += 16;
            static_cast<LibPayloadEntry*>(list->unk70)[i].streams[0] = address;
            tags[4] = (s64)vertex_count | 0x30000000 | (u64)(u32)(reinterpret_cast<u8*>(part) + offset) << 32;
            tags += 6;
            address += vertex_count * 16;
        }
        else
        {
            static_cast<LibPayloadEntry*>(list->unk70)[i].streams[0] = 0;
        }

        if (flags & 2)
        {
            u32 offset = part->second_offset;
            tags[0] = 0x10000001;
            tags[2] = (s64)vertex_count | 0x10000000 | (u64)(u32)(data + offset) << 32;
            address += 16;
            static_cast<LibPayloadEntry*>(list->unk70)[i].streams[1] = address;
            tags[4] = (s64)vertex_count | 0x30000000 | (u64)(u32)(reinterpret_cast<u8*>(part) + offset) << 32;
            tags += 6;
            address += vertex_count * 16;
        }
        else
        {
            static_cast<LibPayloadEntry*>(list->unk70)[i].streams[1] = 0;
        }

        if (flags & 8)
        {
            u32 offset = part->third_offset;
            tags[0] = 0x10000001;
            s32 qwords = (vertex_count + 3) / 4;
            tags[2] = (s64)qwords | 0x10000000 | (u64)(u32)(data + offset) << 32;
            address += 16;
            static_cast<LibPayloadEntry*>(list->unk70)[i].streams[2] = address;
            tags[4] = (s64)qwords | 0x30000000 | (u64)(u32)(reinterpret_cast<u8*>(part) + offset) << 32;
            tags += 6;
            address += qwords * 16;
        }
        else
        {
            static_cast<LibPayloadEntry*>(list->unk70)[i].streams[2] = 0;
        }

        if (flags & 4)
        {
            u32 offset = part->fourth_offset;
            tags[0] = 0x10000001;
            s32 qwords = (vertex_count + 3) / 4;
            tags[2] = (s64)qwords | 0x10000000 | (u64)(u32)(data + offset) << 32;
            address += 16;
            static_cast<LibPayloadEntry*>(list->unk70)[i].streams[3] = address;
            tags[4] = (s64)qwords | 0x30000000 | (u64)(u32)(reinterpret_cast<u8*>(part) + offset) << 32;
            tags += 6;
            address += qwords * 16;
        }
        else
        {
            static_cast<LibPayloadEntry*>(list->unk70)[i].streams[3] = 0;
        }

        if (flags & 0x10)
        {
            u32 offset = part->fifth_offset;
            tags[0] = 0x10000001;
            tags[2] = (s64)fifth_count | 0x10000000 | (u64)(u32)(data + offset) << 32;
            address += 16;
            static_cast<LibPayloadEntry*>(list->unk70)[i].streams[4] = address;
            tags[4] = (s64)fifth_count | 0x30000000 | (u64)(u32)(reinterpret_cast<u8*>(part) + offset) << 32;
            tags += 6;
            address += fifth_count * 16;
        }
        else
        {
            static_cast<LibPayloadEntry*>(list->unk70)[i].streams[4] = 0;
        }

        if (flags & 0x20)
        {
            for (s32 k = 0; k < count; k++)
            {
                void* record = records[k];

                if (record)
                {
                    s32 qwords = sizes[k] / 16;
                    reference->tag = (s64)qwords | 0x30000000 | (u64)(u32)record << 32;
                    reference++;
                    static_cast<LibPayloadEntry*>(list->unk70)[i].children[k] = qwords;
                }
                else
                {
                    static_cast<LibPayloadEntry*>(list->unk70)[i].children[k] = 0;
                }
            }
        }
    }
}

/**
 * @brief Build a packet set's payload in its buffer: align the buffer to 128 bytes, copy the model's resource payload
 *        into it through the uncached segment, then hand it to the model.
 * @param list List whose payload to build.
 * @param set Packet set.
 */
extern "C" void func_004AAFF0(LibClass177A20* list, s32 set)
{
    list->payloads[set] = reinterpret_cast<void*>((reinterpret_cast<u32>(list->payload_buffers[set]) + 127) & ~127);
    const unsigned __int128* source = reinterpret_cast<const unsigned __int128*>(
        list->model->resource != 0 ? func_004D5B50(list->model->resource) : 0);
    unsigned __int128* dest = reinterpret_cast<unsigned __int128*>(reinterpret_cast<u32>(list->payloads[set]) | EE_UNCACHED_ACCELERATED);
    s32 size = func_004D5F50(list->model);
    s32 blocks = size / 128;

    for (s32 i = 0; i < blocks; i++)
    {
        dest[0] = source[0];
        dest[1] = source[1];
        dest[2] = source[2];
        dest[3] = source[3];
        dest[4] = source[4];
        dest[5] = source[5];
        dest[6] = source[6];
        dest[7] = source[7];
        source += 8;
        dest += 8;
    }

    s32 rest = (size - blocks * 128) / 16;

    for (s32 i = 0; i < rest; i++)
    {
        *dest++ = *source++;
    }

    list->model->load_payload(list->payloads[set], set);
    list->model->select_payload(list->payloads[set], set);
}

/**
 * @brief Allocate a packet set's payload buffer for the model's payload, then build the payload in it.
 * @param set Packet set; set one is skipped when the list has a single payload.
 */
void LibClass177A20::allocate_payload(s32 set)
{
    if (unk8d_0 && set == 1)
    {
        return;
    }

    if (D_001B65A8 != 0)
    {
        if (payload_buffers[set] != 0)
        {
            resident_heap_release(payload_buffers[set]);
        }

        payload_buffers[set] = resident_heap_allocate(D_001B65A8, func_004D5F50(model) + LIB_PAYLOAD_BUFFER_EXTRA);
    }
    else
    {
        free_guess(payload_buffers[set]);
        payload_buffers[set] = malloc_guess(func_004D5F50(model) + LIB_PAYLOAD_BUFFER_EXTRA);
    }

    if (payload_buffers[set] != 0)
    {
        FlushCache(0);
        func_004AAFF0(this, set);
    }
}

/** @brief Once the list is empty, detach it, clear the model's payload and free the payload buffers. */
void LibClass177A20::release_model()
{
    if (model != 0 && node_count == 0)
    {
        detach_owner();
        model->clear_payload();
        model = 0;
        delete unk5c;
        delete unk60;
        delete unk68;
        delete unk6c;
        delete unk70;
        unk5c = 0;
        unk60 = 0;
        unk68 = 0;
        unk6c = 0;
        unk70 = 0;
    }
}

/**
 * @brief Attach a list to a model: add it to the links, size its two bitsets to the model's parts (clearing the
 *        first), and allocate its five per-part buffers, all or none.
 * @param list List with no model yet.
 * @param model Model to attach.
 * @param links List to add the list to.
 */
extern "C" void func_004AB360(LibClass177A20* list, LibModel* model, LibUpdateList* links)
{
    if (list->model)
    {
        return;
    }

    links->append_node(static_cast<LibListObject*>(list), LibUpdateList::DEFAULT_NODE_KIND);
    list->model = model;
    u32 count = reinterpret_cast<LibMeshHeader*>(lib_resource_active_payload(list->model->resource))->part_count;

    if (!list->unk2c.words_are_borrowed)
    {
        delete[] list->unk2c.words;
    }

    list->unk2c.bit_count = count;
    s32 words = (count + 31) / 32;
    list->unk2c.word_count = words;
    list->unk2c.words = new (0) u32[list->unk2c.word_count];
    list->unk2c.words_are_borrowed = 0;

    s32 word_count = list->unk2c.word_count;

    for (s32 i = 0; i < word_count; i++)
    {
        list->unk2c.words[i] = 0;
    }

    if (!list->unk40.words_are_borrowed)
    {
        delete[] list->unk40.words;
    }

    list->unk40.bit_count = count;
    list->unk40.word_count = words;
    list->unk40.words = new (0) u32[list->unk40.word_count];
    list->unk40.words_are_borrowed = 0;
    delete list->unk5c;
    delete list->unk60;
    delete list->unk68;
    delete list->unk6c;
    delete list->unk70;

    if (D_001B65A8)
    {
        u32 size = (count * 0x10 + 0x10 + count * 2) * 0x10;
        list->unk5c = resident_heap_allocate(D_001B65A8, size);
        list->unk60 = resident_heap_allocate(D_001B65A8, size);
        size = (count + 2) * 0x10;
        list->unk68 = resident_heap_allocate(D_001B65A8, size);
        list->unk6c = resident_heap_allocate(D_001B65A8, size);
        list->unk70 = resident_heap_allocate(D_001B65A8, (count + 1) * 0x58);
    }
    else
    {
        u32 size = (count * 0x10 + 0x10 + count * 2) * 0x10;
        list->unk5c = malloc_guess(size);
        list->unk60 = malloc_guess(size);
        size = (count + 2) * 0x10;
        list->unk68 = malloc_guess(size);
        list->unk6c = malloc_guess(size);
        list->unk70 = malloc_guess((count + 1) * 0x58);
    }

    FlushCache(0);

    if (!list->unk5c || !list->unk60 || !list->unk68 || !list->unk6c || !list->unk70)
    {
        delete list->unk5c;
        delete list->unk60;
        delete list->unk68;
        delete list->unk6c;
        delete list->unk70;
        list->unk5c = 0;
        list->unk60 = 0;
        list->unk68 = 0;
        list->unk6c = 0;
        list->unk70 = 0;
        return;
    }
}

/** @brief Release the model and the payload buffers, then destroy the list. */
LibClass177A20::~LibClass177A20()
{
    if (model != 0)
    {
        release_model();
    }

    resident_queue_allocation_release(g_resident_release_queues, payload_buffers[0]);
    payload_buffers[0] = 0;
    resident_queue_allocation_release(g_resident_release_queues, payload_buffers[1]);
    payload_buffers[1] = 0;
    delete unk70;
    unk70 = 0;
    delete unk5c;
    unk5c = 0;
    delete unk60;
    unk60 = 0;
    delete unk68;
    unk68 = 0;
    delete unk6c;
    unk6c = 0;
}

/** @brief Initialize the list. */
LibClass177A20::LibClass177A20()
{
    model = 0;
    payload_buffers[0] = 0;
    payload_buffers[1] = 0;
    unk58 = 0;
    unk5c = 0;
    unk60 = 0;
    unk68 = 0;
    unk6c = 0;
    unk70 = 0;
    unk84 = 0;
    unk8d_1 = 1;
    unk8c = 0;
    unk8d_0 = D_001B65A0;
    unk89 = 0;
    payload_set = 0;
    unk88 = 0;
    // TODO: The game masks one zero for both of these bits, as if they came from the same variable; I don't
    // know what it was.
    u8 off = 0;
    unk8d_2 = off;
    unk8d_3 = off;
}
