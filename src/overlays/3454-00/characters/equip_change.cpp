#include "overlays/3454-00/characters/equip_change.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_records.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_effect_body.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/characters/base_polygon.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/character_status.h"
#include "overlays/3454-00/battle_data_read_manager.h"
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3454-00/system/battle_setup.h"
#include "overlays/3454-00/battle_items.h"

class FieldMotionBlend;

struct Battle263530Object8;
class Battle2639A0Object2;
class Battle2639A0Object3;
struct Battle2705C0Object6;

struct Battle2AE820Object4;

extern Battle2AE820Object4 D_3DCA90[];
extern u16 D_3DD620[];
extern u8 D_3DD638[];

class Battle263530Object7
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(s32 value0, float value1, s32 value2, s32 value3);

    u8 unk04[0x2C];
    FieldVec4A unk30;
    u8 unk40[0x10];
    LibScene* unk50;
    s8 unk54;
    u8 unk55[0x3];
    s32 unk58;
    u8 unk5c[0x74];
    Battle263530Object8* unkd0;
    s32 unkd4;
    s32 unkd8;
    u8 unkdc[0x114];
    u8 unk1f0[36];
    s32 unk214[31];
    FieldShapeResource* unk290;
    u8 unk294[0x60];
    s32 unk2f4;
    u8 unk2f8[0xAC];
    s32 unk3a4;
    u8 unk3a8[0x180];
    void* unk528;
    u8 unk52c[0x828];
    s32 unkd54;
};

struct Battle263530Object
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0c;
    s32 unk10;
    s32 unk14;
};

struct Battle263530Object9
{
    s32 unk00;
    s32 unk04;
    FieldMotionBlend* unk08;
    u8 unk0c[0x201];
    u8 unk20d;
    u8 unk20e[0x12];
};

struct Battle263530Object8
{
    Battle263530Object9 unk00[1];
};

struct Battle263530Object4
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0c;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1c;
};

struct Battle263530Object5
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0c;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1c;
};

u8 create_battle_model(BattleStage* self, void* object, void* object2, LibLightList* object3, void* object4, LibRenderer* object5, u8 value,
                       s32 value2, u8 value3);

void set_model_color_factor(Battle2705C0Object6* self, const FieldVec4A* color, s32 index);

void set_model_color_factor(Battle2705C0Object6* self, const FieldVec4A* color, s32 index);

