#include "include_asm.h"
#include "vu0.h"
#include "overlays/1070-00/text_00202FB0.h"
#include "overlays/1070-00/text_00284BF0.h"
#include "overlays/1067-00/character_resources.h"
#include "overlays/1067-00/field_sounds.h"
#include "overlays/1067-00/named_actor.h"
#include "overlays/1067-00/field_transition.h"
#include "overlays/1067-00/height_map_object.h"
#include "overlays/1067-00/item_panel.h"
#include "overlays/lib/model.h"
#include "overlays/lib/scene.h"
#include "sdk/main/libc_0013CA60.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/lib/light_random.h"
#include "main/entry_table.h"
#include "sdk/main/libc_guess_0013CD50.h"
#include "overlays/lib/shape.h"
#include "overlays/lib/animation.h"
#include "overlays/1067-00/field_runtime.h"
#include "overlays/1067-00/field_sounds_inlines.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/1067-00/script_field_commands.h"
#include "overlays/1067-00/particle_effects.h"
#include "overlays/1067-00/script_object.h"
#include "main/resident_data.h"
#include "overlays/1067-00/event_actor.h"
#include "overlays/1067-00/field_change.h"
#include "overlays/1067-00/idle_command_list.h"
#include "angle.h"
#include "overlays/1067-00/field_shapes.h"
#include "overlays/lib/link_system.h"
#include "overlays/lib/renderer.h"
#include "overlays/lib/light_list.h"
#include "overlays/lib/transform_owner_inlines.h"
#include "main/sound.h"
#include "overlays/1067-00/field_loader_storage.h"
#include "overlays/1067-00/named_actor_inlines.h"
#include "overlays/lib/depth_of_field.h"
#include "sdk/main/libc_guess_0013C948.h"
#include "main/system.h"
#include "overlays/lib/save_data.h"
#include "overlays/lib/animation_channels.h"
#include "overlays/lib/field_runtime.h"
#include "overlays/1067-00/camera_motion.h"
#include "overlays/1067-00/field_camera.h"
#include "overlays/1067-00/field_loader.h"
#include "overlays/1067-00/player_actor.h"
#include "overlays/1067-00/menu_camera.h"
#include "overlays/1067-00/camera_commands.h"
#include "overlays/1067-00/field_frame.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "overlays/lib/quaternion.h"
#include "overlays/lib/label_widgets.h"
#include "overlays/1067-00/resource_channel.h"
#include "overlays/lib/message_window.h"
#include "overlays/1067-00/field_message_windows.h"
#include "overlays/lib/quaternion_inlines.h"
#include "main/utility.h"
#include "overlays/1067-00/grid_effect.h"
#include "overlays/1067-00/attached_actor.h"
#include "overlays/1067-00/music_loader.h"
#include "ee.h"
#include "overlays/1067-00/segment_clamp_vu0.h"
#include "overlays/1067-00/field_settings.h"
#include "overlays/1067-00/actor_commands.h"
#include "overlays/1067-00/enemy_actor.h"
#include "overlays/1067-00/target_shapes.h"
#include "overlays/1067-00/track_actor.h"
#include "overlays/1067-00/actor_face.h"
#include "overlays/1067-00/transform_list.h"
#include "main/archive.h"
#include "sdk/main/libkernl_00121940.h"
#include "overlays/lib/transitions.h"
#include "overlays/1067-00/resource_loader_list.h"
#include "overlays/1067-00/field_archive.h"
#include "overlays/1067-00/script_field_commands_inlines.h"
#include "overlays/1067-00/model_actor.h"
#include "types.h"
#include "overlays/lib/transform.h"
#include "overlays/lib/emission.h"
#include "overlays/lib/image_model.h"
#include "main/release_queue.h"
#include "overlays/1067-00/field_delta.h"
#include "overlays/1067-00/animation_entries.h"
#include "overlays/1067-00/actor_base.h"
#include "overlays/1067-00/map_shapes.h"
#include "overlays/lib/clip_region.h"
#include "overlays/lib/transform_vu0.h"
#include "overlays/lib/color_model.h"
#include "overlays/lib/shape_vu0.h"
#include "overlays/lib/transform_inlines.h"
#include "overlays/1067-00/vector_load_vu0.h"
#include "overlays/1067-00/map_object_inlines.h"
#include "overlays/lib/camera_context.h"
#include "overlays/1067-00/retained_resource_loader.h"
#include "sdk/main/libc_guess_00137290.h"
#include "clamp.h"
#include "overlays/1070-00/text_00213F40.h"
#include "overlays/lib/character_record.h"
#include "overlays/lib/character.h"
#include "overlays/1067-00/shadow_object.h"
#include "overlays/lib/matrix.h"
#include "overlays/lib/matrix_vu0.h"
#include "overlays/1067-00/rigid_body.h"
#include "main/decode.h"
#include "overlays/lib/panel.h"
#include "overlays/lib/text_widget.h"
#include "overlays/1067-00/character_actor.h"
#include "overlays/lib/grid_emitter.h"
#include "overlays/1067-00/follow_camera.h"
#include "overlays/1067-00/timed_command_list.h"
#include "overlays/1067-00/object_lists.h"
#include "overlays/1067-00/battle_resource_preloader.h"
#include "overlays/1067-00/shape_channel.h"
#include "overlays/lib/tracks.h"
#include "overlays/lib/quaternion_track.h"
#include "overlays/1067-00/context_resource_loader.h"
#include "overlays/1067-00/path_motion.h"
#include "overlays/lib/battle_setup.h"
#include "main/sound_set.h"
#include "overlays/1067-00/resource_requests.h"
#include "overlays/1067-00/buffer_slots.h"
#include "overlays/1067-00/menu_manager.h"
#include "overlays/1067-00/menu_runtime.h"
#include "overlays/1067-00/script_sound_commands.h"
#include "main/main.h"
#include "overlays/1067-00/field_class_154E20_inlines.h"
#include "overlays/lib/color_fade.h"
#include "overlays/1067-00/battle_start.h"

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/debug_setting", func_0020F600);

