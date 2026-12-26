#ifndef SO3_OVERLAYS_3454_00_BATTLE_OBJECT_H
#define SO3_OVERLAYS_3454_00_BATTLE_OBJECT_H

#include "types.h"
#include "main/sound_stream.h"
#include "overlays/lib/character.h"
#include "overlays/lib/clip_region.h"
#include "overlays/lib/counted_list.h"
#include "overlays/lib/height_grid.h"
#include "overlays/lib/transform.h"
#include "overlays/lib/vector.h"
#include "overlays/lib/scene.h"
#include "overlays/lib/shape.h"
#include "overlays/3454-00/battle_model_settings.h"
#include "overlays/3454-00/battle_object_ref.h"

struct Battle272160Object;
struct ResidentSoundEmitter;

/**
 * @brief Free storage from the default heap.
 * @param object Storage to release.
 */
void operator delete(void* object);

/** One byte of independent flags. */
struct BattleFlagBits
{
    u8 ignores_invincibility : 1;
    u8 overrides_silent_hit : 1;
    u8 silent_hit : 1;
    u8 has_experience_bonus : 1;
    u8 slows_in_air : 1;
    u8 is_countered : 1;
    u8 touches_ground : 1;
    u8 ignores_gravity : 1;
};

/** Scene of one battle model, with vtable D_15E450 in main data. */
class BattleScene : public LibScene
{
public:
    BattleScene()
    {
        unkb0 = 0;
        unkb1 = 0;
        unkb2 = 0;
    }

    virtual ~BattleScene();

    s8 unkb0;
    s8 unkb1;
    s8 unkb2;
};

/** Listed battle object, with vtable D_15EEF0 in main data. */
class BattleObject : public LibListObject
{
public:
    BattleObject()
    {
        unk14 = 0;
    }

    virtual ~BattleObject();

    Battle272160Object* unk14;
    s32 scene_data;
    u8 unk1c[0x4];
    FieldVec4A unk20;
    FieldVec4A color_factor;
    FieldVec4A scale;
};

/** Battle object drawn by one model, with vtable D_15F5F0 in main data. */
class BattleModelObject : public BattleObject
{
public:
    BattleModelObject();

    /** @brief Release the model, then destroy the object. */
    virtual ~BattleModelObject();

    /** @brief Advance the object. */
    virtual void update();

    /** @brief Called when the model has been created; nothing to do here. */
    virtual void on_model_created();

    /** @brief Take the model off the renderer if it is registered, then delete it. */
    void release_model();

    BattleScene* model;
    u8 model_registered;
    u8 pause_mask;
    u8 render_mode;
#ifdef SO3_BATTLE_3253
    u8 unk57[0x1];
    class BattleDebugLabel* debug_label;
#else
    u8 unk57[0x1];
#endif
    ResidentSoundEmitter* sound_emitter;
#ifndef SO3_BATTLE_3253
    u8 unk5c[0x4];
#endif
    FieldVec4A position;
    FieldVec4A model_scale;
    FieldVec4A unk80;
    FieldVec4A rotation;
    FieldVec4A velocity;
    FieldVec4A unkb0;
    u8 unkc0;
    u8 has_part_flag;
    u8 unkc2[0xE];
};

/** Shape of a battle body: attributes, one descriptor and its records. */
struct BattleBodyShape
{
    FieldShapeAttributes data;
    FieldShapeDescriptor descriptor;
    FieldShapeRecord records[3];
};

#endif
