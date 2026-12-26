#include "overlays/3253-00/enemies/earth_dragon.h"
#include "overlays/3253-00/enemies/enemy_inlines.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_sequencer.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_element.h"
#include "overlays/3253-00/characters/character_element2.h"
#include "overlays/3253-00/characters/character_element3.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/enemy_behavior.h"
#include "overlays/3253-00/characters/enemy_character.h"
#include "overlays/3253-00/characters/enemy_character_common.h"
#include "overlays/3253-00/characters/enemy_plan.h"
#include "overlays/3253-00/characters/vibration_sound_sequencer.h"
#include "overlays/3253-00/effects/base_polygon_object.h"
#include "overlays/3253-00/effects/breath_object.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/interface/effect_manager.h"
#include "overlays/3253-00/system/battle_setup.h"

class Battle35C6D0Object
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

    virtual float func_slot38(void* object0, s32 value1);
};

/** @brief Run skill 5: come down to the ground, then wait 30 seconds before taking off again. */
void BattleEarthDragonActor::update_skill_5()
{
    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    clear_vector((LibVector4*)&velocity);
    velocity.w = 1.0f;

    switch (action_step)
    {
    case 0:
        set_motion(0xE9, 0.0f, 0, 0);
        action_step++;
        return;
    case 1:
        if (battle_get_part_frame(&part_set) < 25.0f)
        {
            return;
        }

        action_step++;
        vertical_speed = 0.05882353f * (((Battle35C6D0Object*)*(s32*)&(g_battle->app->stage_holder)->stage)->func_slot38(&position, 0) - position.y);
        return;
    case 2:
        if (!(battle_get_part_frame(&part_set) < 42.0f))
        {
            action_step++;
            return;
        }

        velocity.y = vertical_speed;
        return;
    case 3:
        velocity.y = ((Battle35C6D0Object*)*(s32*)&(g_battle->app->stage_holder)->stage)->func_slot38(&position, 0) - position.y;

        if (battle_part_is_finished(&part_set))
        {
            battle_actor_set_state((Battle2A0720Object4*)this, 0);
            start_landing(this);
            flight_change_delay = 1800.0f;
        }

        break;
    }
}

/** @brief Run skill 4: rise to the flight height, then wait 10 seconds before landing again. */
void BattleEarthDragonActor::update_skill_4()
{
    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        set_motion(0xE8, 0.0f, 0, 0);
        action_step++;
        return;
    case 1:
        if (battle_get_part_frame(&part_set) < 55.0f)
        {
            return;
        }

        action_step++;
        vertical_speed = -0.033333335f * (30.0f + default_flight_height);
        return;
    default:
        if (!(battle_get_part_frame(&part_set) < 85.0f))
        {
            vertical_speed = 0.0f;
        }

        if (!battle_part_is_finished(&part_set))
        {
            clear_vector((LibVector4*)&velocity);
            velocity.w = 1.0f;
            velocity.y = vertical_speed;
            is_on_ground = 0;
            is_falling = 0;
            return;
        }

        battle_actor_set_state((Battle2A0720Object4*)this, 0);
        start_flying(this);
        flight_change_delay = 600.0f;
        break;
    }
}

class BattleActor;
class BattleEffect;
class BattleGeneralAttack;
struct BattleIndexedData;

class BattleEarthDragonActor;
struct BattlePartSet;

struct Battle35C9F0Object2;
struct Battle35C9F0Object3;
struct Battle35C9F0Object6;
struct Battle35CC10Object7;

extern u8 D_3E5180[];
extern const char D_3E7E10[];
extern u8 D_3E5190[];

struct Battle35C9F0Object5
{
    FieldVec4A unk00;
};

struct Battle35C9F0Object4
{
    u8 unk00[0x56A];
    u8 unk561;
    u8 unk562[0x68D];
    Battle35C9F0Object6* unkbf8[2283];
    u8 unk2fa4_old[0x10];
    float unk2fa4[1];
};

struct Battle35C9F0Object6
{
    u8 unk00[0x50];
    u16 unk50;
};

struct Battle35C9F0Object2
{
    u8 unk00[0x78];
    Battle35C9F0Object3* unk78[1];
};

struct Battle35C9F0Object3
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x4B0];
    float unk520;
    u8 unk524[0x174];
    float unk698;

    float get_unk698() const
    {
        return unk698;
    }
};

float battle_apply_attack_hit(void* object0, void* object1, void* object2, s32 value3, s32 value4, void* object5, s32 value6, s32 value7, s32 value8);

