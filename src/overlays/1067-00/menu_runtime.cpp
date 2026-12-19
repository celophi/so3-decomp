#include "include_asm.h"
#include "overlays/1067-00/field_change.h"
#include "overlays/1067-00/window_base.h"
#include "overlays/1067-00/script_object.h"
#include "overlays/lib/camera.h"
#include "overlays/lib/quaternion.h"
#include "overlays/lib/quaternion_inlines.h"
#include "overlays/lib/transform_vu0.h"
#include "overlays/lib/light_list.h"
#include "overlays/1067-00/field_light.h"
#include "main/resident_data.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/lib/transitions.h"
#include "overlays/lib/color_fade.h"
#include "overlays/1067-00/field_frame.h"
#include "sdk/main/libc_guess_00137290.h"
#include "overlays/lib/item_allocation.h"
#include "overlays/lib/save_data.h"
#include "overlays/lib/animation_channels.h"
#include "overlays/1067-00/menu_runtime.h"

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

    FieldMenuController* state;
    u8 unk18[4];
    FieldMenuOwner* owner;
    FieldResourceRequestHandler* request;
    u8 unk24[8];
    u8 skip_transition;
    u8 unk2d[0x34];
    u8 closed;
    u8 unk62[0x2A];
};

/** Menu runtime shared through D_001B643C, with vtable D_153D40 in main data. */
class FieldMenuRuntime
{
public:
    u32 system_settings;
    u32 character_record;
    u32 entry3;
    FieldMenuOwner* owner;
    FieldMenuManager* manager;
    FieldResourceRequestHandler* request;
    u32 unk18;
    LibCamera* camera;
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
        camera = 0;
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

extern FieldMenuRuntime* D_001B643C;
extern u8 D_001B65A0;
extern ResidentObject1B64F8* g_game_state;

/** @brief Set each party member's aura bits from story flags 0x1C6 through 0x1CB. */
void func_408090();

/** The fields of FieldMenuOwner that field_set_menu_callback sets. */
struct FieldMenuCallbackView
{
    u8 unk00[0x24];
    void* callback;
    void* unk28;
};

/** FieldMenuDisplayCamera::move: the camera move update runs each frame. */
enum FieldMenuCameraMove
{
    MENU_CAMERA_MOVE_NONE = 0,
    MENU_CAMERA_MOVE_GLIDE = 1,
    MENU_CAMERA_MOVE_ORBIT = 2,
    MENU_CAMERA_MOVE_TURN = 3
};

/** FieldMenuDisplayCamera::view_angle_fade: raise or lower the orbit tilt by one step this frame, then go idle. */
enum FieldMenuViewAngleFade
{
    MENU_VIEW_ANGLE_INCREASE = 0,
    MENU_VIEW_ANGLE_DECREASE = 1,
    MENU_VIEW_ANGLE_IDLE = 0x80
};

static const float MENU_VIEW_ANGLE_STEP = 0.0043633231f;

static const float MENU_VIEW_ANGLE_MAX = 0.6981317f;

/**
 * Menu camera that eases towards target positions and orientations: moves glide to a position, orbit the look-at point
 * or turn around it by a set of angles.
 */
class FieldMenuDisplayCamera : public LibCamera
{
public:
    /**
     * @brief Create the camera with no move, no target orientation and the view angle fade idle.
     * @param context Display context.
     */
    FieldMenuDisplayCamera(void* context) : LibCamera(context)
    {
        target_orientation = FieldVec4C(0.0f);
        target_translation.clear();
        look_at_point.clear();
        orbit_start.clear();
        move = MENU_CAMERA_MOVE_NONE;
        move_elapsed = 0.0f;
        move_time = 0.0f;
        turn_angles.clear();
        unk8ec = 0.0f;
        unk8e8 = 0.0f;
        view_angle_fade = MENU_VIEW_ANGLE_IDLE;
        view_angle = 0.0f;
    }

    /** @brief Destroy the camera. */
    virtual ~FieldMenuDisplayCamera();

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

    /** @brief Glide the position towards the target position. */
    void step_glide();

    /** @brief Orbit the look-at point, spinning by the shared orbit angle and tilted by the view angle. */
    void step_orbit();

    /** @brief Turn around the look-at point by a share of the turn angles each frame, easing the position towards the result. */
    void step_turn();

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

    FieldVec4C target_orientation;
    FieldVec4B target_translation;
    FieldVec4B look_at_point;
    FieldVec4B orbit_start;
    u8 move;
    u8 unk8c1[0xF];
    FieldVec4B turn_angles;
    float move_time;
    float move_elapsed;
    float unk8e8;
    float unk8ec;
    FieldVec4B saved_screen_min;
    FieldVec4B saved_screen_max;
    float view_angle;
    u8 view_angle_fade;
    u8 unk915[0x2B];
};

/** Makes a display current a few frames after it was created, then releases itself. */
class FieldDelayedDisplaySwitch : public LibListObject
{
public:
    /** @brief Destroy the object. */
    virtual ~FieldDelayedDisplaySwitch();

    /**
     * @brief Report this object's default list kind.
     * @return Always 2.
     */
    virtual s32 get_default_list_kind();

    /** @brief Count frames; on the fourth, make the stored display current and queue this object for release. */
    virtual void update();

    /**
     * @brief Create the object for a display.
     * @param display Display to make current.
     */
    FieldDelayedDisplaySwitch(LibListObject* display) : display(display), frames(0)
    {
    }

