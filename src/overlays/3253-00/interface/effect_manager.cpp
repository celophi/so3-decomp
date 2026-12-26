#include "overlays/3253-00/interface/effect_manager.h"
#include "overlays/3253-00/outside_functions.h"

class LibImageModel;

struct Battle243C70Object;
struct Battle243C70Object5;
struct Battle243C70Object6;
struct Battle243D50Object3;
struct Battle243D50Object4;
class Battle243E90Object;
struct Battle243E90Object3;
struct Battle243E90Object5;
struct Battle243E90Object6;
struct Battle243E90Object7;
struct Battle244040Object2;
struct Battle244040Object3;
struct Battle244040Object5;
class Battle2440D0Object2;
struct Battle244290Object4;
struct Battle2443F0Object;
struct Battle244460Object2;
struct Battle244680Object;
struct Battle2446A0Object;

extern const char D_3E0E70[];
extern const char D_3E0E90[];
extern const char D_3E0EB0[];
extern u8 D_15D3A0[];
extern const char D_3E0EE0[];
extern u16 D_3DCFE8[];

void func_004D91E0(LibScreenText* text, u32 color, s32 width, s32 height);

void func_00146F20(void* object0, void* object1, s32 value2, s32 value3);

void func_00146F90(void* object0, void* object1, void* object2, s32 value3, s32 value4);

void* func_002443F0(Battle2443F0Object* self, s16 value);

void func_00473E20(void* object0);

void func_459960(void* object);

void func_459DB0(void* object);

struct Battle243E90Object4
{
    s32 count;
    s32 word_count;
    Battle243E90Object5* words;
    u8 unk0c[0x8];
};

struct Battle243E90Object3
{
    Battle243E90Object4 slots[5];
    Battle243E90Object6* unk64[5];
    Battle243E90Object7* unk78[5];
    s32 unk8c;
    u8 unk90;
    u8 unk91;
    u8 records_caller;
    u8 unk93;
    s32* return_addresses[5];
    s32 return_address;
};

struct Battle243E90Object6
{
    s32 unk00[1];
};

struct Battle243E90Object5
{
    s64 unk00[1];
};

struct Battle243E90Object7
{
    s32 unk00[1];
};

/**
 * @brief Test one bit of a bit set.
 * @param words Bit set, 64 bits per word.
 * @param index Bit number.
 * @return 1 if the bit is set, otherwise 0.
 */
static inline u8 used(const u64* words, u32 index)
{
    return ((words[index >> 6] >> (index & 63)) & 1) != 0;
}

/**
 * @brief Count the slots of a pool that are not in use.
 * @param self Effect manager.
 * @param pool Pool, 0 to 4.
 * @return Number of free slots.
 */
s32 count_free_effect_slots(Battle243E90Object3* self, s32 pool)
{
    const Battle243E90Object4* slots = &self->slots[pool];
    s32* objects = self->unk64[pool]->unk00;
    s32 free_count = 0;

    for (s32 slot = 0; slot < slots->count; slot++)
    {
        if (objects[slot] == 0 && !used((const u64*)slots->words->unk00, slot))
        {
            free_count++;
        }
    }

    return free_count;
}

struct Battle243C70Object2
{
    u8 unk00[0x50];
    BattleSlotMask unk50;
    u8 unk5c[0x18];
    Battle243C70Object5* unk74;
};

struct Battle243C70Object5
{
    Battle243C70Object* unk00[1];
};

struct Battle243C70Object
{
    u8 unk00[0x14];
    s32 unk14;
    u8 unk18[0x38];
    Battle243C70Object6* unk50;
};

struct Battle243C70Object6
{
    u8 unk00[0x7C];
    s32 unk7c;
};

struct Battle243C70Object3
{
    u8 unk00[0x50];
    s32 unk50;
};

/**
 * @brief Attach the effects of a model to its root again, after the root was exchanged.
 * @param self Effect manager.
 * @param model Model that owns the effects.
 */
