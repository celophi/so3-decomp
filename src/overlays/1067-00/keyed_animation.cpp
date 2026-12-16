#include "include_asm.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/1067-00/character_actor.h"
#include "main/resident_data.h"
#include "overlays/lib/animation_channels.h"
#include "vu0.h"
#include "overlays/1067-00/keyed_animation.h"

extern "C" const char D_31A7D8[] = "Bip01";

/** @brief Clear the animation pointers, flag bit 1 at offset 0x66 and the list owner. */
void FieldClass150280::func_001E7560()
{
    unk14 = 0;
    unk18 = 0;
    flags.bit1 = 0;
    owner = 0;
}

/**
 * @brief Move the loaded animation to its last frame and reset the attached Lib vector state.
 */
void FieldClass150280::func_001E7590()
{
    if (unk14)
    {
        unk2c = unk14->unk64 - 1.0f;
        lib_animation_apply_frame(unk14, unk2c, 0);
        LibAnimationTarget* state = unk18;
        state->has_translation = 0;
        state->has_orientation = 0;
        state->has_scale = 0;
        clear_vector(&state->translation_delta);
        state->translation_delta.w = 1.0f;
        clear_vector(&state->orientation_delta);
        state->orientation_delta.w = 1.0f;
        clear_vector(&state->scale_delta);
        state->scale_delta.w = 1.0f;
        LibVector4 origin;
        origin.x = 0.0f;
        origin.y = 0.0f;
        origin.z = 0.0f;
        origin.w = 1.0f;
        copy_vector(&unk18->channel_translation, &origin);
        LibVector4 zero;
        zero.x = 0.0f;
        zero.y = 0.0f;
        zero.z = 0.0f;
        zero.w = 0.0f;
        copy_vector(&unk18->channel_rotation, &zero);
        copy_vector(&unk18->channel_scale, &origin);
    }
    else
    {
        unk2c = 0.0f;
    }
}

/**
 * @brief Evaluate the attached channel at the current animation key.
 * @return Evaluated float, or zero when no channel is attached.
 */
float FieldClass150280::func_001E7660()
{
    if (unk28)
    {
        float value;
        unk28->evaluate(unk2c, &value);
        return value;
    }

    return 0.0f;
}

/**
 * @brief Load the animation when needed and reset its playback range and attached state.
 * @param start First playback frame.
 * @param end Last playback frame.
 */
void FieldClass150280::func_001E76B0(float start, float end)
{
    if (!flags.bit3)
    {
        void* heap = resident_exchange_allocation_heap(g_field_context_ref->context->unk70);

        if (!lib_animation_bind_channels(unk14, unk1c->unk7c, 0))
        {
            resident_exchange_allocation_heap(heap);
            return;
        }

        resident_exchange_allocation_heap(heap);
        flags.bit3 = 1;
    }

    unk14->started = 0;
    LibVector4 initial;
    initial.x = 0.0f;
    initial.y = 0.0f;
    initial.z = 0.0f;
    initial.w = 0.0f;
    unk18->set_translation_vector(&initial);
    LibAnimationTarget* state = unk18;
    state->has_translation = 0;
    state->has_orientation = 0;
    state->has_scale = 0;
    clear_vector(&state->translation_delta);
    state->translation_delta.w = 1.0f;
    clear_vector(&state->orientation_delta);
    state->orientation_delta.w = 1.0f;
    clear_vector(&state->scale_delta);
    state->scale_delta.w = 1.0f;
    lib_animation_bind_state(unk14, unk18, D_31A7D8);
    lib_animation_read_channel_pose(unk14, unk18);
    unk2c = start;
    unk50 = 0;
    unk58 = 2;
    unk5c = -1;
    unk64 = 0;
    unk60 = 1.0f;
    unk30 = start;
    unk34 = end;
    unk28 = 0;
    unk20 = 0;
    unk24 = 0;
    unk40.set(FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f));
    flags.bit0 = 0;
    flags.bit2 = 0;
    flags.bit4 = 0;
    flags.bit5 = 0;
    flags.bit6 = 0;
}

/**
 * @brief Evaluate a node's attached channel at its current animation key.
 * @param node Node to evaluate.
 * @return Evaluated value, or zero when no channel is attached.
 */
static inline float node_value(FieldClass150280* node)
{
    if (node->unk28)
    {
        float value;
        node->unk28->evaluate(node->unk2c, &value);
        return value;
    }

    return 0.0f;
}

