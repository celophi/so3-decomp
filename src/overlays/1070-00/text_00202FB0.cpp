#include "include_asm.h"
#include "vu0.h"
#include "overlays/1070-00/text_00202FB0.h"
#include "overlays/1070-00/text_00284BF0.h"
#include "overlays/1067-00/character_resources.h"
#include "overlays/1067-00/field_sounds.h"

void func_001FCE00(void);

void func_002074B0(void* receiver, void* child);

void func_0020E850(void* receiver, void* child);

s32 func_0020AA00(void* object, s32 value, s32 flags, s32 parameter);

extern void* D_001B64E4;

void func_00265A70(void* owner, void* value, s32 enabled);

extern void* D_001B6620;
extern FieldContextRef* D_001B64B0;

void func_121E80(void* owner, void* object);

void func_00206880(void* object);

void func_002B3010(void* context, u32 value);

void func_002C84A0(void* object);

void func_4F0EF0(void);

/** Partial receiver with an optional child pointer at offset 0x300. */
struct FieldOptionalChild300
{
    u8 unk00[0x88];
    s32 unk88;
    u8 unk8c[0x274];
    void* unk300;
};

/** Partial receiver with a child pointer at 0x80 and word at 0x88. */
struct FieldOptionalChild80
{
    u8 unk00[0x80];
    void* unk80;
    u32 unk84;
    s32 unk88;
};

/** Partial list element with a word key at offset 0x54. */
typedef struct FieldKeyListElement54
{
    FieldFlagListElement base;
    u8 unk50[4];
    u32 unk54;
} FieldKeyListElement54;

/** Partial list element with a word key at offset 0x270. */
typedef struct FieldKeyListElement270
{
    FieldFlagListElement base;
    u8 unk50[0x220];
    u32 unk270;
} FieldKeyListElement270;

/** Partial receiver with three independently observed scalar float fields. */
typedef struct FieldFloatPredicate180
{
    u8 unk00[0x180];
    float unk180;
    float unk184;
    float unk188;
} FieldFloatPredicate180;

static inline FieldStateListElement3C* find_state_element(FieldContext34* object, s32 key);

/**
 * @brief Find the first element whose signed key matches the supplied key.
 * @param object Receiver containing the circular list.
 * @param key Signed key to find.
 * @return The matching element, or null at the sentinel.
 */
static inline FieldStateListElement3C* find_state_element(FieldContext34* object, s32 key)
{
    FieldResourceListNode* node = &object->unk14;

    for (;;)
    {
        node = node->next;

        if (&object->unk14 == node)
        {
            break;
        }

        if (key == ((FieldStateListElement3C*)node)->unk3c)
        {
            return (FieldStateListElement3C*)node;
        }
    }

    return 0;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_00202FB0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_00203070);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_002030C0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_00203110);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_00203180);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_002033C0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_00203450);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_002034D0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", __dt__18FieldTreasureChestFv);

void func_00203690(void* object)
{
    func_4D7EB0(object);
    func_121E80(D_001B6620, object);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_002036C0);

void func_00203750(void)
{
    func_001FCE00();
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_00203770);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_00203810);

/**
 * @brief Run the shared update when either receiver flag is set.
 * @param object Receiver with the two flags at offset 0x590.
 */
void func_00203850(FieldBytePairOwner* object)
{
    u8 flags = object->unk590_0 | object->unk590_1;

    if (flags == 0) {
        func_002C84A0(object);
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_00203890);

s32 func_00203900(void* object)
{
    return 0;
}

s32 func_00203910(void* arg1, void* arg2, void* arg3, void* arg4, void* arg5, void* arg6, s32* output)
{
    *output = 0;
    return 0;
}

/**
 * @brief Clear bit six of the receiver's flag word at offset 0x204.
 * @param object Receiver whose flag is cleared.
 */
void func_00203920(FieldWordFlags204* object)
{
    object->unk204 &= ~0x40;
}

void func_00203940(void* object)
{
}

bool func_00203950(const void* object)
{
    const FieldFloatPredicate180* state = (const FieldFloatPredicate180*)object;
    return state->unk180 != 0.0f || state->unk184 != 0.0f || state->unk188 != 0.0f;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_002039C0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_002039D0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_002039E0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_002039F0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_00203A00);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_00203B90);

