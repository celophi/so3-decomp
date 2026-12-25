#include "overlays/3454-00/skills/gravity_bullet.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/base_polygon_object.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/interface/effect_manager.h"
#include "overlays/3454-00/skills/gravity_bullet_object.h"
#include "overlays/3454-00/skills/maria.h"
#include "overlays/3454-00/system/battle_setup.h"

class Battle2B2050Object;
class BattleGeneralAttack;
struct BattleIndexedData;
class LibTransform;

struct BattlePartSet;
class BattlePlayerActor;

class Battle2D9570Object2;

extern u8 D_160E50[];
extern u8 D_160E74[];

float func_004CCBE0(void* object0, void* object1);

/** @brief Destroy the object. */
BattleGravityBulletEffect::~BattleGravityBulletEffect()
{
}

struct Battle2D9510Object
{
    s32 unk00;
    u8 unk04[0x2A4];
    s32 unk2a8;
    u8 unk2ac[0x1B4];
    s32 unk460;
    s32 unk464;
    u8 unk468[0x10];
    s8 unk478;
};

/**
 * @brief Construct the bullet with its start speed and without an effect on the ground.
 * @param self Memory of the effect.
 * @return The effect.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_002D9510(Battle2D9510Object* self)
{
    func_003B3430(self);
    self->unk00 = (s32)D_160E50;
    self->unk2a8 = (s32)D_160E74;
    self->unk464 = 0;
    self->unk460 = 0x401A7B96;
    self->unk478 = 1;
    return self;
}

struct Battle2D9570Object7
{
    u8 unk00[0x8];
};

class Battle2D9570Object5
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(s32 value0, float value1, s32 value2, s32 value3);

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

    virtual u8 func_slotC8();

    u8 unk04[0x54];
    s32 unk58;
    u8 unk5c[0x4];
    FieldVec4A unk60;
    u8 unk70[0x180];
    u8 unk1f0[120];
    Battle2B2050Object* unk268;
    u8 unk26c[0x304];
    u8 unk570;
    u8 unk571[0x617];
    s32 unkb88;
    u8 unkb8c[0x2C];
    s32 unkbb8;
    u8 unkbbc[0x104];
    s32 unkcc0;
    u8 unkcc4[0xD];
    s8 unkcd1;
    u8 unkcd2[0x8];
    s8 unkcda;
    u8 unkcdb[0x4];
    u8 unkcdf;
    u8 unkce0[0xC4];
    Battle2D9570Object7 unkda4[1074];
    Battle2D9570Object2* unk2f34;
    s16 unk2f38;
    s16 unk2f3a;
    s32 unk2f3c;
};

class Battle2D9570Object2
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

    virtual u8 func_slot54(s32 value0, s32 value1, s32 value2, s32 value3);

    u8 unk04[0x5C];
    FieldVec4A unk60;
    u8 unk70[0x220];
    s32 unk290;
    s32 unk294;
    u8 unk298[0x10];
    s32 unk2a8;
    u8 unk2ac[0x4];
    FieldVec4A unk2b0;
    u8 unk2c0[0x74];
    s32 unk334;
    Battle2D9570Object5* unk338;
    u8 unk33c[0x1C];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0x8];
    s32 unk368;
    u8 unk36c[0x1];
    s8 unk36d;
    u8 unk36e[0x26];
    float unk394;
    u8 unk398[0x8];
    s8 unk3a0;
    u8 unk3a1[0x1];
    s8 unk3a2;
    u8 unk3a3[0xB5];
    s8 unk458;
    u8 unk459[0x7];
    s32 unk460;
    s32 unk464;
    u8 unk468[0x8];
    s32 unk470;
    Battle2D9570Object2* unk474;
    s8 unk478;
};

/**
 * @brief Update Gravity Bullet: create the bullet in front of the gun and let it go at the marker of the motion.
 * @param self Maria.
 */
