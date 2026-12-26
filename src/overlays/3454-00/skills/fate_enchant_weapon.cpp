
#include "overlays/3454-00/skills/fate_enchant_weapon.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_records.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/battle_sequencer.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/base_polygon_object.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/effect_owner.h"
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3454-00/skills/fayt.h"
#include "overlays/3454-00/system/battle_setup.h"
#include "overlays/3454-00/skills/cannon_shield_object.h"
#include "overlays/3454-00/battle_root_particle.h"

struct Battle2B2AF0ObjectBase
{
    u8 unk00[0x18];
};

class Battle2B2AF0Object : public Battle2B2AF0ObjectBase
{
public:
    virtual void func_slot08();

    virtual float func_slot0C();
};

/** @brief Update the angel of the divine weapon, and fade it out once it was told to end. */
void BattleDivineWeaponAngel::update()
{
    BattleDivineWeaponAngel* self = (BattleDivineWeaponAngel*)this;

    if (!has_missing_bits(g_battle->status->pause_flags, self->effect_pause_mask))
    {
        BattleEffect::update();

        if (self->is_ending == 1 && self->is_finished == 0)
        {
            self->fade_out();

            if (self->is_finished != 0)
            {
                ((Battle2B2AF0Object*)&self->pool)->func_slot0C();
            }
        }

        self->timer += g_frame_ticks;
    }
}

struct Battle2B2BA0Object
{
    u8 unk00[0x380];
    float unk380;
    float unk384;
};

/**
 * @brief Let the weapon give off more particles while its owner attacks and fewer otherwise.
 */
void BattleEnchantWeaponEffect::update_enchant_emission()
{
    float new_scale;

    if (this->emitter != 0)
    {
        float current_scale = emission_scale;

        if (((BattleActor*)attacker)->state == 5)
        {
            new_scale = current_scale;
            new_scale += 0.2f;
            new_scale = ee_min(new_scale, 3.0f);
        }
        else
        {
            new_scale = current_scale;
            new_scale -= 0.2f;
            new_scale = ee_max(new_scale, 1.0f);
        }

        emission_scale = new_scale;
        Battle2B2BA0Object* emitter = this->emitter;
        emitter->unk380 = new_scale;
        emitter->unk384 = new_scale;
    }
}

struct Battle2B2C30Object
{
    u8 unk00[0x22C];
    float unk22c;
};

/**
 * @brief Get the emitter number that belongs to a kind of enchantment.
 * @param kind Kind of the enchantment.
 * @return Emitter number.
 */
static inline s32 motion_for_kind(s32 kind)
{
    switch (kind)
    {
    case 0:
    case 1:
        return 2;
    case 2:
        return 0;
    }

    return 1;
}

/**
 * @brief Update the effect that wraps the enchanted weapon.
 *
 * It waits for the start frame, runs for 30 to 60 seconds depending on the level of the ability, and then ends. It also ends when the battle is over.
 *
 */
void BattleEnchantWeaponEffect::update()
{
    BattleEnchantWeaponEffect* self = (BattleEnchantWeaponEffect*)this;

    if (!has_missing_bits(g_battle->status->pause_flags, self->effect_pause_mask))
    {
        BattleEffect::update();

        if (g_battle->status->phase >= 6 && self->state != 3)
        {
            self->state = 3;
            self->ends_itself = 1;
            self->waits_for_particles = 1;
        }

        u8 state = self->state;

        switch (state)
        {
        case 0:
            self->timer += g_frame_ticks;

            if (!(self->timer < D_3E0590[self->enchant_kind]))
            {
                self->is_active = 1;
                self->state = 1;

                self->emitter = (Battle2B2BA0Object*)(get_effect_emitter((u8*)&self->pool, motion_for_kind(self->enchant_kind)));
                self->emission_scale = 1.0f;
                s32 level = ((BattleActor*)self->attacker)->get_ability_level(self->attack_index);

                if (level < 0)
                {
                    level = -level;
                }

                switch (level)
                {
                case 0:
                    self->duration = 0.0f;
                    return;
                case 3:
                case 2:
                case 1:
                    self->duration = 1800.0f;
                    return;
                case 7:
                case 6:
                case 5:
                case 4:
                    self->duration = 2700.0f;
                    return;
                default:
                    self->duration = 3600.0f;
                    return;
                }
            }

            break;
        case 1:
            if (is_motion_held((BattlePartSet*)&self->part_set) != 0)
            {
                self->timer = 0.0f;
                self->state = 2;
                return;
            }

            break;
        case 2:
            ((BattleEnchantWeaponEffect*)self)->update_enchant_emission();

            if (self->enchant_kind == 2)
            {
                Battle2B2C30Object* light = (Battle2B2C30Object*)self->lights;

                if (light != 0)
                {
                    float time = self->timer;
                    light->unk22c = 1.0f - 0.25f * (time - 4.0f * (s32)(0.25f * time));
                }

                if (is_motion_held((BattlePartSet*)&self->part_set) != 0)
                {
                    resume_motion((BattlePartSet*)&self->part_set);
                    battle_set_part_frame((BattlePartSet*)&self->part_set, 180.0f);
                }
            }

            float timer = self->timer + g_frame_ticks;
            self->timer = timer;

            if (!(timer < self->duration))
            {
                self->has_ended = 1;
                self->state = 3;
                set_motion_hold((BattlePartSet*)&self->part_set, 0);
                resume_motion((BattlePartSet*)&self->part_set);
                self->ends_itself = 1;
                self->waits_for_particles = 1;
            }

            break;
        }
    }
}