/**
 * @brief Hit every character within a radius of a point, each one again only after the hit interval.
 * @param self Enemy that acts.
 * @param position Middle of the area.
 * @param radius Radius of the area.
 */
void hit_actors_near_earth_dragon(Battle35C9F0Object4* self, Battle35C9F0Object5* position, float radius)
{
    FieldVec4A center;
    FieldVec4A contact;
    FieldVec4A actor_center;
    center = position->unk00;
    float hit_interval = (float)(s32)self->unkbf8[self->unk561]->unk50;

    if (hit_interval == 0.0f)
    {
        hit_interval = 3.4028235e38f;
    }

    Battle35C9F0Object2* characters = (Battle35C9F0Object2*)g_battle->app->characters;
    s32 i = 0;

    while (i < 0xB)
    {
        Battle35C9F0Object3* actor = characters->unk78[i];

        if (actor != 0 && ((BattleActor*)actor)->is_enemy == 0 && !battle_actor_is_down((BattleActor*)actor) &&
            !is_out_of_battle((const BattleObjectB84*)actor))
        {
            float time_left = self->unk2fa4[i];

            if (time_left <= 0.0f)
            {
                if (battle_point_near_actor((Battle3ACC50Object*)&center, (Battle3ACC50Object2*)actor, radius))
                {
                    actor_center = actor->unk60;
                    actor_center.y -= 0.5f * ((BattleActor*)actor)->height;
                    find_contact_point(&contact, &center, &actor_center, actor->unk520);
                    battle_apply_attack_hit(self, actor, &contact, 1, self->unk561, 0, 0x100, 0, 0);
                    self->unk2fa4[i] = hit_interval;
                }
            }
            else
            {
                self->unk2fa4[i] = time_left - g_frame_ticks;
            }
        }

        i++;
    }
}

class Battle35CC10Object
{
public:
    virtual void func_slot08(s32 value0);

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

    u8 unk04[0x4C];
    Battle35CC10Object7* unk50;
    u8 unk54[0xC];
    FieldVec4A unk60;
    u8 unk70[0x20];
    FieldVec4A unk90;
    u8 unka0[0x1F0];
    s32 unk290;
    s32 unk294;
    s32 unk298;
    float unk29c;
    u8 unk2a0[0x94];
    s32 unk334;
    BattleEarthDragonActor* unk338;
    u8 unk33c[0x51];
    s8 unk399;
    u8 unk39a[0x5];
    s8 unk39f;
    s8 unk3a0;
    s8 unk3a1;
    u8 unk3a2[0xB2];
    s8 unk458;
};

struct Battle35CC10Object2Base
{
    u8 unk00[0x18];
};

class Battle35CC10Object2 : public Battle35CC10Object2Base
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
};

struct Battle35CC10Object3
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
};

struct Battle35CC10Object7
{
    u8 unk00[0x7C];
    s32 unk7c;
};

struct Battle35CC10Object4
{
    FieldVec4A unk00;
};

struct Battle35CC10Object5
{
    FieldVec4A unk00;
};

struct Battle35CC10Object6
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    Battle35CC10Object* unk0c;
};

/**
 * @brief Create an effect for the dragon and place it.
 * @param self Enemy that acts.
 * @param records Records of the effect.
 * @param position Position, or null.
 * @param rotation Rotation, or null.
 * @param parent Model it hangs on, or 0.
 * @param handle Receives the effect slot and the effect, or null.
 * @param duration Time it lasts, or 0 to keep it until it is released.
 * @return Effect, or null if it could not be created.
 */