bool func_00203BE0(const FieldByteFlags81* object)
{
    return object->unk81_0 != 0;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_00203BF0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_00203CA0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_00203DD0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_00204120);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", __dt__20FieldTransformMotionFv);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_00204230);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", __dt__22FieldCameraMotionTrackFv);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_00204300);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_002043B0);

s32 func_00204470(void* object)
{
    return 2;
}

void func_00204480(FieldRecordQueue* object)
{
    if (object->unk1c != 0)
    {
        for (s32 index = 0; index < object->unk24; index++)
        {
            FieldRecord1C* record = &object->unk1c[index];
            record->unk0c = -1;
            record->unk04 = 0;
            record->unk10 = 0;
            record->unk16_0 = 0;
            record->unk16_1 = 1;
            record->unk08_0 = 0;
            record->unk16_2 = 0;
            record->unk14 = 0;
            record->unk15 = 0;
        }
    }

    object->unk20 = 0;
    object->unk33 = 0;
    object->unk31 = 0;
    object->unk32 = 0;
}

void func_00204550(void* object)
{
    func_4D7EB0(object);
    func_121E80(D_001B6620, object);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_00204580);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_00204870);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_00204AD0);

/**
 * @brief Initialize the receiver and update its shared context value.
 * @param object Receiver containing the value at offset 0x3C.
 */
void func_00205090(void* object)
{
    func_00206880(object);
    func_002B3010(D_001B64B0->context->unk2c, *(u32*)((u8*)object + 0x3C));
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_002050D0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_00205260);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_00205410);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_00205480);

FieldRecord1C* func_00205620(FieldRecord1C* record)
{
    record->unk0c = -1;
    record->unk04 = 0;
    record->unk10 = 0;
    record->unk16_0 = 0;
    record->unk16_1 = 1;
    record->unk08_0 = 0;
    record->unk16_2 = 0;
    record->unk14 = 0;
    record->unk15 = 0;
    return record;
}

/**
 * @brief Release the requests of every loader in the manager's list.
 */
void FieldLoaderManager::release_all_requests()
{
    FieldListLinks* node = reinterpret_cast<FieldListLinks*>(&sentinel);

    for (;;)
    {
        node = node->next;

        if (!node || reinterpret_cast<FieldListLinks*>(&sentinel) == node)
        {
            break;
        }

        static_cast<FieldRangeLoader*>(node)->release_requests();
    }
}

/** @brief Update the loaders, then run and drop the completion callback once every loader has finished. */
void FieldLoaderManager::update()
{
    update_nodes();

    if (finished_callback != 0)
    {
        bool finished = true;
        FieldListLinks* node = reinterpret_cast<FieldListLinks*>(&sentinel);

        for (;;)
        {
            node = node->next;

            if (reinterpret_cast<FieldListLinks*>(&sentinel) == node)
            {
                break;
            }

            if (static_cast<FieldRangeLoader*>(node)->request_state < 5)
            {
                finished = false;
            }
        }

        if (finished)
        {
            finished_callback->on_notify(0);
            finished_callback = 0;
        }
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_002057A0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_00205840);

u8 func_002058A0(FieldContext34* object, s32 key)
{
    FieldStateListElement3C* found = find_state_element(object, key);

    if (found == 0)
    {
        return 0xFE;
    }

    return found->unk15;
}

FieldStateListElement3C* func_002058F0(FieldContext34* object, s32 key, s32 unused)
{
    return find_state_element(object, key);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", __dt__28FieldHeapSceneResourceLoaderFv);

s32 func_002059A0(void* object)
{
    return 3;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_002059B0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", __dt__16FieldRangeLoaderFv);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_00205B10);

s32 func_00205BD0(void* object)
{
    return 3;
}

void func_00205BE0(void* object)
{
    func_4D7EB0(object);
    func_121E80(D_001B6620, object);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_00205C10);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_00205E50);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_00205F20);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_00206030);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_002064D0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_00206760);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_00206880);

