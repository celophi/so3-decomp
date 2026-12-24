#include "include_asm.h"
#include "overlays/1070-00/text_00284BF0.h"
#include "overlays/1070-00/text_002649B0.h"
#include "overlays/1070-00/text_001E2B40.h"
#include "overlays/1067-00/movie_player.h"
#include "overlays/1067-00/idle_command_list.h"
#include "overlays/1067-00/foot_placement.h"
#include "overlays/1067-00/script_list_window.h"
#include "overlays/1067-00/retained_resource_loader.h"
#include "overlays/1067-00/camera_shake.h"
#include "overlays/1067-00/field_transition.h"
#include "overlays/1067-00/script_object.h"
#include "overlays/lib/animation.h"
#include "overlays/lib/transform.h"
#include "overlays/lib/vector_inlines.h"
#include "vu0.h"
#include "overlays/1067-00/door_state.h"
#include "overlays/1067-00/enemy_actor.h"
#include "overlays/1067-00/height_map_object.h"
#include "main/resident_data.h"
#include "overlays/lib/scene.h"
#include "overlays/lib/animation_channels.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "main/main.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/1067-00/actor_commands.h"
#include "overlays/1067-00/attached_actor.h"
#include "overlays/1067-00/target_shapes.h"
#include "overlays/1067-00/track_actor.h"
#include "overlays/1067-00/field_sounds_inlines.h"
#include "overlays/lib/light_random.h"
#include "overlays/lib/model.h"
#include "overlays/1067-00/actor_face.h"
#include "overlays/1067-00/field_loader.h"
#include "overlays/1067-00/script_actor_commands.h"
#include "overlays/lib/light.h"
#include "overlays/1067-00/resource_loader_list.h"
#include "overlays/1067-00/named_actor.h"
#include "overlays/1067-00/release_rings.h"
#include "sdk/main/libkernl_00121940.h"
#include "sdk/main/libc_guess_00137290.h"
#include "sdk/main/libc_guess_0013CD50.h"
#include "overlays/1067-00/field_runtime.h"
#include "overlays/lib/quaternion.h"
#include "overlays/1067-00/field_light.h"
#include "overlays/1067-00/script_field_commands_inlines.h"
#include "overlays/1067-00/field_loader_storage.h"
#include "overlays/1067-00/retained_field.h"
#include "overlays/lib/texture_scroll_channel.h"
#include "overlays/1067-00/field_camera.h"
#include "overlays/lib/transform_vu0.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "overlays/1067-00/character_actor.h"
#include "overlays/lib/field_runtime.h"
#include "overlays/lib/label_widgets.h"
#include "overlays/lib/transform_owner_inlines.h"
#include "overlays/lib/marker_widget_inlines.h"
#include "overlays/lib/selection_box_inlines.h"
#include "overlays/lib/movement_widget_inlines.h"
#include "overlays/1067-00/buffer_slots.h"
#include "overlays/1067-00/field_change.h"
#include "overlays/1067-00/field_map.h"
#include "overlays/lib/lod_controller.h"
#include "overlays/1067-00/record_selection.h"
#include "overlays/1067-00/menu_manager.h"
#include "overlays/1067-00/menu_runtime.h"
#include "main/system.h"
#include "main/utility.h"
#include "overlays/1067-00/field_random.h"
#include "overlays/1067-00/map_effects.h"
#include "overlays/lib/palette_blend_channel.h"
#include "overlays/1067-00/script_inventor_commands.h"
#include "overlays/1067-00/script_party_commands.h"
#include "overlays/lib/game_state.h"
#include "overlays/lib/sound_effects.h"
#include "overlays/lib/system_settings.h"
#include "overlays/1067-00/script_flow_commands.h"
#include "overlays/1067-00/battle_start.h"
#include "overlays/1067-00/field_script.h"
#include "main/input.h"
#include "overlays/1067-00/player_actor.h"
#include "overlays/1067-00/item_panel.h"
#include "overlays/1067-00/input_state.h"
#include "overlays/1067-00/script_sound_commands.h"
#include "ee.h"
#include "overlays/lib/renderer.h"
#include "main/sound_stream.h"
#include "overlays/lib/save_data.h"
#include "main/entry_table.h"
#include "overlays/lib/movie_player.h"
#include "overlays/1067-00/field_settings.h"

extern FieldContextRef* D_001B64B0;

void func_002776B0(void* object);

void func_002783E0(void* object, float first, float second, float third);

void func_002772B0(void* object, u32 value);

void func_0020CE90(void* object, u32 value);

void func_001FCB70(void* object, float value);

void func_001FCB00(void* object, u32 value);

void func_00273B00(void* object, u32 value);

void func_00276D80(void* object, float value);

void func_0020A000(FieldContext58* context, u32 first, u32 second);

void func_00223580(void* owner, void* object);

void func_0025A0C0(void* target, u32 nested_value, u32 receiver_value);

