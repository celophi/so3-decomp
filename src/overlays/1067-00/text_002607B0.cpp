#include "include_asm.h"
#include "overlays/1067-00/text_002607B0.h"
#include "overlays/1067-00/text_002CD390.h"
#include "overlays/1067-00/text_002CEAF0.h"
#include "overlays/1067-00/text_002BC510.h"
#include "overlays/1067-00/text_001E1590.h"
#include "overlays/lib/camera.h"
#include "overlays/lib/quaternion.h"
#include "overlays/lib/vector_inlines.h"

/** Field context object at 0x14, as far as the menu owner reads it. */
struct FieldContextScene
{
    u8 unk00[0x308];
    u32 unk308;
};

/** Menu manager, as far as the menu owner sets it up. */
class FieldMenuManager : public FieldListObject
{
public:
    FieldMenuManager();

    FieldClass153E30* state;
    u8 unk18[4];
    FieldClass153E00* owner;
    FieldResourceRequestHandler* request;
    u8 unk24[8];
    u8 skip_transition;
    u8 unk2d[0x5F];
};

/** Menu runtime shared through D_001B643C, with vtable D_153D40 in main data. */
class FieldMenuRuntime
{
public:
    u32 system_settings;
    u32 character_record;
    u32 entry3;
    FieldClass153E00* owner;
    FieldMenuManager* manager;
    FieldResourceRequestHandler* request;
    u32 unk18;
    u32 unk1c;
    FieldBufferSlots* buffers;

    /**
     * @brief Look up the resident entries the menus read.
     * @param manager Menu manager.
     */
    // TODO: The game clears the manager before the other members, which only this initializer-then-body split
    // reproduces; I don't know what the original wrote.
    FieldMenuRuntime(FieldMenuManager* manager)
        : manager(0)
    {
        system_settings = 0;
        character_record = 0;
        entry3 = 0;
        owner = 0;
        request = 0;
        unk18 = 0;
        unk1c = 0;
        buffers = 0;
        this->manager = manager;
        system_settings = resident_find_entry(resident_get_entry_table(resident_get_system()), 1);
        character_record = resident_find_entry(resident_get_entry_table(resident_get_system()), 2);
        entry3 = resident_find_entry(resident_get_entry_table(resident_get_system()), 3);
        owner = 0;
        request = 0;
        unk18 = 0;
    }

    /** @brief Destroy the runtime. */
    virtual ~FieldMenuRuntime();
};

extern "C" FieldMenuRuntime* D_001B643C;

struct FieldObject261810
{
    u8 unk00[0x24];
    void* unk24;
    void* unk28;
};

/** Field camera that eases towards target positions and orientations, with vtables D_153D50 and D_153DD8 in main data. */
class FieldClass153D50 : public LibCamera
{
public:
    /** @brief Destroy the camera. */
    virtual ~FieldClass153D50();

    /** @brief Fade the view angle, run the current camera move, face the look-at point and update the camera. */
    virtual void update();

    /**
     * @brief Move the camera and its target position.
     * @param value New position.
     */
    virtual void set_translation_vector(const LibVector4* value);

    /**
     * @brief Move the camera and its target position.
     * @param value New position.
     */
    virtual void copy_translation(const LibVector4* value);

    /**
     * @brief Turn the camera and its target orientation.
     * @param value New orientation.
     */
    virtual void set_orientation(const LibVector4* value);

    /**
     * @brief Turn the camera and its target orientation.
     * @param value New orientation.
     */
    virtual void copy_orientation(const LibVector4* value);

    /**
     * @brief Report the camera kind.
     * @return Always 2.
     */
    virtual s32 get_camera_kind();

    /** @brief Keep a copy of the screen bounds. */
    void save_screen_bounds();

    /** @brief Step the move of kind 1. */
    void step_move_1();

    /** @brief Step the move of kind 2. */
    void step_move_2();

    /** @brief Step the move of kind 3. */
    void step_move_3();

    /**
     * @brief Turn the camera to face a point.
     * @param point Point to face.
     * @param roll Roll angle in radians.
     * @param apply Nonzero to turn the camera now; zero only sets the target orientation.
     */
    void look_at(const FieldVec4B* point, float roll, s32 apply);

    /**
     * @brief Move a value towards its target over the move's remaining time.
     * @param value Value to move.
     * @param target Target value.
     * @param snap Distance per second under which the value jumps to the target.
     * @return One while the value is still moving, otherwise zero.
     */
    s32 approach(float* value, const float* target, float snap);