void FieldClass16C970::func_slot0c(void* arg)
{
    unk34_0 = 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", __dt__16FieldClass16C940Fv);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_002069A0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_00206A80);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_00206A90);

void* func_00206AA0(void* object)
{
    return (u8*)object + 0x120;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", __dt__18FieldTransformListFv);

/**
 * @brief Copy the shared vector, set the receiver's float limit, and update it.
 * @param object Receiver whose vector and limit fields are updated.
 */
void func_00206B70(void* object)
{
    unsigned __int128* vector = (unsigned __int128*)((u8*)D_001B64B0->context->unk14 + 0x250);
    *(unsigned __int128*)((u8*)object + 0x120) = *vector;
    *(float*)((u8*)object + 0x12C) = 100000.0f;
    func_4F0EF0();
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_00206BB0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_00206BC0);

void func_00206BD0(void* object)
{
}

void func_00206BE0(void* object)
{
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_00206BF0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_00206C10);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_00206CA0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_00206D10);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_00206DC0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_00206EA0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_00206FC0);

/**
 * @brief Preserve the prior state, select state three, and update the adjacent flags.
 * @param object Receiver whose state and flags are updated.
 * @param value Value whose low byte is stored at offset 0x323.
 */
void func_00207020(FieldStateBytes321* object, u32 value)
{
    object->unk322 = object->unk321;
    object->unk321 = 3;
    object->unk324_0 = 0;
    object->unk323 = value;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_00207050);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_002071F0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_00207310);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_002074B0);

/** Store a supplied word unless it is the sentinel, then update the child. */
void func_002075F0(void* object, s32 value)
{
    FieldOptionalChild300* state = (FieldOptionalChild300*)object;

    if (value != -1)
    {
        state->unk88 = value;
    }

    if (state->unk300 != 0)
    {
        func_002074B0(object, state->unk300);
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_00207630);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_00207830);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_00207A60);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_00207AE0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_00207CC0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_00207D10);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_00207DB0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_00207E10);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_00207EE0);

void func_00207FE0(FieldFlagElement6D* object)
{
    object->base.unk4c_2 = 0;
    object->base.unk24 = -3;
    object->unk6d_1 = 0;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_00208020);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_00208170);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_00208200);

void func_002082E0(FieldFlagElement69* object)
{
    object->base.unk4c_2 = 0;
    object->base.unk24 = -3;
    object->unk69_1 = 0;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_00208320);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_002083B0);

void func_002085D0(FieldFlagVectorElement* object, u32 value14,
    const unsigned __int128* value280, const unsigned __int128* value290,
    u32 value18, s32 value28, s32 value2c, s32 value30)
{
    object->base.unk28 = value28;
    object->base.unk2c = value2c;
    object->base.unk30 = value30;
    object->base.unk14 = value14;
    object->base.unk18 = value18;
    object->unk280 = *value280;
    object->unk290 = *value290;
}

/**
 * @brief Place the sound object's transform and store its operand words.
 * @param value14 Word stored at offset 0x14.
 * @param position Position passed to the embedded transform.
 * @param value18 Word stored at offset 0x18.
 * @param value28 Word stored at offset 0x28.
 * @param value2c Word stored at offset 0x2C.
 * @param value30 Word stored at offset 0x30.
 */
void FieldPlacedSound::place_sound(u32 value14, const FieldVec4A* position, u32 value18, u32 value28, u32 value2c, u32 value30)
{
    transform.set_translation_vector(reinterpret_cast<const LibVector4*>(position));
    volume = value28;
    play_low = value2c;
    play_value = value30;
    id = value14;
    sound = value18;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_00208690);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_002087F0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_00208870);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_00208B70);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_00208D10);

void func_00208E70(FieldFlagListElement* object, u32 value14, u32 value18,
    s32 value28, s32 value34, s32 value2c, s32 value30)
{
    object->unk14 = value14;
    object->unk18 = value18;
    object->unk28 = value28;
    object->unk34 = value34;
    object->unk2c = value2c;
    object->unk30 = value30;
}

/** @brief Resume every suspended sound. */
void FieldSoundList::resume_sounds()
{
    FieldListLinks* node = reinterpret_cast<FieldListLinks*>(&sentinel);

    for (;;)
    {
        node = node->next;

        if (reinterpret_cast<FieldListLinks*>(&sentinel) == node)
        {
            break;
        }

        static_cast<FieldSound*>(node)->resume();
    }
}

void func_00208EF0(FieldFlagListElement* object)
{
    object->unk4c_2 = 0;
    object->unk24 = -3;
}

