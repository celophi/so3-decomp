#include "include_asm.h"
#include "overlays/1067-00/menu_windows.h"
#include "overlays/1067-00/script_object.h"
#include "main/resident_data.h"
#include "overlays/lib/color_fade.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "overlays/cequip/cequip.h"
#include "overlays/cstatus/text.h"
#include "overlays/cskill/text.h"
#include "overlays/citem/citem.h"
#include "overlays/cconfig/config_controller.h"
#include "overlays/cmc/cmc.h"
#include "overlays/ctactics/ctactics.h"
#include "overlays/cshop/cshop.h"
#include "overlays/citemcreation/item_creation_state.h"
#include "overlays/1067-00/menu_manager.h"

// This overlay only has an untyped view of the Lib entry tables these take.

static const u32 MENU_REPEAT_DELAY = 4;

/** Partial runtime directory containing the deferred window-removal list. */
struct FieldWindowRemovalContext
{
    u8 pad00[0x30];
    FieldCountedList pending_removals;
};

/** Menu manager with vtable D_15B020 in main data; it loads the requested menu and runs its controller. */
class FieldMenuManager : public FieldListObject
{
    public:
        FieldMenuManager();

        virtual ~FieldMenuManager();

        /**
         * @brief Report this object's list kind.
         * @return Always 3.
         */
        virtual s32 get_default_list_kind();

        /** @brief Detach the manager and add it to the resident release queue. */
        virtual void release();

        /**
         * @brief Pass the pad's buttons to the active window and play the sound for its result.
         * @param window Active window.
         * @return One once the menu is running; zero for a null window or while loading.
         */
        u8 handle_input(FieldMenuWindow* window);

        /** @brief Load the requested menu, poll the active controller for the next menu or a close request, flush deferred window removals and fade out on close. */
        virtual void update();

        FieldMenuController* state;
        u8 menu;
        u8 unk19;
        u16 argument;
        FieldMenuOwner* owner;
        FieldResourceRequestHandler* request;
        s32 resource_key;
        u8 phase;
        u8 load_state;
        u16 unk2a;
        u8 skip_transition;
        u8 unk2d[3];
        FieldMenuWindowList removals;
        s32 sounds[MENU_SOUND_COUNT];
        u32 last_stop_result;
        u8 ready;
        u8 closed;
        u8 unk62;
        u8 unk63;
        float transition_time;
        u8 shown;
        u8 unk69[3];
        u32 unk6c;
        u8 unk70;
        u8 unk71[3];
        float timer;
        u32 repeat_delay_4;
        u32 repeat_delay_5;
        u32 repeat_delay_6;
        u32 repeat_delay_7;
        u8 unk88;
};

/**
 * @brief Select the resources for a menu.
 * @param owner Menu owner.
 * @param menu Menu to open.
 * @param argument Menu argument.
 * @return The menu's keyed resource, or -1 when it has none.
 */
static inline s32 menu_resource_key(FieldMenuOwner* const& owner, s32 menu, s32 argument)
{
    return owner->select_menu_resources(menu, argument);
}

/** Partial resident object reached through the menu runtime. */
struct FieldMenuRuntimeObject
{
    u8 unk00[0x40];
    u8 unk40;
};

/** Partial resident menu runtime. */
struct FieldMenuRuntime
{
    u8 unk00[0xC];
    FieldMenuRuntimeObject* entry3;
    FieldMenuManager* manager;
};

extern FieldMenuRuntime* D_001B643C;

/** The field's FieldInputState as the menu reads it: pad 0's held, pressed and auto-repeated buttons. */
struct FieldMenuPad
{
    u8 unk00[0x14];
    u32 held;
    u8 unk18[0xC];
    u32 pressed;
    u8 unk28[4];
    u32 repeat;
};

/**
 * @brief Return the pad state.
 * @return Pad state.
 */
static inline FieldMenuPad* menu_pad()
{
    return reinterpret_cast<FieldMenuPad*>(g_field_context_ref->context->input);
}

/**
 * @brief Return the configured button masks.
 * @return Button masks, one per menu command.
 */
static inline u16* menu_buttons()
{
    return reinterpret_cast<u16*>(g_field_context_ref->settings_record);
}

/**
 * @brief Return the field object that owns the screen effects.
 * @return Field display object.
 */
static inline FieldDisplayScript* field_display()
{
    return reinterpret_cast<FieldDisplayScript*>(g_field_context_ref->context->script);
}

