#include "overlays/3253-00/magic/meteor_swarm.h"
#include "overlays/3253-00/magic/magic_common.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_stage.h"
#include "overlays/3253-00/characters/battle_field.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/effects/effect_owner.h"
#include "overlays/3253-00/effects/general_attack_object.h"
#include "overlays/3253-00/effects/general_flight_object.h"
#include "overlays/3253-00/interface/camera_motion.h"
#include "overlays/3253-00/interface/effect_manager.h"
#include "overlays/3253-00/magic/magic_start_effect.h"
#include "overlays/3253-00/system/battle_setup.h"

class BattleActor;
class BattleGeneralAttack;
struct BattleIndexedData;
struct ResidentSoundEmitter;

struct Battle249480Object2;
struct Battle249480Object3;
struct Battle3B41F0Object2;
struct Battle3B5AC0Object2;
struct Battle3C9A30Object;

struct Battle3857B0Object7Bitsd6
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 2;
    u8 bit4 : 1;
    u8 bit5 : 1;
    u8 bit6 : 1;
    u8 bit7 : 1;
};

struct Battle3857B0Object7
{
    u8 unk00[0x14];
    u8 unk14;
    u8 unk15;
    u8 unk16;
    u8 unk17;
    float unk18;
    float unk1c;
    float unk20;
    float unk24;
    u8 unk28[0x20];
    BattleSequencer* unk48;
    u8 unk4c[0x4];
    s32 unk50;
    BattleActor* unk54;
    s32 unk58;
    u8 unk5c[0x7A];
    union
    {
        u8 unkd6;
        Battle3857B0Object7Bitsd6 unkd6_bits;
    };
    u8 unkd7[0x1];
    u8 unkd8[1];
};

float func_004E8EE0(void* object0, void* object1);

/**
 * @brief Mark the spell as running or over.
 * @param value Spell script.
 * @param running True while the spell runs.
 */
static inline void set_running(Battle3857B0Object7* value, bool running)
{
    value->unkd6_bits.bit0 = running;
}

/**
 * @brief Run the spell Meteor Swarm: dim the field, let 12 to 20 meteors fall by the level of the spell, light the field up again and end.
 * @param self Spell script.
 */