void func_0025A230(void* target, u32 nested_value, u32 receiver_value);

/** Child value forwarded by func_00291560. */
struct FieldNestedChild91560
{
    u8 unk00[0x70];
    u32 unk70;
};

/** Nested receiver value read by func_00291560. */
struct FieldNestedValue91560
{
    u8 unk00[0x7C];
    FieldNestedChild91560* unk7c;
};

/** Partial receiver with a nested pointer and word at offset 0x1C. */
struct FieldReceiver91560
{
    u8 unk00[0x10];
    FieldNestedValue91560* unk10;
    u8 unk14[8];
    u32 unk1c;
};

/** Partial source with a linked target and three float values. */
struct FieldThreeFloatValueSource
{
    u8 unk00[0x10];
    FieldTargetLink* unk10;
    u8 unk14[8];
    float unk1c;
    float unk20;
    float unk24;
};

FieldEnableSceneEntryCommand::~FieldEnableSceneEntryCommand()
{
}

/**
 * @brief Set or clear bit 0 of the named scene entry's flags.
 * @return One once the actor's scene is usable, zero while it is not.
 */
s32 FieldEnableSceneEntryCommand::execute()
{
    FieldActor* actor = static_cast<FieldActorCommandList*>(owner)->actor;
    LibEntryManager* scene = static_cast<LibEntryManager*>(actor->scene);

    if (scene != 0 && (actor->is_hidden ? false : true))
    {
        LibTransformOwner* entry = static_cast<LibTransformOwner*>(lib_find_named_entry(scene, (const char*)entry_name));

        if (entry != 0)
        {
            if (enable)
            {
                entry->draw_flags &= ~LIB_DRAW_HIDDEN;
            }
            else
            {
                entry->draw_flags |= LIB_DRAW_HIDDEN;
            }
        }

        return 1;
    }

    return 0;
}

s32 func_0028FF70(const FieldValueSource* object)
{
    func_001FCB00(object->unk10->unk7c, object->unk1c);
    return 1;
}

s32 func_0028FFA0(const FieldTwoFloatValueSource* object)
{
    func_001FCB70(object->unk10->unk7c, object->unk1c);
    return 1;
}

/**
 * @brief Set the actor's draw layers.
 * @return Always one.
 */
s32 FieldSetDrawLayersCommand::execute()
{
    static_cast<FieldActorCommandList*>(owner)->actor->set_draw_layers(layers);
    return 1;
}

s32 func_00290010(const FieldValueSource* object)
{
    func_002772B0(object->unk10->unk7c, object->unk1c);
    return 1;
}

/** @brief Delete the object unless the list took it. */
FieldHandToUpdateListCommand::~FieldHandToUpdateListCommand()
{
    if (!appended)
    {
        delete object;
        object = 0;
    }
}

/**
 * @brief Append the object to the actor's update list.
 * @return One once appended, zero while the actor has no list.
 */
s32 FieldHandToUpdateListCommand::execute()
{
    FieldActorCommandList* list = static_cast<FieldActorCommandList*>(owner);
    FieldUpdateList* nodes = static_cast<FieldAnimatedActor*>(list->actor)->idle_commands;

    if (nodes != 0)
    {
        nodes->append_node(object, LibUpdateList::DEFAULT_NODE_KIND);
        appended = 1;
        return 1;
    }

    list->delay = 1.0f;
    return 0;
}

/**
 * @brief Apply each byte whose mask bit is set and whose target exists.
 * @return Always one.
 */
s32 FieldPackedBytesCommand::execute()
{
    FieldCharacterActor* actor = static_cast<FieldCharacterActor*>(static_cast<FieldActorCommandList*>(owner)->actor);
    FieldFaceBlendState* blend = actor->eye_blend;
    FieldFaceCells* part = actor->face;

    if ((mask & 1) && blend != 0)
    {
        blend->eye_row = values;
    }

    if ((mask & 2) && part != 0)
    {
        part->row = values >> 8;
    }

    if ((mask & 4) && blend != 0)
    {
        blend->set_mode_and_rates(0.0f, (u8)(values >> 16), 9);
    }

    if ((mask & 8) && part != 0)
    {
        part->expression = values >> 24;
    }

    return 1;
}

s32 func_002902B0(const FieldValueSource* object)
{
    func_0020CE90(object->unk10->unk7c, object->unk1c);
    return 1;
}

s32 func_002902E0(const FieldByteValueSource10* object)
{
    func_00273B00(object->unk10->unk7c, object->unk1c);
    return 1;
}

/**
 * @brief Store the cell on the actor's eye blend and show it on the blend's child sheet when the sheet has that many
 * cells.
 * @return Always one.
 */
s32 FieldSetFaceCellCommand::execute()
{
    FieldFaceBlendState* blend = static_cast<FieldCharacterActor*>(static_cast<FieldActorCommandList*>(owner)->actor)->eye_blend;
    LibImageSequenceChannel* child;

    if (blend != 0)
    {
        blend->value = cell;
        child = blend->child;

        if (child != 0 && blend->value < child->sequence->entry_count)
        {
            child->frame = blend->value;
        }
    }

    return 1;
}