/** Phases of FieldMenuManager::update. */
enum FieldMenuPhase
{
    MENU_PHASE_IDLE = 0,
    MENU_PHASE_START = 1,
    MENU_PHASE_START_2 = 2,
    MENU_PHASE_WAIT_MENU = 3,
    MENU_PHASE_LOAD = 4,
    MENU_PHASE_RUN = 6,
    MENU_PHASE_FADE_OUT = 7,
    MENU_PHASE_RELEASE = 8,
    MENU_PHASE_DONE = 9
};

/** Steps of field_advance_menu_load. */
enum FieldMenuLoadState
{
    MENU_LOAD_IDLE = 0,
    MENU_LOAD_REQUEST = 1,
    MENU_LOAD_FADE_OUT = 2,
    MENU_LOAD_RELEASE = 3,
    MENU_LOAD_WAIT_RESOURCES = 4,
    MENU_LOAD_LAUNCH = 5,
    MENU_LOAD_FADE_IN = 6,
    MENU_LOAD_WAIT_FADE_IN = 7,
    MENU_LOAD_DONE = 8
};

FieldWindowMarkerList::FieldWindowMarkerList()
{
    head = new (0) FieldListNode;

    if (head == 0)
    {
        throw;
    }

    head->next = 0;
    count = 0;
}

FieldWindowMarkerList::~FieldWindowMarkerList()
{
    clear_markers();

    if (head != 0)
    {
        ::operator delete(head);
        head = 0;
    }
}

/**
 * @brief Delete every node after the head node and reset the count.
 */
void FieldCountedList::clear_markers()
{
    FieldListNode* node = head->next;

    if (node == 0)
    {
        return;
    }

    while (node != 0)
    {
        FieldListNode* next = node->next;
        delete node;
        node = next;
    }

    head->next = 0;
    count = 0;
}

FieldWindowStepperList::FieldWindowStepperList()
{
    head = new (0) FieldListNode;

    if (head == 0)
    {
        throw;
    }

    head->next = 0;
    count = 0;
}

FieldWindowStepperList::~FieldWindowStepperList()
{
    clear_steppers();

    if (head != 0)
    {
        ::operator delete(head);
        head = 0;
    }
}

/**
 * @brief Delete every node after the head node and reset the count.
 */
void FieldCountedList::clear_steppers()
{
    FieldListNode* node = head->next;

    if (node == 0)
    {
        return;
    }

    while (node != 0)
    {
        FieldListNode* next = node->next;
        delete node;
        node = next;
    }

    head->next = 0;
    count = 0;
}

/**
 * @brief Remove the first value from the list.
 * @param value Receives the removed value.
 * @return One when a value was removed, otherwise zero.
 */
s32 FieldCountedList::pop_stepper(void** value)
{
    FieldListNode* node = head->next;

    if (node != 0)
    {
        *value = node->value;
    }
    else
    {
        return 0;
    }

    head->next = node->next;
    delete node;
    count--;
    return 1;
}

FieldWindowGridList::FieldWindowGridList()
{
    head = new (0) FieldListNode;

    if (head == 0)
    {
        throw;
    }

    head->next = 0;
    count = 0;
}

FieldWindowGridList::~FieldWindowGridList()
{
    clear_grids();

    if (head != 0)
    {
        ::operator delete(head);
        head = 0;
    }
}

/**
 * @brief Delete every node after the head node and reset the count.
 */
void FieldCountedList::clear_grids()
{
    FieldListNode* node = head->next;

    if (node == 0)
    {
        return;
    }

    while (node != 0)
    {
        FieldListNode* next = node->next;
        delete node;
        node = next;
    }

    head->next = 0;
    count = 0;
}

/**
 * @brief Remove the first value from the list.
 * @param value Receives the removed value.
 * @return One when a value was removed, otherwise zero.
 */
s32 FieldCountedList::pop_grid(void** value)
{
    FieldListNode* node = head->next;

    if (node != 0)
    {
        *value = node->value;
    }
    else
    {
        return 0;
    }

    head->next = node->next;
    delete node;
    count--;
    return 1;
}

FieldClass15AFD8::FieldClass15AFD8()
{
    head = new (0) FieldListNode;

    if (head == 0)
    {
        throw;
    }

    head->next = 0;
    count = 0;
}

FieldClass15AFD8::~FieldClass15AFD8()
{
    func_002CF300();

    if (head != 0)
    {
        ::operator delete(head);
        head = 0;
    }
}