/**
 * @brief Once the old model is gone, build the actor's model again from the file with the new weapon.
 *
 * Also binds the collision shapes and the motions to the new model, and leaves it invisible so that it can fade
 * in.
 *
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void BattleWeaponChanger::update()
{
    Battle263530Object7* actor;
    Battle263530Object8* motions;
    s32 motion_count;
    s32 i;
    void* shape_data;
    void* model;

    if (unk28 != 0)
    {
        actor = unk1c;
        ((BattleMotionPlayer*)actor->unk1f0)->release();
        ((BattleActor*)actor)->free_tint_palettes();
        resident_decode_resource_block(g_resident_resource_decoder, unk20, (void*)unk24, 0);
        Battle263530Object* joint = (Battle263530Object*)actor->unk214;
        s32 joint_index = 0;

        do
        {
            joint->unk00 = 0;
            joint->unk04 = 0;
            joint_index += 6;
            joint->unk08 = 0;
            joint->unk0c = 0;
            joint->unk10 = 0;
            joint->unk14 = 0;
            joint++;
        } while (joint_index < 0x19);

        joint->unk00 = 0;
        load_model_data((BattleStage*)actor, (void*)unk24, 1);
        create_battle_model((BattleStage*)actor, g_battle->app->display, g_update_list, g_light_list, g_display_manager,
                            (LibRenderer*)g_renderer, 1, 2, 0);
        ((BattleEffectBody*)actor)->set_model_fog(g_battle->app->camera->camera->fog_enabled);
        shape_data = (void*)battle_get_indexed_entry((BattleIndexedData*)&unk14, 2);
        memcpy(shape_data, (void*)actor->unkd54, battle_get_indexed_entry((BattleIndexedData*)&unk14, 3) - (s32)shape_data);

        if (shape_data != 0)
        {
            if (actor->unk290 != 0)
            {
                operator delete(actor->unk528);
                actor->unk528 = 0;
                delete actor->unk290;
                actor->unk290 = 0;
            }

            actor->unk290 = new (0) FieldShapeResource;
            bind_shape_resource(actor->unk290, shape_data);
            bind_shape_transforms(actor->unk290, actor->unk50);
            actor->unk2f4 = actor->unk58;
            actor->unk3a4 = actor->unk58;
        }

        motion_count = actor->unkd8;
        motions = actor->unkd0;

        for (i = 0; i < motion_count; i++)
        {
            model = actor->unk50;

            if (model != 0 && &motions->unk00[i] != 0)
            {
                if (motions->unk00[i].unk20d != 0)
                {
                    FieldMotionBlend* old_track = motions->unk00[i].unk08;

                    delete old_track;

                    motions->unk00[i].unk08 = 0;
                    ((LibAnimation*)((s32)&motions->unk00[i] + 0xB0))->lib_animation_clear_targets();
                }

                lib_animation_bind_targets((void*)((s32)&motions->unk00[i] + 0xB0), model);
                motions->unk00[i].unk00 = (s32)model;
                motions->unk00[i].unk04 = (s32)lib_find_named_entry((LibEntryManager*)model, g_bip01_text);
                motions->unk00[i].unk20d = 1;
            }

            Battle263530Object4* channel_nodes = (Battle263530Object4*)((s32)&motions->unk00[i] + 0x10);
            s32 node_index = 0;
            Battle263530Object5* joint_numbers = ((Battle263530Object5*)D_3DCA90);

            do
            {
                node_index += 8;
                channel_nodes->unk00 = actor->unk214[joint_numbers->unk00];
                channel_nodes->unk04 = actor->unk214[joint_numbers->unk04];
                channel_nodes->unk08 = actor->unk214[joint_numbers->unk08];
                channel_nodes->unk0c = actor->unk214[joint_numbers->unk0c];
                channel_nodes->unk10 = actor->unk214[joint_numbers->unk10];
                channel_nodes->unk14 = actor->unk214[joint_numbers->unk14];
                channel_nodes->unk18 = actor->unk214[joint_numbers->unk18];
                channel_nodes->unk1c = actor->unk214[joint_numbers->unk1c];
                joint_numbers++;
                channel_nodes++;
            } while (node_index < 0x10);
        }

        actor->unkd4 = -1;
        actor->func_slot20(0, 0.0f, 1, 0);
        ((BattleEffectBody*)actor)->motion_player.advance(0, 0, 0.0f);
        find_face_parts((BattlePlayerActor*)actor);
        ((BattleEffectBody*)actor)->func_002709E0(0, 1);
        lib_scene_set_part_markers(actor->unk50);
        actor->unk54 = 1;
        g_battle->app->effects->reattach_model_effects((BattleModelObject*)actor);
        FieldVec4A color = actor->unk30;
        ((BattleEffectBody*)actor)->set_visible(1);
        color.w = 0.001f;
        set_model_color_factor((Battle2705C0Object6*)actor, (const FieldVec4A*)&color, 1);
        ((BattleModelObject*)actor)->set_model_render_mode(2);
        unk28 = 0;
    }
}

struct Battle2639A0ObjectBitsf
{
    u8 bit0 : 1;
    u8 bit1 : 7;
};

class Battle2639A0Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20();

    virtual void func_slot24();

    virtual void func_slot28();

    virtual void func_slot2C();

    virtual void func_slot30();

    virtual void func_slot34();

    virtual void func_slot38();

    virtual void func_slot3C();

    virtual void func_slot40();

    virtual void func_slot44();

    virtual void func_slot48();

    virtual void func_slot4C();

    virtual void func_slot50();

    virtual void func_slot54();

    virtual void func_slot58();

    virtual void func_slot5C();

    virtual void func_slot60();

    virtual void func_slot64();

    virtual void func_slot68();

    virtual void func_slot6C();

    virtual void func_slot70();

    virtual void func_slot74();

    virtual void func_slot78();

    virtual void func_slot7C();

    virtual void func_slot80();

    virtual void func_slot84();

    virtual void func_slot88();

    virtual void func_slot8C();

    virtual void func_slot90();

    virtual void func_slot94();

    virtual void func_slot98();

    virtual void func_slot9C();

    virtual void func_slotA0();

    virtual void func_slotA4();

    virtual void func_slotA8();

    virtual void func_slotAC();

    virtual void func_slotB0();

    virtual void func_slotB4();

    virtual void func_slotB8();

    virtual void func_slotBC();

    virtual void func_slotC0();

    virtual void func_slotC4();

    virtual void func_slotC8();

    virtual void func_slotCC();

    virtual void func_slotD0();

    virtual void func_slotD4();

    virtual void func_slotD8();

    virtual void func_slotDC();

    virtual void func_slotE0();

    virtual void func_slotE4();

    virtual void func_slotE8();

    virtual void func_slotEC();

    virtual void func_slotF0();

    virtual void func_slotF4();

    virtual void func_slotF8();

    virtual void func_slotFC();

    virtual void func_slot100();

    virtual void func_slot104();

    virtual void func_slot108();

    virtual void func_slot10C(s32 value0);

    u8 unk04[0xB];
    union
    {
    u8 unk0f;
    Battle2639A0ObjectBitsf unk0f_bits;
    };
    u8 unk10[0x20];
    FieldVec4A unk30;
    u8 unk40[0x250];
    Battle2639A0Object3* unk290;
    u8 unk294[0x294];
    void* unk528;
    u8 unk52c[0x16];
    u8 overrides_knockback_power : 1;
    u8 overrides_knockback_resistance : 1;
    u8 unk542_2 : 1;
    u8 suppresses_hits : 1;
    u8 renews_disable_2 : 1;
    u8 is_changing_equipment : 1;
    u8 renews_disable_4 : 1;
    u8 is_updating_conditions : 1;
    u8 unk543[0x641];
    LibCharacterRecord* unkb84;
    u8 unkb88[0x34];
    Battle2639A0Object2* unkbbc[1];
};

class Battle2639A0Object2
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();
};

class Battle2639A0Object3
{
public:
    u8 unk00[0xC];

    virtual void func_slot08(s32 value0);
};

class Battle2639A0Object5
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    u8 unk04[0x24];
    s8 unk28;
};

void set_model_color_factor(Battle2705C0Object6* self, const FieldVec4A* color, s32 index);

/**
 * @brief Run an equipment change: fade the actor out, read the new model file, swap the model and fade the actor in.
 *
 * Poison is taken off before the swap and put back afterward. Two step counters run side by side, one for the
 * actor and one for the file.
 *
 */
