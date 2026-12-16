#include "include_asm.h"
#include "overlays/1067-00/text_002BC510.h"
#include "main/resident_data.h"
#include "overlays/lib/animation.h"
#include "overlays/lib/color_fade.h"
#include "overlays/lib/disc_effects.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/lib/image_model.h"
#include "overlays/lib/panel.h"
#include "overlays/lib/light_glare.h"
#include "overlays/lib/text_widget.h"
#include "overlays/1067-00/text_00202240.h"
#include "overlays/1067-00/text_002CEAF0.h"
#include "overlays/1067-00/field_message_windows.h"
#include "overlays/1067-00/text_00212560.h"
#include "overlays/1067-00/text_0024DE80.h"
#include "overlays/1067-00/text_00257750.h"
#include "overlays/1067-00/text_0026EE10.h"
#include "overlays/1067-00/text_0028E530.h"
#include "overlays/1067-00/field_class_154C10.h"
#include "overlays/lib/draw_widget.h"
#include "overlays/lib/field_runtime.h"
#include "overlays/lib/model.h"
#include "overlays/lib/renderer.h"
#include "overlays/1067-00/field_random.h"
#include "overlays/1067-00/text_002CD390.h"
#include "overlays/1067-00/text_002636B0.h"
#include "overlays/1067-00/text_002607B0.h"
#include "overlays/1067-00/text_0020E4B0.h"
#include "overlays/1067-00/text_0023B1D0.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "overlays/1067-00/text_00200710.h"
#include "overlays/1067-00/text_001E6C50.h"
#include "overlays/lib/render_buffer.h"
#include "overlays/1067-00/text_0022DC70.h"
#include "sdk/main/libkernl_00121940.h"
#include "overlays/cequip/cequip.h"
#include "overlays/cstatus/text.h"
#include "overlays/cskill/text.h"
#include "overlays/citem/citem.h"
#include "overlays/cconfig/config_controller.h"
#include "overlays/cmc/cmc.h"
#include "overlays/ctactics/ctactics.h"
#include "overlays/cshop/cshop.h"
#include "overlays/citemcreation/item_creation_state.h"

// This overlay only has an untyped view of the Lib entry tables these take.

extern "C" void func_002CEDA0(FieldCountedList* list);

extern "C" void func_002CEF20(FieldCountedList* list);

extern "C" void func_002CF110(FieldCountedList* list);

extern "C" void func_002CF300(FieldCountedList* list);

extern "C" void func_002CF480(FieldCountedList* list);

extern "C" void func_002CF600(FieldCountedList* list);

extern "C" void func_002CF780(FieldCountedList* list);

extern "C" void func_002CF900(FieldCountedList* list);

extern "C" void func_002CFA80(FieldCountedList* list);

extern "C" void func_002CFC00(FieldCountedList* list);

extern "C" void func_002CFD80(FieldCountedList* list);

/** Partial runtime directory containing the deferred window-removal list. */
struct FieldWindowRemovalContext
{
    u8 pad00[0x30];
    FieldCountedList pending_removals;
};

extern "C" void func_00264460(FieldCountedList* list, void* value);

extern "C" u8 func_0022A160(FieldScreenTransition* transition);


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
        virtual void func_001DD7B0();

        /**
         * @brief Pass the pad's buttons to the active window and play the sound for its result.
         * @param window Active window.
         * @return One once the menu is running; zero for a null window or while loading.
         */
        u8 handle_input(FieldClass15AE70* window);

        /** @brief Load the requested menu, poll the active controller for the next menu or a close request, flush deferred window removals and fade out on close. */
        virtual void update();

        FieldClass153E30* state;
        u8 menu;
        u8 unk19;
        u16 argument;
        FieldClass153E00* owner;
        FieldResourceRequestHandler* request;
        s32 resource_key;
        u8 phase;
        u8 load_state;
        u16 unk2a;
        u8 skip_transition;
        u8 unk2d[3];
        FieldClass153EC0 removals;
        s32 sounds[8];
        u32 unk5c;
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
        u32 unk78;
        u32 unk7c;
        u32 unk80;
        u32 unk84;
        u8 unk88;
};

/**
 * @brief Select the resources for a menu.
 * @param owner Menu owner.
 * @param menu Menu to open.
 * @param argument Menu argument.
 * @return The menu's keyed resource, or -1 when it has none.
 */
static inline s32 menu_resource_key(FieldClass153E00* const& owner, s32 menu, s32 argument)
{
    return func_00261160(owner, menu, argument);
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
    FieldMenuRuntimeObject* unk0c;
    FieldMenuManager* manager;
};

extern "C" FieldMenuRuntime* D_001B643C;

/** Partial pad state with its button masks. */
struct FieldMenuPad
{
    u8 unk00[0x14];
    u32 unk14;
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
    return reinterpret_cast<u16*>(g_field_context_ref->unk04);
}

extern "C" void func_00264580(FieldCountedList* list);

extern "C" s32 func_00264650(FieldCountedList* list, void** value);

/**
 * @brief Return the field object that owns the screen effects.
 * @return Field display object.
 */
static inline FieldClass1516A0* field_display()
{
    return reinterpret_cast<FieldClass1516A0*>(g_field_context_ref->context->unk38);
}

enum FieldMenuId
{
    FIELD_MENU_1 = 1,
    FIELD_MENU_EQUIP = 2,
    FIELD_MENU_STATUS = 3,
    FIELD_MENU_SKILL = 4,
    FIELD_MENU_ITEM = 5,
    FIELD_MENU_CONFIG = 6,
    FIELD_MENU_7 = 7,
    FIELD_MENU_TACTICS = 8,
    FIELD_MENU_SHOP = 11,
    FIELD_MENU_ITEM_CREATION = 12
};

FieldClass15AE70::~FieldClass15AE70()
{
}

FieldClass15AE70::FieldClass15AE70()
{
    unk04 = 0;
    unk08 = 0;
    unk0a = 0x80;
    unk0c = 0;
    unk10 = 0;
    unk98 = 0;
    unk9c = 0;
    unk0d = 0;
    unka4 = 0.0f;
    unka0 = 0;
}

FieldClass15B008::FieldClass15B008()
{
    head = new (0) FieldListNode;

    if (head == 0)
    {
        throw;
    }

    head->next = 0;
    count = 0;
}

FieldClass15B008::~FieldClass15B008()
{
    func_002CEDA0(this);

    if (head != 0)
    {
        ::operator delete(head);
        head = 0;
    }
}

/**
 * @brief Delete every node after the head node and reset the count.
 * @param list List to clear.
 */
extern "C" void func_002CEDA0(FieldCountedList* list)
{
    FieldListNode* node = list->head->next;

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

    list->head->next = 0;
    list->count = 0;
}

FieldClass15AFF8::FieldClass15AFF8()
{
    head = new (0) FieldListNode;

    if (head == 0)
    {
        throw;
    }

    head->next = 0;
    count = 0;
}

