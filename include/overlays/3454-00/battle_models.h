#ifndef SO3_OVERLAYS_3454_00_BATTLE_MODELS_H
#define SO3_OVERLAYS_3454_00_BATTLE_MODELS_H

#include "types.h"
#include "overlays/lib/emission.h"
#include "overlays/lib/image_model.h"
#include "overlays/lib/model.h"

/** Image model whose update can be suspended, with vtable D_15D3E0 in main data. */
class BattleClass15D3E0 : public LibImageModel
{
public:
    virtual ~BattleClass15D3E0();

    /** @brief Advance the model when unk02 is clear apart from the bits this object allows. */
    virtual void update();

    u8 unkaf0;
};

/** Image model whose update can be suspended, with vtable D_15D4D0 in main data. */
class BattleClass15D4D0 : public LibImageModel
{
public:
    virtual ~BattleClass15D4D0();

    /** @brief Advance the model when unk02 is clear. */
    virtual void update();
};

/** Particle emitter whose update can be suspended, with vtable D_15D5C0 in main data. */
class BattleClass15D5C0 : public LibParticleEmitter
{
public:
    virtual ~BattleClass15D5C0();

    /** @brief Advance the emitter when unk02 is clear apart from the bits this object allows. */
    virtual void update();

    u8 unk4a0;
};

/** Particle emitter whose update can be suspended, with vtable D_15D660 in main data. */
class BattleClass15D660 : public LibParticleEmitter
{
public:
    virtual ~BattleClass15D660();

    /** @brief Advance the emitter when unk02 is clear. */
    virtual void update();
};

/** Model with vtable D_15E490 in main data. */
class BattleClass15E490 : public LibModel
{
public:
    virtual ~BattleClass15E490();
};

#endif
