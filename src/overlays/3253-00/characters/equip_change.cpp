#include "overlays/3253-00/characters/equip_change.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_records.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3253-00/characters/animation_manager.h"
#include "overlays/3253-00/characters/base_polygon.h"
#include "overlays/3253-00/characters/character_element_palette.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/character_status.h"
#include "overlays/3253-00/interface/data_read_manager.h"
#include "overlays/3253-00/interface/effect_manager.h"
#include "overlays/3253-00/system/battle_setup.h"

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
    u8 unk52c[0x838];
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
    Battle263530Object3* unk08;
    u8 unk0c[0x201];
    u8 unk20d;
    u8 unk20e[0x12];
};

struct Battle263530Object8
{
    Battle263530Object9 unk00[1];
};

class Battle263530Object3
{
public:
    u8 unk00[0xC];

    virtual void func_slot08(s32 value0);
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

u8 create_battle_model(Battle270B40Object4* self, void* object, void* object2, LibLightList* object3, void* object4, Battle270B40Object6* object5, u8 value,
                       s32 value2, u8 value3);

void set_model_color_factor(Battle2705C0Object6* self, const FieldVec4A* color, s32 index);

void set_model_render_mode(Battle270480Object4* self, u8 value);

void set_model_color_factor(Battle2705C0Object6* self, const FieldVec4A* color, s32 index);

void set_model_render_mode(Battle270480Object4* self, u8 value);

/**
 * @brief Once the old model is gone, build the actor's model again from the file with the new weapon.
 *
 * Also binds the collision shapes and the motions to the new model, and leaves it invisible so that it can fade
 * in.
 *
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void BattleClass15EF30::update()
{
    BattleClass15EF30* self = (BattleClass15EF30*)this;
    Battle263530Object7* actor;
    Battle263530Object8* motions;
    s32 motion_count;
    s32 i;
    void* shape_data;
    void* model;

    if (self->unk28 != 0)
    {
        actor = self->unk1c;
        release_motion_set((Battle2AF540Object3*)actor->unk1f0);
        free_tint_palettes((Battle2817A0Object2*)actor);
        resident_decode_resource_block(g_resident_resource_decoder, self->unk20, (void*)self->unk24, 0);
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
        load_model_data((Battle270F90Object2*)actor, (void*)self->unk24, 1);
        create_battle_model((Battle270B40Object4*)actor, g_battle->app->display, g_update_list, g_light_list, g_display_manager,
                            (Battle270B40Object6*)g_renderer, 1, 2, 0);
        set_model_fog((BattleEffectBody*)(Battle270410Object*)actor, g_battle->app->camera->camera->fog_enabled);
        shape_data = (void*)battle_get_indexed_entry((BattleIndexedData*)&self->unk14, 2);
        memcpy(shape_data, (void*)actor->unkd54, battle_get_indexed_entry((BattleIndexedData*)&self->unk14, 3) - (s32)shape_data);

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
                    Battle263530Object3* old_track = motions->unk00[i].unk08;

                    if (old_track != 0)
                    {
                        old_track->func_slot08(1);
                    }

                    motions->unk00[i].unk08 = 0;
                    func_0048DBF0((s32)&motions->unk00[i] + 0xB0);
                }

                lib_animation_bind_targets((void*)((s32)&motions->unk00[i] + 0xB0), model);
                motions->unk00[i].unk00 = (s32)model;
                motions->unk00[i].unk04 = (s32)lib_find_named_entry((LibEntryManager*)model, (char*)D_3E1BF8);
                motions->unk00[i].unk20d = 1;
            }

            Battle263530Object4* channel_nodes = (Battle263530Object4*)((s32)&motions->unk00[i] + 0x10);
            s32 node_index = 0;
            Battle263530Object5* joint_numbers = ((Battle263530Object5*)D_3DD140);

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
        advance_motion((BattlePartSet*)actor->unk1f0, 0, 0, 0.0f);
        find_face_parts((Battle2A2070Object3*)actor);
        func_00278300((BattleEffectBody*)actor, 0, 1);
        lib_scene_set_part_markers(actor->unk50);
        actor->unk54 = 1;
        reattach_model_effects((Battle243C70Object2*)g_battle->app->effects, (Battle243C70Object3*)actor);
        FieldVec4A color = actor->unk30;
        battle_effect_body_set_visible((BattleEffectBody*)actor, 1);
        color.w = 0.001f;
        set_model_color_factor((Battle2705C0Object6*)actor, (const FieldVec4A*)&color, 1);
        set_model_render_mode((Battle270480Object4*)actor, 2);
        self->unk28 = 0;
    }
}

class Battle2639A0Object4
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    u8 unk04[0x10];
    Battle2639A0Object* unk14;
    void* unk18;
    Battle2639A0Object5* unk1c;
    s32 unk20;
    s32 unk24;
    s8 unk28;
    s8 unk29;
    s8 unk2a;
    u8 unk2b;
    u16 unk2c;
};

struct Battle2639A0ObjectBitsf
{
    u8 bit0 : 1;
    u8 bit1 : 7;
};

struct Battle2639A0ObjectBits542
{
    u8 bit0 : 5;
    u8 bit5 : 1;
    u8 bit6 : 2;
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
    union
    {
        u8 unk542;
        Battle2639A0ObjectBits542 unk542_bits;
    };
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

void set_model_render_mode(Battle270480Object4* self, u8 value);

void set_model_color_factor(Battle2705C0Object6* self, const FieldVec4A* color, s32 index);

/**
 * @brief Run an equipment change: fade the actor out, read the new model file, swap the model and fade the actor in.
 *
 * Poison is taken off before the swap and put back afterward. Two step counters run side by side, one for the
 * actor and one for the file.
 *
 * @param self Equipment change in progress.
 */
void update_equipment_change(Battle2639A0Object4* self)
{
    FieldVec4A fade_color;
    FieldVec4A appear_color;

    switch (self->unk28)
    {
    case 0:
        set_model_render_mode((Battle270480Object4*)self->unk14, 2);
        self->unk28++;
        break;
    case 1:
        Battle2639A0Object* fading_actor = self->unk14;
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
            battle_effect_body_set_visible((BattleEffectBody*)fading_actor, 0);
            fading_actor->func_slot60();

            if (character_flags(fading_actor->unkb84) & 8)
            {
                self->unk2b = 1;
                cure_poison((BattleActor*)fading_actor, 1);
            }
            else
            {
                self->unk2b = 0;
            }

            self->unk28++;
        }

        break;
    case 2:
        self->unk2a++;

        if (self->unk2a >= 2)
        {
            Battle2639A0Object* hidden_actor = self->unk14;
            hidden_actor->unk0f |= 1;
            self->unk2a = 0;
            self->unk28++;
        }

        break;
    case 3:
        if (self->unk29 >= 2)
        {
            Battle2639A0Object* stripped_actor = self->unk14;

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

            release_battle_model((BattleModelObject*)stripped_actor);
            self->unk1c->unk28 = 1;
            self->unk28++;
        }

        break;
    case 4:
        self->unk2a++;

        if (self->unk2a >= 4)
        {
            self->unk14->unk0f &= ~1;
            create_tint_palettes((Battle281180Object14*)self->unk14);
            self->unk14->func_slot64();
            self->unk2a = 0;
            self->unk28++;
        }

        break;
    case 5:
        if (self->unk2b != 0)
        {
            poison_actor((Battle292EA0Object2*)self->unk14, 1);
        }

        self->unk28++;
        break;
    case 6:
        Battle2639A0Object* appearing_actor = self->unk14;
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
            set_model_render_mode((Battle270480Object4*)appearing_actor, 0);
            self->unk28++;
        }