FieldClass15AFF8::~FieldClass15AFF8()
{
    func_002CEF20(this);

    if (head != 0)
    {
        ::operator delete(head);
        head = 0;
    }
}

/**
 * @brief Delete every node after the head node and reset the count.
 * @param list List to clear.
 */
extern "C" void func_002CEF20(FieldCountedList* list)
{
    FieldListNode* node = list->head->next;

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

    list->head->next = 0;
    list->count = 0;
}

/**
 * @brief Remove the first value from the list.
 * @param list List to take from.
 * @param value Receives the removed value.
 * @return One when a value was removed, otherwise zero.
 */
extern "C" s32 func_002CEFA0(FieldCountedList* list, void** value)
{
    FieldListNode* node = list->head->next;

    if (node != 0)
    {
        *value = node->value;
    }
    else
    {
        return 0;
    }

    list->head->next = node->next;
    delete node;
    list->count--;
    return 1;
}

FieldClass15AFE8::FieldClass15AFE8()
{
    head = new (0) FieldListNode;

    if (head == 0)
    {
        throw;
    }

    head->next = 0;
    count = 0;
}

FieldClass15AFE8::~FieldClass15AFE8()
{
    func_002CF110(this);

    if (head != 0)
    {
        ::operator delete(head);
        head = 0;
    }
}

/**
 * @brief Delete every node after the head node and reset the count.
 * @param list List to clear.
 */
extern "C" void func_002CF110(FieldCountedList* list)
{
    FieldListNode* node = list->head->next;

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

    list->head->next = 0;
    list->count = 0;
}

/**
 * @brief Remove the first value from the list.
 * @param list List to take from.
 * @param value Receives the removed value.
 * @return One when a value was removed, otherwise zero.
 */
extern "C" s32 func_002CF190(FieldCountedList* list, void** value)
{
    FieldListNode* node = list->head->next;

    if (node != 0)
    {
        *value = node->value;
    }
    else
    {
        return 0;
    }

    list->head->next = node->next;
    delete node;
    list->count--;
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
    func_002CF300(this);

    if (head != 0)
    {
        ::operator delete(head);
        head = 0;
    }
}

/**
 * @brief Delete every node after the head node and reset the count.
 * @param list List to clear.
 */
extern "C" void func_002CF300(FieldCountedList* list)
{
    FieldListNode* node = list->head->next;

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

    list->head->next = 0;
    list->count = 0;
}

FieldClass15AFC8::FieldClass15AFC8()
{
    head = new (0) FieldListNode;

    if (head == 0)
    {
        throw;
    }

    head->next = 0;
    count = 0;
}

FieldClass15AFC8::~FieldClass15AFC8()
{
    func_002CF480(this);

    if (head != 0)
    {
        ::operator delete(head);
        head = 0;
    }
}

/**
 * @brief Delete every node after the head node and reset the count.
 * @param list List to clear.
 */
extern "C" void func_002CF480(FieldCountedList* list)
{
    FieldListNode* node = list->head->next;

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

    list->head->next = 0;
    list->count = 0;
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
    func_002CF600(this);

    if (head != 0)
    {
        ::operator delete(head);
        head = 0;
    }
}

/**
 * @brief Delete every node after the head node and reset the count.
 * @param list List to clear.
 */
extern "C" void func_002CF600(FieldCountedList* list)
{
    FieldListNode* node = list->head->next;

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

    list->head->next = 0;
    list->count = 0;
}

FieldClass15AFA8::FieldClass15AFA8()
{
    head = new (0) FieldListNode;

    if (head == 0)
    {
        throw;
    }

    head->next = 0;
    count = 0;
}

FieldClass15AFA8::~FieldClass15AFA8()
{
    func_002CF780(this);

    if (head != 0)
    {
        ::operator delete(head);
        head = 0;
    }
}

/**
 * @brief Delete every node after the head node and reset the count.
 * @param list List to clear.
 */
extern "C" void func_002CF780(FieldCountedList* list)
{
    FieldListNode* node = list->head->next;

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

    list->head->next = 0;
    list->count = 0;
}

FieldClass15AF98::FieldClass15AF98()
{
    head = new (0) FieldListNode;

    if (head == 0)
    {
        throw;
    }

    head->next = 0;
    count = 0;
}

FieldClass15AF98::~FieldClass15AF98()
{
    func_002CF900(this);

    if (head != 0)
    {
        ::operator delete(head);
        head = 0;
    }
}

/**
 * @brief Delete every node after the head node and reset the count.
 * @param list List to clear.
 */
extern "C" void func_002CF900(FieldCountedList* list)
{
    FieldListNode* node = list->head->next;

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

    list->head->next = 0;
    list->count = 0;
}

FieldClass15AF88::FieldClass15AF88()
{
    head = new (0) FieldListNode;

    if (head == 0)
    {
        throw;
    }

    head->next = 0;
    count = 0;
}

FieldClass15AF88::~FieldClass15AF88()
{
    func_002CFA80(this);

    if (head != 0)
    {
        ::operator delete(head);
        head = 0;
    }
}

/**
 * @brief Delete every node after the head node and reset the count.
 * @param list List to clear.
 */
extern "C" void func_002CFA80(FieldCountedList* list)
{
    FieldListNode* node = list->head->next;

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

    list->head->next = 0;
    list->count = 0;
}

FieldClass15AF78::FieldClass15AF78()
{
    head = new (0) FieldListNode;

    if (head == 0)
    {
        throw;
    }

    head->next = 0;
    count = 0;
}

FieldClass15AF78::~FieldClass15AF78()
{
    func_002CFC00(this);

    if (head != 0)
    {
        ::operator delete(head);
        head = 0;
    }
}

/**
 * @brief Delete every node after the head node and reset the count.
 * @param list List to clear.
 */
extern "C" void func_002CFC00(FieldCountedList* list)
{
    FieldListNode* node = list->head->next;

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

    list->head->next = 0;
    list->count = 0;
}

FieldClass15AF68::FieldClass15AF68()
{
    head = new (0) FieldListNode;

    if (head == 0)
    {
        throw;
    }

    head->next = 0;
    count = 0;
}

FieldClass15AF68::~FieldClass15AF68()
{
    func_002CFD80(this);

    if (head != 0)
    {
        ::operator delete(head);
        head = 0;
    }
}

/**
 * @brief Delete every node after the head node and reset the count.
 * @param list List to clear.
 */
extern "C" void func_002CFD80(FieldCountedList* list)
{
    FieldListNode* node = list->head->next;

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

    list->head->next = 0;
    list->count = 0;
}

s32 FieldMenuManager::get_default_list_kind()
{
    return 3;
}