void reattach_model_effects(Battle243C70Object2* self, Battle243C70Object3* model)
{
    const BattleSlotMask* slots = &self->unk50;
    s32 count = *(const s32*)slots->unk00;

    for (s32 i = 0; i < count; i++)
    {
        if (is_slot_used(slots, i))
        {
            Battle243C70Object* effect = self->unk74->unk00[i];

            if (effect != 0 && effect->unk14 == (s32)model)
            {
                effect->unk50->unk7c = model->unk50;
                func_00473E20(effect->unk50);
            }
        }
    }
}

struct Battle243D50Object2
{
    Battle243D50Object3* unk00;
    u8 unk04[0x10];
};

struct Battle243D50Object
{
    u8 unk00[0x8];
    Battle243D50Object2 unk08[5];
    u8 unk6c[0xC];
    Battle243D50Object4* unk78[1];
};

struct Battle243D50Object3
{
    u64 unk00[1];
};

struct Battle243D50Object4
{
    s32 unk00[1];
};

/**
 * @brief Check whether a slot still holds the effect that was put there.
 * @param self Effect manager.
 * @param pool Pool, 0 to 4.
 * @param slot Slot of the effect.
 * @param serial Serial number the effect got.
 * @return Whether the slot is in use and has that serial number.
 */
u8 battle_is_effect_loaded(Battle243D50Object* self, s32 pool, s32 slot, s32 serial)
{
    if (pool >= 0 && pool <= 4 && serial > -1 && slot >= 0 && slot < D_3DCFE8[pool] && (self->unk08[pool].unk00->unk00[(u32)slot >> 6] >> (slot & 0x3F)) & 1 &&
        serial == self->unk78[pool]->unk00[slot])
    {
        return 1;
    }

    return 0;
}

struct Battle243E00Object
{
    s32 unk00;
};

struct Battle243E00Object2
{
    u8 unk00[0x78];
    s32 unk78[1];
};

/**
 * @brief Read the serial number of a slot, to notice later when the slot has been given to another effect.
 * @param self Effect manager.
 * @param pool Pool, 0 to 4.
 * @param slot Slot of the effect.
 * @return Serial number, or -1 for a bad pool or slot.
 */
s32 battle_get_effect_serial(Battle243E00Object2* self, s32 pool, s32 slot)
{
    if (pool < 0 || pool >= 5)
    {
        return -1;
    }

    if (slot < 0 || ((u16*)D_3DCFE8)[pool] <= slot)
    {
        return -1;
    }

    Battle243E00Object* serial = (Battle243E00Object*)(slot * 4);
    serial = (Battle243E00Object*)(self->unk78[pool] + (s32)serial);
    return serial->unk00;
}

class Battle243E90Object
{
public:
    u8 unk00[0x10];

    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20();

    virtual void func_slot24(s32 value0, s32 value1);

    virtual void func_slot28();

    virtual void func_slot2C(s32 value0, s32 value1, s32 value2);
};

/**
 * @brief Pass an effect on to battle_add_effect.
 * @param manager Effect manager.
 * @param effect Effect.
 * @param list_kind Zero for the renderer's list, else the update list.
 * @param pool Pool, 0 to 4.
 * @return Slot of the effect, or -1.
 */
s32 battle_add_effect_entry(void* manager, void* effect, s32 list_kind, s32 pool)
{
    ((Battle243E90Object3*)manager)->records_caller = 0;
    return battle_add_effect((Battle243E90Object3*)manager, effect, list_kind, pool);
}

/**
 * @brief Put an object at the start of a list.
 * @param list List to change.
 * @param object Object to put in.
 * @param kind Kind of the node.
 */
static inline void insert_node_first(LibUpdateList* list, void* object, s32 kind)
{
    void* position = list;
    list->insert_node_after(position, object, kind);
}

/**
 * @brief Put an effect into a pool and into the list that runs it.
 * @param self Effect manager.
 * @param object Effect.
 * @param list_kind Zero for the renderer's list, else the update list; pool 3 always uses the renderer's.
 * @param pool Pool, 0 to 4.
 * @return Slot of the effect, or -1 when the pool is full or the manager takes no effects.
 */