void BattleEquipmentChange::update()
{
    FieldVec4A fade_color;
    FieldVec4A appear_color;

    switch (unk28)
    {
    case 0:
        ((BattleModelObject*)unk14)->set_model_render_mode(2);
        unk28++;
        break;
    case 1:
        Battle2639A0Object* fading_actor = unk14;
        fade_color.x = fading_actor->unk30.x;
        fade_color.y = fading_actor->unk30.y;
        fade_color.z = fading_actor->unk30.z;
        fade_color.w = fading_actor->unk30.w;

        if (!(fade_color.w <= 0.0f))
        {
            fade_color.w -= 0.17f * (float)g_battle->frame_ticks;

            if (fade_color.w <= 0.0f)
            {
                fade_color.w = 0.0f;
            }
        }

        set_model_color_factor((Battle2705C0Object6*)fading_actor, (const FieldVec4A*)&fade_color, 1);

        if (fade_color.w <= 0.0f)
        {
            ((BattleEffectBody*)fading_actor)->set_visible(0);
            fading_actor->func_slot60();

            if (character_flags(fading_actor->unkb84) & 8)
            {
                unk2b = 1;
                ((BattleActor*)fading_actor)->cure_poison(1);
            }
            else
            {
                unk2b = 0;
            }

            unk28++;
        }

        break;
    case 2:
        unk2a++;

        if (unk2a >= 2)
        {
            Battle2639A0Object* hidden_actor = unk14;
            hidden_actor->unk0f |= 1;
            unk2a = 0;
            unk28++;
        }

        break;
    case 3:
        if (unk29 >= 2)
        {
            Battle2639A0Object* stripped_actor = unk14;

            for (s32 i = 0; i < 4; i++)
            {
                Battle2639A0Object2* trail = stripped_actor->unkbbc[i];

                if (trail != 0)
                {
                    lib_object_detach_owner(trail);
                    stripped_actor->unkbbc[i]->func_slot10();
                    stripped_actor->unkbbc[i] = 0;
                }
            }

            if (stripped_actor->unk290 != 0)
            {
                operator delete(stripped_actor->unk528);
                stripped_actor->unk528 = 0;
                Battle2639A0Object3* old_shape = stripped_actor->unk290;

                if (old_shape != 0)
                {
                    old_shape->func_slot08(1);
                }

                stripped_actor->unk290 = 0;
            }

            ((BattleModelObject*)stripped_actor)->release_battle_model();
            unk1c->unk28 = 1;
            unk28++;
        }

        break;
    case 4:
        unk2a++;

        if (unk2a >= 4)
        {
            unk14->unk0f &= ~1;
            ((BattleActor*)unk14)->create_tint_palettes();
            unk14->func_slot64();
            unk2a = 0;
            unk28++;
        }

        break;
    case 5:
        if (unk2b != 0)
        {
            ((BattleActor*)unk14)->poison_actor(1);
        }

        unk28++;
        break;
    case 6:
        Battle2639A0Object* appearing_actor = unk14;
        appear_color = appearing_actor->unk30;

        if (appear_color.w < 1.0f)
        {
            appear_color.w += 0.17f * (float)g_battle->frame_ticks;

            if (!(appear_color.w < 1.0f))
            {
                appear_color.w = 1.0f;
            }
        }

        set_model_color_factor((Battle2705C0Object6*)appearing_actor, (const FieldVec4A*)&appear_color, 1);

        if (!(appear_color.w < 1.0f))
        {
            ((BattleModelObject*)appearing_actor)->set_model_render_mode(0);
            unk28++;
        }

        break;
    default:
        lib_object_detach_owner(unk1c);
        unk1c->func_slot10();
        BattleStatus* status = g_battle->status;
        status->unk08_bits.is_changing_equipment = 0;
        unk14->func_slot10C((s32)status);
        unk14->is_changing_equipment = 0;
        lib_object_detach_owner(this);
        destroy();
        return;
    }

    switch (unk29)
    {
    case 0:
        unk24 = ((BattleDataReadManager*)file_reader)->queue_request(unk2c, unk20, 0, 0, 0, 0, 0x34BC0, 1);

        if (unk24 >= 0)
        {
            unk29++;
        }

        break;
    case 1:
        if (((BattleDataReadManager*)file_reader)->get_request_state(unk24) == 0)
        {
            ((BattleDataReadManager*)file_reader)->take_data(unk24);
            unk29++;
        }

        break;
    }
}