/**
 * @brief Delete every node after the head node and reset the count.
 */
void FieldCountedList::func_002CF300()
{
    FieldListNode* node = head->next;

    if (node == 0)
    {
        return;
    }

    while (node != 0)
    {
        FieldListNode* next = node->next;
        delete node;
        node = next;
    }

    head->next = 0;
    count = 0;
}

FieldWindowImageList::FieldWindowImageList()
{
    head = new (0) FieldListNode;

    if (head == 0)
    {
        throw;
    }

    head->next = 0;
    count = 0;
}

FieldWindowImageList::~FieldWindowImageList()
{
    clear_images();

    if (head != 0)
    {
        ::operator delete(head);
        head = 0;
    }
}

/**
 * @brief Delete every node after the head node and reset the count.
 */
void FieldCountedList::clear_images()
{
    FieldListNode* node = head->next;

    if (node == 0)
    {
        return;
    }

    while (node != 0)
    {
        FieldListNode* next = node->next;
        delete node;
        node = next;
    }

    head->next = 0;
    count = 0;
}

FieldClass15AFB8::FieldClass15AFB8()
{
    head = new (0) FieldListNode;

    if (head == 0)
    {
        throw;
    }

    head->next = 0;
    count = 0;
}

FieldClass15AFB8::~FieldClass15AFB8()
{
    func_002CF600();

    if (head != 0)
    {
        ::operator delete(head);
        head = 0;
    }
}

/**
 * @brief Delete every node after the head node and reset the count.
 */
void FieldCountedList::func_002CF600()
{
    FieldListNode* node = head->next;

    if (node == 0)
    {
        return;
    }

    while (node != 0)
    {
        FieldListNode* next = node->next;
        delete node;
        node = next;
    }

    head->next = 0;
    count = 0;
}

FieldWindowLabelList::FieldWindowLabelList()
{
    head = new (0) FieldListNode;

    if (head == 0)
    {
        throw;
    }

    head->next = 0;
    count = 0;
}

FieldWindowLabelList::~FieldWindowLabelList()
{
    clear_labels();

    if (head != 0)
    {
        ::operator delete(head);
        head = 0;
    }
}

/**
 * @brief Delete every node after the head node and reset the count.
 */
void FieldCountedList::clear_labels()
{
    FieldListNode* node = head->next;

    if (node == 0)
    {
        return;
    }

    while (node != 0)
    {
        FieldListNode* next = node->next;
        delete node;
        node = next;
    }

    head->next = 0;
    count = 0;
}

FieldWindowNumberList::FieldWindowNumberList()
{
    head = new (0) FieldListNode;

    if (head == 0)
    {
        throw;
    }

    head->next = 0;
    count = 0;
}

FieldWindowNumberList::~FieldWindowNumberList()
{
    clear_numbers();

    if (head != 0)
    {
        ::operator delete(head);
        head = 0;
    }
}

/**
 * @brief Delete every node after the head node and reset the count.
 */
void FieldCountedList::clear_numbers()
{
    FieldListNode* node = head->next;

    if (node == 0)
    {
        return;
    }

    while (node != 0)
    {
        FieldListNode* next = node->next;
        delete node;
        node = next;
    }

    head->next = 0;
    count = 0;
}

FieldWindowTextList::FieldWindowTextList()
{
    head = new (0) FieldListNode;

    if (head == 0)
    {
        throw;
    }

    head->next = 0;
    count = 0;
}

FieldWindowTextList::~FieldWindowTextList()
{
    clear_texts();

    if (head != 0)
    {
        ::operator delete(head);
        head = 0;
    }
}

/**
 * @brief Delete every node after the head node and reset the count.
 */
void FieldCountedList::clear_texts()
{
    FieldListNode* node = head->next;

    if (node == 0)
    {
        return;
    }

    while (node != 0)
    {
        FieldListNode* next = node->next;
        delete node;
        node = next;
    }

    head->next = 0;
    count = 0;
}

FieldWindowScissorList::FieldWindowScissorList()
{
    head = new (0) FieldListNode;

    if (head == 0)
    {
        throw;
    }

    head->next = 0;
    count = 0;
}

FieldWindowScissorList::~FieldWindowScissorList()
{
    clear_scissors();

    if (head != 0)
    {
        ::operator delete(head);
        head = 0;
    }
}