    FieldVec4B target_orientation;
    FieldVec4B target_translation;
    FieldVec4B look_at_point;
    FieldVec4B unk8b0;
    u8 move;
    u8 unk8c1[0xF];
    FieldVec4B unk8d0;
    float move_time;
    float unk8e4;
    float unk8e8;
    float unk8ec;
    FieldVec4B saved_screen_min;
    FieldVec4B saved_screen_max;
    float view_angle;
    u8 view_angle_fade;
    u8 unk915[0x2B];
};

/** Partial FieldListObject subclass with vtable D_153D20 in main data. */
class FieldClass153D20 : public FieldListObject
{
public:
    /** @brief Destroy the object. */
    virtual ~FieldClass153D20();

    /**
     * @brief Report this object's default list kind.
     * @return Always 2.
     */
    virtual s32 get_default_list_kind();

    /** @brief Count frames; on the fourth, make the stored display current and queue this object for release. */
    virtual void update();

    LibListObject* display;
    u8 frames;
};

/** @brief Destroy the object. */
FieldClass153D20::~FieldClass153D20()
{
}

/**
 * @brief Report this object's default list kind.
 * @return Always 2.
 */
s32 FieldClass153D20::get_default_list_kind()
{
    return 2;
}

/** @brief Count frames; on the fourth, make the stored display current and queue this object for release. */
void FieldClass153D20::update()
{
    if (3 < ++frames)
    {
        g_display_manager->current_display = display;
        lib_object_detach_owner(this);
        resident_enqueue_object(g_resident_release_queues, this);
    }
}

/** @brief Fade the view angle, run the current camera move, face the look-at point and update the camera. */
void FieldClass153D50::update()
{
    if (g_frame_seconds <= 0.0f)
    {
        return;
    }

    switch (view_angle_fade)
    {
    case 0:
        view_angle += 0.0043633231f;

        if (view_angle >= 0.6981317f)
        {
            view_angle = 0.6981317f;
        }

        break;
    case 1:
        view_angle -= 0.0043633231f;

        if (view_angle <= 0.0f)
        {
            view_angle = 0.0f;
        }

        break;
    }

    switch (move)
    {
    case 1:
        step_move_1();
        break;
    case 2:
        step_move_2();
        break;
    case 3:
        step_move_3();
        break;
    }

    view_angle_fade = 0x80;
    look_at(&look_at_point, 0.0f, 1);
    look_at_target = 0;
    LibCamera::update();
}

/** @brief Step the move of kind 1. */
void FieldClass153D50::step_move_1()
{
    LibVector4 position;
    copy_vector(&position, &translation);
    approach(&position.x, &target_translation.x, 0.1f);
    approach(&position.y, &target_translation.y, 0.1f);
    approach(&position.z, &target_translation.z, 0.1f);
    transform_dirty = 1;
    copy_vector(&translation, &position);
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002607B0", step_move_2__16FieldClass153D50Fv);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002607B0", step_move_3__16FieldClass153D50Fv);

/** @brief Keep a copy of the screen bounds. */
void FieldClass153D50::save_screen_bounds()
{
    saved_screen_min = screen_min;
    saved_screen_max = screen_max;
}

/**
 * @brief Turn the camera to face a point.
 * @param point Point to face.
 * @param roll Roll angle in radians.
 * @param apply Nonzero to turn the camera now; zero only sets the target orientation.
 */