/** @brief Called when the equipment changed; nothing to do for this actor. */
void BattlePlayerActor::on_equipment_changed()
{
}

/**
 * @brief Called after the actor's model was swapped; nothing to do for this actor.
 */
void BattlePlayerActor::func_00263EB0()
{
}

/**
 * @brief Called before the actor's model is swapped; nothing to do for this actor.
 */
void BattlePlayerActor::func_00263EC0()
{
}

struct Battle263ED0Team
{
    u8 unk00[0x78];
    BattlePlayerActor* unk78[11];
    void* unka4[11];
};

/**
 * @brief Compute the checksum of an item record.
 * @param record Record to read.
 * @return Checksum.
 */
static inline u16 item_checksum(ItemCreationAllocationRecord* record)
{
    return (0x83CF << record->checksum_shift) ^ ((((const u16*)record)[4] + (((const u16*)record)[0] + ((const u16*)record)[2])) ^
                                                 (((const u16*)record)[1] + (((const u16*)record)[3] + ((const u16*)record)[5])));
}

/**
 * @brief Test whether the checksum of an item record is wrong.
 * @param record Record to test.
 * @return True if it is wrong.
 */
static inline bool is_item_invalid(ItemCreationAllocationRecord* record)
{
    u16 stored = record->checksum;
    return stored != item_checksum(record);
}

/**
 * @brief Return the definition number of an item record.
 * @param record Record to read.
 * @return Definition number, or 0 if the checksum is wrong.
 */
static inline u16 item_definition_index(ItemCreationAllocationRecord* record)
{
    if (is_item_invalid(record))
    {
        return 0;
    }

    return record->definition_factors.bits.definition_index;
}

/**
 * @brief Find an actor in a team.
 * @param team Team to search.
 * @param object Actor to find.
 * @return Member number, or -1 if the actor is not in the team.
 */