void field_queue_window_removal(FieldWindowRemovalContext* context, FieldClass15AE70* window)
{
    if (window != 0)
    {
        func_00264460(&context->pending_removals, window);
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

    if (sound < 0 || sound >= 8)
    {
        return 0;
    }

    if (manager->sounds[index] == -1)
    {
        manager->sounds[index] = resident_sound_play(g_sound, index, 0, 0, 0x7F, 0x40, 0);
    }
    else
    {
        if (static_cast<u8>(resident_sound_is_active(g_sound, manager->sounds[index])) == 1)
        {
            manager->unk5c = static_cast<u8>(resident_sound_stop(g_sound, manager->sounds[index], 0));
            manager->sounds[index] = -1;
        }

        manager->sounds[index] = resident_sound_play(g_sound, sound, 0, 0, 0x7F, 0x40, 0);
    }

    return 1;
}

/**
 * @brief Start one of the menu's eight sounds.
 * @param manager Menu manager.
 * @param sound Sound slot.
 * @return One when the sound was started; zero for a slot out of range.
 */
extern "C" s32 field_play_menu_sound(FieldMenuManager* manager, s16 sound)
{
    return play_menu_sound(manager, sound);
}

u8 FieldMenuManager::handle_input(FieldClass15AE70* window)
{
    if (window == 0)
    {
        return 0;
    }

    if (phase != 6)
    {
        return 0;
    }

    u8 result = 0;
    u32 pressed = menu_pad()->pressed;
    u32 repeat = menu_pad()->repeat;

    if (unk78 != 0)
    {
        unk78--;
    }

    if (unk7c != 0)
    {
        unk7c--;
    }

    if (unk80 != 0)
    {
        unk80--;
    }

    if (unk84 != 0)
    {
        unk84--;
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
        if ((repeat & menu_buttons()[4]) && unk78 == 0)
        {
            unk78 = 4;
            result = window->func_slotd0();

            if (result != 0)
            {
                goto play;
            }
        }

        if ((repeat & menu_buttons()[5]) && unk7c == 0)
        {
            unk7c = 4;
            result = window->func_slotd4();

            if (result != 0)
            {
                goto play;
            }
        }

        if ((repeat & menu_buttons()[6]) && unk80 == 0)
        {
            unk80 = 4;
            result = window->func_slotd8();

            if (result != 0)
            {
                goto play;
            }
        }

        if ((repeat & menu_buttons()[7]) && unk84 == 0)
        {
            unk84 = 4;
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
        else if (pressed & 8)
        {
            window->func_slote0();
        }
        else if (pressed & 1)
        {
            window->func_slote4();
        }
        else
        {
            if (window->func_slote8())
            {
                if (pressed & 0x10)
                {
                    window->func_slota0();
                    goto play;
                }

                if (pressed & 0x40)
                {
                    window->func_slota4();
                    goto play;
                }

                if (pressed & 0x80)
                {
                    window->func_slota8();
                    goto play;
                }

                if (pressed & 0x20)
                {
                    window->func_slotac();
                    goto play;
                }
            }


            u16* buttons = menu_buttons();
            FieldMenuPad* pad = menu_pad();

            if (buttons[0] & pad->unk14)
            {
                window->func_slot78();
            }
            else if (buttons[1] & pad->unk14)
            {
                window->func_slot7c();
            }
            else if (buttons[2] & pad->unk14)
            {
                window->func_slot80();
            }
            else if (buttons[3] & pad->unk14)
            {
                window->func_slot84();
            }
            else if (buttons[4] & pad->unk14)
            {
                window->func_slot88();
            }
            else if (buttons[5] & pad->unk14)
            {
                window->func_slot8c();
            }
            else if (buttons[6] & pad->unk14)
            {
                window->func_slot90();
            }
            else if (buttons[7] & pad->unk14)
            {
                window->func_slot94();
            }
            else if (pad->unk14 & 8)
            {
                window->func_slot98();
            }
            else if (pad->unk14 & 1)
            {
                window->func_slot9c();
            }
            else
            {
                if (menu_pad()->repeat & 0x10)
                {
                    window->func_slot68();
                }

                if (menu_pad()->repeat & 0x40)
                {
                    window->func_slot6c();
                }

                if (menu_pad()->repeat & 0x80)
                {
                    window->func_slot70();
                }

                if (menu_pad()->repeat & 0x20)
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
            play_menu_sound(this, 0);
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
extern "C" s32 field_launch_menu(FieldMenuManager* manager, u8 menu)
{
    u8 result = 0;

    switch (menu)
    {
        case FIELD_MENU_1:
        {
            FieldClass154AD0* controller = new (0) FieldClass154AD0;
            g_update_list->append_node(static_cast<FieldClass153E30*>(controller), LibUpdateList::DEFAULT_NODE_KIND);
            manager->state = controller;
            result = controller->func_00264110();
            break;
        }
        case FIELD_MENU_ITEM:
        {
            ItemController* controller = new (0) ItemController;
            g_update_list->append_node(static_cast<FieldClass153E30*>(controller), LibUpdateList::DEFAULT_NODE_KIND);
            manager->state = controller;
            result = controller->func_00264110();
            break;
        }
        case FIELD_MENU_EQUIP:
        {
            EquipController* controller = new (0) EquipController;
            g_update_list->append_node(static_cast<FieldClass153E30*>(controller), LibUpdateList::DEFAULT_NODE_KIND);
            manager->state = controller;
            result = controller->func_00264110();
            break;
        }
        case FIELD_MENU_SKILL:
        {
            SkillController* controller = new (0) SkillController;
            g_update_list->append_node(static_cast<FieldClass153E30*>(controller), LibUpdateList::DEFAULT_NODE_KIND);
            manager->state = controller;
            result = controller->func_00264110();
            break;
        }
        case FIELD_MENU_STATUS:
        {
            StatusResourceState* controller = new (0) StatusResourceState;
            g_update_list->append_node(static_cast<FieldClass153E30*>(controller), LibUpdateList::DEFAULT_NODE_KIND);
            manager->state = controller;
            result = controller->func_00264110();
            break;
        }
        case FIELD_MENU_CONFIG:
        {
            ConfigController* controller = new (0) ConfigController;
            g_update_list->append_node(static_cast<FieldClass153E30*>(controller), LibUpdateList::DEFAULT_NODE_KIND);
            manager->state = controller;
            result = controller->func_00264110();
            break;
        }
        case FIELD_MENU_TACTICS:
        {
            TacticsController* controller = new (0) TacticsController;
            g_update_list->append_node(static_cast<FieldClass153E30*>(controller), LibUpdateList::DEFAULT_NODE_KIND);
            manager->state = controller;
            result = controller->func_00264110();
            break;
        }
        case FIELD_MENU_7:
        {
            CardMenuController* controller = new (0) CardMenuController;
            g_update_list->append_node(static_cast<FieldClass153E30*>(controller), LibUpdateList::DEFAULT_NODE_KIND);
            manager->state = controller;
            controller->func_00263CA0(manager->argument);
            result = controller->func_00264110();
            break;
        }
        case FIELD_MENU_SHOP:
        {
            ShopState* controller = new (0) ShopState;
            g_update_list->append_node(static_cast<FieldClass153E30*>(controller), LibUpdateList::DEFAULT_NODE_KIND);
            shop_set_id(controller, manager->argument);
            manager->state = controller;
            result = controller->func_00264110();
            break;
        }
        case FIELD_MENU_ITEM_CREATION:
        {
            ItemCreationSelectedDisplayState* controller = new (0) ItemCreationSelectedDisplayState;
            g_update_list->append_node(static_cast<FieldClass153E30*>(controller), LibUpdateList::DEFAULT_NODE_KIND);
            manager->state = controller;
            result = controller->func_00264110();
            break;
        }    }

    return result != 0;
}

/**
 * @brief Advance the menu load: request resources, fade out, release the old controller, launch the new one and fade in.
 * @param manager Menu manager.
 * @return Load state after this step, or zero while waiting on resources or when the launch fails.
 */
extern "C" u8 field_advance_menu_load(FieldMenuManager* manager)
{
    switch (manager->load_state)
    {
        case 0:
            break;
        case 1:
            manager->ready = 0;
            manager->resource_key = menu_resource_key(manager->owner, manager->menu, manager->argument);

            if (manager->resource_key != -1)
            {
                field_start_keyed_resource_request(manager->request, manager->resource_key, 1);
                field_set_next_resource_request(manager->request, manager->owner->menu_resource_key, 0);
            }
            else
            {
                field_start_keyed_resource_request(manager->request, manager->owner->menu_resource_key, 0);
            }

            if (manager->skip_transition != 0)
            {
                manager->skip_transition = 0;
                manager->load_state = 5;
                manager->transition_time = 4.0f;
            }
            else
            {
                func_0020F230(field_display(), 0, 0, 0x80000000, 0, 0, 0, 10.0f, 0.0f, 0.0f);
                FieldScreenTransition* transition;
                (transition = field_display()->effects.transition)->depth = D_001B6694;
                transition->unkf0 = 10;
                manager->load_state = 2;
                manager->transition_time = 4.0f;
            }

            break;
        case 2:
            if (func_0022A160(field_display()->effects.transition) == 0)
            {
                manager->load_state = 3;
            }

            break;
        case 3:
            if (manager->state != 0)
            {
                func_00264010(manager->state);
                manager->state->func_slot5c();
                manager->state = 0;
            }

            manager->ready = 0;

            if (manager->resource_key != -1)
            {
                manager->load_state = 4;
            }
            else
            {
                manager->load_state = 5;
            }

            break;
        case 4:
            if (manager->request->unk1e == 0)
            {
                return 0;
            }

            manager->load_state = 5;
        case 5:
        {
            FieldClass153E00* owner = manager->owner;

            if (owner->unk3c->unk09 == 0)
            {
                return 0;
            }

            if (owner->unk2e == 0)
            {
                return 0;
            }

            if (manager->request->unk20 == 0)
            {
                return 0;
            }

            if (manager->request->unk1c == 0)
            {
                return 0;
            }

            manager->request->unk28 = manager->menu;

            bool launched = field_launch_menu(manager, manager->menu);

            if (!launched)
            {
                return 0;
            }

            manager->request->deliver_completed_request();
            manager->load_state = 6;
        }
        case 6:
        {
            func_0020F230(field_display(), 0, 0x80000000, 0, 0, 0, 0, manager->transition_time, 0.0f, 0.0f);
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
            manager->load_state = 7;
            manager->timer = 0.0f;
        }
        case 7:
            if (func_0022A160(field_display()->effects.transition) == 0)
            {
                manager->load_state = 8;
                static_cast<FieldClass15AE70*>(manager->state->func_00261150())->func_slot24(0);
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

void FieldMenuManager::update()
{
    switch (phase)
    {
        case 0:
            break;
        case 1:
            phase = 2;
            break;
        case 2:
            phase = 3;
            break;
        case 3:
            if (menu == 0)
            {
                break;
            }

            phase = 4;
            load_state = 1;
        case 4:
            if (field_advance_menu_load(this) != 8)
            {
                break;
            }

            phase = 6;
        case 6:
        {
            if (state == 0)
            {
                break;
            }

            FieldClass15AE70* window = static_cast<FieldClass15AE70*>(state->func_00261150());
            u8 next = window->func_slot30();

            if (next != 0)
            {
                switch (next & 0xFF)
                {
                    case 0xFF:
                        phase = 7;
                        break;
                    default:
                        menu = next;

                        if (window->func_slot38() != 0x80)
                        {
                            argument = window->func_slot38();
                        }

                        phase = 4;
                        load_state = 1;
                        break;
                }

                return;
            }

            state->func_00263E90();

            if (ready == 0)
            {
                break;
            }

            FieldClass153270* child = state->unk30;

            if (child != 0)
            {
                switch (child->state)
                {
                    case 1:
                        return;
                    case 2:
                        child->state = 3;
                        break;
                }
            }

            handle_input(window);

            if (removals.count != 0)
            {
                void* value = 0;

                while (func_00264650(&removals, &value))
                {
                    state->remove_child(value);
                }

                func_00264580(&removals);
            }

            if (shown == 0)
            {
                shown = 1;
            }

            break;
        }
        case 7:
        {
            func_0020F230(field_display(), 0, 0, 0x80000000, 0, 0, 0, 10.0f, 0.0f, 0.0f);
            FieldScreenTransition* transition;
            (transition = field_display()->effects.transition)->depth = D_001B6694;
            transition->unkf0 = 10;
            phase = 8;
            break;
        }
        case 8:
            if (func_0022A160(field_display()->effects.transition) != 0)
            {
                break;
            }

            if (state != 0)
            {
                FieldClass15AE70* window = static_cast<FieldClass15AE70*>(state->func_00261150());

                if (window->func_slot38() == 0x40)
                {
                    D_001B643C->unk0c->unk40 = 1;
                }

                func_00264010(state);
                state->func_slot5c();
                state = 0;
            }

            closed = 1;
            phase = 9;
            break;
        case 9:
            break;
    }
}

s32 func_002D1440(FieldMenuManager* object, s32 value, u32 flags)
{
    object->menu = value;

    if (flags != 0)
    {
        object->argument = flags;
    }
    else
    {
        object->argument = 0;
    }

    if (((u16)flags) & 8)
    {
        object->unk88 = 0;
    }
    else
    {
        object->unk88 = 1;
    }

    return 1;
}

void FieldMenuManager::func_001DD7B0()
{
    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

FieldMenuManager::~FieldMenuManager()
{
}

FieldMenuManager::FieldMenuManager()
{
    state = 0;
    resource_key = 0;
    menu = 0;
    argument = 0x80;
    owner = 0;
    request = 0;
    unk80 = 0;
    unk84 = 0;
    phase = 3;
    load_state = 0;
    unk2a = 0;
    skip_transition = 0;
    memset_guess(sounds, 0, sizeof(sounds));
    unk5c = 0;
    ready = 0;
    unk62 = 0;
    closed = 0;
    shown = 0;
    transition_time = 0.0f;
    unk6c = 0;
    unk70 = 0;
    timer = 0.0f;
    unk88 = 0;
    unk78 = 0;
    // unk80 and unk84 are cleared twice in the original.
    unk80 = 0;
    unk7c = 0;
    unk84 = 0;
}

void FieldClass15B040::update_requests(s32 cancel_request)
{
    ResidentContext* context = g_field_context_ref->context;

    if (context->unkdd.unk4 || context->unkdd.unk6)
    {
        return;
    }

    if (request_state == 0)
    {
        if (cancel_request != 0)
        {
            return;
        }

        if (!(context->unk58->unk1e0 <= 0.0f))
        {
            return;
        }

        if (field_records_blocked())
        {
            return;
        }

        while (current_request < request_count)
        {
            if (!requests[current_request].unk16_0)
            {
                break;
            }

            current_request++;
        }

        func_00433AA0();
        FlushCache(0);
        u32 size = requests[current_request].byte_capacity + 0x80;
        void* buffer = func_00433880(size, 0);

        if (buffer == 0)
        {
            FieldResourceLoaderList* manager = static_cast<FieldResourceLoaderList*>(owner);
            FieldClass150060* node = reinterpret_cast<FieldClass150060*>(&manager->sentinel);
            u8 busy = 0;

            for (;;)
            {
                node = node->unk08;

                if (reinterpret_cast<FieldClass150060*>(&manager->sentinel) == node)
                {
                    break;
                }

                FieldResourceLoadTask* loader = static_cast<FieldResourceLoadTask*>(node);

                if ((loader->get_load_kind() == 1 || loader->get_load_kind() == 2) && this != loader && loader->poll_request_release() == 1)
                {
                    busy = 1;
                }
            }

            if (busy)
            {
                return;
            }

            buffer = func_00433880(size, 0);

            if (buffer == 0)
            {
                return;
            }
        }

        if (buffer != 0)
        {
            FieldResourceRequest* record = &requests[current_request];
            record->buffer_base = (u32)buffer;
            record->unk08_0 = 0;
            start_current_read();
        }
    }
    else
    {
        FieldResourceLoader::update_requests(cancel_request);
    }
}

FieldClass15B040::~FieldClass15B040()
{
    if (!unk34_0)
    {
        g_field_context_ref->context->unk58->unk1c8 = 0;
    }
}

/** Partial FieldClass150F90 with vtable D_15B090 in main data. */
class FieldClass15B090 : public FieldClass150F90
{
public:
    FieldClass15B090();

    /** @brief Destroy the object. */
    virtual ~FieldClass15B090();

    /** @brief Fade, spin and drop the object, releasing it once it has faded out. */
    virtual void update();

    /**
     * @brief Run the base release handler, detach the object, then release it.
     * @param value Release mode; the release ring passes zero.
     */
    virtual void func_00204E40(s32 value);

    /** @brief Forward the object to func_00204FC0. */
    virtual void func_001DE3B0();

    float unka0;
    float unka4;
    float unka8;
    float unkac;
    float unkb0;
    u8 unkb4_0 : 1;
    u8 unkb4_1 : 1;
    u8 unkb4_2_7 : 6;
    u8 unkb5[0xB];
};

FieldClass15B090::~FieldClass15B090()
{
}

/**
 * @brief Run the base handler, then detach and release the object.
 * @param value Release mode; the release ring passes zero.
 */
void FieldClass15B090::func_00204E40(s32 value)
{
    FieldClass150F90::func_00204E40(value);
    lib_object_detach_owner(this);
    func_001DD7B0();
}

void FieldClass15B090::func_001DE3B0()
{
    func_00204FC0(this);
}

void FieldClass15B090::update()
{
    if (!unkb4_1)
    {
        unkb0 = unk20.y;
        unkb4_1 = 1;
    }

    unka0 -= g_frame_ticks;

    if (unka0 <= 0.0f)
    {
        float scale = (unka0 + 16.0f) / 16.0f;
        unk40.z = scale;
        unk40.x = scale;

        if (scale <= 0.0f)
        {
            lib_object_detach_owner(this);
            func_001DD7B0();
            return;
        }

        unk8c_4 = 1;
    }

    float dt = g_frame_ticks;
    float speed = unkb4_0 ? 0.05f : -0.05f;
    unka4 += speed * dt;
    LibVector4 direction;
    LibVector4 angles;
    LibVector4 rotation;
    direction.x = -lib_sine_degree9(unka4);
    direction.y = 0.0f;
    direction.z = lib_cosine_degree9(unka4);
    angles.x = 0.0f;
    angles.y = 0.0f;
    angles.z = 0.0f;
    angles.w = 1.0f;
    lib_direction_angles_xz(&angles, &direction, 0.0f);
    lib_quaternion_from_euler(reinterpret_cast<FieldVec4B*>(&rotation), &angles.x);
    lib_quaternion_slerp_async(reinterpret_cast<FieldVec4B*>(&unk30), reinterpret_cast<FieldVec4B*>(&unk30), reinterpret_cast<FieldVec4B*>(&rotation), 1.0f);
    unk20.y += unka8 * g_frame_ticks;
    unka8 += 0.5f * g_frame_ticks;

    if (!(unk20.y <= unkb0))
    {
        unk20.y = unkb0;
        unkac = unka8 = 0.5f * unkac;
    }

    FieldClass150F90::update();
}

/** Partial renderable entry with its kind and flags. */
struct FieldRenderableEntry
{
    u8 unk00[0x6A];
    u16 flags;
    u16 kind;
};

FieldClass15B090::FieldClass15B090()
{
    unk78 |= 0x20000;
    unk70 = 0x7FFFFFFF;
    unka0 = 285.0f;
    unka4 = 0.0f;
    unka8 = -10.0f;
    unkac = -10.0f;
    unkb4_0 = field_random() & 1;
    unkb4_1 = 0;
    unk74 = 0xF900;
    func_00204A10(0xF900);

    for (FieldRenderableEntry* entry = static_cast<FieldRenderableEntry*>(lib_find_renderable_entry(static_cast<LibEntryManager*>(unk7c), 0)); entry != 0;
         entry = static_cast<FieldRenderableEntry*>(lib_find_next_renderable_entry(static_cast<LibEntryManager*>(unk7c), entry)))
    {
        if (entry->kind == 0x100)
        {
            entry->flags |= 0x1000;
        }
    }
}

/** Partial resident state entry 4: a timer and its counters. */
struct FieldResidentEntry4
{
    u8 unk00[0xD];
    u8 flags;
    u8 unk0e[0x1B6];
    s32 unk1c4;
    float unk1c8;
    u8 unk1cc[8];
    s16 unk1d4[6];
};

/**
 * @brief Return resident state entry 4.
 * @return Entry 4.
 */
static inline FieldResidentEntry4* resident_entry4()
{
    return reinterpret_cast<FieldResidentEntry4*>(resident_find_entry(resident_get_entry_table(resident_get_system()), 4));
}

/**
 * @brief Pick a random pair from a 0xFFFF-terminated pair list.
 * @param pairs First pair; left at the terminator.
 * @param first Receives the pair's first value.
 * @param second Receives the pair's second value.
 * @return Always one.
 */
static inline s32 pick_pair(u16*& pairs, u32* first, s32* second)
{
    u16* start = pairs;
    s32 count = 0;

    while (*pairs != 0xFFFF)
    {
        pairs += 2;
        count++;
    }

    u16* pair = start + (field_random() % count) * 2;
    *first = pair[0];
    *second = pair[1];
    return 1;
}

static inline void release_container(FieldClass15B0E0* object)
{
    object->number = 0;

    if (object->container != 0)
    {
        object->container->destroy();
        object->container = 0;
    }

    object->unk55_3 = 0;
}

static inline void release_retained(FieldClass15B0E0* object)
{
    if (object->model != 0)
    {
        object->model->destroy();
        object->model = 0;
    }

    if (!object->unk55_1)
    {
        delete object->draw_buffer;
        object->draw_buffer = 0;
    }

    object->draw_buffer = 0;
    object->unk55_1 = 0;
    object->unk24 = 10.0f;
}

static inline void reset_entry_timer(FieldClass15B0E0* object)
{
    FieldResidentEntry4* entry = resident_entry4();
    entry->unk1c8 = 0.0f;
    entry->unk1c4 = 0;
    s32 flags = entry->flags;
    flags &= ~1;
    entry->flags = flags;
    object->unk28 = -140.0f;
    memset_guess(entry->unk1d4, 0, sizeof(entry->unk1d4));
}

void FieldClass15B0E0::func_002D1D70()
{
    release_container(this);
}

void FieldClass15B0E0::func_001DDB30(void* arg)
{
    unk20 = 0;
}

s32 FieldClass15B0E0::func_002D1DE0(u32* first, s32* second, s32 level)
{
    u16* entry = table;

    if (entry == 0)
    {
        return 0;
    }

    if (*entry != 0xFFFF)
    {
        do
        {
            if (level < *entry)
            {
                entry++;
                return pick_pair(entry, first, second);
            }

            u16* group = entry;

            while (*entry != 0xFFFF)
            {
                entry++;
            }

            entry++;

            if (*entry == 0xFFFF)
            {
                group++;
                return pick_pair(group, first, second);
            }
        } while (*entry != 0xFFFF);
    }

    return 0;
}

void FieldClass15B0E0::func_002D1FD0()
{
    table = static_cast<u16*>(func_00201EA0(g_field_context_ref->context->unk2c, 'ITEM', 0, 0));
}

void FieldClass15B0E0::func_002D2020()
{
    if (unk48 != 0)
    {
        unk48->unk4d_3 = 1;
    }
}

void FieldClass15B0E0::func_001DD7B0()
{
    release_retained(this);
    resident_enqueue_object(g_resident_release_queues, this);

    if (unk48 != 0)
    {
        unk48->func_001DD7B0();
        unk48 = 0;
    }

    release_container(this);
}

void FieldClass15B0E0::func_002D2170()
{
    release_retained(this);
}

void FieldClass15B0E0::func_002D2210(s32 flag)
{
    if (flag != 0 && !unk55_0)
    {
        resident_entry4()->unk1c8 = 0.0f;
    }

    unk55_0 = flag;
    unk38 = unk34;
    unk34 = g_field_context_ref->context->unk08->unkb8;
    unk24 = 10.0f;
}

s32 FieldClass15B0E0::func_002D22B0(const FieldVec4A* position)
{
    if (table == 0)
    {
        return 0;
    }

    FieldClass15B090* child = new (0) FieldClass15B090;

    if (child == 0)
    {
        return 0;
    }

    child->func_00205710(position);
    static_cast<LibUpdateList*>(g_field_context_ref->context->unk04)->append_node(child, LibUpdateList::DEFAULT_NODE_KIND);
    FieldResidentEntry4* entry = resident_entry4();
    entry->flags = (entry->flags & ~1) | 1;
    entry->unk1c4++;
    entry->unk1c8 = 540.0f;
    return 1;
}

void FieldClass15B0E0::func_002D23B0()
{
    float* timer = &resident_entry4()->unk1c8;

    if (*timer > 1.0f)
    {
        *timer -= 3.0f;

        if (*timer < 1.0f)
        {
            *timer = 1.0f;
        }
    }
}

extern LibDisplayManager* g_scene_display_manager;

extern "C" void lib_draw_buffer_end(LibDrawBuffer* buffer, u8 mode, float distance, s32 flag);

/** Cell of the panel's texture: two opposite texture corners and the size on screen. */
struct FieldItemPanelCell
{
    u32 first;
    u32 second;
    u16 width;
    u16 height;
    u8 unk0c;
    u8 unk0d[3];
};

/** One piece of the panel: its texture cell, position and colour. */
struct FieldItemPanelPiece
{
    s8 cell;
    float x;
    float y;
    u32 color;
};

extern "C" const FieldItemPanelCell D_30EB64[];
extern "C" FieldItemPanelPiece D_30EBC0[];
extern "C" FieldVec4A D_0050CAD0;

/**
 * @brief Fill draw settings with the defaults for a triangle strip.
 * @param settings Settings to fill.
 */
static inline void init_panel_settings(LibDrawSettings* settings)
{
    settings->prim = 0xC;
    settings->texture_index = 0;
    settings->blend_mode = 0;
    settings->unk04 = 0;
    settings->unk05 = 0;
    settings->unk06 = 1;
    settings->unk07 = 1;
    settings->unk08 = 1.0f;
    settings->unk0C = 1.0f;
    settings->unk10 = 0.5f;
    settings->unk18 = 0;
    settings->unk19 = 0;
    settings->unk1A = 0;
    settings->unk1B = 0;
    settings->unk1C = 0;
    settings->unk14 = 0.0f;
}

/**
 * @brief Append one vertex to a draw buffer.
 * @param buffer Draw buffer.
 * @param position Vertex position.
 * @param normal Vertex normal.
 * @param texcoord Packed texture coordinates.
 * @param color Vertex color.
 */
static inline void add_panel_vertex(LibDrawBuffer* buffer, const FieldVec4A& position, const FieldVec4A& normal, u32 texcoord, u32 color)
{
    *buffer->positions = position;
    buffer->positions++;
    *buffer->normals = normal;
    buffer->normals++;
    *buffer->texcoords++ = texcoord;
    *buffer->colors++ = color;
    buffer->vertex_count++;
}

/**
 * @brief Load the script's text resource slot unless it is already loaded.
 * @param script Script that owns the slot.
 */
static inline void load_text_slot(FieldClass151D40* script)
{
    if ((s32)script->unk550 > 0)
    {
        return;
    }

    u32* data = static_cast<u32*>(script->script_data);

    if (data[1])
    {
        script->unk550 = lib_load_resource_slot(g_field_runtime, reinterpret_cast<u8*>(data) + data[1]);
    }
    else if (script->unk59d_3 && script->unk54c)
    {
        script->unk550 = lib_load_resource_slot(g_field_runtime, script->unk54c);
    }
}

/**
 * @brief Return the field script's text resource slot, loading it first when it isn't loaded yet.
 * @return Resource slot.
 */
static inline u32 field_script_text_source()
{
    FieldClass151D40* script = reinterpret_cast<FieldClass151D40*>(g_field_context_ref->context->unk38);

    if ((s32)script->unk550 <= 0 && script->script_data)
    {
        load_text_slot(script);
    }

    return script->unk550;
}

/**
 * @brief Check whether the retained window is counting.
 * @param window Window.
 * @return Whether its offset 0x4C is above zero.
 */
static inline s32 is_counting(const FieldClass1504F0* window)
{
    return window->unk4c > 0;
}

/**
 * @brief Move a number sideways and mark it for redraw.
 * @param widget Number to move.
 * @param x New left edge.
 */
static inline void set_number_x(LibObject174F20* widget, float x)
{
    widget->unk18.unk00 = x;
    widget->needs_redraw = 1;
}

/**
 * @brief Show a value in a number and mark it for redraw.
 * @param widget Number to change.
 * @param value New value.
 */
static inline void set_number_value(LibObject174F20* widget, u32 value)
{
    widget->numeric_value = value;
    widget->needs_redraw = 1;
}

/**
 * @brief Clear flag 0 of resident entry 4.
 * @param entry Entry to change.
 */
static inline void clear_timer_flag(FieldResidentEntry4* entry)
{
    s32 flags = entry->flags;
    flags &= ~1;
    entry->flags = flags;
}

/**
 * @brief Return the field's current scene loader.
 * @return Scene loader, or null.
 */
static inline FieldClass153CD0* current_scene()
{
    return reinterpret_cast<FieldClass153CD0*>(g_field_context_ref->context->unk08);
}

// TODO: Only matches at optimization level 4; I don't know what the rest of the file does differently.
#pragma push
#pragma optimization_level 4
/** @brief Keep the item panel's timer and counter, then slide the panel in or out and rebuild its quads. */
void FieldClass15B0E0::update()
{
    ResidentContext* context = g_field_context_ref->context;

    if (context->unkdd.unk5)
    {
        return;
    }

    if (context->unkde_1 || context->unkdd.unk4 || context->unkdd.unk0 || func_00291080(g_field_context_ref))
    {
        release_retained(this);
        release_container(this);
        return;
    }

    if (g_field_context_ref->context->unkdd.unk6)
    {
        release_retained(this);
        release_container(this);
    }

    if (unk24 > 0.0f)
    {
        unk24 -= g_frame_ticks;
        return;
    }

    FieldClass153CD0* scene = current_scene();

    if (!scene)
    {
        return;
    }

    if (!unk55_3)
    {
        if (g_field_context_ref->context->unkdd.unk6)
        {
            return;
        }

        unk55_3 = 1;

        if (!container)
        {
            container = new (0) LibContainer(0.0f, 0.0f, 0.0f);
            lib_queue_display_object(g_field_runtime, container);
        }

        if (number)
        {
            number = new (0) LibObject174F20;
            lib_numeric_widget_init_rectangle(number, 0, 0, 1, -160.0f, 62.0f, 128.0f, 48.0f);
            lib_container_attach_widget(container, number);
        }
    }

    const FieldResourceDescriptor* resource = &D_303CB0[scene->unkb8];

    if (unk54 < 0)
    {
        unk54 = resource->unk13;
    }

    FieldResidentEntry4* entry = reinterpret_cast<FieldResidentEntry4*>(resident_find_entry(resident_get_entry_table(resident_get_system()), 4));
    float* timer = &entry->unk1c8;
    s32* count = &entry->unk1c4;
    s16* history = entry->unk1d4;
    s16 map = scene->unkb8;
    bool active = true;

    if (resource->unk13 == 0)
    {
        active = false;
    }

    if (unk54 != resource->unk13)
    {
        active = false;
    }

    if (!scene->current_object)
    {
        return;
    }

    if (!(static_cast<FieldClass154C10*>(scene->current_object)->unk1e0 & 0x1000))
    {
        if (!scene->unke0)
        {
            return;
        }

        if (!func_0024E830(reinterpret_cast<FieldOwner24E860*>(scene->unke0)))
        {
            active = false;
        }
    }

    if (g_field_context_ref->context->unkde_4)
    {
        active = false;
    }

    if (!table)
    {
        active = false;
    }

    if (!active)
    {
        memset_guess(history, 0, sizeof(entry->unk1d4));
        shown_count = 0;
        unk54 = -1;
        reset_entry_timer(this);
        return;
    }

    ResidentContextObject38* script = g_field_context_ref->context->unk38;
    u8 visible = false;

    if (!g_field_context_ref->context->unkde_2 && !script->unk4c8_0 && !g_field_context_ref->context->unkdd.unk7)
    {
        if (*timer > 0.0f)
        {
            *timer -= g_frame_ticks;
        }

        if (func_00217600(script, 0x48) && *timer <= 0.0f)
        {
            clear_timer_flag(entry);
            memset_guess(history, 0, sizeof(entry->unk1d4));
            u32 first;
            s32 second;

            if (func_002D1DE0(&first, &second, *count))
            {
                func_00217320(reinterpret_cast<FieldScriptObject151D40*>(g_field_context_ref->context->unk38), first, 1);
                unk20 = new (0) FieldClass1538D0;
                unk20->init(this, field_script_text_source(), second, 1, 0, 1);
                static_cast<LibRenderer*>(g_renderer)->append_node(static_cast<LibCallbackTransform*>(unk20), -1);
            }

            *count = 0;
            shown_count = 0;
        }

        visible = func_00217600(script, 0x48);
        unk2c = 10.0f;
    }
    else if (unk48 && is_counting(unk48))
    {
        visible = func_00217600(script, 0x48);
    }
    else if (unk2c > 0.0f)
    {
        unk2c -= g_frame_ticks;
        visible = func_00217600(script, 0x48);
    }

    bool seen = false;

    if (func_00217600(script, 0x48) && history[0] != map)
    {
        for (s32 i = 0; i < 6; i++)
        {
            if (map == history[i])
            {
                seen = true;
                break;
            }
        }

        if (!seen)
        {
            history[5] = history[4];
            history[4] = history[3];
            history[3] = history[2];
            history[2] = history[1];
            history[1] = history[0];
            history[0] = map;
        }
    }

    if (g_field_context_ref->context->unkde_2 || seen)
    {
        *timer = 0.0f;
    }

    if (g_field_context_ref->context->unk38->unk4c8_0 || g_field_context_ref->context->unkdd.unk7)
    {
        if (model && !unk55_2)
        {
            model->draw_flags |= 1;
            unk55_2 = 1;
        }

        if (!number)
        {
            return;
        }

        set_number_x(number, -160.0f);
        return;
    }

    if (!visible)
    {
        unk28 -= 10.0f * g_frame_ticks;

        if (unk28 < -140.0f)
        {
            unk28 = -140.0f;
        }
    }
    else
    {
        unk28 += 10.0f * g_frame_ticks;

        if (unk28 > 0.0f)
        {
            unk28 = 0.0f;
        }
    }

    if (unk28 <= -140.0f)
    {
        release_retained(this);

        if (number)
        {
            set_number_x(number, -160.0f);
        }
    }
    else
    {
        if (shown_count < *count)
        {
            shown_count++;
        }

        if (number)
        {
            set_number_value(number, shown_count);
            set_number_x(number, unk28 - 48.0f);
        }

        if (!model && !g_field_context_ref->context->unk38->unk4c8_0)
        {
            void* data = func_00201EA0(g_field_context_ref->context->unk2c, 0x50534946, 7, 0);

            if (!data)
            {
                return;
            }

            draw_buffer = new (0) LibDrawBuffer;
            model = new (0) LibModel;
            LibDrawBuffer* buffer = draw_buffer;

            if (!buffer || !model)
            {
                return;
            }

            if (!buffer->allocate_storage(2, 0x1000, 8, 8))
            {
                return;
            }

            texture_index = lib_draw_buffer_add_texture(buffer, reinterpret_cast<LibImageResource*>(((u32)data + 0x7F) & ~0x7F));
            LibModel* object = model;
            object->draw_flags |= LIB_DRAW_FLAG_0400;
            object->light_mask = 0;
            object->attach_draw_buffer(buffer);
            reinterpret_cast<FieldVec4A&>(object->bounding_sphere) = FieldVec4A(0.0f, 0.0f, 0.0f, 100000.0f);
            object->set_translation_vector(reinterpret_cast<const LibVector4*>(&FieldVec4A(0.0f, 0.0f, 0.0f, 1.0f)));
            set_vector(&object->offset_translation, 0.0f, 0.0f, 0.0f, 1.0f);
            lib_rebuild_offset_transform(object);
            object->transform_dirty = 1;
            object->LibColorModel::set_color_modulation(0, reinterpret_cast<const LibVector4*>(&FieldVec4A(1.0f, 1.0f, 1.0f, 1.0f)));
            object->display_manager = g_scene_display_manager;
        }
    }

    if (!model)
    {
        return;
    }

    if (unk55_2)
    {
        model->draw_flags &= ~1;
        unk55_2 = 0;
    }

    LibDrawBuffer* buffer = draw_buffer;
    lib_draw_buffer_begin(buffer, 6, 1);
    LibDrawSettings settings;
    init_panel_settings(&settings);
    settings.prim |= 0x50;
    settings.blend_mode = 2;
    settings.unk06 = 0;
    settings.unk05 = 1;
    FieldVec4A position(0.0f, 0.0f, 0.0f, 1.0f);

    const FieldItemPanelCell* cells = D_30EB64;

    for (s32 i = 0; D_30EBC0[i].cell != -1; i++)
    {
        FieldItemPanelPiece* piece = &D_30EBC0[i];
        u32 color;
        const FieldItemPanelCell* cell;

        if (piece->cell == 0 && g_field_context_ref->context->unkdc != 0)
        {
            cell = &cells[g_field_context_ref->context->unkdc] + 3;
        }
        else
        {
            cell = &cells[piece->cell];
        }

        settings.unk04 = cell->unk0c;
        lib_draw_buffer_apply_settings(buffer, &settings);
        color = piece->color;
        u32 first = cell->first;
        u32 second = cell->second;
        lib_draw_buffer_begin_primitive(buffer, 4);
        position.x = piece->x + unk28;
        position.y = piece->y;
        add_panel_vertex(buffer, position, FieldVec4A(0.0f, -1.0f, 0.0f, 1.0f), first, color);
        position.x = piece->x + cell->width + unk28;
        add_panel_vertex(buffer, position, FieldVec4A(0.0f, -1.0f, 0.0f, 1.0f), (second & 0xFFFF) | (first & 0xFFFF0000), color);
        position.x = piece->x + unk28;
        position.y = piece->y + cell->height;
        add_panel_vertex(buffer, position, FieldVec4A(0.0f, -1.0f, 0.0f, 1.0f), (first & 0xFFFF) | (second & 0xFFFF0000), color);
        position.x = piece->x + cell->width + unk28;
        add_panel_vertex(buffer, position, FieldVec4A(0.0f, -1.0f, 0.0f, 1.0f), second, color);
    }

    settings.prim &= ~0x10;
    lib_draw_buffer_apply_settings(buffer, &settings);
    float length = 85.0f * *timer / 540.0f;
    s32 frame = (s32)*timer % 30;
    u32 color;

    if (length < 21.25f && frame < 15)
    {
        color = 0x506464F9;
    }
    else
    {
        color = 0x507DDC59;
    }

    lib_draw_buffer_begin_primitive(buffer, 4);
    add_panel_vertex(buffer, FieldVec4A(-290.0f + unk28, -138.0f, 0.0f, 1.0f), D_0050CAD0, 0, color);
    add_panel_vertex(buffer, FieldVec4A(-290.0f + length + unk28, -138.0f, 0.0f, 1.0f), D_0050CAD0, 0, color);
    add_panel_vertex(buffer, FieldVec4A(-290.0f + unk28, -133.0f, 0.0f, 1.0f), D_0050CAD0, 0, color);
    add_panel_vertex(buffer, FieldVec4A(-290.0f + length + unk28, -133.0f, 0.0f, 1.0f), D_0050CAD0, 0, color);
    LibModel* object = model;
    lib_draw_buffer_end(buffer, 1, 50000.0f, 1);

    if (!unk55_1)
    {
        static_cast<LibRenderer*>(g_renderer)->append_node(object, -1);
        object->attach_draw_buffer(buffer);
        unk55_1 = 1;
    }

    if (object->unk793 < 4)
    {
        object->unk793++;
    }

    object->unk795 = 1;

    for (s32 i = 0; i < 0x20; i++)
    {
        object->unk728[i] = 0;
    }

    object->unk797_1 = 1;
}
#pragma pop

void FieldClass15B0E0::func_002D3920()
{
    reset_entry_timer(this);
}

FieldClass15B0E0::~FieldClass15B0E0()
{
    if (unk20 != 0)
    {
        unk20->destroy();
        unk20 = 0;
    }
}

FieldClass15B0E0::FieldClass15B0E0()
{
    unk55_0 = 0;
    unk55_1 = 0;
    unk55_2 = 0;
    unk55_3 = 0;
    unk24 = 0.0f;
    unk28 = -140.0f;
    unk2c = 0.0f;
    shown_count = 0;
    draw_buffer = 0;
    model = 0;
    unk48 = 0;
    table = 0;
    unk20 = 0;
    unk54 = -1;
    container = 0;
    number = 0;
    reset_entry_timer(this);
}

s32 FieldClass15B0E0::get_default_list_kind()
{
    return 4;
}