void* create_earth_dragon_effect(BattleEarthDragonActor* self, Battle35CC10Object3* records, Battle35CC10Object4* position, Battle35CC10Object5* rotation,
                                 s32 parent, Battle35CC10Object6* handle, float duration)
{
    s32 serial;
    bool has_failed;
    Battle35CC10Object* effect;
    s32 slot;
    s32 pool;
    bool has_time_limit;
    s32 animation_index;
    void* records_table;
    s32 animation_data;
    void* effects;
    effect = (Battle35CC10Object*)operator new(0x450, 329, D_3E7DD0);

    if (effect != 0)
    {
        effect = (Battle35CC10Object*)func_003AE200(effect);
    }

    slot = -1;
    serial = -1;
    pool = -1;

    if (effect != 0)
    {
        has_failed = 1;
        effect->unk334 = (s32)self->target;
        effect->unk338 = self;
        ((Battle35CC10Object2*)&effect->unk290)->func_slot2C();
        effect->unk399 = records->unk08;

        if (parent == 0)
        {
            pool = 2;
        }
        else
        {
            pool = 4;
            effect->unk50->unk7c = parent;
        }

        if (duration < 0.0f)
        {
            has_time_limit = 1;
        }
        else if (duration == 0.0f)
        {
            has_time_limit = 0;
            effect->unk298 = 3;
            effect->unk29c = 0.0f;
        }
        else
        {
            effect->unk298 = 1;
            has_time_limit = 1;
            effect->unk29c = duration;
        }

        effect->unk458 = has_time_limit;
        effect->unk39f = 1;
        effect->unk3a1 = 1;
        effect->unk3a0 = 1;

        if (position != 0)
        {
            effect->unk60 = position->unk00;
        }

        if (rotation != 0)
        {
            effect->unk90 = rotation->unk00;
        }

        animation_index = records->unk04;
        records_table = &self->effect_records;
        animation_data = animation_index >= 0 ? battle_get_indexed_entry((BattleIndexedData*)records_table, animation_index) : 0;

        if (effect->func_slot54(battle_get_indexed_entry((BattleIndexedData*)records_table, records->unk00), animation_data, 0, 0) & 0xFF)
        {
            effects = g_battle->app->effects;
            slot = battle_add_effect((Battle243E90Object3*)effects, effect, 1, pool);

            if (slot >= 0)
            {
                effect->unk290 = pool;
                effect->unk294 = slot;
                serial = battle_get_effect_serial((Battle243E00Object2*)effects, pool, slot);
                has_failed = 0;
            }
        }

        if (has_failed)
        {
            if (effect != 0)
            {
                effect->func_slot08(1);
            }

            effect = 0;
            FlushCache(0);
        }
    }

    if (handle != 0)
    {
        handle->unk00 = slot;
        handle->unk04 = serial;
        handle->unk08 = pool;
        handle->unk0c = effect;
    }

    return effect;
}

struct Battle35CE90Object3
{
    u8 unk00[0xB0];
    s32 unkb0;
};

class Battle35CE90Object4
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(void* value0);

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

    virtual s32 func_slot108();

    u8 unk04[0x81C];
    s32 unk820;
    s32 unk824;
    u8 unk828[0x110];
    s32 unk938;
    u8 unk93c[0x14];
    s32 unk950;
    float unk954;
    float unk958;
    s32 unk95c;
    s8 unk960;
    s8 unk961;
    s8 unk962;
    s8 unk963;
};

struct Battle35CE90Object5
{
    u8 unk00[0xB0];
    s32 unkb0;
};

/**
 * @brief Run skill 3: surround the dragon with an effect and a glow, and hit everyone near it from frame 86 to 120.
 */