static inline s32 find_member(Battle263ED0Team* team, BattlePlayerActor* object)
{
    BattlePlayerActor** member = team->unk78;

    for (s32 i = 0; i < 11; member++, i++)
    {
        if (*member == object)
        {
            return i;
        }
    }

    return -1;
}

/**
 * @brief Prepare a weapon loader for an actor.
 * @param target Loader to change.
 * @param object Actor.
 * @param resource Resource number.
 */
static inline void start(BattleWeaponChanger* target, BattlePlayerActor* object, s32 resource)
{
    target->unk1c = (Battle263530Object7*)(object);
    Battle263ED0Team* team = (Battle263ED0Team*)g_battle->app->characters;
    set_indexed_data((BattleIndexedData*)&target->unk14, (BattleIndexedDataBlock*)(team->unka4[find_member(team, object)]));
    target->unk24 = battle_get_indexed_entry((BattleIndexedData*)&target->unk14, 1);
    target->unk20 = (ResidentResourceHeader*)(resource);
    target->unk28 = 0;
}

/**
 * @brief Return the weapon variant of an item definition.
 * @param index Definition number.
 * @return Weapon variant.
 */
static inline u16 weapon_kind(u16 index)
{
    return g_item_catalog[index].weapon_variant;
}

/**
 * @brief Refresh an actor's equipment and prepare the change of its model.
 *
 * The stamina of the equipment is kept. The test for a new weapon model is always overruled, so the function
 * returns before it loads a model.
 *
 * @param self Equipment change to prepare.
 * @param actor Actor whose equipment changed.
 * @return 1 if a model change was started, otherwise 0.
 */
s32 start_equipment_change(BattleEquipmentChange* self, BattlePlayerActor* actor)
{
    LibCharacterEquipment* equipment = actor->get_equipment();

    if (equipment == 0)
    {
        return 0;
    }

    s32 item_id = equipment_item_id(equipment, 0);
    ItemCreationAllocationRecord* item = find_item_record(g_game_state, item_id);
    g_battle->status->unk07_bits.commands_on_cooldown |= 4;

    if (item == 0)
    {
        s32 stamina = equipment_stamina(actor->get_equipment());
        actor->refresh_equipment();
        set_equipment_stamina(actor->get_equipment(), stamina);
        return 0;
    }

    s32 kind = weapon_kind(item_definition_index(item));

    bool changed = false;

    if ((s8)actor->weapon_variant != kind)
    {
        changed = true;
    }

    s32 stamina = equipment_stamina(actor->get_equipment());
    actor->refresh_equipment();
    set_equipment_stamina(actor->get_equipment(), stamina);
    changed = false;

    if (!changed)
    {
        return 0;
    }

    s32 type = actor->record->character_id;

    if (type == 1 && g_battle->status->unk09_bits.locks_fayt_weapon)
    {
        return 0;
    }

    if (type == 2 && g_battle->status->unk09_bits.locks_cliff_weapon)
    {
        return 0;
    }

    self->unk1c = (Battle2639A0Object5*)((BattleWeaponChanger*)new (0) BattleWeaponChanger);

    if (((BattleWeaponChanger*)self->unk1c) == 0)
    {
        return 0;
    }

    g_update_list->append_node(((BattleWeaponChanger*)self->unk1c), -1);
    self->unk14 = (Battle2639A0Object*)(actor);
    actor->weapon_variant = kind;
    actor->is_changing_equipment = 1;
    g_battle->status->unk08_bits.is_changing_equipment = 1;
    self->unk20 = g_battle->app->menu->texture_buffer;
    start(((BattleWeaponChanger*)self->unk1c), actor, self->unk20);

    if (type == 1 && g_battle->status->unk09_bits.has_alternate_fayt_weapon)
    {
        if (kind <= 9)
        {
            self->unk2c = 0x11E1;
        }
        else
        {
            self->unk2c = 0x11E2;
        }
    }
    else
    {
        s32 index = actor->record->character_id - 1;
        s32 variant = actor->get_equipment()->character_resource_variant;
        self->unk2c = D_3DD620[index] + (kind + D_3DD638[index] * variant);
    }

    return 1;
}

/** @brief Construct an equipment change that has not started. */
BattleEquipmentChange::BattleEquipmentChange()
{
    file_reader = g_battle->app->file_reader;
    unk28 = 0;
    unk29 = 0;
    unk2a = 0;
}