/**
 * @brief Advance the node's animation by a time step and return its current vector.
 * @param arg Pointer argument passed through by FieldClass1502E0::func_001E81D0; not used here.
 * @param flag8 Flag bit 8 of the list's halfword at offset 0xB4.
 * @param flag9 Flag bit 9 of the list's halfword at offset 0xB4.
 * @param step Time step.
 * @return The node's vector.
 */
FieldVec4A FieldClass150280::func_001E78B0(void* arg, bool flag8, bool flag9, float step)
{
    float zero;
    u8 suppressed = 0;
    u8 completed = 0;
    s32 loops = 0;
    s32 status = 0;
    float old_key = unk2c;
    float increment = unk60 * (step * g_frame_ticks);

    if ((!unk50 || unk5c < 0) && flags.bit5 && (!flags.bit0 || unk5c != -1))
    {
        increment = 0.0f;
    }

    if (flags.bit2)
    {
        unk2c -= increment;
        func_004B43C0(unk14, unk2c, 0);
        zero = 0.0f;
        completed = unk2c <= zero;
    }
    else
    {
        zero = 0.0f;

        if (zero != increment)
        {
            unk2c += increment;
            loops = (s32)(unk2c / unk14->unk64);
            float frame = unk5c > 1 ? unk2c - (float)loops * unk14->unk64 : unk2c;

            if (unk24 && !flag9 && (unk24->draw_flags & 0x59) && flags.bit6)
            {
                status = func_004B46E0(unk14, unk18, frame, 0);
            }
            else if (unk2c < 0.0f)
            {
                status = lib_animation_apply_frame(unk14, frame, 0);
            }
            else
            {
                flags.bit6 = 1;
                status = func_004B43C0(unk14, frame, 0);
            }
        }
        else
        {
            func_004B46E0(unk14, unk18, old_key, 0);
        }

        if (unk34 != -1.0f)
        {
            if (!(unk2c < unk34))
            {
                completed = true;
            }
        }
        else if (!(unk2c < 0.0f) && (status > 0 || loops > 0))
        {
            if (unk5c < 0)
            {
                completed = loops >= 1 && unk58 != 0;
            }
            else
            {
                completed = loops >= unk5c && unk58 != 0;
            }
        }
    }

    if (completed)
    {
        flags.bit5 = 1;
        float residual = unk2c - (float)loops * (float)unk14->unk64;

        if (unk50 && unk5c >= 0)
        {
            FieldClass1DD400* callback = unk50;
            unk50 = 0;
            callback->func_001DDB30(&residual);
            unk58 = 1;
        }
        else if (flags.bit0)
        {
            switch (unk5c)
            {
            case -1:
                unk2c = unk30;
                residual = unk30;
                func_004B43C0(unk14, residual, 2);
                func_004C2CD0(unk18);
                break;
            case -2:
                if (unk34 != -1.0f)
                {
                    unk2c = unk34;
                }
                else
                {
                    unk2c = old_key;
                }

                residual = unk2c;
                break;
            }
        }
        else
        {
            unk2c = old_key;

            if (unk5c != -2)
            {
                suppressed = true;
            }
        }
    }

    if (unk20 && !suppressed)
    {
        unk20->set_orientation(&unk18->orientation);
        unk20->set_scale_vector(&unk18->scale);
        LibVector4 position;
        FieldVec4A vector(0.0f, 0.0f, 0.0f, 0.0f);
        copy_vector(&position, &unk18->translation);
        u32 kind = (u32)unk54 >> 16;

        if ((flag8 && node_value(this) != 0.0f) || (unk2c < zero && !flags.bit4))
        {
            if (kind < 42 || kind > 46)
            {
                if (!(old_key < zero) && !(unk2c < zero) && unk58 == 2)
                {
                    unk40.set(reinterpret_cast<const FieldVec4A&>(unk18->translation_delta));
                }
                else
                {
                    unk18->translation_delta.set(FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f));

                    if (unk2c < 0.0f)
                    {
                        unk40.set(FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f));
                    }
                }

                position.z = 0.0f;
                vector = reinterpret_cast<const FieldVec4A&>(unk40);
            }
        }

        unk20->set_translation_vector(&position);
        return vector;
    }

    return FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
}

void func_001E7E90(FieldVectorSlots50* object, const unsigned __int128* value)
{
    object->ready = 1;
    object->slots[0] = *value;
}

