#ifndef SO3_OVERLAYS_LIB_SCENE_PARTICLES_H
#define SO3_OVERLAYS_LIB_SCENE_PARTICLES_H

#include "types.h"
#include "overlays/lib/particles.h"
#include "overlays/lib/vector.h"

/** Record of a scene file that describes particles and their emitter. */
struct LibSceneParticleRecord
{
    u32 unk00;
    s32 unk04;
    u32 unk08;
    u32 unk0c;
    s32 unk10;
    s32 image_offset;
    s32 rows;
    u8 columns;
    u8 shape;
    u8 kind;
    u8 unk1f;
    float unk20;
    float unk24;
    void* unk28;
    u8 unk2c;
    u8 unk2d;
    u8 unk2e;
    u8 unk2f;
    u8 unk30[0x1];
    u8 unk31;
    s16 image_slot;
    float unk34;
    float unk38;
    float unk3c;
    float unk40;
    float unk44;
    float unk48;
    float unk4c;
    float unk50;
    float unk54;
    float unk58;
    u32 unk5c;
    float unk60;
    float unk64;
    u8 end_condition;
    u8 unk69;
    u8 unk6a;
    u8 unk6b;
    u8 unk6c;
    u8 unk6d;
    u8 unk6e;
    u8 unk6f;
    u8 unk70;
    u8 unk71;
    u8 unk72;
    u8 unk73;
    u8 unk74;
    u8 unk75;
    u8 swirls;
    u8 unk77;
    u8 unk78;
    u8 unk79;
    u8 unk7a;
    u8 unk7b;
    u8 unk7c;
    u8 unk7d;
    u8 unk7e;
    u8 unk7f;
    u8 unk80;
    u8 unk81;
    u8 unk82;
    u8 unk83;
    u8 unk84;
    u8 unk85;
    u8 unk86;
    u8 unk87;
    u8 unk88;
    u8 unk89[0x3];
    float unk8c;
    float unk90;
    float unk94;
    float end_limit;
    float unk9c;
    float unka0;
    float unka4;
    float unka8;
    float unkac;
    float unkb0;
    float unkb4;
    float unkb8;
    float unkbc;
    float unkc0;
    float unkc4;
    float unkc8;
    float unkcc;
    float unkd0;
    float unkd4;
    float unkd8;
    float unkdc;
    float unke0;
    float unke4;
    u8 unke8;
    u8 unke9;
    u8 unkea;
    u8 unkeb;
    float unkec;
    float unkf0;
    float unkf4;
    float unkf8;
    float unkfc;
    float unk100;
    float unk104;
    float unk108;
    float unk10c;
    float unk110;
    float unk114;
    float unk118;
    float unk11c;
    float unk120;
    float unk124;
    float unk128;
    float unk12c;
    float unk130;
    float unk134;
    float unk138;
    u8 unk13c;
    u8 unk13d;
    u8 unk13e;
    u8 unk13f;
    u8 unk140;
    u8 unk141;
    u8 unk142;
    u8 unk143;
    float unk144;
    float unk148;
    float unk14c;
    float unk150;
    float unk154;
    float unk158;
    float unk15c;
    float unk160;
    float unk164;
    float unk168;
    float unk16c;
    float unk170;
    float unk174;
    float unk178;
    float unk17c;
    float unk180;
    float unk184;
    float unk188;
    float unk18c;
    float unk190;
    float unk194;
    float unk198;
    float unk19c;
    float unk1a0;
    float unk1a4;
    u8 unk1a8;
    u8 unk1a9;
    u8 unk1aa;
    u8 unk1ab;
    float unk1ac;
    float unk1b0;
    float unk1b4;
    float unk1b8;
    float unk1bc;
    float unk1c0;
    float unk1c4;
    float unk1c8;
    u8 unk1cc;
    u8 unk1cd;
    u8 unk1ce;
    u8 unk1cf;
    u8 unk1d0;
    u8 unk1d1;
    u8 unk1d2;
    u8 unk1d3;
    u8 unk1d4;
    u8 unk1d5;
    u8 unk1d6;
    u8 unk1d7[0x1];
    float unk1d8;
    float unk1dc;
    float unk1e0;
    float unk1e4;
    float unk1e8;
    float unk1ec;
    float unk1f0;
    float unk1f4;
    float unk1f8;
    float unk1fc;
    float unk200;
    float unk204;
    float unk208;
    float unk20c;
    float unk210;
    float unk214;
    float unk218;
    float unk21c;
    float unk220;
    float unk224;
    float unk228;
    float unk22c;
    float unk230;
    float unk234;
    float unk238;
    float unk23c;
    s16 instruction_count;
    s16 link_count;
    s32 instructions_offset;
    u8 unk248;
    u8 unk249;
    u8 unk24a;
    u8 unk24b;
    u8 unk24c;
    u8 unk24d[3];
    s32 links[1];
};