/**
 * @brief Conditionally set flag bit five according to whether the supplied value is zero.
 * @param object Receiver whose flag byte is updated.
 * @param value Zero to set the flag, or a nonzero value to clear it.
 * @param update Nonzero to update the flag, or zero to preserve it.
 */
void func_0020F6D0(FieldByteFlags8C* object, u32 value, u32 update)
{
    if (update != 0)
    {
        object->unk8c_5 = !value;
    }
}

/**
 * @brief Copy an aligned 16-byte value when the source is present.
 * @param object Receiver containing the aligned destination value.
 * @param source Aligned value to copy, or null to preserve the destination.
 */
void func_0020F710(FieldAlignedValue20* object, const unsigned __int128* source)
{
    if (source != 0)
    {
        object->unk20 = *source;
    }
}

/**
 * @brief Set bit one of the pointed-to receiver's flag byte at offset 0x2C.
 * @param object Owner of the receiver whose flag is set.
 */
void func_0020F730(FieldFlags2COwner* object)
{
    object->unk04->unk2c_1 = 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/debug_setting", func_0020F750);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/debug_setting", func_0020F840);

/**
 * @brief Set bit zero of the pointed-to receiver's flag byte at offset 0x7AF.
 * @param object Owner of the receiver whose flag is set.
 */
void func_0020FAC0(FieldFlags7AFOwner* object)
{
    object->unk04->unk7af_0 = 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/debug_setting", func_0020FAE0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/debug_setting", func_0020FBF0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/debug_setting", func_0020FCF0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/debug_setting", func_0020FE70);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/debug_setting", func_0020FF40);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/debug_setting", func_0020FFE0);

void func_43AC40(void* object);

void func_4781A0(void* object);

extern u8 D_17B8A0[];

/** Partial receiver initialized by func_00215CC0. */
struct FieldInitializedState3C
{
    void* vtable;
    u8 unk04[0x38];
    u8 unk3c;
};

/**
 * @brief Checksum a byte array.
 * @param object Unused receiver.
 * @param data Bytes to checksum.
 * @param count Number of bytes.
 * @return Checksum.
 */
u32 func_00213F40(void* object, const u8* data, s32 count)
{
    u32 checksum = 0x8D3C43F9;
    s32 i;

    for (i = 0; i < count; i++)
    {
        checksum ^= *data++;
        checksum = checksum * 2 + 0x31;
    }

    return checksum;
}