s32 battle_add_effect(Battle243E90Object3* self, void* object, s32 list_kind, s32 pool)
{
    self->return_address = ee_get_return_address();

    if (!self->unk90)
    {
        return -1;
    }

    u32 slot = find_free_effect_slot((Battle244040Object3*)self, pool);

    if (slot == -1)
    {
        return -1;
    }

    if (pool == 3 || list_kind == 0)
    {
        if (self->unk91 != 0)
        {
            insert_node_first((LibUpdateList*)g_renderer, object, -1);
        }
        else
        {
            ((LibUpdateList*)g_renderer)->append_node(object, -1);
        }
    }
    else if (self->unk91 != 0)
    {
        insert_node_first(g_update_list, object, -1);
    }
    else
    {
        g_update_list->append_node(object, -1);
    }

    if (self->records_caller != 0)
    {
        self->return_addresses[pool][slot] = self->return_address;
    }

    self->records_caller = 1;
    self->unk64[pool]->unk00[slot] = (s32)object;
    u32 word = slot >> 6;
    self->slots[pool].words->unk00[word] |= (s64)1 << (slot & 0x3F);
    self->unk78[pool]->unk00[slot] = self->unk8c;
    self->unk8c = (self->unk8c + 1) & 0x7FFFFFFF;
    return slot;
}

struct Battle244040Object4
{
    u8 unk00[0x14];
};

struct Battle244040Object3
{
    Battle244040Object4 unk00[5];
    Battle244040Object2* unk64[1];
};

struct Battle244040Object
{
    s32 unk00;
    u8 unk04[0x4];
    Battle244040Object5* unk08;
};

struct Battle244040Object2
{
    s32 unk00;
};

struct Battle244040Object5
{
    u64 unk00[1];
};

/**
 * @brief Find a slot of a pool that is not in use.
 * @param self Effect manager.
 * @param pool_index Pool, 0 to 4.
 * @return Slot, or -1 when the pool is full.
 */
s32 find_free_effect_slot(Battle244040Object3* self, s32 pool_index)
{
    Battle244040Object* pool = (Battle244040Object*)&self->unk00[pool_index];
    Battle244040Object2* objects = self->unk64[pool_index];
    s32 count = pool->unk00;

    for (s32 i = 0; i < count; i++)
    {
        if (objects[i].unk00 == 0)
        {
            if (!used(pool->unk08->unk00, i))
            {
                return i;
            }
        }
    }

    return -1;
}

struct Battle2440D0Object4
{
    s32 unk00;
    s32 unk04;
    u64* unk08;
    s32 unk0c;
    s32 unk10;
};

struct Battle2440D0Object3
{
    Battle2440D0Object4 unk00[5];
    Battle2440D0Object2** unk64[5];
    s32* unk78[5];
    s32 unk8c;
    u8 unk90;
    u8 unk91;
    u8 unk92;
    u8 unk93;
    s32* return_addresses[5];
};

class Battle2440D0Object2
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    u8 unk04[0xC];
    s32 unk10;
    u8 unk14[0xABC];
    s32 unkad0;
};

/**
 * @brief Read how many uses an object has left.
 * @param object Object.
 * @return Use count.
 */
static inline s32 uses_of(const Battle2440D0Object2* object)
{
    return object->unkad0;
}

/**
 * @brief Drop one use of an object and delete it with the last one.
 * @param object Object.
 */
static inline void release_use(Battle2440D0Object2* object)
{
    if (object->unkad0 > 0)
    {
        s32 uses = object->unkad0 - 1;
        object->unkad0 = uses;

        if (uses == 0)
        {
            object->func_slot10();
        }
    }
}

/**
 * @brief Take an effect out of its pool and delete it. An effect of pool 3 that is still used only loses one use.
 * @param self Effect manager.
 * @param pool_index Pool, 0 to 4.
 * @param slot Slot of the effect.
 */