/**
 * @brief Delete every node after the head node and reset the count.
 */
void FieldCountedList::clear_scissors()
{
    FieldListNode* node = head->next;

    if (node == 0)
    {
        return;
    }

    while (node != 0)
    {
        FieldListNode* next = node->next;
        delete node;
        node = next;
    }

    head->next = 0;
    count = 0;
}

FieldWindowPanelList::FieldWindowPanelList()
{
    head = new (0) FieldListNode;

    if (head == 0)
    {
        throw;
    }

    head->next = 0;
    count = 0;
}

FieldWindowPanelList::~FieldWindowPanelList()
{
    clear_panels();

    if (head != 0)
    {
        ::operator delete(head);
        head = 0;
    }
}

/**
 * @brief Delete every node after the head node and reset the count.
 */
void FieldCountedList::clear_panels()
{
    FieldListNode* node = head->next;

    if (node == 0)
    {
        return;
    }

    while (node != 0)
    {
        FieldListNode* next = node->next;
        delete node;
        node = next;
    }

    head->next = 0;
    count = 0;
}

/**
 * @brief Report this object's list kind.
 * @return Always 3.
 */
s32 FieldMenuManager::get_default_list_kind()
{
    return 3;
}

/**
 * @brief Queue a window to be removed from the active controller after the manager's next input step.
 * @param context Runtime directory holding the pending removals.
 * @param window Window to remove; null is ignored.
 */
void field_queue_window_removal(FieldWindowRemovalContext* context, FieldMenuWindow* window)
{
    if (window != 0)
    {
        context->pending_removals.func_00264460(window);
    }
}

/**
 * @brief Start one of the menu's eight sounds, restarting it when it is already playing.
 * @param manager Menu manager.
 * @param sound Sound slot.
 * @return One when the sound was started; zero for a slot out of range.
 */
static inline s32 play_menu_sound(FieldMenuManager* manager, s16 sound)
{
    u32 index = sound;

    if (sound < 0 || sound >= MENU_SOUND_COUNT)
    {
        return 0;
    }

    if (manager->sounds[index] == -1)
    {
        manager->sounds[index] = resident_sound_play(g_sound, index, 0, 0, RESIDENT_SOUND_VOLUME_FULL, RESIDENT_SOUND_PAN_CENTRE, 0);
    }
    else
    {
        if (static_cast<u8>(resident_sound_is_active(g_sound, manager->sounds[index])) == 1)
        {
            manager->last_stop_result = static_cast<u8>(resident_sound_stop(g_sound, manager->sounds[index], 0));
            manager->sounds[index] = -1;
        }

        manager->sounds[index] = resident_sound_play(g_sound, sound, 0, 0, RESIDENT_SOUND_VOLUME_FULL, RESIDENT_SOUND_PAN_CENTRE, 0);
    }

    return 1;
}

/**
 * @brief Start one of the menu's eight sounds.
 * @param manager Menu manager.
 * @param sound Sound slot.
 * @return One when the sound was started; zero for a slot out of range.
 */
s32 field_play_menu_sound(FieldMenuManager* manager, s16 sound)
{
    return play_menu_sound(manager, sound);
}

/**
 * @brief Pass the pad's buttons to the active window and play the sound for its result.
 *
 * Pressed configured buttons come first, then the auto-repeat of buttons 4 to 7 (every fourth frame), then Start,
 * Select and the d-pad, then held buttons, and with nothing held the d-pad's auto-repeat. A button handler returns
 * the sound to play: 1 to 3 play that sound slot, 4 plays MENU_SOUND_CURSOR.
 * @param window Active window.
 * @return One once the menu is running; zero for a null window or while loading.
 */