void FieldClass153D50::look_at(const FieldVec4B* point, float roll, s32 apply)
{
    FieldVec4B position(*reinterpret_cast<const FieldVec4B*>(&translation));
    FieldVec4B direction = *point - position;
    LibMatrix44Value matrix;
    lib_matrix_look_at(&matrix, &position, &direction, roll);
    FieldVec4B rotation;
    lib_matrix_to_quaternion(&rotation, &matrix);

    if (apply)
    {
        target_orientation.set(rotation);
        transform_dirty = 1;
        copy_vector(&orientation, reinterpret_cast<const LibVector4*>(&rotation));
    }
    else
    {
        target_orientation.set(rotation);
    }
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002607B0", approach__16FieldClass153D50FPfPCff);

/** @brief Delete the attached object at offset 0x4C. */
void FieldClass153E00::func_slot1c()
{
    unk4c->func_001DD7B0();
}

/**
 * @brief Set the active menu window's state to 0xFF with flags 0x40.
 * @param object Unused.
 * @return Zero when there is no menu runtime, one otherwise.
 */
s32 func_002610E0(void* object)
{
    if (!D_001B643C)
    {
        return 0;
    }

    static_cast<FieldClass15AE70*>(D_001B643C->manager->state->func_00261150())->set_state(0xFF, 0x40);
    return 1;
}

/**
 * @brief Read the stored pointer at offset 0x20.
 * @return Stored pointer.
 */
void* FieldClass153E30::func_00261150()
{
    return unk20;
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002607B0", func_00261160);

/**
 * @brief Store two pointers on an object.
 * @param object Object to update.
 * @param first Pointer to store at offset 0x24.
 * @param second Pointer to store at offset 0x28.
 */
void func_00261810(FieldObject261810* object, void* first, void* second)
{
    object->unk24 = first;
    object->unk28 = second;
}

/**
 * @brief Create the display owner unless one exists.
 * @return True when it was created.
 */
u8 FieldClass153E00::create_display_owner()
{
    if (unk3c)
    {
        return false;
    }

    unk3c = new (0) FieldClass159AA0;

    if (!unk3c)
    {
        return false;
    }

    unk3c->unk0c = unk58;
    unk3c->unk04 = static_cast<FieldContextScene*>(g_field_context_ref->context->unk14)->unk308;
    return true;
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002607B0", func_002618B0);

/**
 * @brief Report nothing to do.
 * @param object Unused.
 * @return Always 0.
 */
s32 func_00261D20(void* object)
{
    return 0;
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002607B0", func_00261D30);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002607B0", func_00261E60);

/** Partial owner of a temporary display. */
struct FieldObject261FC0
{
    u8 unk00[0x50];
    LibListObject* display;
};

/**
 * @brief Make the scene's display current again and destroy the owner's display.
 * @param owner Owner of the temporary display.
 */
void func_00261FC0(FieldObject261FC0* owner)
{
    g_display_manager->current_display =
        reinterpret_cast<LibListObject*>(static_cast<FieldContextScene*>(g_field_context_ref->context->unk14)->unk308);

    if (owner->display)
    {
        owner->display->destroy();
        owner->display = 0;
    }
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002607B0", func_00262020);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002607B0", func_00262120);

/**
 * @brief Move the camera and its target position.
 * @param value New position.
 */
void FieldClass153D50::set_translation_vector(const LibVector4* value)
{
    target_translation.set(*reinterpret_cast<const FieldVec4B*>(value));
    transform_dirty = 1;
    copy_vector(&translation, value);
}

/**
 * @brief Clear an aligned vector.
 * @param vector Vector to clear.
 */
void func_002624B0(FieldVector262900* vector)
{
    vector->packed = 0;
}

void func_002624C0(FieldVector2624* first, FieldVector2624* second,
                   const FieldVector2624* source)
{
    *first = *second = *source;
}

/**
 * @brief Set all four vector components to one value.
 * @param vector Vector to update.
 * @param value Value to store in each component.
 * @return The vector.
 */
FieldVector2624* func_002624D0(FieldVector2624* vector, float value)
{
    vector->x = value;
    vector->y = value;
    vector->z = value;
    vector->w = value;
    return vector;
}

/**
 * @brief Return the vector unchanged.
 * @param vector Vector to return.
 * @return The vector.
 */
FieldVector2624* func_002624F0(FieldVector2624* vector)
{
    return vector;
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002607B0", func_00262500);

/** Partial owner of a scene light, holding the light list it replaced while the light is up. */
struct FieldObject2625C0
{
    u8 unk00[0x5C];
    void* light;
    u8 unk60[4];
    LibLightList* previous_lights;
};

/**
 * @brief Give the renderer back the light list the owner replaced, and release the owner's scene light.
 * @param owner Light owner.
 */
void func_002625C0(FieldObject2625C0* owner)
{
    g_light_list = owner->previous_lights;
    static_cast<LibRenderer*>(g_renderer)->light_list = g_light_list;
    g_light_list->manager = g_display_manager;
    resident_enqueue_object(g_resident_release_queues, owner->light);
    owner->light = 0;
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002607B0", func_00262610);

/**
 * @brief Clear an aligned vector and set its fourth component to 1.0.
 * @param vector Vector to initialize.
 */
void func_00262900(FieldVector262900* vector)
{
    vector->packed = 0;
    vector->floats[3] = 1.0f;
}

/** @brief Initialize the transform without a look-at target or roll. */
LibLookAtTransform::LibLookAtTransform()
{
    look_at_target = 0;
    roll_angle = 0.0f;
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002607B0", func_00262950);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002607B0", func_00262A80);

/**
 * @brief Read the halfword state flags.
 * @return Stored value.
 */
u16 FieldClass15AE70::func_slot38()
{
    return unk0a;
}

/**
 * @brief Read the byte state code.
 * @return Stored value.
 */
u8 FieldClass15AE70::func_slot30()
{
    return unk08;
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002607B0", func_00262BB0);

/** @brief Destroy the camera. */
FieldClass153D50::~FieldClass153D50()
{
}

/** @brief Release the request handler, the menu manager, the buffer slots and the menu runtime. */
void FieldClass153E00::release_systems()
{
    if (request_handler)
    {
        lib_object_detach_owner(request_handler);
        request_handler->func_001DD7B0();
        request_handler = 0;
    }

    if (menu_manager)
    {
        lib_object_detach_owner(menu_manager);
        menu_manager->func_001DD7B0();
        menu_manager = 0;
    }

    if (buffers)
    {
        buffers->func_001DD7B0();
        buffers = 0;
    }

    if (D_001B643C)
    {
        if (D_001B643C)
        {
            delete D_001B643C;
            D_001B643C = 0;
        }
    }
}

/** @brief Destroy the runtime. */
FieldMenuRuntime::~FieldMenuRuntime()
{
}

/**
 * @brief Create the request handler, the menu manager, the buffer slots and the menu runtime.
 * @return True when all four were created.
 */
u8 FieldClass153E00::create_systems()
{
    if (create_request_handler() == false)
    {
        return false;
    }

    if (create_menu_manager() == false)
    {
        return false;
    }

    if (create_buffer_slots() == false)
    {
        return false;
    }

    if (create_runtime() == false)
    {
        return false;
    }

    request_handler->unk24 = (u32)menu_manager;
    request_handler->buffer_slots = buffers;
    return true;
}

/**
 * @brief Create the buffer slots and add them to the update list.
 * @return True when they were created.
 */
u8 FieldClass153E00::create_buffer_slots()
{
    buffers = new (0) FieldBufferSlots;

    if (!buffers)
    {
        return false;
    }

    g_update_list->append_node(buffers, -1);
    return true;
}

/**
 * @brief Create the menu runtime shared through D_001B643C.
 * @return True when it was created.
 */
u8 FieldClass153E00::create_runtime()
{
    if (!request_handler)
    {
        return false;
    }

    D_001B643C = new (0) FieldMenuRuntime(menu_manager);

    if (!D_001B643C)
    {
        return false;
    }

    D_001B643C->owner = this;
    D_001B643C->request = request_handler;
    D_001B643C->buffers = buffers;
    return true;
}

/**
 * @brief Create the menu manager for the requested menu and add it to the update list.
 * @return True when it was created.
 */
u8 FieldClass153E00::create_menu_manager()
{
    if (!request_handler)
    {
        return false;
    }

    menu_manager = new (0) FieldMenuManager;

    if (!menu_manager)
    {
        return false;
    }

    func_002D1440(menu_manager, menu, menu_argument);
    menu_manager->skip_transition = 1;
    menu_manager->owner = this;
    menu_manager->request = request_handler;
    g_update_list->append_node(menu_manager, -1);
    return true;
}

/**
 * @brief Create the resource request handler and add it to the update list.
 * @return True when it was created.
 */
u8 FieldClass153E00::create_request_handler()
{
    request_handler = new (0) FieldResourceRequestHandler;

    if (!request_handler)
    {
        return false;
    }

    g_update_list->append_node(request_handler, -1);
    return true;
}

/** @brief Destroy the menu owner. */
FieldClass153E00::~FieldClass153E00()
{
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002607B0", func_002633C0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002607B0", __ct__16FieldClass153E00FiUi);

/**
 * @brief Report the camera kind.
 * @return Always 2.
 */
s32 FieldClass153D50::get_camera_kind()
{
    return 2;
}

/**
 * @brief Turn the camera and its target orientation.
 * @param value New orientation.
 */
void FieldClass153D50::copy_orientation(const LibVector4* value)
{
    target_orientation.set(*reinterpret_cast<const FieldVec4B*>(value));
    transform_dirty = 1;
    copy_vector(&orientation, value);
}

/**
 * @brief Turn the camera and its target orientation.
 * @param value New orientation.
 */
void FieldClass153D50::set_orientation(const LibVector4* value)
{
    target_orientation.set(*reinterpret_cast<const FieldVec4B*>(value));
    transform_dirty = 1;
    copy_vector(&orientation, value);
}

/**
 * @brief Move the camera and its target position.
 * @param value New position.
 */
void FieldClass153D50::copy_translation(const LibVector4* value)
{
    target_translation.set(*reinterpret_cast<const FieldVec4B*>(value));
    transform_dirty = 1;
    copy_vector(&translation, value);
}

/**
 * @brief Report the fixed type value for this receiver.
 * @param object Receiver to inspect.
 * @return Always 3.
 */
s32 func_00263680(FieldObject153E00* object)
{
    return 3;
}