/**
 * @brief Store stamina, limited to zero through 9999 and the effective stamina.
 * @param equipment Character equipment record.
 * @param stamina Stamina to store.
 * @return Stored stamina, or zero for an invalid checksum.
 */
s32 lib_equipment_set_stamina(LibCharacterEquipment* equipment, s32 stamina)
{
    if (equipment->stamina_checksum != (equipment->checksum_salt ^ (equipment->encoded_stamina ^ (equipment->encoded_base_stamina + equipment->encoded_effective_stamina))))
    {
        return 0;
    }

    stamina = limit_value(stamina, 0, 9999);

    if (stamina > (equipment->encoded_effective_stamina ^ 0x7E93))
    {
        stamina = equipment->encoded_effective_stamina ^ 0x7E93;
    }

    equipment->encoded_stamina = stamina ^ 0x7E93;
    equipment->stamina_checksum = stamina_checksum(equipment);
    return stamina;
}

s32 func_002140E0(const FieldCheckedState00* object)
{
    s32 check = object->unk10c ^ (object->unk0a ^ (object->unk06 + object->unk08));

    if (object->unkec != check)
    {
        return 0;
    }

    return object->unk0a ^ 0x7E93;
}

s32 lib_equipment_limit_stamina(FieldCheckedState00* object, s32 value)
{
    value += 32113;
    value = clamp(value, 32113, 42112);
    value -= 32113;
    return value;
}

/**
 * @brief Store luck, limited to zero through 255 and the effective luck.
 * @param equipment Character equipment record.
 * @param luck Luck to store.
 * @return Stored luck, or zero for an invalid checksum.
 */
s32 lib_equipment_set_luck(LibCharacterEquipment* equipment, s32 luck)
{
    if (equipment->luck_checksum != (equipment->checksum_salt ^ (equipment->encoded_luck ^ (equipment->encoded_base_luck + equipment->encoded_effective_luck))))
    {
        return 0;
    }

    luck = limit_value(luck, 0, 255);

    if (luck > (equipment->encoded_effective_luck ^ 0x7E93))
    {
        luck = equipment->encoded_effective_luck ^ 0x7E93;
    }

    equipment->encoded_luck = luck ^ 0x7E93;
    equipment->luck_checksum = luck_checksum(equipment);
    return luck;
}

s32 func_00214200(const FieldCheckedState00* object)
{
    s32 check = object->unk10c ^ (object->unk04 ^ (object->unk00 + object->unk02));

    if (object->unke8 != check)
    {
        return 0;
    }

    return object->unk04 ^ 0x7E93;
}

/**
 * @brief Limit luck to zero through 255.
 * @param luck Luck to limit.
 * @return Limited luck.
 */
s32 LibCharacterEquipment::lib_equipment_limit_luck(s32 luck) const
{
    return limit_value(luck, 0, 255);
}

/**
 * @brief Store the critical rate, limited to zero through 255 and the effective rate.
 * @param record Character record.
 * @param rate Critical rate to store.
 * @return Stored rate, or zero for an invalid checksum.
 */
s32 lib_character_set_critical_rate(LibCharacterRecord* record, s32 rate)
{
    if (record->critical_rate_checksum != (record->checksum_salt ^ (record->encoded_critical_rate ^ (record->encoded_base_critical_rate + record->encoded_effective_critical_rate))))
    {
        return 0;
    }

    rate = limit_value(rate, 0, 255);

    if (rate > (record->encoded_effective_critical_rate ^ 0x7E93))
    {
        rate = record->encoded_effective_critical_rate ^ 0x7E93;
    }

    record->encoded_critical_rate = rate ^ 0x7E93;
    record->critical_rate_checksum = critical_rate_checksum(record);
    return rate;
}

s32 func_00214320(const FieldCheckedState7C* object)
{
    s32 check = object->unka8 ^ (object->unk80 ^ (object->unk7c + object->unk7e));

    if (object->unkac != check)
    {
        return 0;
    }

    return object->unk80 ^ 0x7E93;
}

/**
 * @brief Limit the critical rate to zero through 255.
 * @param rate Critical rate to limit.
 * @return Limited rate.
 */