void update_meteor_swarm_spell(Battle3857B0Object7* self)
{
    BattleStatus* status = g_battle->status;

    if (status->pause_flags != 0)
    {
        return;
    }

    switch (self->unk14)
    {
    case 0:
    {
        create_magic_start_rings((BattleMagicScript*)self, 3.0f);
        self->unk48 = battle_start_sequencer(self->unk54, (void*)battle_get_indexed_entry((BattleIndexedData*)self->unkd8, 5));

        if (self->unk48 == 0)
        {
            battle_show_debug_text(new (333, D_3E87C8) BattleDebugText, D_3E87E0);
        }

        self->unk14 = 1;
        set_field_dimmed(g_battle->app->stage_holder->stage, 1);
        self->unk20 = 45.0f;
        s32 level = self->unk54->get_ability_mastery(0x11);

        if (level < 0)
        {
            level = -level;
        }

        switch (level)
        {
        case 0:
            self->unk16 = 0;
            self->unk24 = 484.0f;
            break;
        case 1:
        case 2:
        case 3:
            self->unk16 = 12;
            self->unk24 = 52.0f;
            break;
        case 4:
        case 5:
        case 6:
        case 7:
            self->unk16 = 16;
            self->unk24 = 36.0f;
            break;
        default:
            self->unk16 = 20;
            self->unk24 = 28.0f;
            break;
        }

        break;
    }
    case 1:
    {
        float timer = self->unk20 - D_1B66B4;

        if (timer <= 0.0f)
        {
            if (status->phase <= 4)
            {
                BattleMeteorSwarmMeteor* meteor = new (130, D_3E87C8) BattleMeteorSwarmMeteor;

                if (meteor != 0)
                {
                    meteor->target = (void*)self->unk58;
                    meteor->unk338 = self->unk54;
                    static_cast<BattleEffectOwner&>(*meteor).link_owner();
                    meteor->attack_kind = 0;
                    meteor->attack_index = 17;
                    set_flight_homing((Battle3C9A30Object*)meteor->unk460, 0, 0, 0.0f);
                    meteor->unk4f4[1] = 1;
                    FieldVec4A size;
                    size.x = 130.0f;
                    size.y = 0.5f;
                    size.z = 160.0f;
                    size.w = 0.0f;
                    *(FieldVec4A*)meteor->unk460 = size;
                    FieldVec4A direction;
                    clear_vector((LibVector4*)&direction);
                    direction.y = 0.70710677f;
                    direction.z = -0.70710677f;
                    FieldVec4A rotation;
                    clear_vector((LibVector4*)&rotation);
                    func_004E9850(&rotation, &direction, 0.0f);
                    func_004E8EE0(&meteor->rotation, &rotation);
                    meteor->direction = direction;
                    meteor->takes_rotation_direction = 0;
                    vu0_load_vf2(&direction);
                    BattleStage* stage = g_battle->app->stage_holder->stage;
                    float left = stage->unk1b4;
                    float right = stage->unk1b8;
                    float top = stage->unk1bc;
                    float bottom = stage->unk1c0;
                    float field_width = 0.85f * (right - left);
                    float field_depth = 0.85f * (bottom - top);
                    float width = 0.5f * field_width;
                    float depth = 0.5f * field_depth;
                    FieldVec4A landing_position;
                    clear_vector((LibVector4*)&landing_position);
                    landing_position.w = 1.0f;

                    switch (self->unk15 & 0xFF & 0xFF)
                    {
                    case 0:
                    case 5:
                    case 9:
                    case 12:
                    case 16:
                        landing_position.x = left + width * func_0010D3B0();
                        landing_position.z = top + depth * func_0010D3B0();
                        break;
                    case 1:
                    case 4:
                    case 10:
                    case 15:
                    case 17:
                        landing_position.x = left + width + width * func_0010D3B0();
                        landing_position.z = top + depth + depth * func_0010D3B0();
                        break;
                    case 2:
                    case 6:
                    case 8:
                    case 14:
                    case 18:
                        landing_position.x = left + width * func_0010D3B0();
                        landing_position.z = top + depth + depth * func_0010D3B0();
                        break;
                    case 3:
                    case 7:
                    case 11:
                    case 13:
                    case 19:
                        landing_position.x = left + width + width * func_0010D3B0();
                        landing_position.z = top + depth * func_0010D3B0();
                        break;
                    }

                    vu0_move_back_along_vf2(&landing_position, 3000.0f, &meteor->position);
                    void* file_index = self->unkd8;
                    meteor->file_index = (s32)file_index;
                    s32 shape_entry = battle_get_indexed_entry((BattleIndexedData*)file_index, 1);
                    s32 shape_data = battle_copy_aligned(shape_entry, battle_get_indexed_entry((BattleIndexedData*)file_index, 2) - shape_entry);
                    bool has_failed = true;

                    if (shape_data != 0 && meteor->load((void*)battle_get_indexed_entry((BattleIndexedData*)file_index, 0), shape_data, 1) & 0xFF)
                    {
                        s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, meteor, 1, 2);

                        if (slot >= 0)
                        {
                            meteor->hit_interval = 20.0f;
                            meteor->hit_mode = 2;
                            has_failed = false;
                            meteor->unk290 = 2;
                            meteor->unk294 = slot;

                            if (allocate_sound_slots((Battle3B5AC0Object2*)&meteor->unk290, 1) != 0)
                            {
                                ResidentSoundEmitter* emitter = meteor->sound_emitter;
                                s32 sound = resident_sound_play_at(g_sound, 0x1A1, emitter, 0, 0, 0x7F, 0);
                                set_magic_sound(*meteor, 0, sound);
                            }
                        }
                    }

                    if (has_failed)
                    {
                        delete meteor;
                        meteor = 0;
                        FlushCache(0);
                    }
                }

                if (meteor == 0)
                {
                    battle_show_debug_text(new (267, D_3E87C8) BattleDebugText, D_3E8800);
                }
            }
            else
            {
                self->unk14 = 2;
            }

            self->unk15++;

            if (self->unk15 < self->unk16 - 4)
            {
                timer = self->unk24;
            }
            else
            {
                timer = 0.33333334f * self->unk24;
            }
        }

        self->unk20 = timer;

        if (self->unkd6_bits.bit1 != 0 && self->unk15 >= self->unk16)
        {
            self->unk14 = 2;
        }

        break;
    }
    case 2:
        self->unk1c += D_1B66B4;

        if (self->unk1c >= 60.0f)
        {
            self->unk1c = 0.0f;
            set_field_dimmed(g_battle->app->stage_holder->stage, 0);
            self->unk14 = 3;
        }

        break;
    case 3:
        self->unk1c += D_1B66B4;

        if (self->unk1c >= 180.0f)
        {
            self->unkd6_bits.bit4 = 1;
            self->unk50 = 0;
            set_running(self, false);
        }

        break;
    default:
        self->unk14 = 3;
        break;
    }

    if (self->unkd6_bits.bit1 == 0)
    {
        self->unk18 += D_1B66B4;

        if (self->unk18 >= 180.0f || g_battle->status->phase >= 6)
        {
            self->unkd6_bits.bit1 = 1;
        }
    }
}