u8 FieldMenuManager::handle_input(FieldMenuWindow* window)
{
    if (window == 0)
    {
        return 0;
    }

    if (phase != MENU_PHASE_RUN)
    {
        return 0;
    }

    u8 result = 0;
    u32 pressed = menu_pad()->pressed;
    u32 repeat = menu_pad()->repeat;

    if (repeat_delay_4 != 0)
    {
        repeat_delay_4--;
    }

    if (repeat_delay_5 != 0)
    {
        repeat_delay_5--;
    }

    if (repeat_delay_6 != 0)
    {
        repeat_delay_6--;
    }

    if (repeat_delay_7 != 0)
    {
        repeat_delay_7--;
    }

    if (pressed & menu_buttons()[0])
    {
        result = window->func_slotb0();
    }
    else if (pressed & menu_buttons()[1])
    {
        result = window->func_slotb4();
    }
    else if (pressed & menu_buttons()[2])
    {
        result = window->func_slotb8();
    }
    else if (pressed & menu_buttons()[3])
    {
        result = window->func_slotbc();
    }
    else
    {
        if ((repeat & menu_buttons()[4]) && repeat_delay_4 == 0)
        {
            repeat_delay_4 = MENU_REPEAT_DELAY;
            result = window->func_slotd0();

            if (result != 0)
            {
                goto play;
            }
        }

        if ((repeat & menu_buttons()[5]) && repeat_delay_5 == 0)
        {
            repeat_delay_5 = MENU_REPEAT_DELAY;
            result = window->func_slotd4();

            if (result != 0)
            {
                goto play;
            }
        }

        if ((repeat & menu_buttons()[6]) && repeat_delay_6 == 0)
        {
            repeat_delay_6 = MENU_REPEAT_DELAY;
            result = window->func_slotd8();

            if (result != 0)
            {
                goto play;
            }
        }

        if ((repeat & menu_buttons()[7]) && repeat_delay_7 == 0)
        {
            repeat_delay_7 = MENU_REPEAT_DELAY;
            result = window->func_slotdc();

            if (result != 0)
            {
                goto play;
            }
        }

        if (pressed & menu_buttons()[4])
        {
            result = window->func_slotc0();
        }
        else if (pressed & menu_buttons()[5])
        {
            result = window->func_slotc4();
        }
        else if (pressed & menu_buttons()[6])
        {
            result = window->func_slotc8();
        }
        else if (pressed & menu_buttons()[7])
        {
            result = window->func_slotcc();
        }
        else if (pressed & MENU_PAD_START)
        {
            window->func_slote0();
        }
        else if (pressed & MENU_PAD_SELECT)
        {
            window->func_slote4();
        }
        else
        {
            if (window->func_slote8())
            {
                if (pressed & MENU_PAD_UP)
                {
                    window->func_slota0();
                    goto play;
                }

                if (pressed & MENU_PAD_DOWN)
                {
                    window->func_slota4();
                    goto play;
                }

                if (pressed & MENU_PAD_LEFT)
                {
                    window->func_slota8();
                    goto play;
                }

                if (pressed & MENU_PAD_RIGHT)
                {
                    window->func_slotac();
                    goto play;
                }
            }

            u16* buttons = menu_buttons();
            FieldMenuPad* pad = menu_pad();

            if (buttons[0] & pad->held)
            {
                window->func_slot78();
            }
            else if (buttons[1] & pad->held)
            {
                window->func_slot7c();
            }
            else if (buttons[2] & pad->held)
            {
                window->func_slot80();
            }
            else if (buttons[3] & pad->held)
            {
                window->func_slot84();
            }
            else if (buttons[4] & pad->held)
            {
                window->func_slot88();
            }
            else if (buttons[5] & pad->held)
            {
                window->func_slot8c();
            }
            else if (buttons[6] & pad->held)
            {
                window->func_slot90();
            }
            else if (buttons[7] & pad->held)
            {
                window->func_slot94();
            }
            else if (pad->held & MENU_PAD_START)
            {
                window->func_slot98();
            }
            else if (pad->held & MENU_PAD_SELECT)
            {
                window->func_slot9c();
            }
            else
            {
                if (menu_pad()->repeat & MENU_PAD_UP)
                {
                    window->func_slot68();
                }

                if (menu_pad()->repeat & MENU_PAD_DOWN)
                {
                    window->func_slot6c();
                }

                if (menu_pad()->repeat & MENU_PAD_LEFT)
                {
                    window->func_slot70();
                }

                if (menu_pad()->repeat & MENU_PAD_RIGHT)
                {
                    window->func_slot74();
                }
            }
        }
    }

play:
    switch (result)
    {
        case 1:
            play_menu_sound(this, 1);
            break;
        case 2:
            play_menu_sound(this, 2);
            break;
        case 3:
            play_menu_sound(this, 3);
            break;
        case 4:
            play_menu_sound(this, MENU_SOUND_CURSOR);
            break;
        case 0:
            break;
    }

    return 1;
}

/**
 * @brief Create the requested menu's controller, register it, and make it the active State.
 *
 * Every menu overlay loads at the same address, so each case calls the
 * constructor of whichever overlay the manager loaded for that menu.
 * @param manager Menu manager.
 * @param menu Menu to open.
 * @return True when the controller's record selection was created; false for an unknown menu.
 */