void battle_remove_effect(Battle2440D0Object3* self, s32 pool_index, u32 slot)
{
    Battle2440D0Object4* pool = &self->unk00[pool_index];
    Battle2440D0Object2** entry = &self->unk64[pool_index][slot];

    if (*entry != 0)
    {
        if ((*entry)->unk10 == (*(s32*)&(Battle243E90Object*)g_renderer))
        {
            if (pool_index == 3)
            {
                Battle2440D0Object2* object = *entry;

                if (uses_of(object) <= 0)
                {
                    object->func_slot10();
                }
                else
                {
                    release_use(object);
                }

                *entry = 0;
            }
            else if (*entry != 0)
            {
                (*entry)->func_slot10();
                *entry = 0;
            }
        }
        else if (*entry != 0)
        {
            func_004D7EB0(*entry);
            (*entry)->func_slot10();
            *entry = 0;
        }

        pool->unk08[slot >> 6] &= ~((u64)1 << (slot & 0x3F));
        self->return_addresses[pool_index][slot] = 0;
    }
}

/** @brief Release the resources of an image model and queue it for deletion. */
void LibImageModel::destroy()
{
    func_459DB0((u8*)this + 0x5A4);
    func_459960(this);
}

/**
 * @brief Look for an effect that is still in use.
 * @param self Effect manager.
 * @param has_leak Set when there is one.
 */
static inline void find_effect_leak(Battle243E90Object3* self, bool& has_leak)
{
    for (s32 pool = 0; pool < 5; pool++)
    {
        const Battle243E90Object4* slots = &self->slots[pool];
        s32* objects = self->unk64[pool]->unk00;

        for (s32 slot = 0; slot < slots->count; slot++)
        {
            if (objects[slot] != 0 && used((const u64*)slots->words->unk00, slot) && self->return_addresses[pool][slot] != 0)
            {
                has_leak = true;
                return;
            }
        }
    }
}

/**
 * @brief When effects are left at the end of a battle, list them with the address that created each until a button is pressed.
 * @param self Effect manager.
 */
void check_effect_leaks(Battle243E90Object3* self)
{
    char text[128];
    bool has_leak = false;
    find_effect_leak(self, has_leak);

    if (has_leak)
    {
        g_program_running = 0;
        g_display->set_output(true, false);
        g_display->set_clear_color(0, 0x10, 0x68, 0x48);
        s32 frame = 0;
        bool is_done;

        do
        {
            is_done = false;
            g_display->flip(frame, g_packet_queue);
            frame++;
            lib_packet_queue_sync(g_packet_queue, 0);
            lib_begin_frame_packet();
            D_1B6644->begin(0x20, 0x20);
            func_004D91E0(D_1B6644, 0x80808040, 0x10, 0x10);
            func_004D9590(D_1B6644, D_3E0E70);
            func_004D91E0(D_1B6644, 0x80404080, 0x16, 0x16);
            func_004D9590(D_1B6644, D_3E0E90);
            func_004D91E0(D_1B6644, 0x80808080, 0x12, 0x11);

            for (s32 pool = 0; pool < 5; pool++)
            {
                const Battle243E90Object4* slots = &self->slots[pool];
                s32* objects = self->unk64[pool]->unk00;

                for (s32 slot = 0; slot < slots->count; slot++)
                {
                    if (objects[slot] != 0 && used((const u64*)slots->words->unk00, slot))
                    {
                        s32 address = self->return_addresses[pool][slot];

                        if (address != 0)
                        {
                            sprintf(text, D_3E0EB0, pool, slot, address);
                            func_004D9590(D_1B6644, text);
                        }
                    }
                }
            }

            if (resident_pad_get_held(g_input_system, 0) & (PAD_CIRCLE | PAD_CROSS))
            {
                is_done = true;
            }

            FlushCache(0);
            resident_packet_submit(D_1B6644->packet, 0);
            lib_packet_queue_sync(g_packet_queue, 0);
            g_display->wait_for_field(frame);
        } while (!is_done);
    }

    g_program_running = 1;
}