/** @brief Destroy the object. */
BattleMeteorSwarmMeteor::~BattleMeteorSwarmMeteor()
{
}

/**
 * @brief Hit an actor and let the meteor fly on.
 * @param meteor Meteor to work on.
 * @param origin Place where the hit comes from.
 * @param emitter Emitter that hit.
 * @param target Actor that was hit.
 * TODO: The last parameters follow my guess about the arguments of func_003AF250.
 */
void hit_actor_with_meteor(void* meteor, s32 origin, void* emitter, void* target)
{
    hit_actor_with_effect((Battle3B41F0Object2*)((u8*)meteor + 0xD0), origin, (s32)emitter, (s32)target);
    ((BattleMeteorSwarmMeteor*)meteor)->is_finished = 0;
}

/** @brief Move the meteor. On the ground it shakes the camera and explodes. */
void BattleMeteorSwarmMeteor::update()
{
    FieldVec4A position;
    FieldVec4A shake;

    if (!has_missing_bits(g_battle->status->pause_flags, unk2a4))
    {
        func_003C4A60((Battle3C9480Object4*)this);

        if (is_finished == 0)
        {
            position = this->position;
            float ground = get_ground_height(&position);

            if (!(position.y < ground))
            {
                position.y = ground;
                is_finished = 1;
                shake.x = 15.0f;
                shake.w = 1.0f;
                shake.y = 15.0f;
                shake.z = 15.0f;
                start_battle_camera_shake(g_battle->app->camera, (Battle249480Object2*)&shake, (Battle249480Object3*)&position, 90.0f, 0.0f);
                BattleGeneralAttack* explosion = new (63, D_3E8890) BattleGeneralAttack;

                if (explosion != 0)
                {
                    explosion->target = this->target;
                    explosion->unk338 = unk338;
                    static_cast<BattleEffectOwner&>(*explosion).link_owner();
                    set_attack(explosion, attack_kind, attack_index);
                    explosion->position = position;
                    BattleIndexedData* files = (BattleIndexedData*)file_index;
                    s32 shape_entry = battle_get_indexed_entry(files, 3);
                    s32 shape_data = battle_copy_aligned(shape_entry, battle_get_indexed_entry(files, 4) - shape_entry);
                    bool has_failed = true;

                    if (shape_data != 0)
                    {
                        void* model_data = (void*)battle_get_indexed_entry(files, 2);

                        if (explosion->load(model_data, battle_get_indexed_entry(files, 4), shape_data, 1) & 0xFF)
                        {
                            s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, explosion, 1, 2);

                            if (slot >= 0)
                            {
                                explosion->unk290 = 2;
                                explosion->unk294 = slot;
                                has_failed = false;
                                explosion->hit_interval = 20.0f;
                                add_attack_window((Battle3C8390Object2*)explosion, 4, 0.0f, 50.0f);

                                if (allocate_sound_slots((Battle3B5AC0Object2*)&explosion->unk290, 1) != 0)
                                {
                                    s32 sound = resident_sound_play_at(g_sound, 0x184, explosion->sound_emitter, 0, 0, 0x7F, 0);
                                    set_magic_sound(*explosion, 0, sound);
                                }
                            }
                        }
                    }

                    if (has_failed)
                    {
                        explosion->destroy();
                        explosion = 0;
                        FlushCache(0);
                    }
                }

                if (explosion == 0)
                {
                    battle_show_debug_text(new (102, D_3E8890) BattleDebugText, D_3E88B0);
                }
            }
        }
    }
}