s32 field_launch_menu(FieldMenuManager* manager, u8 menu)
{
    u8 result = 0;

    switch (menu)
    {
        case FIELD_MENU_MAIN:
        {
            FieldMainMenu* controller = new (0) FieldMainMenu;
            g_update_list->append_node(static_cast<FieldMenuController*>(controller), LibUpdateList::DEFAULT_NODE_KIND);
            manager->state = controller;
            result = controller->func_00264110();
            break;
        }
        case FIELD_MENU_ITEM:
        {
            ItemController* controller = new (0) ItemController;
            g_update_list->append_node(static_cast<FieldMenuController*>(controller), LibUpdateList::DEFAULT_NODE_KIND);
            manager->state = controller;
            result = controller->func_00264110();
            break;
        }
        case FIELD_MENU_EQUIP:
        {
            EquipController* controller = new (0) EquipController;
            g_update_list->append_node(static_cast<FieldMenuController*>(controller), LibUpdateList::DEFAULT_NODE_KIND);
            manager->state = controller;
            result = controller->func_00264110();
            break;
        }
        case FIELD_MENU_SKILL:
        {
            SkillController* controller = new (0) SkillController;
            g_update_list->append_node(static_cast<FieldMenuController*>(controller), LibUpdateList::DEFAULT_NODE_KIND);
            manager->state = controller;
            result = controller->func_00264110();
            break;
        }
        case FIELD_MENU_STATUS:
        {
            StatusResourceState* controller = new (0) StatusResourceState;
            g_update_list->append_node(static_cast<FieldMenuController*>(controller), LibUpdateList::DEFAULT_NODE_KIND);
            manager->state = controller;
            result = controller->func_00264110();
            break;
        }
        case FIELD_MENU_CONFIG:
        {
            ConfigController* controller = new (0) ConfigController;
            g_update_list->append_node(static_cast<FieldMenuController*>(controller), LibUpdateList::DEFAULT_NODE_KIND);
            manager->state = controller;
            result = controller->func_00264110();
            break;
        }
        case FIELD_MENU_TACTICS:
        {
            TacticsController* controller = new (0) TacticsController;
            g_update_list->append_node(static_cast<FieldMenuController*>(controller), LibUpdateList::DEFAULT_NODE_KIND);
            manager->state = controller;
            result = controller->func_00264110();
            break;
        }
        case FIELD_MENU_CARD:
        {
            CardMenuController* controller = new (0) CardMenuController;
            g_update_list->append_node(static_cast<FieldMenuController*>(controller), LibUpdateList::DEFAULT_NODE_KIND);
            manager->state = controller;
            controller->func_00263CA0(manager->argument);
            result = controller->func_00264110();
            break;
        }
        case FIELD_MENU_SHOP:
        {
            ShopState* controller = new (0) ShopState;
            g_update_list->append_node(static_cast<FieldMenuController*>(controller), LibUpdateList::DEFAULT_NODE_KIND);
            shop_set_id(controller, manager->argument);
            manager->state = controller;
            result = controller->func_00264110();
            break;
        }
        case FIELD_MENU_ITEM_CREATION:
        {
            ItemCreationSelectedDisplayState* controller = new (0) ItemCreationSelectedDisplayState;
            g_update_list->append_node(static_cast<FieldMenuController*>(controller), LibUpdateList::DEFAULT_NODE_KIND);
            manager->state = controller;
            result = controller->func_00264110();
            break;
        }
    }

    return result != 0;
}

/**
 * @brief Advance the menu load: request resources, fade out, release the old controller, launch the new one and fade in.
 * @param manager Menu manager.
 * @return Load state after this step, or zero while waiting on resources or when the launch fails.
 */