/**
 * @brief Remove the effects of all pools.
 * @param self Effect manager.
 */
void battle_remove_all_effects(void* self)
{
    for (s32 i = 0; i < 5; i++)
    {
        battle_remove_pool_effects((Battle244290Object2*)self, i);
    }
}

struct Battle244290Object3
{
    u8 unk00[0x14];
};

struct Battle244290Object2
{
    Battle244290Object3 unk00[1];
};

struct Battle244290Object
{
    s32 unk00;
    u8 unk04[0x4];
    Battle244290Object4* unk08;
};

struct Battle244290Object4
{
    u64 unk00[1];
};

/**
 * @brief Remove every effect of a pool.
 * @param self Effect manager.
 * @param pool_index Pool, 0 to 4.
 */
void battle_remove_pool_effects(Battle244290Object2* self, s32 pool_index)
{
    Battle244290Object* pool = (Battle244290Object*)&self->unk00[pool_index];

    for (void* i = 0; (s32)i < pool->unk00; i = (u8*)i + 1)
    {
        if ((pool->unk08->unk00[(u32)i >> 6] >> ((s32)i & 0x3F)) & 1)
        {
            battle_remove_effect((Battle2440D0Object3*)self, pool_index, (s32)i);
        }
    }
}

/**
 * @brief Destroy the effect manager with the tables of its five pools.
 * @param self Effect manager, may be null.
 * @param delete_flag Above zero to free the memory as well.
 * @return The effect manager.
 */