s32 LibCharacterRecord::lib_character_limit_critical_rate(s32 rate) const
{
    return limit_value(rate, 0, 255);
}

/**
 * @brief Store intelligence, limited by type to 9999 and to the effective intelligence.
 * @param record Character record.
 * @param intelligence Intelligence to store.
 * @return Stored intelligence, or zero for an invalid checksum.
 */
s32 lib_character_set_intelligence(LibCharacterRecord* record, s32 intelligence)
{
    if (record->hit_checksum != (record->checksum_salt ^ (record->encoded_hit ^ (record->encoded_base_hit + record->encoded_effective_hit))))
    {
        return 0;
    }

    intelligence = limit_by_type(record, intelligence, 9999, 9999);

    if (intelligence > (record->encoded_effective_intelligence ^ LIB_CHARACTER_XOR_WORD))
    {
        intelligence = record->encoded_effective_intelligence ^ LIB_CHARACTER_XOR_WORD;
    }

    record->encoded_intelligence = intelligence ^ LIB_CHARACTER_XOR_WORD;
    record->hit_checksum = hit_checksum(record);
    return intelligence;
}

s32 lib_character_get_intelligence(const FieldCheckedState7C* object)
{
    u32 check = object->unka8 ^ (object->unk60 ^ (object->unk58 + object->unk5c));

    if (object->unka0 != check)
    {
        return 0;
    }

    return object->unk6c ^ LIB_CHARACTER_XOR_WORD;
}

/**
 * @brief Limit agility by type to 9999.
 * @param record Character record.
 * @param agility Agility to limit.
 * @return Limited agility.
 */
s32 func_002144E0(const LibCharacterRecord* record, s32 agility)
{
    return limit_by_type(record, agility, 9999, 9999);
}

/**
 * @brief Store HIT, limited by type to 9999 and to the effective HIT.
 * @param record Character record.
 * @param hit HIT to store.
 * @return Stored HIT, or zero for an invalid checksum.
 */
s32 lib_character_set_hit(LibCharacterRecord* record, s32 hit)
{
    if (record->hit_checksum != (record->checksum_salt ^ (record->encoded_hit ^ (record->encoded_base_hit + record->encoded_effective_hit))))
    {
        return 0;
    }

    hit = limit_by_type(record, hit, 9999, 9999);

    if (hit > (record->encoded_effective_hit ^ LIB_CHARACTER_XOR_WORD))
    {
        hit = record->encoded_effective_hit ^ LIB_CHARACTER_XOR_WORD;
    }

    record->encoded_hit = hit ^ LIB_CHARACTER_XOR_WORD;
    record->hit_checksum = hit_checksum(record);
    return hit;
}

s32 func_00214650(const FieldCheckedState7C* object)
{
    u32 check = object->unka8 ^ (object->unk60 ^ (object->unk58 + object->unk5c));

    if (object->unka0 != check)
    {
        return 0;
    }

    return object->unk60 ^ LIB_CHARACTER_XOR_WORD;
}

/**
 * @brief Limit agility by type to 9999.
 * @param record Character record.
 * @param agility Agility to limit.
 * @return Limited agility.
 */
s32 func_00214690(const LibCharacterRecord* record, s32 agility)
{
    return limit_by_type(record, agility, 9999, 9999);
}

/**
 * @brief Store the effective agility, limited by type to 9999.
 *
 * It then compares the new value with the effective agility it just stored, so
 * the recursive step never runs.
 * @param record Character record.
 * @param agility Effective agility.
 * @return Stored effective agility, or zero for an invalid checksum.
 */
s32 lib_character_set_effective_agility(LibCharacterRecord* record, s32 agility)
{
    if (record->agility_checksum != (record->checksum_salt ^ (record->encoded_agility ^ (record->encoded_base_agility + record->encoded_effective_agility))))
    {
        return 0;
    }

    agility = limit_by_type(record, agility, 9999, 9999);
    record->encoded_effective_agility = agility ^ LIB_CHARACTER_XOR_WORD;
    record->agility_checksum = agility_checksum(record);

    if (agility < character_effective_agility(record))
    {
        set_effective_agility_again(record, agility);
    }

    return agility;
}