        break;
    default:
        lib_object_detach_owner(self->unk1c);
        self->unk1c->func_slot10();
        BattleStatus* status = g_battle->status;
        status->unk08_bits.is_changing_equipment = 0;
        self->unk14->func_slot10C((s32)status);
        self->unk14->unk542_bits.bit5 = 0;
        lib_object_detach_owner(self);
        self->func_slot10();
        return;
    }

    switch (self->unk29)
    {
    case 0:
        self->unk24 = queue_file_read((Battle2584D0Object3*)self->unk18, self->unk2c, self->unk20, 0, 0, 0, 0, 0x34BC0, 1);

        if (self->unk24 >= 0)
        {
            self->unk29++;
        }

        break;
    case 1:
        if (get_file_read_state((Battle258B00Object2*)self->unk18, self->unk24) == 0)
        {
            take_file_read_data((Battle258A30Object3*)self->unk18, self->unk24);
            self->unk29++;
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
 * @param self Player actor.
 */
void func_0026A8F0(BattlePlayerActor* self)
{
}

/**
 * @brief Called before the actor's model is swapped; nothing to do for this actor.
 * @param self Player actor.
 */
void func_0026A970(BattlePlayerActor* self)
{
}

struct Battle263ED0Object16
{
    s16 unk00;
};

struct Battle263ED0Object15Bits542
{
    u8 bit0 : 5;
    u8 bit5 : 1;
    u8 bit6 : 2;
};

class Battle263ED0Object15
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

    virtual LibCharacterEquipment* func_slotA0();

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

    u8 unk04[0x53E];
    union
    {
        u8 unk542;
        Battle263ED0Object15Bits542 unk542_bits;
    };
    u8 unk543[0x641];
    Battle263ED0Object16* unkb84;
    u8 unkb88[0x171];
    s8 unkcec;
    u8 unkcfa_old[0x6];
};

struct Battle263ED0Team
{
    u8 unk00[0x78];
    Battle263ED0Object15* unk78[11];
    void* unka4[11];
};

struct Battle263ED0Object10
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    u8 unk0c[0x2];
    s8 unk0e;
    s8 unk0f;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    Battle263ED0Object15* unk1c;
    s32 unk20;
    s32 unk24;
    s8 unk28;
};