void func_00208F20(FieldContext58* object)
{
    FieldResourceListNode* node = &object->unk14;

    for (;;)
    {
        node = node->next;

        if (&object->unk14 == node)
        {
            break;
        }

        ((FieldFlagListElement*)node)->unk4c_2 = 1;
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_00208F60);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_00208FC0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_002090B0);

s32 func_002091E0(FieldContext58* object)
{
    FieldResourceListNode* node = &object->unk14;

    for (;;)
    {
        node = node->next;

        if (&object->unk14 == node)
        {
            break;
        }

        s32 nonnegative = ((FieldFlagListElement*)node)->unk24 > -1;

        if (nonnegative)
        {
            return 1;
        }
    }

    return 0;
}

void func_00209230(FieldContext58* object, u32 key)
{
    enum
    {
        FIELD_LIST_FLAG_1 = 0x2,
        FIELD_LIST_FLAG_3 = 0x8
    };
    FieldResourceListNode* node = &object->unk14;

    for (;;)
    {
        node = node->next;

        if (&object->unk14 == node)
        {
            break;
        }

        FieldFlagListElement* element = (FieldFlagListElement*)node;

        if (element->unk1c & FIELD_LIST_FLAG_1)
        {
            if (key == ((FieldKeyListElement54*)element)->unk54)
            {
                element->unk4c_0 = 1;
            }
        }
        else if (element->unk1c & FIELD_LIST_FLAG_3)
        {
            if (key == ((FieldKeyListElement270*)element)->unk270)
            {
                element->unk4c_0 = 1;
            }
        }
    }
}

void func_002092C0(FieldContext58* object)
{
    FieldResourceListNode* node = &object->unk14;

    for (;;)
    {
        node = node->next;

        if (&object->unk14 == node)
        {
            break;
        }

        ((FieldFlagListElement*)node)->unk4c_0 = 1;
    }
}

/**
 * @brief Test the state byte of the receiver's attached object.
 * @param object Field-context object to inspect.
 * @return One when the attachment exists and its byte at +0x15 is 5.
 */
s32 func_00209300(ResidentContextSounds* object)
{
    ResidentContextAttachment* attachment = object->music_loader;

    if (attachment == 0)
    {
        return 0;
    }

    if (attachment->unk15 == 5)
    {
        return 1;
    }

    return 0;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_00209330);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_002093C0);

FieldRecord18* func_002096A0(FieldRecord18* record)
{
    record->unk0c = -1;
    record->unk04 = 0;
    record->unk10 = 0;
    record->unk16_0 = 0;
    record->unk16_1 = 1;
    record->unk08_0 = 0;
    record->unk16_2 = 0;
    record->unk14 = 0;
    record->unk15 = 0;
    return record;
}

void func_00209720(FieldRecordQueue18* object)
{
    if (object->unk1c != 0)
    {
        for (s32 index = 0; index < object->unk24; index++)
        {
            FieldRecord18* record = &object->unk1c[index];
            record->unk0c = -1;
            record->unk04 = 0;
            record->unk10 = 0;
            record->unk16_0 = 0;
            record->unk16_1 = 1;
            record->unk08_0 = 0;
            record->unk16_2 = 0;
            record->unk14 = 0;
            record->unk15 = 0;
        }
    }

    object->unk20 = 0;
    object->unk33 = 0;
    object->unk31 = 0;
    object->unk32 = 0;
}

void func_002097F0(FieldContext58* object, void* value, s32 unused)
{
    object->unk1d0 = object->unk1cc;
    object->unk1cc = value;
    object->unk1ec = 1;
}

s32 func_00209810(const FieldContext58* object, s8 index)
{
    const FieldContext58Entry* entry = &object->unkb0[index];

    if (entry->unk16_2 != 0)
    {
        return 1;
    }

    if (entry->unk16_0 != 0)
    {
        return 2;
    }

    return 0;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_00209860);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_00209B60);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_00209CA0);

FieldFlagListElement* func_00209E40(FieldContext58* object, u32 key)
{
    FieldResourceListNode* node = &object->unk14;

    for (;;)
    {
        node = node->next;

        if (node == 0 || &object->unk14 == node)
        {
            break;
        }

        if (key == ((FieldFlagListElement*)node)->unk14)
        {
            return (FieldFlagListElement*)node;
        }
    }

    return 0;
}