void func_001E7EB0(FieldVectorSlots50* object, const unsigned __int128* value)
{
    object->ready = 1;
    object->slots[2] = *value;
}

void func_001E7ED0(FieldVectorSlots50* object, const unsigned __int128* value)
{
    object->ready = 1;
    object->slots[1] = *value;
}

FieldClass150280::~FieldClass150280()
{
    if (flags.bit1)
    {
        FieldClass1502E0* list = unk1c->unk3a0;

        if (list && list->unk90 && unk14 == list->unk90->unk00)
        {
            list->unk90->func_001E9050();
        }

        if (flags.bit3 && unk14)
        {
            lib_animation_release_channels(unk14);
        }

        flags.bit3 = 0;

        if (unk14)
        {
            unk14->destroy();
            unk14 = 0;
        }

        if (unk18)
        {
            unk18->destroy();
            unk18 = 0;
        }
    }
}

FieldClass150280::FieldClass150280()
{
    unk14 = 0;
    unk18 = 0;
    unk50 = 0;
    unk20 = 0;
    unk24 = 0;
    unk28 = 0;
    unk54 = -1;
    unk2c = 0.0f;
    unk58 = 2;
    unk40.set(FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f));
    unk64 = 0;
    unk60 = 1.0f;
    unk34 = -1.0f;
    unk30 = 0.0f;
    unk5c = -1;
    flags.bit0 = 0;
    flags.bit1 = 0;
    flags.bit2 = 0;
    flags.bit3 = 0;
    flags.bit4 = 0;
    flags.bit5 = 0;
    flags.bit6 = 0;
}

FieldVec4B FieldClass1502E0::func_001E81D0(void* arg, float step)
{
    FieldVec4B result(0.0f, 0.0f, 0.0f, 1.0f);

    if (unk7c && unkac <= 0.0f)
    {
        result = unk7c->func_001E78B0(arg, unkb4 & 0x100 ? true : false, unkb4 & 0x200 ? true : false, step);
        unkb8 = unk7c->unk58;

        if (unk90 && !(unk7c->unk2c < 0.0f))
        {
            delete unk90;
            unk90 = 0;
        }
    }

    return result;
}

s32 FieldClass1502E0::func_001E82B0(s32 key)
{
    if (find(key))
    {
        return 0;
    }

    void* data = func_00201EA0(g_field_context_ref->context->unk2c, 'ANIM', key, 0);

    if (!data)
    {
        return 0;
    }

    FieldClass150280* item = new(0) FieldClass150280;

    if (!item)
    {
        return 0;
    }

    FieldClass150EB0* owner = unk78;
    item->unk14 = new(0) LibAnimation;
    item->unk18 = new(0) LibAnimationTarget;
    item->flags.bit1 = 1;
    item->unk54 = key;
    item->unk1c = owner;
    LibAnimation* anim = item->unk14;

    if (anim->entries)
    {
        lib_animation_release_channels(anim);
        delete[] anim->entries;
    }

    anim->targets_bound = 0;

    if (!anim->resource_is_borrowed)
    {
        operator delete(anim->resource_data);
    }

    anim->resource_is_borrowed = 1;
    anim->resource_data = (void*)(((u32)data + 0x7F) & ~0x7F);
    func_004BFE10(item->unk14, item->unk1c->unk7c);
    append_node(item, -1);
    return 1;
}

FieldKeyedListNode54* func_001E8490(FieldKeyedListNode54* list, u32 key)
{
    FieldKeyedListNode54* node = list;

    for (;;)
    {
        node = node->next;

        if (list == node)
        {
            break;
        }

        if (key == node->unk54)
        {
            return node;
        }
    }

    return 0;
}

/**
 * @brief Read a cached animation node's resource key.
 * @param item Cached node.
 * @return The node's key.
 */
static inline s32 cached_key(const FieldClass150280* item)
{
    return item->unk54;
}

/**
 * @brief Read the owner's animation target.
 * @param owner Animation owner.
 * @return The owner's target.
 */
static inline void* owner_key(const FieldClass150EB0* owner)
{
    return owner->unk7c;
}

/**
 * @brief Read an animation node's animation.
 * @param item Animation node.
 * @return The node's animation.
 */
static inline LibAnimation* item_animation(const FieldClass150280* item)
{
    return item->unk14;
}

/**
 * @brief Test whether a list walk is back at its head.
 * @param head List head.
 * @param current Node the walk reached.
 * @return Whether current is the head.
 */