struct Battle263ED0Object14
{
    u8 unk00[0x14];
    Battle263ED0Object15* unk14;
    u8 unk18[0x4];
    Battle263ED0Object10* unk1c;
    s32 unk20;
    u8 unk24[0x8];
    s16 unk2c;
};

void* func_00100E70(s32 size, s32 line, const char* file);

/**
 * @brief Test whether an item number is valid.
 * @param number Item number, starting at 1.
 * @return True if it is valid.
 */
static inline bool is_item_number(s16 number)
{
    u8 valid = number > 0 && number <= 3000;
    return valid;
}

/**
 * @brief Return the record of an item.
 * @param records Item records.
 * @param number Item number, starting at 1.
 * @return Record, or 0 for a bad number.
 */
static inline ItemCreationAllocationRecord* item_record(ItemCreationAllocationRecord* records, s16 number)
{
    if (is_item_number(number))
    {
        return &records[number - 1];
    }

    return 0;
}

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
static inline s32 find_member(Battle263ED0Team* team, Battle263ED0Object15* object)
{
    Battle263ED0Object15** member = team->unk78;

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
static inline void start(Battle263ED0Object10* target, Battle263ED0Object15* object, s32 resource)
{
    target->unk1c = object;
    Battle263ED0Team* team = (Battle263ED0Team*)g_battle->app->characters;
    set_indexed_data((CachedDescriptorF2520*)&target->unk14, (BattleIndexedDataBlock*)(team->unka4[find_member(team, object)]));
    target->unk24 = battle_get_indexed_entry((BattleIndexedData*)&target->unk14, 1);
    target->unk20 = resource;
    target->unk28 = 0;
}

/**
 * @brief Return the weapon variant of an item definition.
 * @param index Definition number.
 * @return Weapon variant.
 */
static inline u16 weapon_kind(u16 index)
{
    return D_1B6570[index].weapon_variant;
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
s32 start_equipment_change(Battle263ED0Object14* self, Battle263ED0Object15* actor)
{
    LibCharacterEquipment* equipment = actor->func_slotA0();

    if (equipment == 0)
    {
        return 0;
    }

    s32 item_id = equipment_item_id(equipment, 0);
    ItemCreationAllocationRecord* item = item_record(D_1B6578, item_id);
    g_battle->status->unk07_bits.commands_on_cooldown |= 4;

    if (item == 0)
    {
        s32 stamina = equipment_stamina(actor->func_slotA0());
        actor->func_slotD4();
        set_equipment_stamina(actor->func_slotA0(), stamina);
        return 0;
    }

    s32 kind = weapon_kind(item_definition_index(item));

    bool changed = false;

    if (actor->unkcec != kind)
    {
        changed = true;
    }

    s32 stamina = equipment_stamina(actor->func_slotA0());
    actor->func_slotD4();
    set_equipment_stamina(actor->func_slotA0(), stamina);
    changed = false;

    if (!changed)
    {
        return 0;
    }

    s32 type = actor->unkb84->unk00;

    if (type == 1 && g_battle->status->unk09_bits.bit5)
    {
        return 0;
    }

    if (type == 2 && g_battle->status->unk09_bits.bit3)
    {
        return 0;
    }

    self->unk1c = (Battle263ED0Object10*)new (113, D_3E1400) BattleClass15EF30;

    if (self->unk1c == 0)
    {
        return 0;
    }

    g_update_list->append_node(self->unk1c, -1);
    self->unk14 = actor;
    actor->unkcec = kind;
    actor->unk542_bits.bit5 = 1;
    g_battle->status->unk08_bits.is_changing_equipment = 1;
    self->unk20 = g_battle->app->menu->texture_buffer;
    start(self->unk1c, actor, self->unk20);

    if (type == 1 && g_battle->status->unk09_bits.bit2)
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
        s32 index = actor->unkb84->unk00 - 1;
        s32 variant = actor->func_slotA0()->character_resource_variant;
        self->unk2c = D_3DDC90[index] + (kind + D_3DDC78[index] * variant);
    }

    return 1;
}

struct Battle264560Object
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    u8 unk0c[0x2];
    s8 unk0e;
    s8 unk0f;
    s32 unk10;
    u8 unk14[0x4];
    s32 unk18;
    u8 unk1c[0xC];
    s8 unk28;
    s8 unk29;
    s8 unk2a;
};

/**
 * @brief Construct an equipment change that has not started.
 * @param self Object to construct.
 * @return The object.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* construct_equipment_change(Battle264560Object* self)
{
    self->unk00 = (s32)D_1575F0;
    self->unk00 = (s32)D_157600;
    self->unk04 = 0;
    self->unk08 = 0;
    self->unk00 = (s32)D_157610;
    self->unk0e = 0;
    self->unk0f = 0;
    self->unk10 = 0;
    self->unk00 = (s32)D_15A5E0;
    self->unk18 = *(s32*)&g_battle->app->file_reader;
    self->unk28 = 0;
    self->unk29 = 0;
    self->unk2a = 0;
    return self;
}