/**
 * @brief Move the actor's eye blend coordinates toward the command's goals.
 * @return Always one.
 */
s32 FieldMoveFaceCoordinatesCommand::execute()
{
    FieldFaceBlendState* blend = static_cast<FieldCharacterActor*>(static_cast<FieldActorCommandList*>(owner)->actor)->eye_blend;

    if (blend != 0)
    {
        blend->move_coordinates(second_x, second_y, first_x, first_y, frames);
    }

    return 1;
}

/**
 * @brief Look up the keyed object and attach the actor to it.
 * @return Always one.
 */
s32 FieldAttachActorCommand::execute()
{
    FieldActor* actor = static_cast<FieldActorCommandList*>(owner)->actor;
    FieldObject* parent;

    if (key == 0xFFFFFFFF)
    {
        parent = 0;
    }
    else
    {
        parent = g_field_context_ref->context->object_manager->find_object_by_id(key & 0x7FFFFFFF, 0xFFFFFFFF);
    }

    s32 keep_offset = (key & 0x80000000) != 0;
    actor->attach_to_parent(parent, name[0] ? name : 0, 0, keep_offset);
    return 1;
}

s32 func_00290450(const FieldValueSource* object)
{
    object->unk10->unk7c->unk580 = object->unk1c;
    return 1;
}

s32 func_00290470(const FieldValueSource* object)
{
    object->unk10->unk7c->unk57c = object->unk1c;
    return 1;
}