    LibListObject* display;
    u8 frames;
};

/** @brief Destroy the object. */
FieldDelayedDisplaySwitch::~FieldDelayedDisplaySwitch()
{
}

/**
 * @brief Report this object's default list kind.
 * @return Always 2.
 */
s32 FieldDelayedDisplaySwitch::get_default_list_kind()
{
    return 2;
}

/** @brief Count frames; on the fourth, make the stored display current and queue this object for release. */
void FieldDelayedDisplaySwitch::update()
{
    if (3 < ++frames)
    {
        g_display_manager->current_display = display;
        lib_object_detach_owner(this);
        resident_enqueue_object(g_resident_release_queues, this);
    }
}

extern float D_001B6444;

/**
 * @brief Build a unit quaternion from an axis and angle.
 * @param rotation Receives the quaternion.
 * @param axis_angle Axis in x, y and z, angle in radians in w.
 */
static inline void axis_rotation(FieldVec4B* rotation, const FieldVec4B& axis_angle)
{
    const LibVector4* axis = reinterpret_cast<const LibVector4*>(&axis_angle);
    lib_quaternion_from_axis_angle(rotation, axis);
    lib_normalize_quaternion(rotation);
}

/**
 * @brief Add the first three components of a point to a transformed vector.
 * @param value Transformed vector.
 * @param point Point to add.
 * @return The sum, with value's fourth component.
 */
static inline FieldVec4B translate(const FieldVec4A& value, const FieldVec4B& point)
{
    FieldVec4B result(value);
    result.x += point.x;
    result.y += point.y;
    result.z += point.z;
    return result;
}

/** @brief Fade the view angle, run the current camera move, face the look-at point and update the camera. */
void FieldMenuDisplayCamera::update()
{
    if (g_frame_seconds <= 0.0f)
    {
        return;
    }

    switch (view_angle_fade)
    {
    case MENU_VIEW_ANGLE_INCREASE:
        view_angle += MENU_VIEW_ANGLE_STEP;

        if (view_angle >= MENU_VIEW_ANGLE_MAX)
        {
            view_angle = MENU_VIEW_ANGLE_MAX;
        }

        break;
    case MENU_VIEW_ANGLE_DECREASE:
        view_angle -= MENU_VIEW_ANGLE_STEP;

        if (view_angle <= 0.0f)
        {
            view_angle = 0.0f;
        }

        break;
    }

    switch (move)
    {
    case MENU_CAMERA_MOVE_GLIDE:
        step_glide();
        break;
    case MENU_CAMERA_MOVE_ORBIT:
        step_orbit();
        break;
    case MENU_CAMERA_MOVE_TURN:
        step_turn();
        break;
    }

    view_angle_fade = MENU_VIEW_ANGLE_IDLE;
    look_at(&look_at_point, 0.0f, 1);
    look_at_target = 0;
    LibCamera::update();
}

/** @brief Glide the position towards the target position. */
void FieldMenuDisplayCamera::step_glide()
{
    LibVector4 position;
    copy_vector(&position, &translation);
    approach(&position.x, &target_translation.x, 0.1f);
    approach(&position.y, &target_translation.y, 0.1f);
    approach(&position.z, &target_translation.z, 0.1f);
    transform_dirty = 1;
    copy_vector(&translation, &position);
}

/** @brief Orbit the look-at point, spinning by the shared orbit angle and tilted by the view angle. */
void FieldMenuDisplayCamera::step_orbit()
{
    if (move_time <= 0.0f)
    {
        return;
    }

    if (move_time <= move_elapsed)
    {
        move = MENU_CAMERA_MOVE_NONE;
        return;
    }

    FieldVec4B offset = orbit_start - look_at_point;
    FieldVec4B rotation;
    FieldVec4B tilt;
    FieldVec4B spin;
    D_001B6444 += 0.4f;
    axis_rotation(&tilt, FieldVec4B(1.0f, 0.0f, 0.0f, view_angle));
    axis_rotation(&spin, FieldVec4B(0.0f, 1.0f, 0.0f, 0.017453292f * D_001B6444));
    rotation = multiply_rotations(spin, tilt);
    lib_normalize_quaternion(&rotation);
    LibMatrix44Value matrix = func_004CE980(rotation);
    func_004CECD0(matrix);
    vu0_start_microprogram_830_matrix(&matrix);
    vu0_wait_microprogram();
    vu0_store_vf1_vf4(&matrix);
    offset = translate(func_004CF830(offset, matrix), look_at_point);
    transform_dirty = 1;
    copy_vector(&translation, &offset);

    if (D_001B6444 >= 360.0f)
    {
        D_001B6444 = 0.0f;
    }
}

/** @brief Turn around the look-at point by a share of the turn angles each frame, easing the position towards the result. */
void FieldMenuDisplayCamera::step_turn()
{
    if (move_time <= 0.0f)
    {
        return;
    }

    if (move_time <= this->move_elapsed)
    {
        move = MENU_CAMERA_MOVE_NONE;
        return;
    }

    FieldVec4B offset = orbit_start - look_at_point;
    FieldVec4B angles = turn_angles * (1.0f / move_time) * move_elapsed;
    FieldVec4B rotation;
    move_elapsed += 1.0f;
    lib_quaternion_from_euler(&rotation, &angles.x);
    LibMatrix44Value matrix = func_004CE980(rotation);
    func_004CECD0(matrix);
    vu0_start_microprogram_830_matrix(&matrix);
    vu0_wait_microprogram();
    vu0_store_vf1_vf4(&matrix);
    offset = translate(func_004CF830(offset, matrix), look_at_point);
    target_translation.set(offset);
    target_orientation.set(rotation);
    approach(&offset.x, &target_translation.x, 0.1f);
    approach(&offset.y, &target_translation.y, 0.1f);
    approach(&offset.z, &target_translation.z, 0.1f);
    transform_dirty = 1;
    copy_vector(&translation, &offset);
}

/** @brief Keep a copy of the screen bounds. */
void FieldMenuDisplayCamera::save_screen_bounds()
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
void FieldMenuDisplayCamera::look_at(const FieldVec4B* point, float roll, s32 apply)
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

/**
 * @brief Move a value towards its target over the move's remaining time.
 * @param value Value to move.
 * @param target Target value.
 * @param snap Distance per second under which the value jumps to the target.
 * @return One while the value is still moving, otherwise zero.
 */
s32 FieldMenuDisplayCamera::approach(float* value, const float* target, float snap)
{
    float delta;
    float size;
    float step;

    if (move_time <= 0.0f)
    {
        return 0;
    }

    delta = *target - *value;

    if (delta == 0.0f)
    {
        return 0;
    }

    step = delta / move_time * field_frame_ticks();
    size = ee_abs(step);

    if (size < snap / move_time * field_frame_ticks())
    {
        *value = *target;
        return 0;
    }

    *value = *value + step;
    return 1;
}

/** @brief Release the display camera's look-at transform. */
void FieldMenuOwner::func_slot1c()
{
    look_at->destroy();
}

/**
 * @brief Ask the active menu window to close without fading the field back in.
 * @param object Unused.
 * @return Zero when no menu is open, one otherwise.
 */
s32 field_close_menu_without_fade(void* object)
{
    if (!D_001B643C)
    {
        return 0;
    }

    static_cast<FieldMenuWindow*>(D_001B643C->manager->state->get_focus_window())->set_state(FIELD_MENU_CLOSE, FIELD_MENU_CLOSE_WITHOUT_FADE);
    return 1;
}

/**
 * @brief Return the controller's focus window.
 * @return The FieldMenuWindow that has the input focus.
 */
void* FieldMenuController::get_focus_window()
{
    return focus;
}

/**
 * @brief Pick the menu's module resource and its text resource for the game's language.
 * @param menu FieldMenuId to open.
 * @param argument Menu argument; unused.
 * @return The menu's module resource key, or -1 for the main menu, which has no module.
 */
s32 FieldMenuOwner::select_menu_resources(s32 menu, s32 argument)
{
    s8 language = g_field_context_ref->context->language;
    module_key = -1;

    switch (menu)
    {
    case FIELD_MENU_MAIN:
        module_key = -1;

        switch (language)
        {
        case 0:
            if (first_selection)
            {
                menu_resource_key = 0x8C9;
                first_selection = 0;
            }
            else
            {
                menu_resource_key = 0x4C;
            }

            break;
        case 1:
            if (first_selection)
            {
                menu_resource_key = 0x8CA;
                first_selection = 0;
            }
            else
            {
                menu_resource_key = 0x56;
            }

            break;
        case 2:
            if (first_selection)
            {
                menu_resource_key = 0x8CB;
                first_selection = 0;
            }
            else
            {
                menu_resource_key = 0x60;
            }

            break;
        case 3:
            if (first_selection)
            {
                menu_resource_key = 0x8CC;
                first_selection = 0;
            }
            else
            {
                menu_resource_key = 0x6A;
            }

            break;
        case 4:
            if (first_selection)
            {
                menu_resource_key = 0x8CD;
                first_selection = 0;
            }
            else
            {
                menu_resource_key = 0x74;
            }

            break;
        case 5:
            if (first_selection)
            {
                menu_resource_key = 0x8CE;
                first_selection = 0;
            }
            else
            {
                menu_resource_key = 0x7E;
            }

            break;
        }

        break;
    case FIELD_MENU_EQUIP:
        module_key = 0x43;

        switch (language)
        {
        case 0:
            menu_resource_key = 0x4D;
            break;
        case 1:
            menu_resource_key = 0x57;
            break;
        case 2:
            menu_resource_key = 0x61;
            break;
        case 3:
            menu_resource_key = 0x6B;
            break;
        case 4:
            menu_resource_key = 0x75;
            break;
        case 5:
            menu_resource_key = 0x7F;
            break;
        }

        break;
    case FIELD_MENU_STATUS:
        module_key = 0x44;

        switch (language)
        {
        case 0:
            menu_resource_key = 0x4E;
            break;
        case 1:
            menu_resource_key = 0x58;
            break;
        case 2:
            menu_resource_key = 0x62;
            break;
        case 3:
            menu_resource_key = 0x6C;
            break;
        case 4:
            menu_resource_key = 0x76;
            break;
        case 5:
            menu_resource_key = 0x80;
            break;
        }

        break;
    case FIELD_MENU_SKILL:
        module_key = 0x45;

        switch (language)
        {
        case 0:
            menu_resource_key = 0x4F;
            break;
        case 1:
            menu_resource_key = 0x59;
            break;
        case 2:
            menu_resource_key = 0x63;
            break;
        case 3:
            menu_resource_key = 0x6D;
            break;
        case 4:
            menu_resource_key = 0x77;
            break;
        case 5:
            menu_resource_key = 0x81;
            break;
        }

        break;
    case FIELD_MENU_ITEM:
        module_key = 0x46;

        switch (language)
        {
        case 0:
            menu_resource_key = 0x50;
            break;
        case 1:
            menu_resource_key = 0x5A;
            break;
        case 2:
            menu_resource_key = 0x64;
            break;
        case 3:
            menu_resource_key = 0x6E;
            break;
        case 4:
            menu_resource_key = 0x78;
            break;
        case 5:
            menu_resource_key = 0x82;
            break;
        }

        break;
    case FIELD_MENU_CONFIG:
        module_key = 0x47;

        switch (language)
        {
        case 0:
            menu_resource_key = 0x51;
            break;
        case 1:
            menu_resource_key = 0x5B;
            break;
        case 2:
            menu_resource_key = 0x65;
            break;
        case 3:
            menu_resource_key = 0x6F;
            break;
        case 4:
            menu_resource_key = 0x79;
            break;
        case 5:
            menu_resource_key = 0x83;
            break;
        }

        break;
    case FIELD_MENU_CARD:
        module_key = 0x48;

        switch (language)
        {
        case 0:
            menu_resource_key = 0x52;
            break;
        case 1:
            menu_resource_key = 0x5C;
            break;
        case 2:
            menu_resource_key = 0x66;
            break;
        case 3:
            menu_resource_key = 0x70;
            break;
        case 4:
            menu_resource_key = 0x7A;
            break;
        case 5:
            menu_resource_key = 0x84;
            break;
        }

        break;
    case FIELD_MENU_TACTICS:
        module_key = 0x49;

        switch (language)
        {
        case 0:
            menu_resource_key = 0x53;
            break;
        case 1:
            menu_resource_key = 0x5D;
            break;
        case 2:
            menu_resource_key = 0x67;
            break;
        case 3:
            menu_resource_key = 0x71;
            break;
        case 4:
            menu_resource_key = 0x7B;
            break;
        case 5:
            menu_resource_key = 0x85;
            break;
        }

        break;
    case FIELD_MENU_SHOP:
        module_key = 0x4A;

        switch (language)
        {
        case 0:
            menu_resource_key = 0x54;
            break;
        case 1:
            menu_resource_key = 0x5E;
            break;
        case 2:
            menu_resource_key = 0x68;
            break;
        case 3:
            menu_resource_key = 0x72;
            break;
        case 4:
            menu_resource_key = 0x7C;
            break;
        case 5:
            menu_resource_key = 0x86;
            break;
        }

        break;
    case FIELD_MENU_ITEM_CREATION:
        module_key = 0x4B;

        switch (language)
        {
        case 0:
            menu_resource_key = 0x55;
            break;
        case 1:
            menu_resource_key = 0x5F;
            break;
        case 2:
            menu_resource_key = 0x69;
            break;
        case 3:
            menu_resource_key = 0x73;
            break;
        case 4:
            menu_resource_key = 0x7D;
            break;
        case 5:
            menu_resource_key = 0x87;
            break;
        }

        break;
    }

    return module_key;
}

/**
 * @brief Set the callback a menu owner notifies with its result flags when the menu is gone, and a second value.
 * @param owner Menu owner.
 * @param callback FieldCallback to notify.
 * @param second Value stored next to it.
 */
void field_set_menu_callback(FieldMenuCallbackView* owner, void* callback, void* second)
{
    owner->callback = callback;
    owner->unk28 = second;
}

/**
 * @brief Create the menu display unless one exists.
 * @return True when it was created.
 */
u8 FieldMenuOwner::create_menu_display()
{
    if (menu_display)
    {
        return false;
    }

    menu_display = new (0) FieldMenuDisplay;

    if (!menu_display)
    {
        return false;
    }

    menu_display->saved_heap = saved_heap;
    menu_display->field_camera = static_cast<FieldContextScene*>(g_field_context_ref->context->camera)->unk308;
    return true;
}

/** Partial field context object at 0x38, as far as the menu owner reads it. */
struct FieldContextObject38
{
    u8 unk00[0x5A4];
    void* timer;
};

/** Partial field context object at 0x20, as far as the menu owner sets its flag. */
struct FieldContextObject20
{
    u8 unk00[0x34];
    u8 unk34_0_3 : 4;
    u8 unk34_4 : 1;
    u8 unk34_5_7 : 3;
};

u8 field_free_preloads_for_menu(void* owner);

s32 field_menu_heap_has_room(void* owner);

s32 is_transition_running(void* object);

/** Steps of FieldMenuOwner::heap_step: make room on the heap before creating the menu systems. */
enum FieldMenuHeapStep
{
    MENU_HEAP_FREE_PRELOADS = 0,
    MENU_HEAP_UNLOAD_CHARACTERS = 1,
    MENU_HEAP_WAIT = 2,
    MENU_HEAP_CREATE_SYSTEMS = 3
};

static const s32 MENU_HEAP_WAIT_FRAMES = 10;

/** FieldMenuOwner::step once the menu systems exist: open the menu display, run the menu, then give the field back. */
enum FieldMenuOwnerStep
{
    MENU_OWNER_WAIT_TRANSITION = 0,
    MENU_OWNER_START_DISPLAY = 1,
    MENU_OWNER_WAIT_DISPLAY = 2,
    MENU_OWNER_ENABLE_OUTPUT = 3,
    MENU_OWNER_WAIT_WINDOW = 4,
    MENU_OWNER_WAIT_MANAGER = 5,
    MENU_OWNER_CLOSE_DELAY = 6,
    MENU_OWNER_LEAVE_DISPLAY = 7,
    MENU_OWNER_WAIT_LEAVE = 8,
    MENU_OWNER_RESTORE_OUTPUT = 9,
    MENU_OWNER_DELETE_DISPLAY = 10,
    MENU_OWNER_FINISH = 11
};

/**
 * @brief Step the menu owner: wait until the heap has room and create the menu systems, then run the menu's open,
 * wait, close and release states.
 */
void FieldMenuOwner::step_menu_owner()
{
    if (g_frame_ticks == 0.0f)
    {
        return;
    }

    if (!systems_created)
    {
        if (heap_step == MENU_HEAP_FREE_PRELOADS && field_menu_heap_has_room(this))
        {
            heap_step = MENU_HEAP_CREATE_SYSTEMS;
        }

        switch (heap_step)
        {
        case MENU_HEAP_FREE_PRELOADS:
            if (field_free_preloads_for_menu(this))
            {
                heap_step++;
            }

            heap_wait_frames++;
            break;
        case MENU_HEAP_UNLOAD_CHARACTERS:
            if (field_menu_heap_has_room(this))
            {
                heap_step = MENU_HEAP_CREATE_SYSTEMS;
                break;
            }

            static_cast<FieldObjectManager*>(g_field_context_ref->context->object_manager)->request_character_unloads();
            heap_step++;
            heap_wait_frames = 0;
            break;
        case MENU_HEAP_WAIT:
            if (field_menu_heap_has_room(this))
            {
                heap_step = MENU_HEAP_CREATE_SYSTEMS;
                break;
            }

            field_free_preloads_for_menu(this);

            if (++heap_wait_frames >= MENU_HEAP_WAIT_FRAMES)
            {
                heap_step = MENU_HEAP_CREATE_SYSTEMS;
            }

            break;
        case MENU_HEAP_CREATE_SYSTEMS:
            create_systems();
            systems_created = 1;
            break;
        }

        return;
    }

    if (!started)
    {
        started = 1;
    }

    switch (step)
    {
    case MENU_OWNER_WAIT_TRANSITION:
    {
        void* timer = reinterpret_cast<FieldContextObject38*>(g_field_context_ref->context->script)->timer;

        if (!timer)
        {
            step = MENU_OWNER_START_DISPLAY;
            break;
        }

        if (!(u8)is_transition_running(timer))
        {
            step = MENU_OWNER_START_DISPLAY;
        }

        break;
    }
    case MENU_OWNER_START_DISPLAY:
        start_display_owner(0);
        step = MENU_OWNER_WAIT_DISPLAY;
    case MENU_OWNER_WAIT_DISPLAY:
        if (open_delay > 0.0f)
        {
            open_delay -= 1.0f;
            break;
        }

        if (menu_display->mode_done != 1)
        {
            break;
        }

        display_owner = 0;
        menu_display->mode_done = 0;
        step = MENU_OWNER_ENABLE_OUTPUT;
    case MENU_OWNER_ENABLE_OUTPUT:
        set_display_output(menu_display, 1);
        step = MENU_OWNER_WAIT_WINDOW;
    case MENU_OWNER_WAIT_WINDOW:
        if (menu_manager->state && menu_manager->state->windows_ready() != 0 && is_window_closed() == 1)
        {
            step = MENU_OWNER_WAIT_MANAGER;
        }

        break;
    case MENU_OWNER_WAIT_MANAGER:
        if (menu_manager->closed)
        {
            close_delay = 2.0f;
            step = MENU_OWNER_CLOSE_DELAY;
            static_cast<FieldContextObject20*>(g_field_context_ref->context->disc_notice)->unk34_4 = 1;
        }

        break;
    case MENU_OWNER_CLOSE_DELAY:
        close_delay -= 1.0f;

        if (close_delay <= 0.0f)
        {
            release_systems();
            step = MENU_OWNER_LEAVE_DISPLAY;
        }

        break;
    case MENU_OWNER_LEAVE_DISPLAY:
        start_display_owner(1);
        set_display_output(menu_display, 0);
        step = MENU_OWNER_WAIT_LEAVE;
        break;
    case MENU_OWNER_WAIT_LEAVE:
        if (menu_display->mode_done == 1)
        {
            step = MENU_OWNER_RESTORE_OUTPUT;
        }

        break;
    case MENU_OWNER_RESTORE_OUTPUT:
        set_display_output(menu_display, 1);
        step = MENU_OWNER_DELETE_DISPLAY;
        break;
    case MENU_OWNER_DELETE_DISPLAY:
        if (menu_display)
        {
            delete menu_display;
            menu_display = 0;
        }

        step = MENU_OWNER_FINISH;
        break;
    case MENU_OWNER_FINISH:
        if (saved_heap)
        {
            resident_exchange_allocation_heap(reinterpret_cast<void*>(saved_heap));
        }

        if (result_callback)
        {
            u32 flags = 0;

            if (unk9b)
            {
                flags |= 2;
            }

            if (unk9c)
            {
                flags |= 1;
            }

            if (unk9d)
            {
                flags |= 4;
            }

            if (unk9e)
            {
                flags |= 8;
            }

            reinterpret_cast<FieldCallback*>(result_callback)->on_notify(reinterpret_cast<void*>(flags));
        }

        func_slot1c();
        release();
        break;
    }
}

/**
 * @brief Report nothing to do.
 * @param object Unused.
 * @return Always 0.
 */
s32 func_00261D20(void* object)
{
    return 0;
}

/**
 * @brief Report whether every preloader and scene loader has finished, freeing preload buffers for the owner while it
 * still needs room.
 * @param owner Owner passed to field_menu_heap_has_room.
 * @return 1 when the loaders are done or the owner was satisfied, 0 while one is still busy.
 */
u8 field_free_preloads_for_menu(void* owner)
{
    FieldResourceLoaderList* manager = static_cast<FieldResourceLoaderList*>(g_field_context_ref->context->loader_list);
    FieldListLinks* node = reinterpret_cast<FieldListLinks*>(&static_cast<LibUpdateList&>(*manager));
    u8 done = 1;

    while (true)
    {
        node = node->next;

        if (reinterpret_cast<FieldListLinks*>(&static_cast<LibUpdateList&>(*manager)) == node)
        {
            break;
        }

        FieldResourceLoadTask* task = static_cast<FieldResourceLoadTask*>(node);

        if (task->get_load_kind() == FIELD_LOAD_KIND_CONTEXT || task->get_load_kind() == FIELD_LOAD_KIND_BATTLE)
        {
            if (task->get_load_kind() == FIELD_LOAD_KIND_BATTLE)
            {
                while (true)
                {
                    if (!static_cast<FieldResourcePreloader*>(task)->free_last_request_buffer())
                    {
                        break;
                    }

                    if (field_menu_heap_has_room(owner))
                    {
                        return 1;
                    }
                }
            }

            if (task->poll_request_release() == 1)
            {
                done = 1;
            }
            else
            {
                done = 0;
            }
        }
    }

    return done;
}

static const s32 MENU_HEAP_PROBE_SIZE = 2000 * 1024;

/**
 * @brief Report whether the heap has room: one 4000 KiB block, two 2000 KiB blocks, or one 2000 KiB block and two
 * thirds of 2000 KiB twice. Every probe block is freed again.
 * @param owner Unused.
 * @return 1 when one of the layouts fits.
 */
s32 field_menu_heap_has_room(void* owner)
{
    void* third;
    void* second;
    void* first;
    void* whole = malloc_guess(2 * MENU_HEAP_PROBE_SIZE);

    if (whole)
    {
        free_guess(whole);
        return 1;
    }

    first = malloc_guess(MENU_HEAP_PROBE_SIZE);
    second = malloc_guess(MENU_HEAP_PROBE_SIZE);

    if (first && second)
    {
        free_guess(first);
        free_guess(second);
        return 1;
    }

    if (first)
    {
        free_guess(first);
    }

    if (second)
    {
        free_guess(second);
    }

    first = malloc_guess(MENU_HEAP_PROBE_SIZE);
    second = malloc_guess(MENU_HEAP_PROBE_SIZE * 2 / 3);
    third = malloc_guess(MENU_HEAP_PROBE_SIZE * 2 / 3);

    if (first && second && third)
    {
        free_guess(first);
        free_guess(second);
        free_guess(third);
        return 1;
    }

    if (first)
    {
        free_guess(first);
    }

    if (second)
    {
        free_guess(second);
    }

    if (third)
    {
        free_guess(third);
    }

    return 0;
}

/** @brief Make the scene's display current again and destroy the owner's display. */
void FieldMenuOwner::restore_scene_display()
{
    g_display_manager->current_display =
        reinterpret_cast<LibListObject*>(static_cast<FieldContextScene*>(g_field_context_ref->context->camera)->unk308);

    if (display)
    {
        display->destroy();
        display = 0;
    }
}

/**
 * @brief Set a display camera's pixel aspect from the display size, widened for a 16:9 screen.
 * @param target Camera to update.
 */
void FieldMenuOwner::set_pixel_aspect(LibListObject* target)
{
    if (target == 0)
    {
        return;
    }

    LibSystemSettings* settings =
        (LibSystemSettings*)resident_find_entry(resident_get_entry_table(resident_get_system()), 1);
    LibCamera* camera = static_cast<LibCamera*>(target);

    if (settings->widescreen)
    {
        camera->pixel_aspect = (1.7777778f * (1.3333334f * (1.0714285f * (float)g_display->display_area.height) /
                                              (float)g_display->display_area.width)) /
                               1.3333334f;
    }
    else
    {
        camera->pixel_aspect =
            (1.3333334f * (1.0714285f * (float)g_display->display_area.height)) / (float)g_display->display_area.width;
    }
}

// TODO: The game calls the camera's member vector constructors out of line here but inlines the whole list object
// constructor chain, which only bottom-up inlining with a cap on the inlined size gives.
#pragma push
#pragma inline_bottom_up on
#pragma inline_max_total_size(500)
/** @brief Create the owner's camera, aimed through a new transform, fit it to the screen and make it current. */
void FieldMenuOwner::create_display()
{
    LibCameraContext* context = g_display;

    if (!context)
    {
        return;
    }

    this->display = new (0) FieldMenuDisplayCamera(context);
    look_at = new (0) LibTransform;
    this->display->look_at_target = look_at;
    FieldVec4B position(400.0f, -400.0f, 500.0f, 1.0f);
    this->display->set_translation_vector(reinterpret_cast<LibVector4*>(&position));
    this->display->roll_angle = 0.0f;
    position = FieldVec4B(0.0f, 0.0f, 0.0f, 1.0f);
    look_at->set_translation_vector(reinterpret_cast<LibVector4*>(&position));
    s32 half_height = context->display_area.height / 2;
    s32 half_width = context->display_area.width / 2;
    FieldMenuDisplayCamera* camera = this->display;
    camera->screen_min.x = GS_COORDINATE_CENTRE - half_width;
    camera->screen_min.y = GS_COORDINATE_CENTRE - half_height;
    camera->screen_min.z = 10.0f;
    camera->screen_min.w = 1.0f;
    camera->screen_max.x = GS_COORDINATE_CENTRE + half_width;
    camera->screen_max.y = GS_COORDINATE_CENTRE + half_height;
    camera->screen_max.z = 10000.0f;
    camera->screen_max.w = 1.0f;
    // TODO: Passing the far depth through a float local keeps its int conversion at run time, as the game does; a
    // literal gets folded.
    float far_depth = 16777000.0f;
    this->display->set_depth_range(10, far_depth);
    this->display->horizontal_fov = 0.76794493f;
    this->display->unk3d2 = 1;
    this->display->set_centre(2048.0f, 2048.0f);
    this->display->width_scale = 1.0f;
    this->display->unk270 = 0.5f;
    set_pixel_aspect(this->display);
    this->display->save_screen_bounds();
    g_display_manager->append_node(this->display, -1);

    if (D_001B643C)
    {
        D_001B643C->camera = this->display;
    }

    this->display_switch = new (0) FieldDelayedDisplaySwitch(this->display);
    g_update_list->append_node(this->display_switch, -1);
}
#pragma pop

/**
 * @brief Move the camera and its target position.
 * @param value New position.
 */
void FieldMenuDisplayCamera::set_translation_vector(const LibVector4* value)
{
    target_translation.set(*reinterpret_cast<const FieldVec4B*>(value));
    transform_dirty = 1;
    copy_vector(&translation, value);
}

/** @brief Clear all four components. */
inline void FieldVec4B::clear()
{
    *(unsigned __int128*)this = 0;
}

/**
 * @brief Copy all four components.
 * @param other Vector to copy.
 * @return A copy of this vector.
 */
inline FieldVec4C FieldVec4C::operator=(const FieldVec4C& other)
{
    *(unsigned __int128*)this = *(const unsigned __int128*)&other;
    return *this;
}

/**
 * @brief Set all four components to one value.
 * @param value Value for each component.
 */
inline FieldVec4C::FieldVec4C(float value)
{
    x = value;
    y = value;
    z = value;
    w = value;
}

/** @brief Leave the components unset. */
inline FieldVec4C::FieldVec4C()
{
}

/** @brief Fit the owner's display to the screen, then set its pixel aspect. */
void FieldMenuOwner::fit_display()
{
    if (!g_display)
    {
        return;
    }

    s32 half_height = g_display->display_area.height / 2;
    s32 half_width = g_display->display_area.width / 2;
    LibCamera* camera = display;
    camera->screen_min.x = GS_COORDINATE_CENTRE - half_width;
    camera->screen_min.y = GS_COORDINATE_CENTRE - half_height;
    camera->screen_min.z = 10.0f;
    camera->screen_min.w = 1.0f;
    camera->screen_max.x = GS_COORDINATE_CENTRE + half_width;
    camera->screen_max.y = GS_COORDINATE_CENTRE + half_height;
    camera->screen_max.z = 16777210.0f;
    camera->screen_max.w = 1.0f;
    set_pixel_aspect(display);
}

/** @brief Give the renderer back the light list the owner replaced, and release the owner's scene light. */
void FieldMenuOwner::restore_light_list()
{
    g_light_list = previous_lights;
    static_cast<LibRenderer*>(g_renderer)->light_list = g_light_list;
    g_light_list->manager = g_display_manager;
    resident_enqueue_object(g_resident_release_queues, light);
    light = 0;
}

// TODO: The game reads the light once for each of these three setters; I don't know what it called them.
/**
 * @brief Set a light's range and recompute its attenuation.
 * @param light Light to update.
 * @param range New range.
 */
static inline void set_range(LibLight* light, float range)
{
    light->unk268 = range;
    field_light_update_attenuation(light);
}

/**
 * @brief Set a light's falloff kind and recompute its attenuation.
 * @param light Light to update.
 * @param falloff Falloff kind: 0 or 1 linear, 2 squared.
 */
static inline void set_falloff(LibLight* light, u8 falloff)
{
    light->unk28b = falloff;
    field_light_update_attenuation(light);
}

/**
 * @brief Set the light list's three scales at 0x310 to one value.
 * @param list Light list.
 * @param value Scale.
 */
static inline void set_scales(LibLightList* list, float value)
{
    list->unk310.x = value;
    list->unk310.y = value;
    list->unk310.z = value;
}

/**
 * @brief Set the light's transform type ID.
 * @param type Type ID.
 */
inline void LibLight::set_light_type(u32 type)
{
    set_type_id(type);
}

/** @brief Start as a white type-3 light with the default cone and ranges, every mask bit and no direction. */
inline LibLight::LibLight() : color(1.0f)
{
    cone_angle = 40.0f;
    packed_intensity = 0.0f;
    unk268 = 480.0f;
    unk274 = 0.0f;
    unk278 = 44.0f;
    unk27c = 1.0f;
    unk288 = 0;
    unk289 = 0;
    unk28a = 0;
    unk28b = 0;
    unk28c = 0;
    unk28d = 0;
    unk28e = 0;
    enabled = 0;
    unk290 = 0;
    unk291 = 0;
    kind = 0;
    mask = 7;
    set_light_type(3);
    direction.set_identity();
}

/** @brief Give the owner its own light list with one white light, and make it the renderer's light list. */
void FieldMenuOwner::create_light()
{
    previous_lights = g_light_list;
    lights = new (0) LibLightList;
    g_light_list = lights;
    static_cast<LibRenderer*>(g_renderer)->light_list = g_light_list;
    g_light_list->manager = g_display_manager;
    this->light = new (0) LibLight;
    LibLight* light = this->light;
    light->color.x = 1.0f;
    light->color.y = 1.0f;
    light->color.z = 1.0f;
    LibVector4 vector;
    vector.x = 1.0f;
    vector.y = 1.0f;
    // TODO: The game stores 1.0 in z before 2048.0; I don't know why.
    vector.z = 1.0f;
    vector.z = 2048.0f;
    copy_vector(reinterpret_cast<LibVector4*>(&this->light->tinted_color), &vector);
    vector.x = 0.0f;
    vector.y = 300.0f;
    vector.z = 600.0f;
    this->light->set_translation_vector(&vector);
    set_range(this->light, 40.0f);
    this->light->unk288 = 1;
    this->light->unk289 = 1;
    set_falloff(this->light, 2);
    this->light->unk28c = 0;
    this->light->enabled = 1;
    this->light->color.w = 10.0f;
    this->light->kind = 0;
    this->light->mask = 1;
    set_scales(g_light_list, 0.25f);
    g_light_list->append_node(this->light, -1);
}

/** @brief Set the vector to (0, 0, 0, 1). */
inline void LibClass173490Entry::set_identity()
{
    *(unsigned __int128*)this = 0;
    w = 1.0f;
}

/** @brief Initialize the transform without a look-at target or roll. */
LibLookAtTransform::LibLookAtTransform()
{
    look_at_target = 0;
    roll_angle = 0.0f;
}

/**
 * @brief Start the display owner once: attach it to the menu display, set its mode and add it to the update list, then
 * run the mode's light and display setup.
 * @param mode Display mode; zero sets up the owner's own light and display.
 */
void FieldMenuOwner::start_display_owner(u16 mode)
{
    if (display_owner)
    {
        return;
    }

    display_owner = new (0) FieldDisplayModeRequest;

    if (display_owner)
    {
        FieldDisplayModeRequest* display = display_owner;

        if (!display->menu_display)
        {
            display->menu_display = menu_display;
        }

        display_owner->mode = mode;
        g_update_list->append_node(display_owner, -1);

        if (mode == 0)
        {
            create_light();
        }
        else
        {
            restore_light_list();
        }

        if (mode == 0)
        {
            create_display();
        }
        else
        {
            restore_scene_display();
        }
    }
}

/**
 * @brief Report whether the menu window has closed; on closing, start the field fade-in unless the window asked
 * to skip it.
 * @return Zero while the window is open, otherwise one.
 */
u8 FieldMenuOwner::is_window_closed()
{
    u8 state = static_cast<FieldMenuWindow*>(this->menu_manager->state->get_focus_window())->func_slot30();

    if (state != FIELD_MENU_CLOSE)
    {
        return 0;
    }

    // TODO: This second test can never fail, but the game tests the state twice and dropping it changes the
    // branches.
    if (state == FIELD_MENU_CLOSE)
    {
        u8 flags = static_cast<FieldMenuWindow*>(this->menu_manager->state->get_focus_window())->func_slot38();

        if (!(flags & FIELD_MENU_CLOSE_WITHOUT_FADE))
        {
            start_screen_transition(reinterpret_cast<FieldDisplayScript*>(g_field_context_ref->context->script), 0, 0, 0x80000000, 0, 0, 0, 8.0f, 0.0f, 0.0f);
            FieldScreenTransition* transition;
            (transition = reinterpret_cast<FieldDisplayScript*>(g_field_context_ref->context->script)->effects.transition)->depth = D_001B6694;
            transition->unkf0 = 10;
            this->close_delay = 8.0f;
        }
    }

    return 1;
}

/**
 * @brief Read the halfword state flags.
 * @return Stored value.
 */
u16 FieldMenuWindow::func_slot38()
{
    return menu_argument;
}

/**
 * @brief Read the byte state code.
 * @return Stored value.
 */
u8 FieldMenuWindow::func_slot30()
{
    return next_menu;
}

/**
 * @brief Clear the new item flags when asked, free the owner's buffer, display and light list, queue the owner for
 * release and restore the context's flag bit.
 */
void FieldMenuOwner::close_menu()
{
    func_408090();

    if (clear_new_items)
    {
        ResidentObject1B64F8* state = g_game_state;
        ItemCreationAllocationRecord* allocation = reinterpret_cast<ItemCreationAllocationRecord*>(state);

        for (s32 i = 0; i < 3000; i++)
        {
            allocation->new_item = 0;
            allocation++;
        }

        ItemCreationCategoryRecord* item_type = state->item_types;

        for (s32 i = 0; i < ITEM_TYPE_COUNT; i++)
        {
            item_type->flags &= ~1;
            item_type++;
        }
    }

    if (buffer)
    {
        delete[] reinterpret_cast<u8*>(buffer);
        buffer = 0;
    }

    if (display)
    {
        delete display;
        display = 0;
    }

    if (lights)
    {
        lights->detach_owner();

        if (lights)
        {
            delete lights;
            lights = 0;
        }
    }

    resident_enqueue_object(g_resident_release_queues, this);
    ResidentContext* context = g_field_context_ref->context;
    context->unkdf_0 = saved_menu_flag;
    D_001B65A0 = context->unkdf_0 != 0;
}

/** @brief Destroy the camera. */
FieldMenuDisplayCamera::~FieldMenuDisplayCamera()
{
}

/** @brief Release the request handler, the menu manager, the buffer slots and the menu runtime. */
void FieldMenuOwner::release_systems()
{
    if (request_handler)
    {
        lib_object_detach_owner(request_handler);
        request_handler->release();
        request_handler = 0;
    }

    if (menu_manager)
    {
        lib_object_detach_owner(menu_manager);
        menu_manager->release();
        menu_manager = 0;
    }

    if (buffers)
    {
        buffers->release();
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
u8 FieldMenuOwner::create_systems()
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
u8 FieldMenuOwner::create_buffer_slots()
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
u8 FieldMenuOwner::create_runtime()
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
u8 FieldMenuOwner::create_menu_manager()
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

    field_select_menu(menu_manager, static_cast<u8>(menu), static_cast<u16>(menu_argument));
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
u8 FieldMenuOwner::create_request_handler()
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
FieldMenuOwner::~FieldMenuOwner()
{
}

/**
 * @brief Reset the owner for a menu: save the allocation heap and the context's menu flag, then create the menu
 *        display.
 * @param requested_menu FieldMenuId to open.
 * @param argument Menu argument.
 */
void FieldMenuOwner::prepare(s32 requested_menu, u32 argument)
{
    first_selection = 1;
    func_408090();
    saved_heap = 0;
    saved_heap = reinterpret_cast<u32>(resident_exchange_allocation_heap(0));
    request_handler = 0;
    menu_manager = 0;
    menu = requested_menu;
    menu_argument = argument;
    result_callback = 0;
    unk28 = 0;
    unk2c = 1;
    field_hidden = 0;
    module_key = -1;
    menu_resource_key = -1;
    step = MENU_OWNER_WAIT_TRANSITION;
    menu_display = 0;
    unk40 = 0;
    display_owner = 0;
    close_delay = 0;
    look_at = 0;
    display = 0;
    display_switch = 0;
    previous_lights = 0;
    lights = 0;
    light = 0;
    saved_menu_flag = g_field_context_ref->context->unkdf_0 != 0;
    ResidentContext* context = g_field_context_ref->context;
    context->unkdf_0 = 1;
    D_001B65A0 = context->unkdf_0 != 0;
    unk6d = 0;
    started = 0;
    unk6e = 0;
    unk7c = 0;
    unk80 = 0;
    unk84 = 0;
    unk74 = 0;
    unk78 = -1;
    systems_created = 0;
    heap_step = MENU_HEAP_FREE_PRELOADS;
    heap_wait_frames = 0;
    clear_new_items = 0;
    unk9b = 0;
    unk9c = 0;
    unk9d = 0;
    unk9e = 0;
    unk88 = 0;
    unk8c = 0;
    unk90 = 0;
    unk92 = 0;
    buffer = 0;
    open_delay = 0.0f;

    if (resident_get_system()->progressive)
    {
        open_delay = 2.0f;
    }

    create_menu_display();
}

/**
 * @brief Look up the resident save section, note whether this is the main menu, then prepare the owner.
 * @param requested_menu FieldMenuId to open; FIELD_MENU_MAIN sets is_main_menu.
 * @param argument Menu argument.
 */
FieldMenuOwner::FieldMenuOwner(s32 requested_menu, u32 argument)
{
    resident_find_entry(resident_get_entry_table(resident_get_system()), 4);

    if (requested_menu == FIELD_MENU_MAIN)
    {
        is_main_menu = 1;
    }
    else
    {
        is_main_menu = 0;
    }

    prepare(requested_menu, argument);
}

/**
 * @brief Report the camera kind.
 * @return Always 2.
 */
s32 FieldMenuDisplayCamera::get_camera_kind()
{
    return 2;
}

/**
 * @brief Turn the camera and its target orientation.
 * @param value New orientation.
 */
void FieldMenuDisplayCamera::copy_orientation(const LibVector4* value)
{
    target_orientation.set(*reinterpret_cast<const FieldVec4B*>(value));
    transform_dirty = 1;
    copy_vector(&orientation, value);
}

/**
 * @brief Turn the camera and its target orientation.
 * @param value New orientation.
 */
void FieldMenuDisplayCamera::set_orientation(const LibVector4* value)
{
    target_orientation.set(*reinterpret_cast<const FieldVec4B*>(value));
    transform_dirty = 1;
    copy_vector(&orientation, value);
}

/**
 * @brief Move the camera and its target position.
 * @param value New position.
 */
void FieldMenuDisplayCamera::copy_translation(const LibVector4* value)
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