static inline bool field_list_ended(const void* head, const void* current)
{
    if (head == current)
    {
        return true;
    }

    return false;
}

/**
 * @brief Find the animation node with a key.
 * @param list Animation list.
 * @param key Resource key.
 * @return The node, or null.
 */
static inline FieldClass150280* field_find_animation(FieldClass1502E0* list, u32 key)
{
    FieldClass150060* head = reinterpret_cast<FieldClass150060*>(&list->sentinel);
    FieldClass150060* node = head;

    for (;;)
    {
        node = node->unk08;

        if (field_list_ended(head, node))
        {
            break;
        }

        if (key == static_cast<FieldClass150280*>(node)->unk54)
        {
            return static_cast<FieldClass150280*>(node);
        }
    }

    return 0;
}

/**
 * @brief Bind a node's animation to its owner's target.
 * @param item Animation node.
 * @return Whether the bind succeeded.
 */
static inline bool field_bind_animation(FieldClass150280* item)
{
    if (!func_004BFE10(item->unk14, item->unk1c->unk7c))
    {
        return false;
    }

    return true;
}

/**
 * @brief Set a node's callback and its flags.
 * @param item Animation node.
 * @param callback Callback object.
 * @param flags Callback flags.
 */
static inline void field_set_callback(FieldClass150280* item, FieldClass1DD400* callback, s32 flags)
{
    item->unk5c = flags;
    item->unk50 = callback;
}