void update_gravity_bullet_skill(Battle2D9570Object5* self)
{
    float marker;
    FieldVec4A direction;
    FieldVec4A start_position;
    FieldVec4A own_position;
    Battle2B2050Object2 flash_color;
    Battle2D9570Object2* current_effect;

    switch (self->unk570)
    {
    case 0:
        stop_maria_skill_effects((BattleMariaActor*)self);
        self->unkcd1 = 1;
        self->unkcda = 1;
        self->unkcc0 = 0;
        self->func_slot20(find_ability_slot((BattlePlayerActor*)self, (s32)self->unkcdf) * 8 + 0xB8, 0.0f, 0, 0);
        set_motion_repeat((BattlePartSet*)self->unk1f0, (u8)0);
        self->unk570++;
        void* old_sequencer = (void*)self->unkbb8;

        if (old_sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, old_sequencer, 3);
            self->unkbb8 = 0;
        }

        void* ability_data = &self->unkda4[find_ability_slot((BattlePlayerActor*)self, (s32)self->unkcdf)];
        self->unkbb8 = (int)battle_start_sequencer(self, (void*)battle_get_indexed_entry((BattleIndexedData*)ability_data, 7));
        Battle2D9570Object2* made = (Battle2D9570Object2*)new (0) BattleGravityBulletEffect;
        Battle2D9570Object2* effect = made;

        if (effect != 0)
        {
            effect->unk334 = self->unkb88;
            effect->unk338 = self;
            ((Battle2B2F50Object2*)&effect->unk290)->func_slot2C();
            s32 ability = self->unkcdf;
            effect->unk358 = 2;
            effect->unk35c = ability;
            effect->unk3a0 = 1;
            func_004CCBE0((void*)(self->unk58 + 0x30), &direction);
            effect->unk2b0 = direction;
            effect->unk3a2 = 0;
            LibTransform* gun_node = (LibTransform*)self->unk268;

            if (!gun_node->matrix_ready)
            {
                gun_node->update_transform_matrix();
            }

            start_position.x = gun_node->transform.m[0][3];
            start_position.y = gun_node->transform.m[1][3];
            start_position.z = gun_node->transform.m[2][3];
            start_position.w = 1.0f;
            own_position = self->unk60;
            start_position.y = own_position.y - 122.0f;
            start_position.x += 60.0f * direction.x;
            start_position.z += 60.0f * direction.z;
            effect->unk60 = start_position;
            s32 shape_source = battle_get_indexed_entry((BattleIndexedData*)ability_data, 2);
            s32 shape_data = battle_copy_aligned(shape_source, battle_get_indexed_entry((BattleIndexedData*)ability_data, 3) - shape_source);
            bool has_failed = 1;

            if (shape_data != 0)
            {
                effect->unk458 = 0;
                current_effect = (Battle2D9570Object2*)battle_get_indexed_entry((BattleIndexedData*)ability_data, 4);
                effect->unk470 = battle_get_indexed_entry((BattleIndexedData*)ability_data, 3);
                effect->unk474 = current_effect;

                if (effect->func_slot54(battle_get_indexed_entry((BattleIndexedData*)ability_data, 0),
                                        battle_get_indexed_entry((BattleIndexedData*)ability_data, 1), shape_data, 1) &
                    0xFF)
                {
                    s32 effect_slot;
                    void* manager = (void*)(s32)g_battle->app->effects;
                    effect_slot = battle_add_effect((Battle243E90Object3*)manager, effect, 1, 2);

                    if (effect_slot >= 0)
                    {
                        float chain_bonus = from_sixteenths(self->func_slotC8());
                        has_failed = 0;
                        effect->unk394 = chain_bonus;
                        effect->unk290 = 2;
                        effect->unk294 = effect_slot;
                        start_effect_sequencer((BattleGeneralAttack*)effect, (void*)battle_get_indexed_entry((BattleIndexedData*)ability_data, 8), 0);
                        self->unk2f3a = 2;
                        self->unk2f38 = effect_slot;
                        self->unk2f3c = battle_get_effect_serial((Battle243E00Object2*)manager, 2, effect_slot);
                    }
                }
            }

            if (has_failed)
            {
                effect->func_slot10();
                effect = 0;
                func_00121FE0(0);
            }
        }

        self->unk2f34 = effect;
        break;
    case 1:
        get_motion_marker((BattlePartSet*)self->unk1f0, &marker);

        if (!(marker < 1.0f))
        {
            current_effect = self->unk2f34;

            if (current_effect != 0)
            {
                current_effect->unk36d = 1;
                current_effect->unk368 = 0;
                create_gravity_bullet_rings((Battle2D8E80Object4*)current_effect);
            }

            self->unk570++;
            flash_color.unk00 = 200.0f;
            flash_color.unk04 = 32.0f;
            flash_color.unk0c = 128.0f;
            flash_color.unk08 = 200.0f;
            create_muzzle_flash((BattleMariaActor*)self, (Battle2D6F30Object5*)&flash_color);
        }

        break;
    default:
        if (battle_part_is_finished((BattlePartSet*)self->unk1f0))
        {
            battle_actor_set_state((Battle2A0720Object4*)self, 0);
            void* last_sequencer = (void*)self->unkbb8;

            if (last_sequencer != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, last_sequencer, 3);
                self->unkbb8 = 0;
            }
        }

        break;
    }
}