void* destroy_effect_manager(BattleEffectManager* self, s16 delete_flag)
{
    if (self != 0)
    {
        s32 pool = 0;
        BattleEffectManager* manager = self;

        do
        {
            operator delete[](manager->unk64);
            manager->unk64 = 0;
            operator delete[](manager->unk78);
            manager->unk78 = 0;
            operator delete[](manager->return_addresses);
            pool++;
            manager->return_addresses = 0;
            manager = (BattleEffectManager*)((u8*)manager + 4);
        } while (pool < 5);

        func_00146F20(self, (void*)func_002443F0, 20, 5);

        if (delete_flag > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

/** @brief Free the bits. */
BattleGridBitset::~BattleGridBitset()
{
    if (!borrowed)
    {
        delete[] bits;
    }
}

struct Battle244460Set
{
    s32 count;
    s32 word_count;
    u64* words;
    u8 borrowed;
    u8 unk0d[0x7];

    /**
     * @brief Allocate cleared bits.
     * @param new_count Number of bits.
     */
    void allocate(s32 new_count)
    {
        if (!borrowed)
        {
            delete[] words;
        }

        count = new_count;
        word_count = (u32)(new_count + 0x3F) >> 6;
        words = new (52, D_3E08B8) u64[word_count];
        borrowed = 0;

        s32 cleared_count = word_count;

        for (s32 i = 0; i < cleared_count; i++)
        {
            words[i] = 0;
        }
    }
};

struct Battle244460Object
{
    Battle244460Set unk00[5];
    Battle244460Object2** unk64[5];
    s32* unk78[5];
    s32 unk8c;
    u8 unk90;
    u8 unk91;
    u8 records_caller;
    u8 unk93;
    s32* return_addresses[5];

    /** @brief Allocate the tables of all five pools. */
    void init()
    {
        Battle244460Set* set = this->unk00;

        for (s32 i = 0; i < 5; i++)
        {
            set->allocate(D_3DCFE8[i]);
            set++;
            // TODO: I guessed the byte offsets; indexing the arrays gives other registers.
            s32 offset = i * 4;
            u8* table = (u8*)this + offset + 0x64;
            *(Battle244460Object2***)table = new (55, D_3E0EE0) Battle244460Object2*[D_3DCFE8[i]];
            Battle244460Object2** object = *(Battle244460Object2***)table;
            s32 j = 0;

            if (j < D_3DCFE8[i])
            {
                do
                {
                    *object = 0;
                    j++;
                    object++;
                } while (j < D_3DCFE8[i]);
            }

            table = (u8*)((s32)this + offset);
            *(s32**)(table + 0x78) = new (63, D_3E0EE0) s32[D_3DCFE8[i]];
            *(s32**)(table + 0x94) = new (66, D_3E0EE0) s32[D_3DCFE8[i]];
            s32 k = 0;

            if (k < D_3DCFE8[i])
            {
                s32 address_offset = 0;
                s32** addresses = (s32**)(table + 0x94);

                do
                {
                    *(s32*)((u8*)*addresses + address_offset) = 0;
                    k++;
                    address_offset += 4;
                } while (k < D_3DCFE8[i]);
            }
        }

        this->unk8c = 0;
        this->unk90 = 1;
        this->unk91 = 0;
        this->records_caller = 1;
        FlushCache(0);
    }
};

/**
 * @brief Construct the effect manager with five empty pools.
 * @param self Effect manager.
 * @return The effect manager.
 */
void* construct_effect_manager(Battle244460Object* self)
{
    func_00146F90(self->unk00, (void*)construct_slot_mask, (void*)func_002443F0, sizeof(Battle244460Set), 5);

    self->init();
    return self;
}

struct Battle244680Object
{
    u8 unk00[0x8];
    s32 unk08;
    s8 unk0c;
    u8 unk0d[0x3];
    s32 unk10;
};

/**
 * @brief Construct a slot mask without storage.
 * @param self Slot mask.
 * @return The slot mask.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* construct_slot_mask(Battle244680Object* self)
{
    self->unk10 = (s32)D_15D3A0;
    self->unk08 = 0;
    self->unk0c = 0;
    return self;
}

struct Battle2446A0Object3
{
    u8 unk00[0x446C];
    Battle2446A0Object* unk446c;
};

struct Battle2446A0Object
{
    u8 unk00[0x96];
    s8 unk96;
    u8 unk97[0x1];
    s8 unk98;
    s8 unk99;
    u8 unk9a[0x4];
    s8 unk9e;
    u8 unk9f[0x1];
    s32 unka0;
    s32 unka4;
    s32 unka8;
    s32 unkac;
    s32 unkb0;
    s32 unkb4;
    s32 unkb8;
    u8 unkbc[0x1C];
    s32 unkd8;
    s32 unkdc;
    u8 unke0[0x1C];
    float unkfc;
    u8 unk100[0x1C];
    s32 unk11c;
    u8 unk120[0x8];
    s32 unk128;
};

/**
 * @brief Give the camera the renderer's extra full screen filter with its default colors, switched off.
 * @param self Camera.
 * @param renderer Renderer that owns the filter.
 * @param display Display the filter works on.
 * TODO: My guess is that the filter blurs or tints the picture during camera effects; I have not seen it in the game.
 */
void set_up_camera_filter(BattleCamera* self, Battle2446A0Object3* renderer, s32 display)
{
    Battle2446A0Object* filter = renderer->unk446c;
    ((LibClass1727E0*)filter)->func_004209C0(8, 8);
    filter->unk128 = display;
    filter->unk96 = 0;
    filter->unk99 = 0;
    filter->unkd8 = 0x3F4CCCCD;
    filter->unk11c = 0x3E3851EC;
    filter->unkb4 = 0x80C8406A;
    filter->unkb0 = 0x68806469;
    filter->unka0 = 0xBF333333;
    filter->unka4 = 0xBFF33333;
    filter->unka8 = 0x3F333333;
    filter->unkac = 0;
    filter->unk98 = 1;
    filter->unk9e = 1;
    filter->unkb8 = 0x808080;
    filter->unkdc = 0;
    filter->unkfc = -4.0f;
    g_renderer_extra_enabled = 0;
    self->hidden_actor_filter = (LibClass1727E0*)filter;
}