/** @brief Resume every sound, reading each link before the call. */
void FieldSoundList::restart_sounds()
{
    FieldListLinks* node = reinterpret_cast<FieldListLinks*>(&sentinel)->next;

    for (;;)
    {
        FieldListLinks* current = node;

        if (current == 0)
        {
            break;
        }

        if (reinterpret_cast<FieldListLinks*>(&sentinel) == current)
        {
            break;
        }

        node = node->next;
        static_cast<FieldSound*>(current)->resume();
    }
}

/** @brief Stop every sound, or suspend the ones that ask to be kept, reading each link before the call. */
void FieldSoundList::stop_or_suspend_sounds()
{
    FieldListLinks* node = reinterpret_cast<FieldListLinks*>(&sentinel)->next;

    for (;;)
    {
        FieldListLinks* current = node;

        if (current == 0)
        {
            break;
        }

        if (reinterpret_cast<FieldListLinks*>(&sentinel) == current)
        {
            break;
        }

        node = node->next;
        static_cast<FieldSound*>(current)->stop_or_suspend();
    }
}

void func_00209F50(FieldFlagListElement* object)
{
    if (object->unk4c_4 == 0)
    {
        object->unk4c_0 = 1;
    }
    else
    {
        object->unk4c_2 = 1;
    }
}

void func_00209FA0(FieldContext58* object, u32 key, u32 value38, u32 value44, u32 value3c, u32 value40)
{
    FieldResourceListNode* node = &object->unk14;

    for (;;)
    {
        node = node->next;

        if (&object->unk14 == node)
        {
            break;
        }

        FieldFlagListElement* element = (FieldFlagListElement*)node;

        if (key == element->unk14)
        {
            element->unk38 = value38;
            element->unk44 = value44;
            element->unk3c = value3c;
            element->unk40 = value40;
            element->unk4c_1 = 1;
            element->unk48 = 5;
            break;
        }
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_0020A000);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_0020A050);

/**
 * @brief Give the object the next order after the last listed object with the same key, then append it.
 * @param object Object to append.
 * @param kind List kind, or DEFAULT_NODE_KIND to use the node's virtual kind.
 */
void FieldSoundList::append_node(void* object, s32 kind)
{
    FieldSound* added = static_cast<FieldSound*>(object);
    float last = -1.0f;
    FieldListLinks* node = reinterpret_cast<FieldListLinks*>(&sentinel);

    for (;;)
    {
        node = node->next;

        if (reinterpret_cast<FieldListLinks*>(&sentinel) == node)
        {
            break;
        }

        FieldSound* sound = static_cast<FieldSound*>(node);

        if (sound->sound == added->sound && sound->handle <= -1 && !(sound->delay <= last))
        {
            last = sound->delay;
        }
    }

    if (last != -1.0f)
    {
        added->delay = last + 1.0f;
    }

    LibUpdateList::append_node(object, kind);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_0020A170);

s32 func_0020A9D0(const FieldSource1BC* object, s32 value)
{
    return func_0020AA00((void*)object, object->unk1bc, 0, value);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_0020AA00);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_0020ABF0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_0020AD50);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_0020AEF0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_0020AFF0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_0020B120);

void func_0020B1A0(FieldInitializedListElement* object)
{
    object->unk50 = &object->unk60;
    object->base.unk4c_2 = 0;
    object->base.unk24 = -3;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_0020B1D0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_0020B2E0);

s32 func_0020B400(void* object)
{
    return 2;
}

void func_0020B410(void* object)
{
    if (object != 0)
    {
        ((FieldUnaryCallback*)object)->callback(1);
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_0020B440);

void func_0020B680(FieldRecordQueue18* object)
{
    advance_record_queue(object);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_0020B750);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_0020B860);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_0020BD00);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_0020BF90);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_0020C0B0);

void func_0020C120(FieldRecordQueue18* object)
{
    object->unk34.bits.bit0 = 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_0020C140);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_0020C2E0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_0020C3C0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_0020C3D0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_0020C3E0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_0020C3F0);

s32 func_0020C480(void* object)
{
    return 2;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_0020C490);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_0020C760);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_0020C7F0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_0020C930);

void* func_0020CBC0(const FieldContext08Target* object)
{
    return object->unk7c;
}

FieldContext08Target* func_0020CBD0(const FieldContext08* object)
{
    return object->unkdc;
}