/**
 * @brief Load the effect and let its motion stop at the end.
 * @param model_data Model file.
 * @param animation_data Animation file, or zero.
 * @param shape_data Hit shape file, or zero.
 * @param owns_shape_data Nonzero to free the shape file with the effect.
 * @return Whether loading worked.
 */
s32 BattleEnchantWeaponEffect::load_enchant_weapon_effect(void* model_data, s32 animation_data, s32 shape_data, s32 owns_shape_data)
{
    unk458[0] = 0;

    if (!(load_effect((Battle3B31B0Object2*)this, model_data, animation_data, shape_data, owns_shape_data) & 0xFF))
    {
        return 0;
    }

    set_motion_hold(&part_set, 1);
    return 1;
}

class BattleActor;
class BattleEffect;
struct BattleIndexedData;

struct BattlePartSet;

extern u8 D_15FAF0[];
extern float D_1B6150[2];
extern float D_1B6158[2];
extern const u8 D_3E06A8[];
extern u8 D_3E06F0[];
extern u8 D_3E0700[];
extern u8 D_3E0710[];

class Battle2B2F50Object2
{
public:
    u8 unk00[0x18];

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

/**
 * @brief Create the angel that appears while the divine weapon is cast.
 * @param self Fayt.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void BattleFaytActor::create_divine_weapon_angel()
{
    FieldVec4A position;
    FieldVec4A rotation;
    BattleDivineWeaponAngel* new_effect = new (0) BattleDivineWeaponAngel;
    BattleDivineWeaponAngel* effect = new_effect;

    if (effect != 0)
    {
        effect->set_actors(target, this);
        s32 ability = this->ability;
        effect->set_attack(2, ability);
        effect->unk458[0] = 0;
        effect->position = position = this->position;
        effect->rotation = rotation = *(FieldVec4A*)&((LibTransform*)sound_emitter)->orientation;
        void* record = (void*)((s32)this + find_ability_slot(this->ability) * 8 + 0xDA4);
        bool has_failed = 1;

        if (effect->load((void*)(battle_get_indexed_entry((BattleIndexedData*)record, 0)), battle_get_indexed_entry((BattleIndexedData*)record, 1), 0, 0) & 0xFF)
        {
            s32 slot = g_battle->app->effects->add(effect, 1, 2);

            if (slot >= 0)
            {
                effect->ends_itself = 1;
                effect->waits_for_particles = 1;
                effect->end_mode = 3;
                effect->end_limit = 0.0f;
                effect->pool = 2;
                has_failed = 0;
                effect->slot = slot;
            }
        }

        if (has_failed)
        {
            delete effect;

            effect = 0;
            FlushCache(0);
        }
    }

    divine_weapon_angel = effect;
}

/**
 * @brief Give off enchantment particles at a position, and create the particle effect on the first call.
 * @param position Where the particles appear.
 */
void BattleFaytActor::emit_enchant_particles(void* position)
{
    BattleRootParticle* particles;
    BattleRootParticle* new_effect;
    s32 slot;
    bool has_failed;
    BattleIndexedData* record;
    particles = (BattleRootParticle*)enchant_particles;

    if (particles != 0)
    {
        particles->queue_particle_request((const FieldVec4A*)position, 6);
        return;
    }

    new_effect = new (0) BattleRootParticle;

    if (new_effect != 0)
    {
        record = &ability_data[find_ability_slot(ability)];
        has_failed = 1;

        if (new_effect->load((void*)battle_get_indexed_entry(record, 2), 0, 0) & 0xFF)
        {
            slot = g_battle->app->effects->add(new_effect, 1, 0);

            if (slot >= 0)
            {
                new_effect->queue_particle_request((const FieldVec4A*)position, 6);
                new_effect->pool = 0;
                has_failed = 0;
                new_effect->slot = slot;
            }
        }

        if (has_failed)
        {
            new_effect->destroy();
            new_effect = 0;
            FlushCache(0);
        }
    }

    enchant_particles = (BattleEffect*)new_effect;
}

/**
 * @brief Cancel an enchantment that was interrupted before it took hold. The element is taken away from the attacks again.
 */
void BattleFaytActor::cancel_enchant_weapon()
{
    BattleEnchantWeaponEffect* enchant_effect = this->enchant_effect;

    if (enchant_effect != 0 && enchant_effect->is_active == 0)
    {
        ability_active = 0;
        has_placed_object = 0;
        release_sequencer(3);

        attack_elements &= ~enchant_elements & 0xFF;

        if (g_battle->status->phase < 6)
        {
            BattleEnchantWeaponEffect* fading_effect = this->enchant_effect;
            fading_effect->is_fading = 1;
            fading_effect->fade_rate = 0.035714287f;
            (this->enchant_effect)->ends_itself = 1;
            (this->enchant_effect)->waits_for_particles = 1;
        }

        this->enchant_effect = 0;
        enchant_effect_slot = -1;
        enchant_effect_serial = -1;
        BattleDivineWeaponAngel* angel = (BattleDivineWeaponAngel*)divine_weapon_angel;

        if (angel != 0)
        {
            angel->is_ending = 1;
            divine_weapon_angel = 0;
        }
    }
}

/**
 * @brief End the enchantment: let its effects run out and take the element away from the attacks.
 */
void BattleFaytActor::end_enchant_weapon()
{
    if (this->enchant_effect != 0)
    {
        bool is_loaded = g_battle->app->effects->is_loaded(4, enchant_effect_slot, enchant_effect_serial);

        if (is_loaded != 0)
        {
            BattleEnchantWeaponEffect* enchant_effect = this->enchant_effect;

            if (enchant_effect->state != 3)
            {
                enchant_effect->state = 3;
                enchant_effect->is_active = 1;
                enchant_effect->has_ended = 1;
                set_motion_hold(&enchant_effect->part_set, 0);
                resume_motion(&enchant_effect->part_set);
                enchant_effect->ends_itself = 1;
                enchant_effect->waits_for_particles = 1;
            }
        }

        this->enchant_effect = 0;
        enchant_effect_slot = -1;
        enchant_effect_serial = -1;
    }

    BattleEffect* particles = enchant_particles;

    if (particles != 0)
    {
        particles->unk1dd = 1;
        enchant_particles = 0;
    }

    ability_active = 0;
    has_placed_object = 0;
    release_sequencer(3);

    attack_elements &= ~enchant_elements & 0xFF;
}

/**
 * @brief Watch a running enchantment, and clean up once its effect has ended or the battle is over.
 */
void BattleFaytActor::update_active_enchant()
{
    if (g_battle->status->phase >= 6)
    {
        BattleEffect* particles = enchant_particles;

        if (particles != 0)
        {
            particles->unk1dd = 1;
            enchant_particles = 0;
        }

        ability_active = 0;
        has_placed_object = 0;
        BattleSequencer* sequencer = this->sequencer;

        release_sequencer(3);

        attack_elements &= ~enchant_elements & 0xFF;
        return;
    }

    if (enchant_effect != 0)
    {
        bool is_loaded = g_battle->app->effects->is_loaded(4, enchant_effect_slot, enchant_effect_serial);

        if (is_loaded)
        {
            if ((s32)divine_weapon_angel != 0 && (enchant_effect)->is_active != 0)
            {
                divine_weapon_angel = 0;
            }

            if ((enchant_effect)->has_ended != 0)
            {
                enchant_effect = 0;
                enchant_effect_slot = -1;
                enchant_effect_serial = -1;
                BattleEffect* particles2 = enchant_particles;

                if (particles2 != 0)
                {
                    particles2->unk1dd = 1;
                    enchant_particles = 0;
                }

                ability_active = 0;
                has_placed_object = 0;
                release_sequencer(3);

                attack_elements &= ~enchant_elements & 0xFF;
                return;
            }
        }
    }
    else
    {
        ability_active = 0;
        has_placed_object = 0;
        release_sequencer(3);

        attack_elements &= ~enchant_elements & 0xFF;
    }
}

/**
 * @brief Update the abilities that enchant the weapon.
 *
 * Three of them give the attacks an element. The fourth is the divine weapon, which also calls the angel.
 *
 */
void BattleFaytActor::update_enchant_weapon()
{
    FieldVec4A position;
    FieldVec4A rotation;
    BattleEnchantWeaponEffect* effect;
    s32 model_index;
    s32 animation_index;
    s32 sequencer_index;
    s32 kind;
    u8 step = action_step;

    switch (step)
    {
    case 0:
        end_enchant_weapon();
        ability_active = 1;
        set_motion(find_ability_slot(this->ability) * 8 + 0xB8, 0.0f, 0, 0);
        action_step++;
        effect = new (0) BattleEnchantWeaponEffect;

        if (effect != 0)
        {
            effect->set_actors(target, this);
            s32 ability = this->ability;
            effect->set_attack(2, ability);
            effect->model->linked = model;
            effect->follows_owner_position = 1;
            effect->follows_owner_rotation = 1;
            effect->follows_owner_direction = 0;
            position = this->position;
            effect->position = position;
            rotation = this->rotation;
            effect->rotation = rotation;

            switch (this->ability)
            {
            case 30:
                sequencer_index = 4;
                animation_index = 1;
                model_index = 0;
                kind = 0;
                attack_elements |= 4;
                enchant_elements = 4;
                break;
            case 0x21:
                model_index = 0;
                animation_index = 1;
                kind = 1;
                sequencer_index = 5;
                attack_elements |= 2;
                enchant_elements = 2;
                break;
            case 0x22:
                animation_index = 1;
                kind = 2;
                model_index = 0;
                sequencer_index = 4;
                attack_elements |= 8;
                enchant_elements = 8;
                break;
            case 0x25:
                create_divine_weapon_angel();
                animation_index = 3;
                enchant_elements = 0;
                model_index = 2;
                sequencer_index = 6;
                kind = 3;
                break;
            }

            BattleIndexedData* record = &ability_data[find_ability_slot(this->ability)];

            release_sequencer(3);

            sequencer = battle_start_sequencer(this, (void*)battle_get_indexed_entry(record, sequencer_index));

            bool has_failed = 1;
            u8 has_loaded = effect->load((void*)battle_get_indexed_entry(record, model_index), battle_get_indexed_entry(record, animation_index), 0, 0);

            if (has_loaded)
            {
                BattleEffectManager* manager = g_battle->app->effects;
                s32 slot = manager->add(effect, 1, 4);

                if (slot >= 0)
                {
                    effect->end_mode = 3;
                    effect->end_limit = 0;
                    effect->enchant_kind = kind;
                    effect->pool = 4;
                    effect->slot = slot;
                    enchant_effect_slot = slot;
                    enchant_effect_serial = manager->get_serial((s32)4, slot);
                    has_failed = 0;
                }
            }

            if (has_failed)
            {
                effect->destroy();
                effect = 0;
                FlushCache(0);
            }
        }

        enchant_effect = effect;

        break;
    case 1:
        if (enchant_effect != 0)
        {
            bool is_loaded =
                g_battle->app->effects->is_loaded((s32)4, enchant_effect_slot, enchant_effect_serial);

            if (is_loaded)
            {
                if ((enchant_effect)->is_active != 0)
                {
                    has_placed_object = 1;
                    action_step++;
                }
            }
            else
            {
                action_step++;
            }

            break;
        }

        action_step = step + 1;
        break;
    case 2:
        if (battle_part_is_finished(&part_set))
        {
            battle_actor_set_state((Battle2A0720Object4*)this, 0);
            action_step++;
        }

        break;
    }
}