u8 field_advance_menu_load(FieldMenuManager* manager)
{
    switch (manager->load_state)
    {
        case MENU_LOAD_IDLE:
            break;
        case MENU_LOAD_REQUEST:
            manager->ready = 0;
            manager->resource_key = menu_resource_key(manager->owner, manager->menu, manager->argument);

            if (manager->resource_key != -1)
            {
                manager->request->field_start_keyed_resource_request(manager->resource_key, 1);
                manager->request->field_set_next_resource_request(manager->owner->menu_resource_key, 0);
            }
            else
            {
                manager->request->field_start_keyed_resource_request(manager->owner->menu_resource_key, 0);
            }

            if (manager->skip_transition != 0)
            {
                manager->skip_transition = 0;
                manager->load_state = MENU_LOAD_LAUNCH;
                manager->transition_time = 4.0f;
            }
            else
            {
                start_screen_transition(field_display(), 0, 0, 0x80000000, 0, 0, 0, 10.0f, 0.0f, 0.0f);
                FieldScreenTransition* transition;
                (transition = field_display()->effects.transition)->depth = D_001B6694;
                transition->unkf0 = 10;
                manager->load_state = MENU_LOAD_FADE_OUT;
                manager->transition_time = 4.0f;
            }

            break;
        case MENU_LOAD_FADE_OUT:
            if ((u8)is_transition_running(field_display()->effects.transition) == 0)
            {
                manager->load_state = MENU_LOAD_RELEASE;
            }

            break;
        case MENU_LOAD_RELEASE:
            if (manager->state != 0)
            {
                manager->state->release_children();
                manager->state->func_slot5c();
                manager->state = 0;
            }

            manager->ready = 0;

            if (manager->resource_key != -1)
            {
                manager->load_state = MENU_LOAD_WAIT_RESOURCES;
            }
            else
            {
                manager->load_state = MENU_LOAD_LAUNCH;
            }

            break;
        case MENU_LOAD_WAIT_RESOURCES:
            if (manager->request->overlay_ready == 0)
            {
                return 0;
            }

            manager->load_state = MENU_LOAD_LAUNCH;
        case MENU_LOAD_LAUNCH:
        {
            FieldMenuOwner* owner = manager->owner;

            if (owner->menu_display->menu_display_ready == 0)
            {
                return 0;
            }

            if (owner->field_hidden == 0)
            {
                return 0;
            }

            if (manager->request->overlay_was_ready == 0)
            {
                return 0;
            }

            if (manager->request->request_completed == 0)
            {
                return 0;
            }

            manager->request->menu = manager->menu;

            bool launched = field_launch_menu(manager, manager->menu);

            if (!launched)
            {
                return 0;
            }

            manager->request->deliver_completed_request();
            manager->load_state = MENU_LOAD_FADE_IN;
        }
        case MENU_LOAD_FADE_IN:
        {
            start_screen_transition(field_display(), 0, 0x80000000, 0, 0, 0, 0, manager->transition_time, 0.0f, 0.0f);
            FieldScreenTransition* transition = field_display()->effects.transition;
            s32 depth = D_001B6694;
            FieldTransitionRect rect;
            rect.bounds[0] = 0;
            rect.bounds[1] = 0;
            rect.bounds[2] = 768;
            rect.bounds[3] = 448;
            const s32* source = rect.bounds;

            for (s32 i = 0; i < 4; i++)
            {
                transition->rect.bounds[i] = source[i];
            }

            transition->depth = depth;
            transition->unkf0 = 10;
            manager->load_state = MENU_LOAD_WAIT_FADE_IN;
            manager->timer = 0.0f;
        }
        case MENU_LOAD_WAIT_FADE_IN:
            if ((u8)is_transition_running(field_display()->effects.transition) == 0)
            {
                manager->load_state = MENU_LOAD_DONE;
                static_cast<FieldMenuWindow*>(manager->state->get_focus_window())->func_slot24(0);
            }

            if (!(manager->timer < 2.0f))
            {
                manager->ready = 1;
            }
            else
            {
                manager->timer += 1.0f;
            }

            break;
    }

    return manager->load_state;
}