/** Key of a swirls grid in its scene record: a key byte and a vector. */
struct LibSceneParticleInstruction
{
    u8 opcode;
    u8 unk01[3];
    float x;
    float y;
    float z;
    float w;
};

/** What ends a scene record's particles. */
enum LibSceneParticleEnd
{
    LIB_SCENE_PARTICLE_END_AGE = 0,
    LIB_SCENE_PARTICLE_END_DISTANCE = 1,
    LIB_SCENE_PARTICLE_END_FADED = 2,
    LIB_SCENE_PARTICLE_END_SPRITE_LOOPS = 3,
    LIB_SCENE_PARTICLE_END_HEIGHT = 4,
    LIB_SCENE_PARTICLE_END_COLLISION = 5
};

/**
 * @brief Take the end of particles without a sprite from their scene record.
 * @param grid Grid.
 * @param record Scene record.
 */
template <class Cell> static inline void lib_set_particle_end(LibGridEmitter<Cell>* grid, const LibSceneParticleRecord* record)
{
    switch (record->end_condition)
    {
    case LIB_SCENE_PARTICLE_END_AGE:
        grid->set_end(LIB_PARTICLE_END_AGE, record->end_limit);
        break;
    case LIB_SCENE_PARTICLE_END_DISTANCE:
        grid->set_end(LIB_PARTICLE_END_DISTANCE, record->end_limit * record->end_limit);
        break;
    case LIB_SCENE_PARTICLE_END_FADED:
        grid->end_condition = LIB_PARTICLE_END_FADED;
        break;
    case LIB_SCENE_PARTICLE_END_HEIGHT:
        grid->set_end(LIB_PARTICLE_END_HEIGHT, record->end_limit);
        break;
    case LIB_SCENE_PARTICLE_END_COLLISION:
        grid->set_end(LIB_PARTICLE_END_COLLISION, record->end_limit);
        break;
    }
}

/**
 * @brief Take the end of sprites from their scene record.
 * @param grid Grid.
 * @param record Scene record.
 */
template <class Cell> static inline void lib_set_sprite_end(LibGridEmitter<Cell>* grid, const LibSceneParticleRecord* record)
{
    switch (record->end_condition)
    {
    case LIB_SCENE_PARTICLE_END_AGE:
        grid->set_end(LIB_PARTICLE_END_AGE, record->end_limit);
        break;
    case LIB_SCENE_PARTICLE_END_DISTANCE:
        grid->set_end(LIB_PARTICLE_END_DISTANCE, record->end_limit * record->end_limit);
        break;
    case LIB_SCENE_PARTICLE_END_FADED:
        grid->end_condition = LIB_PARTICLE_END_FADED;
        break;
    case LIB_SCENE_PARTICLE_END_SPRITE_LOOPS:
        grid->set_end(LIB_PARTICLE_END_SPRITE_LOOPS, record->end_limit);
        break;
    case LIB_SCENE_PARTICLE_END_HEIGHT:
        grid->set_end(LIB_PARTICLE_END_HEIGHT, record->end_limit);
        break;
    case LIB_SCENE_PARTICLE_END_COLLISION:
        grid->set_end(LIB_PARTICLE_END_COLLISION, record->end_limit);
        break;
    }
}

/**
 * @brief Find the particle script of a scene record.
 * @param record Scene record.
 * @return First instruction.
 */
static inline const LibSceneParticleInstruction* lib_get_particle_script(const LibSceneParticleRecord* record)
{
    return reinterpret_cast<const LibSceneParticleInstruction*>(reinterpret_cast<const u8*>(record) + record->instructions_offset);
}

#endif