s32 lib_character_get_effective_agility(const FieldCheckedState7C* object)
{
    u32 check = object->unka8 ^ (object->unk54 ^ (object->unk4c + object->unk50));

    if (object->unk9c != check)
    {
        return 0;
    }

    return object->unk50 ^ LIB_CHARACTER_XOR_WORD;
}

/**
 * @brief Limit agility by type to 9999.
 * @param record Character record.
 * @param agility Agility to limit.
 * @return Limited agility.
 */
s32 func_00214910(const LibCharacterRecord* record, s32 agility)
{
    return limit_by_type(record, agility, 9999, 9999);
}

/**
 * @brief Store defense, limited by type to 9999 or 99999 and to the effective defense.
 * @param record Character record.
 * @param defense Defense to store.
 * @return Stored defense, or zero for an invalid checksum.
 */
s32 lib_character_set_defense(LibCharacterRecord* record, s32 defense)
{
    if (record->defense_checksum != (record->checksum_salt ^ (record->encoded_defense ^ (record->encoded_base_defense + record->encoded_effective_defense))))
    {
        return 0;
    }

    defense = limit_by_type_above(record, defense, 9999, 9999, 99999, 99999);

    if (defense > (record->encoded_effective_defense ^ LIB_CHARACTER_XOR_WORD))
    {
        defense = record->encoded_effective_defense ^ LIB_CHARACTER_XOR_WORD;
    }

    record->encoded_defense = defense ^ LIB_CHARACTER_XOR_WORD;
    record->defense_checksum = defense_checksum(record);
    return defense;
}

s32 func_00214AA0(const FieldCheckedState7C* object)
{
    u32 check = object->unka8 ^ (object->unk48 ^ (object->unk40 + object->unk44));

    if (object->unk98 != check)
    {
        return 0;
    }

    return object->unk48 ^ LIB_CHARACTER_XOR_WORD;
}

/**
 * @brief Limit defense by type to 9999 or 99999.
 * @param record Character record.
 * @param defense Defense to limit.
 * @return Limited defense.
 */
s32 lib_character_limit_defense(const LibCharacterRecord* record, s32 defense)
{
    return limit_by_type_above(record, defense, 9999, 9999, 99999, 99999);
}

/**
 * @brief Store attack, limited by type to 9999 or 99999 and to the effective attack.
 * @param record Character record.
 * @param attack Attack to store.
 * @return Stored attack, or zero for an invalid checksum.
 */
s32 lib_character_set_attack(LibCharacterRecord* record, s32 attack)
{
    if (record->attack_checksum != (record->checksum_salt ^ (record->encoded_attack ^ (record->encoded_base_attack + record->encoded_effective_attack))))
    {
        return 0;
    }

    attack = limit_by_type(record, attack, 9999, 99999);

    if (attack > (record->encoded_effective_attack ^ LIB_CHARACTER_XOR_WORD))
    {
        attack = record->encoded_effective_attack ^ LIB_CHARACTER_XOR_WORD;
    }

    record->encoded_attack = attack ^ LIB_CHARACTER_XOR_WORD;
    record->attack_checksum = attack_checksum(record);
    return attack;
}

s32 func_00214C70(const FieldCheckedState7C* object)
{
    u32 check = object->unka8 ^ (object->unk3c ^ (object->unk34 + object->unk38));

    if (object->unk94 != check)
    {
        return 0;
    }

    return object->unk3c ^ LIB_CHARACTER_XOR_WORD;
}

/**
 * @brief Limit attack by type to 9999 or 99999.
 * @param record Character record.
 * @param attack Attack to limit.
 * @return Limited attack.
 */
s32 lib_character_limit_attack(const LibCharacterRecord* record, s32 attack)
{
    return limit_by_type(record, attack, 9999, 99999);
}

/**
 * @brief Store fury, limited to zero through the maximum.
 * @param fury Displayed fury.
 * @return Stored fury.
 */
float LibCharacterRecord::lib_character_set_fury(float fury)
{
    return set_character_fury(this, fury);
}