/** @brief Load the requested menu, poll the active controller for the next menu or a close request, flush deferred window removals and fade out on close. */
void FieldMenuManager::update()
{
    switch (phase)
    {
        case MENU_PHASE_IDLE:
            break;
        case MENU_PHASE_START:
            phase = MENU_PHASE_START_2;
            break;
        case MENU_PHASE_START_2:
            phase = MENU_PHASE_WAIT_MENU;
            break;
        case MENU_PHASE_WAIT_MENU:
            if (menu == FIELD_MENU_NONE)
            {
                break;
            }

            phase = MENU_PHASE_LOAD;
            load_state = MENU_LOAD_REQUEST;
        case MENU_PHASE_LOAD:
            if (field_advance_menu_load(this) != MENU_LOAD_DONE)
            {
                break;
            }

            phase = MENU_PHASE_RUN;
        case MENU_PHASE_RUN:
        {
            if (state == 0)
            {
                break;
            }

            FieldMenuWindow* window = static_cast<FieldMenuWindow*>(state->get_focus_window());
            u8 next = window->func_slot30();

            if (next != 0)
            {
                switch (next & 0xFF)
                {
                    case FIELD_MENU_CLOSE:
                        phase = MENU_PHASE_FADE_OUT;
                        break;
                    default:
                        menu = next;

                        if (window->func_slot38() != FIELD_MENU_KEEP_ARGUMENT)
                        {
                            argument = window->func_slot38();
                        }

                        phase = MENU_PHASE_LOAD;
                        load_state = MENU_LOAD_REQUEST;
                        break;
                }

                return;
            }

            state->func_00263E90();

            if (ready == 0)
            {
                break;
            }

            FieldCursorParker* child = state->cursor_parker;

            if (child != 0)
            {
                switch (child->state)
                {
                    case CURSOR_PARKER_PARK:
                        return;
                    case CURSOR_PARKER_PARKED:
                        child->state = CURSOR_PARKER_READY;
                        break;
                }
            }

            handle_input(window);

            if (removals.count != 0)
            {
                void* value = 0;

                while (removals.func_00264650(&value))
                {
                    state->remove_child(value);
                }

                removals.func_00264580();
            }

            if (shown == 0)
            {
                shown = 1;
            }

            break;
        }
        case MENU_PHASE_FADE_OUT:
        {
            start_screen_transition(field_display(), 0, 0, 0x80000000, 0, 0, 0, 10.0f, 0.0f, 0.0f);
            FieldScreenTransition* transition;
            (transition = field_display()->effects.transition)->depth = D_001B6694;
            transition->unkf0 = 10;
            phase = MENU_PHASE_RELEASE;
            break;
        }
        case MENU_PHASE_RELEASE:
            if ((u8)is_transition_running(field_display()->effects.transition) != 0)
            {
                break;
            }

            if (state != 0)
            {
                FieldMenuWindow* window = static_cast<FieldMenuWindow*>(state->get_focus_window());

                if (window->func_slot38() == FIELD_MENU_CLOSE_WITHOUT_FADE)
                {
                    D_001B643C->entry3->unk40 = 1;
                }

                state->release_children();
                state->func_slot5c();
                state = 0;
            }

            closed = 1;
            phase = MENU_PHASE_DONE;
            break;
        case MENU_PHASE_DONE:
            break;
    }
}

/**
 * @brief Set the menu the manager loads and its argument; argument bit 3 clears the manager's unk88.
 * @param manager Menu manager.
 * @param menu FieldMenuId to load.
 * @param argument Menu argument.
 * @return Always 1.
 */
s32 field_select_menu(FieldMenuManager* manager, s32 menu, u32 argument)
{
    manager->menu = menu;

    if (argument != 0)
    {
        manager->argument = argument;
    }
    else
    {
        manager->argument = 0;
    }

    if (((u16)argument) & 8)
    {
        manager->unk88 = 0;
    }
    else
    {
        manager->unk88 = 1;
    }

    return 1;
}

/** @brief Detach the manager and add it to the resident release queue. */
void FieldMenuManager::release()
{
    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

/** @brief Destroy the manager. */
FieldMenuManager::~FieldMenuManager()
{
}

/** @brief Start waiting for a menu, with no sounds playing and the argument kept. */
FieldMenuManager::FieldMenuManager()
{
    state = 0;
    resource_key = 0;
    menu = 0;
    argument = FIELD_MENU_KEEP_ARGUMENT;
    owner = 0;
    request = 0;
    repeat_delay_6 = 0;
    repeat_delay_7 = 0;
    phase = MENU_PHASE_WAIT_MENU;
    load_state = MENU_LOAD_IDLE;
    unk2a = 0;
    skip_transition = 0;
    memset_guess(sounds, 0, sizeof(sounds));
    last_stop_result = 0;
    ready = 0;
    unk62 = 0;
    closed = 0;
    shown = 0;
    transition_time = 0.0f;
    unk6c = 0;
    unk70 = 0;
    timer = 0.0f;
    unk88 = 0;
    repeat_delay_4 = 0;
    // repeat_delay_6 and repeat_delay_7 are cleared twice in the original.
    repeat_delay_6 = 0;
    repeat_delay_5 = 0;
    repeat_delay_7 = 0;
}