/** @brief Select and prepare the requested animation, applying a transition from the previous node when requested. */
void FieldClass1502E0::func_001E84E0()
{
    if (!(unkac <= 0.0f) && unk78->unk7c)
    {
        FieldClass150280* previous = unk7c;
        delete unk90;
        unk90 = 0;

        if (!(unkb4 & 0x400))
        {
            unk7c = field_find_animation(this, unk98);

            if (!unk7c)
            {
                for (s32 family = 0; D_301100[family] != -2; family++)
                {
                    if ((unk98 >> 16) == D_301100[family])
                    {
                        for (s32 variant = 1; variant < 8; variant++)
                        {
                            const s16* mapping = D_301380[variant];

                            if (mapping[family] != -1)
                            {
                                unk7c = field_find_animation(this, (mapping[family] << 16) | (u16)unk98);

                                if (unk7c)
                                {
                                    break;
                                }
                            }
                        }

                        break;
                    }
                }
            }
        }
        else
        {
            unk7c = 0;
        }

        if (!unk7c)
        {
            s32 slot = 2;

            if (unka8 == 0.0f)
            {
                for (slot = 0; slot < 2; slot++)
                {
                    if (unk80[slot] && cached_key(unk80[slot]) == unk98)
                    {
                        unkb6 = slot;
                        break;
                    }
                }
            }

            if (slot >= 2)
            {
                FieldResourceList14* context = g_field_context_ref->context->unk2c;
                void* data = func_00201EA0(context, 'ANIM', unk98, 0);

                if (!data)
                {
                    for (s32 family = 0; D_301100[family] != -2; family++)
                    {
                        if ((unk98 >> 16) == D_301100[family])
                        {
                            for (s32 variant = 1; variant < 8; variant++)
                            {
                                const s16* mapping = D_301380[variant];

                                if (mapping[family] != -1)
                                {
                                    data = func_00201EA0(context, 'ANIM', (mapping[family] << 16) | (u16)unk98, 0);

                                    if (data)
                                    {
                                        break;
                                    }
                                }
                            }

                            break;
                        }
                    }

                    if (!data)
                    {
                        float step = g_frame_ticks;
                        unkac -= step;

                        if (unkac <= 0.0f)
                        {
                            unkb8 = 1;
                        }

                        return;
                    }
                }

                unkb6 ^= 1;

                if (unk80[unkb6])
                {
                    unk80[unkb6]->func_001DD7B0();
                    unk80[unkb6] = 0;
                }

                unk80[unkb6] = new(0) FieldClass150280;
                FieldClass150280* item = unk80[unkb6];

                if (!item)
                {
                    return;
                }

                FieldClass150EB0* owner;
                u32 key;
                key = unk98;
                owner = unk78;
                item->unk14 = new(0) LibAnimation;
                item->unk18 = new(0) LibAnimationTarget;
                item->flags.bit1 = 1;
                item->unk54 = key;
                item->unk1c = owner;
                item->unk14->set_resource(data);

                if (!field_bind_animation(item))
                {
                    return;
                }
            }

            unk7c = unk80[unkb6];
        }

        unk7c->func_001E76B0(unk9c, unka4);
        unk7c->unk2c = unka0;
        field_set_callback(unk7c, unk88, unk94);

        if (unkb4 & 1)
        {
            unk7c->func_001E7590();
        }

        if (unkb4 & 2)
        {
            unk7c->flags.bit2 = 1;
        }

        unk7c->unk60 = unkb0;
        unk7c->flags.bit0 = unkb4 & 4 ? true : false;
        unk7c->flags.bit4 = unkb4 & 8 ? true : false;
        LibEntryManager* target = reinterpret_cast<LibEntryManager*>(unk78->unk7c);

        if (!target)
        {
            unk7c->unk20 = 0;
        }
        else
        {
            unk7c->unk20 = static_cast<LibOrientedTransform*>(lib_find_named_entry(target, D_31A7D8));

            if (unk78->unk3b4 != 0xFF && unk78->unk3b4 != 0x10000)
            {
                LibTransformOwner* entry = static_cast<LibTransformOwner*>(lib_find_renderable_entry(target, 0));
                float greatest = -3.4028235e38f;
                LibTransformOwner* best = 0;

                while (entry)
                {
                    if (entry->type_id == 0x100)
                    {
                        float value = entry->get_bounding_sphere()->w;

                        if (!(value <= greatest))
                        {
                            greatest = value;
                            best = entry;
                        }
                    }

                    entry = static_cast<LibTransformOwner*>(lib_find_next_renderable_entry(target, entry));
                }

                unk7c->unk24 = best;
            }
            else
            {
                unk7c->unk24 = 0;
            }
        }

        unk88 = 0;

        if (unk8c)
        {
            FieldClass150280* item = unk7c;
            LibAnimation* animation = item->unk14;
            u32 key = unk8c;

            if (animation && key)
            {
                item->unk28 = lib_animation_find_channel(animation, reinterpret_cast<const void*>(key), 10, 0);
            }
            else
            {
                item->unk28 = 0;
            }
        }

        if (unka8 != 0.0f && unk7c != previous && previous)
        {
            if (!unkbc_0)
            {
                unk90 = new(0) FieldClass150320(unk7c->unk14, target, unka8);
            }

            float frame = func_004BDE00(item_animation(unk7c), owner_key(unk78), item_animation(previous), unka8);
            FieldVec4A length;
            const FieldVec4B& value = previous->unk40;
            vu0_length_xyz(&length, &value);

            if (length.x < 30.0f)
            {
                unk7c->unk40.set(value);
            }

            unk7c->unk2c = frame;
        }

        FieldClass150280* item = unk7c;
        LibAnimation* animation = item->unk14;
        float total = animation->unk64;
        float frame = item->unk2c;
        float cycles = (float)(s32)(frame / total);
        cycles *= total;
        lib_animation_apply_frame(animation, frame - cycles, 0);
        unkac = -1.0f;

        if (previous && previous != unk7c)
        {
            if (previous->flags.bit3 && previous->unk14)
            {
                lib_animation_release_channels(previous->unk14);
            }

            previous->flags.bit3 = 0;
        }
    }
}

void FieldClass1502E0::func_001E8E00(u32 key, u16 flags, float a, float b, float c, float d, float e)
{
    unkac = 300.0f;
    unk98 = key;
    unk9c = a;
    unka0 = b;
    unka8 = c;
    unkb0 = d;
    unkb8 = 2;
    unkb4 = (unkb4 & ~0xFF) | flags;
    unka4 = e;
}

FieldClass1502E0::~FieldClass1502E0()
{
    s32 i;
    delete unk90;
    unk90 = 0;
    unk7c = 0;

    for (i = 0; i < 2; i++)
    {
        if (unk80[i])
        {
            unk80[i]->func_001DD7B0();
            unk80[i] = 0;
        }
    }

    func_001DD730();
}

FieldClass1502E0::FieldClass1502E0()
{
    unk7c = 0;
    unk8c = 0;
    unk90 = 0;
    unkb6 = 0;
    unkac = 0.0f;
    unkb8 = 2;
    unk94 = -1;
    unkb0 = 1.0f;
    unka4 = -1.0f;
    unk80[0] = 0;
    unk80[1] = 0;
    unk88 = 0;
    unkb4 = 0x100;
    unkbc_0 = 0;
}