void BattleEarthDragonActor::update_skill_3()
{
    FieldVec4A aura_position;
    FieldVec4A glow_position;
    FieldVec4A center;

    if (g_battle->status->phase >= 5)
    {
        if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, effect.pool, effect.slot, effect.serial) == 0)
        {
            effect.slot = -1;
            effect.serial = -1;
            effect.pool = -1;
            effect.object = 0;
        }

        BattleEffect* aura = effect.object;

        if (is_other_object(aura, 0) != 0)
        {
            BattleSequencer* sequencer = aura->sequencer;

            if (sequencer != 0)
            {
                sequencer->signal7 = 1;
            }

            Battle35CE90Object3* aura_part = (Battle35CE90Object3*)&effect.object->unk290;
            void* part_sequencer = (void*)aura_part->unkb0;

            if (part_sequencer != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, part_sequencer, 20);
                aura_part->unkb0 = 0;
            }

            effect.object = 0;
        }
    }

    switch (action_step)
    {
    case 0:
        if (!(battle_get_part_frame((BattlePartSet*)((void*)((s32)this + 0x1F0))) < 86.0f))
        {
            action_step++;
            memset(unk2fa4, 0, 0x2C);
            aura_position = position;
            aura_position.y -= 400.0f;
            effect.object = (BattleEffect*)create_earth_dragon_effect(this, (Battle35CC10Object3*)D_3E5190, (Battle35CC10Object4*)&aura_position, 0, (s32)model,
                                                                      (Battle35CC10Object6*)&effect.slot, 0.0f);

            if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, effect.pool, effect.slot, effect.serial) == 0)
            {
                effect.slot = -1;
                effect.serial = -1;
                effect.pool = -1;
                effect.object = 0;
            }

            BattleEffect* aura2 = effect.object;

            if (is_other_object(aura2, 0) != 0)
            {
                start_effect_sequencer((BattleGeneralAttack*)aura2, (void*)battle_get_indexed_entry(&effect_records, 40), 1);
            }

            Battle35CE90Object4* glow = (Battle35CE90Object4*)operator new(0x970, 265, D_3E7DD0);

            if (glow != 0)
            {
                glow = (Battle35CE90Object4*)func_00394840((Battle39AFD0Object*)glow);
            }

            if (glow != 0)
            {
                glow_position = position;
                glow_position.y -= 200.0f;
                glow->func_slot20(&glow_position);
                glow->unk938 = 1;
                glow->unk958 = 120.0f;
                glow->unk95c = 0x28082040;
                glow->unk960 = 0x18;
                glow->unk961 = 10;
                glow->unk962 = 10;
                bool is_added = 0;

                if (glow->func_slot108() != 0)
                {
                    s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, glow, 0, 2);

                    if (slot >= 0)
                    {
                        glow->unk963 = 1;
                        glow->unk950 = 0x3D23D70A;
                        glow->unk954 = 0.25f;
                        glow->unk820 = 2;
                        glow->unk824 = slot;
                        is_added = 1;
                    }
                }

                if (!is_added)
                {
                    glow->func_slot10();
                    glow = 0;
                    FlushCache(0);
                }
            }

            if (glow == 0)
            {
                battle_show_debug_text(new (292, D_3E7DD0) BattleDebugText, D_3E7DE0);
            }
        }

        break;
    case 1:
        center = position;
        center.y -= 200.0f;
        hit_actors_near_earth_dragon((Battle35C9F0Object4*)this, (Battle35C9F0Object5*)&center, 600.0f);

        if (!(battle_get_part_frame((BattlePartSet*)((void*)((s32)this + 0x1F0))) < 120.0f))
        {
            action_step++;

            if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, effect.pool, effect.slot, effect.serial) == 0)
            {
                effect.slot = -1;
                effect.serial = -1;
                effect.pool = -1;
                effect.object = 0;
            }

            BattleEffect* aura3 = effect.object;

            if (is_other_object(aura3, 0) != 0)
            {
                BattleSequencer* sequencer2 = aura3->sequencer;

                if (sequencer2 != 0)
                {
                    sequencer2->signal7 = 1;
                }

                Battle35CE90Object5* aura_part2 = (Battle35CE90Object5*)&effect.object->unk290;
                void* part_sequencer2 = (void*)aura_part2->unkb0;

                if (part_sequencer2 != 0)
                {
                    schedule_sequencer_release(g_battle->app->sequencers, part_sequencer2, 20);
                    aura_part2->unkb0 = 0;
                }

                effect.object = 0;
            }
        }

        break;
    }

    battle_enemy_update_action(this);
}

struct Battle35D2B0Object5
{
    u8 unk00[0xB8];
    s32 unkb8;
    u8 unkbc[0x68];
    BattleEarthDragonActor* unk124;
    s32 unk128;
    s32 unk12c;
    u8 unk130[0x30];
};

/**
 * @brief Run a breath skill of the dragon while the hit window is open.
 * @param self Enemy that acts.
 * @param kind 0 for skill 1, 1 for skill 2.
 */
void update_earth_dragon_breath(BattleEarthDragonActor* self, s32 kind)
{
    Battle35D2B0Object5 settings;
    s32 source_settings;

    if (g_battle->status->phase >= 5)
    {
        BattleBreathObject* target = self->breath;

        if (target != 0)
        {
            target->stop();
            self->breath = 0;
        }

        self->effect.object = 0;
        self->action_step = 100;
    }

    u8 step = self->action_step;

    switch (step)
    {
    case 0:
        if (self->action == 0x12)
        {
            self->effect.object = (BattleEffect*)create_enemy_model_effect(self, (Battle27BD10Object3*)D_3E5180, (Battle27BD10Object4*)&self->position, 0,
                                                                           (s32)self->model, (Battle27BD10Object6*)&self->effect.slot, 0.0f);
        }

        self->action_step++;
        break;
    case 1:
        BattleActionTiming* timing = &self->action_data[self->action]->timings[0];
        float frame = battle_get_part_frame(&self->part_set);
        u16 start_frame = timing->start_frame;
        float start_time = (float)(u32)start_frame;

        if (!(frame < start_time))
        {
            self->action_step++;
            s32 node = (s32)self->control_joint3;
            BattleIndexedData* records = &self->effect_records;

            if (node == 0)
            {
                func_115C20(179, D_3E7DD0, 0x18A89, 0, 0, 0, 0);
            }

            if (kind == 0)
            {
                source_settings = battle_get_indexed_entry(records, 0x23);
            }
            else
            {
                source_settings = battle_get_indexed_entry(records, 0x24);
            }

            memcpy(&settings, (void*)source_settings, 0x160);
            settings.unkb8 = battle_get_indexed_entry(records, 30);
            settings.unk124 = self;
            settings.unk128 = 1;
            settings.unk12c = self->action;
            self->breath = battle_create_breath(self, &settings, node, 2, 1, 300.0f);

            if (self->breath != 0)
            {
                start_breath_sequencer((Battle3B6630Object*)self->breath, (void*)battle_get_indexed_entry(records, 0x27));
            }

            if (self->breath == 0)
            {
                battle_show_debug_text(new (203, D_3E7DD0) BattleDebugText, D_3E7E10);
            }
        }

        break;
    case 2:
        BattleActionTiming* timing2 = &self->action_data[self->action]->timings[0];
        float frame2 = battle_get_part_frame(&self->part_set);
        u16 end_frame = timing2->end_frame;
        float end_time = (float)(u32)end_frame;

        if (!(frame2 < end_time))
        {
            self->action_step++;
            BattleBreathObject* breath = self->breath;

            if (breath != 0)
            {
                breath->stop();
                self->breath = 0;
            }

            self->effect.object = 0;
        }

        break;
    }

    battle_enemy_update_action(self);
}