float func_00214DA0(const FieldFloatState30* object)
{
    return 0.0625f * object->unk30;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/debug_setting", func_00214DC0);

/**
 * @brief Store MP, limited by type and to the maximum MP, and update the down flag.
 *
 * Flag bit 0 is set when MP or HP is zero and cleared once both are above it.
 * @param record Character record.
 * @param mp MP to store.
 * @return Stored MP, or zero for an invalid checksum.
 */
s32 lib_character_set_mp(LibCharacterRecord* record, s32 mp)
{
    if (record->mp_checksum != (record->checksum_salt ^ (record->encoded_mp ^ (record->encoded_base_mp + record->encoded_max_mp))))
    {
        add_character_flags(record, 1);
        return 0;
    }

    mp = limit_by_type(record, mp, 99999, 99999999);

    if (mp > decoded_max_mp(record))
    {
        mp = decoded_max_mp(record);
    }

    if (mp == 0)
    {
        add_character_flags(record, 1);
    }

    if (mp != 0 && (record->encoded_hp ^ LIB_CHARACTER_XOR_WORD) != 0)
    {
        remove_character_flags(record, 1);
    }

    record->encoded_mp = mp ^ LIB_CHARACTER_XOR_WORD;
    record->mp_checksum = record->checksum_salt ^ (record->encoded_mp ^ (record->encoded_base_mp + record->encoded_max_mp));
    return mp;
}

/**
 * @brief Decode current MP, flagging the record when its checksum fails.
 * @param record Character record.
 * @return Current MP, or zero for an invalid checksum.
 */
u32 lib_character_get_mp(LibCharacterRecord* record)
{
    u32 first = record->encoded_base_mp;
    u32 salt = record->encoded_max_mp;
    u32 key = character_checksum_salt(record);
    u32 encoded = record->encoded_mp;
    u32 checksum = record->mp_checksum;

    if (checksum != ((first + salt) ^ encoded ^ key))
    {
        u32 flags = record->encoded_flags;
        s32 flag_salt = record->encoded_experience;

        if (record->flags_experience_checksum == ((flags + key) ^ flag_salt ^ key))
        {
            record->encoded_flags = ((flags ^ LIB_CHARACTER_XOR_WORD) | 1) ^ LIB_CHARACTER_XOR_WORD;
            s32 current_salt = record->encoded_experience;
            record->flags_experience_checksum = ((record->encoded_flags + record->checksum_salt) ^ current_salt) ^ record->checksum_salt;
        }

        return 0;
    }

    return encoded ^ LIB_CHARACTER_XOR_WORD;
}

/**
 * @brief Limit MP by type to 99999 or 99999999.
 * @param record Character record.
 * @param mp MP to limit.
 * @return Limited MP.
 */
s32 func_002150D0(const LibCharacterRecord* record, s32 mp)
{
    return limit_by_type(record, mp, 99999, 99999999);
}

/**
 * @brief Keep only the given flag bits after validating the flags/experience checksum.
 * @param record Character record.
 * @param bits Bits to keep.
 * @return Updated flags, or five for an invalid checksum.
 */
u32 lib_character_mask_flags(LibCharacterRecord* record, u32 bits)
{
    if (record->flags_experience_checksum != (((record->encoded_flags + record->checksum_salt) ^ record->encoded_experience) ^ record->checksum_salt))
    {
        return 5;
    }

    u32 value = record->encoded_flags;
    record->encoded_flags = ((value ^ LIB_CHARACTER_XOR_WORD) & bits) ^ LIB_CHARACTER_XOR_WORD;
    record->flags_experience_checksum = ((record->encoded_flags + record->checksum_salt) ^ record->encoded_experience) ^ record->checksum_salt;
    return record->encoded_flags ^ LIB_CHARACTER_XOR_WORD;
}

/**
 * @brief Store HP, limited by type and to the maximum HP, and update the down flag.
 *
 * Flag bit 0 is set when HP or MP is zero and cleared once both are above it.
 * @param record Character record.
 * @param hp HP to store.
 * @return Stored HP, or zero for an invalid checksum.
 */
s32 lib_character_set_hp(LibCharacterRecord* record, s32 hp)
{
    if (record->hp_checksum != (record->checksum_salt ^ (record->encoded_hp ^ (record->encoded_base_hp + record->encoded_max_hp))))
    {
        add_character_flags(record, 1);
        return 0;
    }

    hp = limit_by_type(record, hp, 99999, 99999999);

    if (hp > decoded_max_hp(record))
    {
        hp = decoded_max_hp(record);
    }

    if (hp == 0)
    {
        add_character_flags(record, 1);
    }

    if (hp != 0 && (record->encoded_mp ^ LIB_CHARACTER_XOR_WORD) != 0)
    {
        remove_character_flags(record, 1);
    }

    record->encoded_hp = hp ^ LIB_CHARACTER_XOR_WORD;
    record->hp_checksum = record->checksum_salt ^ (record->encoded_hp ^ (record->encoded_base_hp + record->encoded_max_hp));
    return hp;
}

/**
 * @brief Decode current HP, flagging the record when its checksum fails.
 * @param record Character record.
 * @return Current HP, or zero for an invalid checksum.
 */
u32 lib_character_get_hp(LibCharacterRecord* record)
{
    u32 first = record->encoded_base_hp;
    u32 salt = record->encoded_max_hp;
    u32 key = character_checksum_salt(record);
    u32 encoded = record->encoded_hp;
    u32 checksum = record->hp_checksum;

    if (checksum != ((first + salt) ^ encoded ^ key))
    {
        u32 flags = record->encoded_flags;
        s32 flag_salt = record->encoded_experience;

        if (record->flags_experience_checksum == ((flags + key) ^ flag_salt ^ key))
        {
            record->encoded_flags = ((flags ^ LIB_CHARACTER_XOR_WORD) | 1) ^ LIB_CHARACTER_XOR_WORD;
            s32 current_salt = record->encoded_experience;
            record->flags_experience_checksum = ((record->encoded_flags + record->checksum_salt) ^ current_salt) ^ record->checksum_salt;
        }

        return 0;
    }

    return encoded ^ LIB_CHARACTER_XOR_WORD;
}

/**
 * @brief Limit MP by type to 99999 or 99999999.
 * @param record Character record.
 * @param mp MP to limit.
 * @return Limited MP.
 */
s32 func_002154A0(const LibCharacterRecord* record, s32 mp)
{
    return limit_by_type(record, mp, 99999, 99999999);
}

/**
 * @brief Set flag bits after validating the flags/experience checksum.
 * @param record Character record.
 * @param bits Bits to set.
 * @return Updated flags, or five for an invalid checksum.
 */
u32 lib_character_add_flags(LibCharacterRecord* record, u32 bits)
{
    if (record->flags_experience_checksum != (((record->encoded_flags + record->checksum_salt) ^ record->encoded_experience) ^ record->checksum_salt))
    {
        return 5;
    }

    u32 value = record->encoded_flags;
    record->encoded_flags = ((value ^ LIB_CHARACTER_XOR_WORD) | bits) ^ LIB_CHARACTER_XOR_WORD;
    record->flags_experience_checksum = ((record->encoded_flags + record->checksum_salt) ^ record->encoded_experience) ^ record->checksum_salt;
    return record->encoded_flags ^ LIB_CHARACTER_XOR_WORD;
}

/**
 * @brief Limit the level to zero through 255.
 * @param level Level to limit.
 * @return Limited level.
 */
s32 LibCharacterRecord::lib_character_limit_level(s32 level) const
{
    return limit_value(level, 0, 255);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/debug_setting", func_002155D0);

void func_002156B0(void* object)
{
    func_43AC40((u8*)object + 0x20);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/debug_setting", func_002156D0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/debug_setting", func_002157E0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/debug_setting", func_00215840);

/** Initialize the receiver's table pointer and state byte after its helper. */
void* func_00215CC0(void* object)
{
    FieldInitializedState3C* state = (FieldInitializedState3C*)object;
    func_4781A0(object);
    state->vtable = D_17B8A0;
    state->unk3c = 13;
    return object;
}

// TODO: the file this function came from was built with other compiler settings than the rest of this unit.
#pragma push
#pragma optimization_level 4
/** @brief Destroy the sound object. */
FieldScriptSound::~FieldScriptSound()
{
}
#pragma pop

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/debug_setting", func_00215DE0);

void func_00215EB0(void* object)
{
}

s32 func_00215EC0(void* object)
{
    return 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/debug_setting", func_00215ED0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/debug_setting", func_00215EE0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/debug_setting", func_00215EF0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/debug_setting", func_00215F00);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/debug_setting", func_00215F10);