FieldContext08* func_0020CBE0(const FieldContextRef* ref)
{
    return ref->context->unk08;
}

void func_0020CBF0(FieldVectorProduct560* object, const unsigned __int128* source)
{
    object->unk560 = *source;
    vu0_multiply_xyzw(&object->unk580, &object->unk560, &object->unk570);
}

u16 func_0020CC20(const FieldObjectFlags* object)
{
    return object->unk6e;
}

void func_0020CC30(FieldVector* out, const FieldVector* left, const FieldVector* right)
{
    vu0_multiply_xyzw(out, left, right);
}

void func_0020CC50(unsigned __int128* out, const unsigned __int128* source)
{
    *out = *source;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_0020CC60);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_0020CCB0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_0020CD40);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_0020CE90);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_0020CF70);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_0020D0F0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_0020D240);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_0020D390);

void func_0020D3E0(void* unused, void* value)
{
    if (D_001B64E4 != 0)
    {
        func_00265A70(D_001B64E4, value, 1);
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_0020D410);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_0020D670);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_0020D760);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_0020D7B0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_0020D810);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_0020DAE0);

void func_0020DC30(void* object, FieldBytePair* pair, s8 first, s8 second)
{
    if (pair != 0)
    {
        pair->unk08 = first;
        pair->unk09 = second;
    }
}

void func_0020DC50(FieldBytePairOwner* object)
{
    object->unk590_0 = 1;
    object->unk590_1 = 1;
    object->unk58d = 4;
    object->unk570 = 40.0f;
    FieldBytePair* pair = object->unk448;

    if (pair != 0)
    {
        pair->unk08 = 0;
        pair->unk09 = 0;
    }

    func_0020D240(object);
    func_0020D810(object, 70.0f);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_0020DCE0);

/**
 * @brief Test two nonzero words and the cleared bit-five flag at offset 0x8C.
 * @param object Receiver to inspect.
 * @return One when both words are nonzero and the flag is clear, otherwise zero.
 */
s32 func_0020DDA0(const FieldWordFlags8C* object)
{
    if (object->unk80 == 0 || object->unk448 == 0 || object->unk8c_5 != 0)
    {
        return 0;
    }

    return 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_0020DDF0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_0020E600);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_0020E850);

/** Store a non-sentinel word and update the receiver's optional child. */
void func_0020EA40(void* object, s32 value)
{
    FieldOptionalChild80* state = (FieldOptionalChild80*)object;

    if (value != -1)
    {
        state->unk88 = value;
    }

    if (state->unk80 != 0)
    {
        func_0020E850(object, state->unk80);
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_0020EA80);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_0020EB10);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_0020EE70);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_0020EF10);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_0020F180);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_0020F380);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", __ct__15FieldNamedActorFv);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_0020F5A0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_0020F600);

/**
 * @brief Conditionally set flag bit five according to whether the supplied value is zero.
 * @param object Receiver whose flag byte is updated.
 * @param value Zero to set the flag, or a nonzero value to clear it.
 * @param update Nonzero to update the flag, or zero to preserve it.
 */
void func_0020F6D0(FieldByteFlags8C* object, u32 value, u32 update)
{
    if (update != 0)
    {
        object->unk8c_5 = !value;
    }
}

/**
 * @brief Copy an aligned 16-byte value when the source is present.
 * @param object Receiver containing the aligned destination value.
 * @param source Aligned value to copy, or null to preserve the destination.
 */
void func_0020F710(FieldAlignedValue20* object, const unsigned __int128* source)
{
    if (source != 0)
    {
        object->unk20 = *source;
    }
}

/**
 * @brief Set bit one of the pointed-to receiver's flag byte at offset 0x2C.
 * @param object Owner of the receiver whose flag is set.
 */
void func_0020F730(FieldFlags2COwner* object)
{
    object->unk04->unk2c_1 = 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_0020F750);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_0020F840);

/**
 * @brief Set bit zero of the pointed-to receiver's flag byte at offset 0x7AF.
 * @param object Owner of the receiver whose flag is set.
 */
void func_0020FAC0(FieldFlags7AFOwner* object)
{
    object->unk04->unk7af_0 = 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_0020FAE0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_0020FBF0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_0020FCF0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_0020FE70);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_0020FF40);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_0020FFE0);