struct Battle35D550Object
{
    u8 unk00[0xB0];
    s32 unkb0;
};

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
/**
 * @brief Handle a state change: stop the breath and the aura, and plan a landing or a takeoff when HP is below 20 percent.
 * @param new_state State it enters.
 * @param previous_state State it leaves.
 */
void BattleEarthDragonActor::on_state_change(u8 new_state, u8 previous_state)
{
    BattleBreathObject* breath;
    BattleEffect* aura;
    BattleSequencer* sequencer;
    Battle35D550Object* aura_part;
    void* part_sequencer;
    BattleEffect* fading_aura;
    s32 hp;
    s32 max_hp;
    float chance;

    if (previous_state == 0xC)
    {
        breath = this->breath;

        if (breath != 0)
        {
            breath->stop();
            this->breath = 0;
        }

        aura = effect.get();

        if (is_other_object(aura, 0) != 0)
        {
            if (action == 20)
            {
                sequencer = aura->sequencer;

                if (sequencer != 0)
                {
                    sequencer->signal7 = 1;
                }

                aura_part = (Battle35D550Object*)&effect.object->unk290;
                part_sequencer = (void*)aura_part->unkb0;

                if (part_sequencer != 0)
                {
                    schedule_sequencer_release(g_battle->app->sequencers, part_sequencer, 20);
                    aura_part->unkb0 = 0;
                }
            }

            fading_aura = effect.object;
            fading_aura->is_fading = 1;
            fading_aura->fade_rate = 0.035714287f;
            effect.object = 0;
        }
    }

    hp = character_hp(record);
    max_hp = character_max_hp(record);

    if ((float)hp / (float)max_hp < 0.2f && flight_change_delay <= 0.0f && wants_flight_change == 0)
    {
        chance = 0.2f;
        chance = flight_height != 0.0f ? 0.7f : chance;

        if (resident_random_fraction() < chance)
        {
            wants_flight_change = 1;
        }
    }

    reset_enemy_plan_on_state_change(this, new_state, previous_state);
}
#pragma pop

/** @brief Update the dragon and start the planned landing or takeoff. */
void BattleEarthDragonActor::update()
{
    if (flag546 != 0)
    {
        BattleStatus* status = g_battle->status;

        if (status->pause_flags == 0)
        {
            u8 phase = status->phase;

            if (phase < 9)
            {
                if (phase == 4 && wants_flight_change != 0 && state == 0 && flag54d == 0)
                {
                    wants_flight_change = 0;

                    if (is_flying == 0)
                    {
                        flight_change_delay = 1800.0f;
                        battle_actor_set_state((Battle2A0720Object4*)this, 0xC);
                        set_action(0x15);
                    }
                    else if (!(flight_height < 0.5f * default_flight_height))
                    {
                        flight_change_delay = 600.0f;
                        battle_actor_set_state((Battle2A0720Object4*)this, 0xC);
                        set_action(0x16);
                    }
                }

                float time_left = flight_change_delay;

                if (!(time_left <= 0.0f))
                {
                    flight_change_delay = time_left - g_frame_ticks;
                }
            }
        }

        update_enemy_actor((Battle27F800Object4*)this);
    }
}
