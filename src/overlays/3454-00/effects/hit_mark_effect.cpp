#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3454-00/system/battle_setup.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_records.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_root_particle.h"

/**
 * @brief Show a hit mark near a point. The mark is moved a little at random.
 * @param point Where the hit landed.
 * @param kind 0 for damage to HP, 1 for damage to MP.
 */
void BattleHitMarks::show(const FieldVec4A* point, s32 kind)
{
    if (g_battle->status->phase > 6)
    {
        return;
    }

    FieldVec4A position = *point;
    float* values = &position.x;
    u32 random_bits;
    float offset;

    // TODO: The Z axis is written apart with its own statement order, a loop over all three does not match.
    for (s32 i = 0; i < 2; i++)
    {
        random_bits = (lib_light_random() & 0x7FFFFF) | 0x3F800000;
        offset = *(float*)&random_bits - 1.0f;
        values[i] += 12.0f - 24.0f * offset;
    }

    random_bits = (lib_light_random() & 0x7FFFFF) | 0x3F800000;
    offset = *(float*)&random_bits - 1.0f;
    offset = 12.0f - 24.0f * offset;
    values[2] += offset;

    switch (kind)
    {
    case 0:
        hp_mark->requests_light = requests_light;
        hp_mark->queue_particle_request(&position, 1);
        break;
    case 1:
        mp_mark->requests_light = requests_light;
        mp_mark->queue_particle_request(&position, 1);
        break;
    }

    requests_light = 1;
}

/** @brief Drop the marks. The two particle objects belong to the effect manager. */
BattleHitMarks::~BattleHitMarks()
{
}

// TODO: My guess is that this is the constructor of BattleRootParticleObject for 40 lights, but written that way it takes one more register here.
struct BattleHitMarkParticleLayout
{
    s32 unk00;
    u8 unk04[0xB];
    u8 unk0f;
    u8 unk10[0xC0];
    u8 unkd0[24];
    s32 unke8;
    u8 unkec[0x134];
    s32 unk220;
    s32 unk224;
    s32 unk228;
    s32 unk22c;
    s32 unk230;
    u8 unk234[0xC];
    s32 unk240;
    u8 unk244[0xC];
    FieldVec4A unk250;
    s32 unk260;
    float unk264;
    s32 unk268;
    float unk26c;
    s8 unk270;
};

struct BattleHitMarkParticleModel : BattleHitMarkParticleLayout
{
    BattleHitMarkParticleModel()
    {
        construct_battle_model_object(this);
    }

    ~BattleHitMarkParticleModel();
};

struct BattleHitMarkParticles : BattleHitMarkParticleModel
{
    BattleHitMarkParticles()
    {
        func_003B60D0((Battle3B60D0Object2*)unkd0);
        unk00 = (s32)D_16F5E0;
        unke8 = (s32)D_16F600;
        unk00 = (s32)D_16E720;
        unke8 = (s32)D_16E740;
        unk224 = 0;
        unk220 = 0;
        unk228 = 0;
        unk22c = 0;
        unk230 = 0;
        unk00 = (s32)D_16E6C0;
        unke8 = (s32)D_16E6E0;
        unk260 = 40;
        unk270 = 1;
        unk240 = (s32)operator new[](160, 0);

        if (unk240 != 0)
        {
            for (s32 i = 0; i < 40; i++)
            {
                ((s32*)unk240)[i] = 0;
            }
        }
    }
};

/** @brief Load the two particle objects, one for HP damage and one for MP damage. */
BattleHitMarks::BattleHitMarks()
{
    BattleIndexedData file_list;
    FieldVec4A hp_light_color;
    FieldVec4A mp_light_color;
    set_indexed_data((CachedDescriptorF2520*)&file_list, (BattleIndexedDataBlock*)g_battle->status->common_file);
    BattleRootParticleObject* hp_particles = (BattleRootParticleObject*)new (0) BattleHitMarkParticles;

    if (hp_particles != 0 && hp_particles->load((void*)battle_get_indexed_entry(&file_list, 1), 0, 0) & 0xFF &&
        g_battle->app->effects->add_without_leak_check(hp_particles, 1, 0) >= 0)
    {
        hp_mark = hp_particles;
        hp_light_color.x = 1.0f;
        hp_light_color.y = 0.5f;
        hp_light_color.z = 0.0f;
        hp_particles->light_color = hp_light_color;
        hp_particles->light_brightness = 0.5f;
        hp_particles->light_fade_rate = 1.0f / 30.0f;
        hp_particles->light_radius = 300.0f;
        hp_particles->object_kind |= 4;
    }

    BattleRootParticleObject* mp_particles = (BattleRootParticleObject*)new (0) BattleHitMarkParticles;

    if (mp_particles != 0 && mp_particles->load((void*)battle_get_indexed_entry(&file_list, 2), 0, 0) & 0xFF &&
        g_battle->app->effects->add_without_leak_check(mp_particles, 1, 0) >= 0)
    {
        mp_mark = mp_particles;
        mp_light_color.x = 1.0f;
        mp_light_color.y = 0.6f;
        mp_light_color.z = 0.9f;
        mp_particles->light_color = mp_light_color;
        mp_particles->light_brightness = 0.5f;
        mp_particles->light_fade_rate = 1.0f / 30.0f;
        mp_particles->light_radius = 300.0f;
        mp_particles->object_kind |= 4;
    }

    requests_light = 1;
}