s32 func_00290490(const FieldValueSource* object)
{
    func_002776B0(object->unk10->unk7c);
    return 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/actor_commands", func_002904C0);

/**
 * @brief Pass four receiver words and the shared context to the helper.
 * @param object Receiver containing the words at offsets 0x1C through 0x28.
 * @return One after the helper call.
 */
s32 func_00290520(const void* object)
{
    const u32* words = (const u32*)object;
    func_00209FA0(D_001B64B0->context->unk58, words[7], words[8], 0x40,
                  words[9], words[10]);
    return 1;
}

/** Partial receiver with two observed words at offsets 0x1C and 0x20. */
struct FieldWordState1C20
{
    u8 pad00[0x1C];
    u32 unk1c;
    u32 unk20;
};

/**
 * @brief Forward the receiver's two words and shared context to func_0020A000.
 * @param object Receiver containing the words at offsets 0x1C and 0x20.
 * @return One after the helper call.
 */
s32 func_00290560(void* object)
{
    FieldWordState1C20* state = (FieldWordState1C20*)object;
    func_0020A000(D_001B64B0->context->unk58, state->unk1c, state->unk20);
    return 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/actor_commands", func_00290590);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/actor_commands", func_002909B0);

/**
 * @brief Set the owning actor's blend mode and rates when it has a blend state.
 * @return Always one.
 */
s32 FieldSetEyeBlendModeCommand::execute()
{
    FieldCharacterActor* actor = static_cast<FieldCharacterActor*>(static_cast<FieldActorCommandList*>(owner)->actor);
    FieldFaceBlendState* blend = actor->eye_blend;

    if (blend != 0)
    {
        blend->set_mode_and_rates(rate, target, mode);
    }

    return 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/actor_commands", func_00290B30);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/actor_commands", func_00290BF0);

s32 func_00290C60(const FieldTwoFloatValueSource* object)
{
    func_00273EA0((FieldFloatTransition330*)object->unk10->unk7c, object->unk1c, object->unk20);
    return 1;
}

/**
 * @brief Apply the flag and the push.
 * @return Always one.
 */
s32 FieldHoldBodyCommand::execute()
{
    FieldRigidBody* actor = static_cast<FieldRigidBody*>(static_cast<FieldActorCommandList*>(owner)->actor);

    actor->set_asleep(hold);
    actor->held = hold;

    if (!hold)
    {
        add_scaled_direction(actor, &direction, amount);
    }

    return 1;
}

/**
 * @brief Put the actor back in its initial pose when bit 1 of the flags is set, otherwise break it apart.
 * @return Always one.
 */
s32 FieldBreakNamedActorCommand::execute()
{
    FieldRigidBody* actor = static_cast<FieldRigidBody*>(static_cast<FieldActorCommandList*>(owner)->actor);

    if (flags & 2)
    {
        actor->reset_to_initial_pose(0);
    }
    else
    {
        break_named_actor(actor, flags);
    }

    return 1;
}

s32 func_00290D70(const FieldValueSource* object)
{
    FieldTargetValues* target = object->unk10->unk7c;
    u32 value = object->unk1c;

    if (value == 0xFFFFFFFF)
    {
        value = target->unk3b0;
    }

    target->unk3ac = value;
    return 1;
}

/**
 * @brief Apply the packed index, mode and flags and the three floats to the actor's look-at helper.
 * @return Always one.
 */
s32 FieldLookAtCommand::execute()
{
    FieldLookAtState* look_at = static_cast<FieldLookAtState*>(static_cast<FieldCharacterActor*>(static_cast<FieldActorCommandList*>(owner)->actor)->look_at);
    u32 packed;
    s32 index;

    if (look_at == 0)
    {
        return 1;
    }

    packed = this->packed;
    index = packed & 0xFFFF;

    if (index == 0xFFFF)
    {
        index = -1;
    }

    look_at->apply_look_at_settings(index, (packed >> 16) & 0xFF, packed >> 24, reach, turn_rate, gesture_rate);
    return 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/actor_commands", func_00290E20);

static inline s32 field_has_flag_n56(FieldFlagTarget204* target, u32 mask)
{
    if (target->flags & mask)
    {
        return 1;
    }

    return 0;
}

s32 func_00291370(FieldFlagCallback10* object)
{
    FieldFlagHandle78* handle = object->handle;

    if (field_has_flag_n56(handle->target, 0x400))
    {
        handle->value = 1.0f;
        return 0;
    }

    return 1;
}

/**
 * @brief Store the actor's colour.
 * @param actor Actor to tint.
 * @param color New colour.
 */
static inline void set_color(FieldActor* actor, const FieldVec4B& color)
{
    reinterpret_cast<FieldVec4B&>(actor->color) = color;
}

/**
 * @brief Fade the actor's colour from the start to the end colour over the duration, keeping its alpha.
 * @return One once the end colour is reached, zero while fading.
 */
s32 FieldColorFadeCommand::execute()
{
    FieldActor* actor = static_cast<FieldActorCommandList*>(owner)->actor;

    elapsed += g_frame_ticks;

    if (!(elapsed < duration))
    {
        end.w = actor->color.w;
        set_color(actor, end);
        actor->actor_flags &= ~ACTOR_FLAG_COLOR_FADING;
        return 1;
    }

    FieldVec4B color;
    color = delta * (elapsed / duration);
    color += start;
    color.w = actor->color.w;
    set_color(actor, color);
    actor->apply_blend_mode((void*)-1);
    actor->actor_flags |= ACTOR_FLAG_COLOR_FADING;
    return 0;
}

s32 func_002914F0(FieldFlagCallback10* object)
{
    FieldFlagHandle78* handle = object->handle;

    if (field_has_flag_n56(handle->target, 0x100))
    {
        handle->value = 1.0f;
        return 0;
    }

    return 1;
}

s32 func_00291530(const void* receiver)
{
    const FieldThreeFloatValueSource* object = (const FieldThreeFloatValueSource*)receiver;
    func_002783E0(object->unk10->unk7c, object->unk1c, object->unk20, object->unk24);
    return 1;
}

/** Forward the context target and two receiver values to its helper. */
s32 func_00291560(void* receiver)
{
    FieldReceiver91560* object = (FieldReceiver91560*)receiver;
    func_0025A0C0(D_001B64B0->context->unk08->unkdc,
                  object->unk10->unk7c->unk70, object->unk1c);
    return 1;
}

/**
 * @brief Wait while the loader's context entry for the actor's object id is active.
 * @return Zero while waiting, otherwise one.
 */
s32 FieldWaitDoorCommand::execute()
{
    if (is_actor_using_door(g_field_context_ref->context->loader->current_object,
                            static_cast<FieldActorCommandList*>(owner)->actor->object_id))
    {
        static_cast<FieldActorCommandList*>(owner)->delay = 1.0f;
        return 0;
    }

    return 1;
}

/** Forward the context target and two receiver values to its helper. */
s32 func_00291610(void* receiver)
{
    FieldReceiver91560* object = (FieldReceiver91560*)receiver;
    func_0025A230(D_001B64B0->context->unk08->unkdc,
                  object->unk10->unk7c->unk70, object->unk1c);
    return 1;
}

/**
 * @brief Set the actor's touch script offset and, once per enemy, read its battle record (kind 0x38) there.
 *
 * Records with three or more words choose one of up to four listed battle groups at random and write the choice back.
 * @return Always one.
 */
s32 FieldSetTouchScriptCommand::execute()
{
    FieldActor* actor = static_cast<FieldActorCommandList*>(owner)->actor;

    actor->touch_script = script_offset;

    if (actor->type_flags & FIELD_TYPE_ENEMY)
    {
        FieldEnemyActor* target = static_cast<FieldEnemyActor*>(actor);

        if (!target->battle_set)
        {
            u32* record = const_cast<u32*>(g_field_context_ref->context->script->find_next_record(script_offset, 0x38));

            if (record != 0)
            {
                u32 count = *(u8*)record;
                s32 key = record[1] >> 16;

                if (key == 0xFFFF)
                {
                    key = -1;
                }

                u32 id = record[1] & 0xFFFF;
                u8 extra = 0;

                if (count > 1)
                {
                    extra = record[2] >> 24;
                }

                if (count > 2)
                {
                    u8 extras[4];
                    u32 ids[4];
                    u32 n = 0;
                    u32 choice;

                    u32 low = record[3];

                    if ((low & 0xFFFF) != 0xFFFF)
                    {
                        ids[n] = low & 0xFFFF;
                        extras[n++] = record[5];
                    }

                    if ((low >> 16 & 0xFFFF) != 0xFFFF)
                    {
                        ids[n] = low >> 16 & 0xFFFF;
                        extras[n++] = record[5] >> 8;
                    }

                    u32 high = record[4];

                    if ((high & 0xFFFF) != 0xFFFF)
                    {
                        ids[n] = high & 0xFFFF;
                        extras[n++] = record[5] >> 16;
                    }

                    if ((high >> 16 & 0xFFFF) != 0xFFFF)
                    {
                        ids[n] = high >> 16 & 0xFFFF;
                        extras[n++] = record[5] >> 24;
                    }

                    u32 pick = (g_random_seed = 1664525L * g_random_seed + 1013904223L) % n;
                    id = ids[pick];
                    extra = extras[pick];
                    record[1] = (record[1] & 0xFFFF0000) | (id & 0xFFFF);
                    record[2] = (record[2] & 0xFFFFFF) | (extra << 24);
                }

                target->battle_group = id;
                target->battle_area = key;
                target->battle_kind = extra;
                target->battle_set = 1;
            }
        }
    }

    return 1;
}

s32 func_00291890(const FieldValueSource* object)
{
    object->unk10->unk7c->unk1fc = object->unk1c;
    return 1;
}

/**
 * @brief Once the actor can be used, mark its node list, clear and restart it, and refresh a flagged actor.
 * @return One once applied, zero while waiting.
 */
s32 FieldRestartIdleCommandsCommand::execute()
{
    FieldActorCommandList* list = static_cast<FieldActorCommandList*>(owner);
    FieldAnimatedActor* actor = static_cast<FieldAnimatedActor*>(list->actor);
    FieldIdleCommandList* nodes = actor->idle_commands;

    if (!actor->is_active() || !nodes)
    {
        list->delay = 1.0f;
        return 0;
    }

    nodes->restart_idle = 1;
    nodes->release_nodes();
    refresh_command_list_state(nodes);

    if (actor->type_flags & FIELD_TYPE_CHARACTER)
    {
        reset_key_table(static_cast<FieldCharacterActor*>(actor), 0);
    }

    return 1;
}

/**
 * @brief Wait until the actor can be used and its node list isn't held.
 * @return One once ready, zero while waiting.
 */
s32 FieldWaitIdleCommandsCommand::execute()
{
    FieldActorCommandList* list = static_cast<FieldActorCommandList*>(owner);
    FieldAnimatedActor* actor = static_cast<FieldAnimatedActor*>(list->actor);
    FieldIdleCommandList* nodes = actor->idle_commands;

    if (!actor->is_active() || !nodes || nodes->running)
    {
        list->delay = 1.0f;
        return 0;
    }

    return 1;
}

/**
 * @brief Once the actor can be used, pass the operand to its node list and keep its low byte.
 * @return One once applied, zero while waiting.
 */
s32 FieldStartIdleCommandsCommand::execute()
{
    FieldActorCommandList* list = static_cast<FieldActorCommandList*>(owner);
    FieldAnimatedActor* actor = static_cast<FieldAnimatedActor*>(list->actor);

    if (!actor->is_active())
    {
        list->delay = 1.0f;
        return 0;
    }

    start_queued_commands(actor->idle_commands, options);
    actor->motion_options = options;
    return 1;
}

/**
 * @brief Store the byte in the actor's child at offset 0x144, retrying every frame until it exists.
 * @return One once stored, zero while the child is missing.
 */
s32 FieldSetTrackRepeatModeCommand::execute()
{
    FieldActorCommandList* list = static_cast<FieldActorCommandList*>(owner);
    FieldMotionTrack* track = list->actor->motion_track;

    if (track != 0)
    {
        track->repeat_mode = repeat_mode;
        return 1;
    }

    list->delay = 1.0f;
    return 0;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/actor_commands", func_00291AB0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/actor_commands", func_00291BE0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/actor_commands", func_00291C70);

/**
 * @brief Scale the actor from its scale on the first frame to the target scale over the duration.
 * @return One once the target scale is reached, zero while scaling.
 */
s32 FieldScaleCommand::execute()
{
    FieldActor* actor = static_cast<FieldActor*>(static_cast<FieldActorCommandList*>(owner)->actor);

    if (elapsed == 0.0f)
    {
        start_scale = actor->scale;
        start_scale.w = 1.0f;
    }

    elapsed += g_frame_ticks;

    if (!(elapsed < duration))
    {
        actor->set_scale(target_scale);
        return 1;
    }

    FieldVec4A scale;
    scale.x = start_scale.x + elapsed * (target_scale.x - start_scale.x) / duration;
    scale.y = start_scale.y + elapsed * (target_scale.y - start_scale.y) / duration;
    scale.z = start_scale.z + elapsed * (target_scale.z - start_scale.z) / duration;
    scale.w = 1.0f;
    actor->set_scale(scale);
    return 0;
}

/**
 * @brief Turn the actor towards the keyed object, offset by the stored vector.
 * @return Always 1.
 */
s32 FieldFaceObjectCommand::execute()
{
    FieldObject* target = reinterpret_cast<FieldObject*>(
        g_field_context_ref->context->object_manager->find_object_by_id(key, (u32)-1));
    FieldActor* actor = static_cast<FieldActorCommandList*>(owner)->actor;

    if (target != 0)
    {
        const FieldVec4B& position = reinterpret_cast<const FieldVec4B&>(actor->position);
        FieldVec4B direction(target->position);
        direction = direction - position + reinterpret_cast<const FieldVec4B&>(offset);

        if (!actor->has_actor_flags(ACTOR_FLAG_FLYING))
        {
            direction.y = 0.0f;
        }

        direction.w = 0.0f;
        actor->face_direction(&direction, duration);
    }

    return 1;
}

/**
 * @brief Start the turn and clear the actor's vector at offset 0x1A0.
 * @return Always one.
 */
s32 FieldTurnCommand::execute()
{
    FieldActor* actor = static_cast<FieldActorCommandList*>(owner)->actor;

    if (use_direction)
    {
        if (!actor->has_actor_flags(2))
        {
            direction.y = 0.0f;
        }

        actor->face_direction(&direction, duration / 60.0f);
        actor->facing = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    }
    else
    {
        update_heading(actor, heading, duration / 60.0f);
        actor->facing = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    }

    return 1;
}

s32 func_00292070(const FieldTwoFloatValueSource* object)
{
    func_00276D80(object->unk10->unk7c, object->unk1c);
    return 1;
}

/**
 * @brief Pass the vector to the actor; FieldCharacterActor actors also get the value 10.
 * @return Always one.
 */
s32 FieldSetPositionCommand::execute()
{
    FieldActor* actor = static_cast<FieldActorCommandList*>(owner)->actor;

    actor->set_position(&position);

    if (actor->type_flags & 8)
    {
        set_physics_delay(actor, 10.0f);
        static_cast<FieldCharacterActor*>(actor)->landing_timer = 10.0f;
    }

    return 1;
}

/**
 * @brief Pass the script offset and the actor's event word to the field script.
 * @return Always one.
 */
s32 FieldSelectEventCommand::execute()
{
    FieldActor* actor = static_cast<FieldActorCommandList*>(owner)->actor;

    g_field_context_ref->context->script->select_packet(offset, (actor->object_id << 16) | 0x201);
    return 1;
}

/**
 * @brief Store the wander centre, drop and ground offset that movement mode 1 uses.
 * @param actor Actor to update.
 * @param center Wander centre.
 * @param drop Wander drop.
 * @param ground_offset Wander ground offset.
 */
static inline void set_wander_parameters(FieldCharacterActor* actor, const FieldVec4A& center, float drop, float ground_offset)
{
    actor->wander_center = center;
    actor->wander_drop = drop;
    actor->wander_ground_offset = ground_offset;
}

/**
 * @brief Store the mode and copy the parameters that mode uses.
 * @return Always one.
 */
s32 FieldMovementModeCommand::execute()
{
    FieldCharacterActor* actor = static_cast<FieldCharacterActor*>(static_cast<FieldActorCommandList*>(owner)->actor);

    actor->move_mode = mode;

    if (actor->move_mode == MOVE_MODE_WANDER)
    {
        actor->wander_target.w = 0.0f;
    }

    switch (mode)
    {
    case MOVE_MODE_WANDER:
        set_wander_parameters(actor, wander_center, wander_drop, wander_ground_offset);
        set_move_speed(actor, move_speed);
        break;
    case MOVE_MODE_FOLLOW:
        actor->follow_target_id = follow_target_id;
        actor->follow_min_distance = follow_min_distance;
        actor->follow_max_distance = follow_max_distance;
        set_move_speed(actor, move_speed);
        actor->formation_rotation = formation_rotation;
        break;
    }

    return 1;
}

/**
 * @brief Test the states selected by the flags.
 * @return Zero while the actor is still busy, otherwise one.
 */
s32 FieldWaitMovementCommand::execute()
{
    FieldActorCommandList* list = static_cast<FieldActorCommandList*>(owner);
    FieldActor* actor = list->actor;

    if (actor->type_flags & 8)
    {
        FieldCharacterActor* mover = static_cast<FieldCharacterActor*>(actor);
        u32 busy;
        u32 wanted;

        if (!started)
        {
            if (mover->has_actor_flags(0x40))
            {
                started_in_event = 1;
            }
            else
            {
                started_in_event = 0;
            }
        }

        if (!started_in_event && mover->has_actor_flags(0x40))
        {
            list->delay = 10.0f;
            return 0;
        }

        wanted = 0;
        busy = 0;

        if (flags & 1)
        {
            wanted |= 1;

            if (mover->move_mode != 0)
            {
                busy |= 1;
            }
        }

        if (flags & 2)
        {
            wanted |= 2;

            if (mover->move_mode == 2 && mover->has_actor_flags(0x8000))
            {
                busy |= 2;
            }
        }

        if (flags & 4)
        {
            wanted |= 4;

            if (!mover->has_actor_flags(0x20003000))
            {
                busy |= 4;
            }
        }

        if (flags & 8)
        {
            wanted |= 8;

            if (!mover->has_actor_flags(0x4000))
            {
                busy |= 8;
            }
        }

        if (flags & 0x10)
        {
            wanted |= 0x10;

            const FieldVec4A* motion = &mover->displacement;

            if (motion->x != 0.0f || motion->y != 0.0f || motion->z != 0.0f)
            {
                busy |= 0x10;
            }
        }

        if (flags & 0x80000000)
        {
            if (busy != 0)
            {
                list->delay = 1.0f;
                return 0;
            }
        }
        else if (wanted != 0 && busy == wanted)
        {
            list->delay = 1.0f;
            return 0;
        }
    }
    else if (actor->type_flags & 0x2000)
    {
        if (actor->is_moving())
        {
            list->delay = 1.0f;
            return 0;
        }
    }

    return 1;
}

s32 func_00292480(FieldFlagCallback10* object)
{
    FieldFlagHandle78* handle = object->handle;

    if (field_has_flag_n56(handle->target, 0x1))
    {
        handle->value = 1.0f;
        return 0;
    }

    return 1;
}

/**
 * @brief Fade the actor's alpha towards the target over the duration, holding ACTOR_FLAG_ALPHA_FADING meanwhile.
 * @return One when complete, otherwise zero.
 */
s32 FieldAlphaFadeCommand::execute()
{
    FieldActor* actor = static_cast<FieldActorCommandList*>(owner)->actor;
    FieldVec4B value(actor->color);
    float w;

    if (elapsed == 0.0f)
    {
        start_alpha = value.w;
    }

    actor->actor_flags |= ACTOR_FLAG_ALPHA_FADING;
    elapsed += g_frame_ticks;

    if (duration != 0.0f && !(duration <= elapsed))
    {
        w = start_alpha + (elapsed * (target_alpha - start_alpha)) / duration;
    }
    else
    {
        w = target_alpha;
    }

    value.w = w;
    // TODO: the copy's dead stack store says the vector at 0x50 is a FieldVec4B here, but FieldObject declares it
    // FieldVec4A (its constructor's chained assignment needs that).
    reinterpret_cast<FieldVec4B&>(actor->color) = value;
    actor->apply_blend_mode((void*)blend_arg);

    if (duration <= elapsed)
    {
        actor->actor_flags &= ~ACTOR_FLAG_ALPHA_FADING;
        return 1;
    }

    return 0;
}

/**
 * @brief Initialize the scalar command.
 * @param value Target value.
 * @param word Word passed to the actor callback.
 * @param duration Duration.
 */
FieldAlphaFadeCommand::FieldAlphaFadeCommand(float value, u32 word, float duration)
{
    code = 0x10013;
    this->duration = duration;
    elapsed = 0.0f;
    blend_arg = word;
    target_alpha = value;
}

/** Partial receiver with an object pointer at offset 0x7C. */
struct FieldPointerAt7C
{
    u8 pad00[0x7C];
    void* value7c;
};

/** Partial receiver with a pointer to FieldPointerAt7C at offset 0x10. */
struct FieldPointerAt10
{
    u8 pad00[0x10];
    FieldPointerAt7C* object;
};

/**
 * @brief Pass the nested pointer and shared context to func_00223580.
 * @param object Receiver containing the nested object pointer.
 * @return One after the helper call.
 */
s32 func_00292660(void* object)
{
    FieldPointerAt10* state = (FieldPointerAt10*)object;
    func_00223580(D_001B64B0->context->unk04, state->object->value7c);
    return 1;
}

s32 func_00292690(const FieldFloatSource10* object)
{
    object->unk10->unk78 = object->unk1c;
    return 1;
}

/**
 * @brief Test the timer and remaining nodes, ignoring a lone command 0x100AB.
 * @return One when the timer is active or a node other than a lone 0x100AB command remains.
 */
s32 FieldActorCommandList::is_finished()
{
    s32 count = node_count;

    if (1 < count)
    {
        return FieldCommandList::is_finished();
    }

    if (delay > 0.0f)
    {
        return 1;
    }

    if (count == 0)
    {
        return 0;
    }

    return static_cast<FieldCommandNode*>(reinterpret_cast<FieldListLinks*>(sentinel.next))->code != 0x100AB;
}

inline FieldSoundObject::~FieldSoundObject()
{
}

FieldActorCommandSound::~FieldActorCommandSound()
{
}

FieldTrackActorSound::~FieldTrackActorSound()
{
}

FieldSetLightMaskCommand::~FieldSetLightMaskCommand()
{
}

FieldSetPhysicsDelayCommand::~FieldSetPhysicsDelayCommand()
{
}

FieldSetDrawLayersCommand::~FieldSetDrawLayersCommand()
{
}

FieldSelectModelNodeCommand::~FieldSelectModelNodeCommand()
{
}

FieldPackedBytesCommand::~FieldPackedBytesCommand()
{
}

FieldSetBreakFlagCommand::~FieldSetBreakFlagCommand()
{
}

FieldRestoreTransformCommand::~FieldRestoreTransformCommand()
{
}

FieldSetFaceCellCommand::~FieldSetFaceCellCommand()
{
}

FieldMoveFaceCoordinatesCommand::~FieldMoveFaceCoordinatesCommand()
{
}

FieldAttachActorCommand::~FieldAttachActorCommand()
{
}

FieldSetRightFootCommand::~FieldSetRightFootCommand()
{
}

FieldSetLeftFootCommand::~FieldSetLeftFootCommand()
{
}

FieldQueueIdleAnimationCommand::~FieldQueueIdleAnimationCommand()
{
}

FieldWaitThenReactCommand::~FieldWaitThenReactCommand()
{
}

FieldChangeSoundCommand::~FieldChangeSoundCommand()
{
}

FieldStopSoundCommand::~FieldStopSoundCommand()
{
}

FieldPlaySoundCommand::~FieldPlaySoundCommand()
{
}

FieldSetEyeBlendModeCommand::~FieldSetEyeBlendModeCommand()
{
}

FieldSetFaceMorphCommand::~FieldSetFaceMorphCommand()
{
}

FieldFollowObjectCommand::~FieldFollowObjectCommand()
{
}

FieldFadeLightIntensityCommand::~FieldFadeLightIntensityCommand()
{
}

FieldHoldBodyCommand::~FieldHoldBodyCommand()
{
}

FieldBreakNamedActorCommand::~FieldBreakNamedActorCommand()
{
}

FieldSelectMotionSetCommand::~FieldSelectMotionSetCommand()
{
}

FieldLookAtCommand::~FieldLookAtCommand()
{
}

FieldSetActorFeaturesCommand::~FieldSetActorFeaturesCommand()
{
}

FieldWaitColorFadeCommand::~FieldWaitColorFadeCommand()
{
}

FieldColorFadeCommand::~FieldColorFadeCommand()
{
}

FieldWaitLandingCommand::~FieldWaitLandingCommand()
{
}

FieldJumpCommand::~FieldJumpCommand()
{
}

FieldCloseNearbyDoorCommand::~FieldCloseNearbyDoorCommand()
{
}

FieldWaitDoorCommand::~FieldWaitDoorCommand()
{
}

FieldDriveNearestDoorCommand::~FieldDriveNearestDoorCommand()
{
}

FieldSetTouchScriptCommand::~FieldSetTouchScriptCommand()
{
}

FieldSetTalkScriptCommand::~FieldSetTalkScriptCommand()
{
}

FieldRestartIdleCommandsCommand::~FieldRestartIdleCommandsCommand()
{
}

FieldWaitIdleCommandsCommand::~FieldWaitIdleCommandsCommand()
{
}

FieldStartIdleCommandsCommand::~FieldStartIdleCommandsCommand()
{
}

FieldSetTrackRepeatModeCommand::~FieldSetTrackRepeatModeCommand()
{
}

FieldStartTrackCommand::~FieldStartTrackCommand()
{
}

FieldSetEnemyBehaviorCommand::~FieldSetEnemyBehaviorCommand()
{
}

FieldScaleCommand::~FieldScaleCommand()
{
}

FieldFaceObjectCommand::~FieldFaceObjectCommand()
{
}

FieldTurnCommand::~FieldTurnCommand()
{
}

FieldSetMoveSpeedCommand::~FieldSetMoveSpeedCommand()
{
}

FieldSetPositionCommand::~FieldSetPositionCommand()
{
}

FieldSelectEventCommand::~FieldSelectEventCommand()
{
}

FieldMovementModeCommand::~FieldMovementModeCommand()
{
}

FieldWaitMovementCommand::~FieldWaitMovementCommand()
{
}

FieldWaitAlphaFadeCommand::~FieldWaitAlphaFadeCommand()
{
}

FieldAlphaFadeCommand::~FieldAlphaFadeCommand()
{
}

FieldRemoveActorCommand::~FieldRemoveActorCommand()
{
}

FieldSetTimerCommand::~FieldSetTimerCommand()
{
}
