#ifndef SO3_OVERLAYS_3253_00_BATTLE_DEBUG_H
#define SO3_OVERLAYS_3253_00_BATTLE_DEBUG_H

#include "types.h"
#include "overlays/3454-00/battle_data.h"
#include "overlays/lib/counted_list.h"
#include "overlays/lib/render_channels.h"
#include "overlays/lib/transitions.h"
#include "sdk/main/libc_0013CA60.h"
#include "sdk/main/libc_guess_0013A4C0.h"

/**
 * @brief Allocate an object, recording where the allocation was made.
 * @param size Size in bytes.
 * @param line Source line of the allocation.
 * @param file Source file name.
 * @return The block, or null when the heap is full.
 */
void* operator new(u32 size, s32 line, const char* file);

/**
 * @brief Allocate an array, recording where the allocation was made.
 * @param size Size in bytes.
 * @param line Source line of the allocation.
 * @param file Source file name.
 * @return The block, or null when the heap is full.
 */
void* operator new[](u32 size, s32 line, const char* file);

/**
 * @brief Report an error with the source position it was found at.
 * @param line Source line of the report.
 * @param file Source file name.
 * @param code Error code.
 * @param value0 First extra value.
 * @param value1 Second extra value.
 * @param value2 Third extra value.
 * @param value3 Fourth extra value.
 */
void func_115C20(s32 line, const char* file, s32 code, s32 value0, s32 value1, s32 value2, s32 value3);

/**
 * @brief Stop and show the last reported error.
 * @param display Display to show it on.
 */
void func_001158F0(LibDisplay* display);

/**
 * @brief Move the text printer to a screen position and start a new text packet.
 * @param text Text printer.
 * @param x Left margin in screen pixels.
 * @param y Top line in screen pixels.
 */
void func_004D9980(LibScreenText* text, u16 x, u16 y);

/**
 * @brief Print a string at the cursor.
 * @param text Text printer.
 * @param string String to print.
 */
void func_004D9590(LibScreenText* text, const char* string);

/**
 * @brief Set the color and the letter size of the text printer.
 * @param text Text printer.
 * @param color Text color.
 * @param width Letter width.
 * @param height Letter height.
 */
void func_004D91E0(LibScreenText* text, u32 color, s32 width, s32 height);

extern LibScreenText* D_1B6644;

extern const char D_3DF5C8[];
extern const char D_3DF840[];
extern const char D_3DF978[];
extern const char D_3DFA28[];
extern const char D_3DFA50[];
extern const char D_3DFB00[];
extern const char D_3DFB10[];
extern const char D_3DFB20[];
extern const char D_3E1030[];
extern const char D_3E0710[];
extern const char D_3E0770[];
extern const char D_3E0788[];
extern const char D_3E07E0[];
extern const char D_3E0870[];
extern const char D_3E0890[];
extern const char D_3E08A8[];
extern const char D_3E08B8[];
extern const char D_3E0AC8[];
extern const char D_3E0B80[];
extern const char D_3E0BB8[];
extern const char D_3E0D10[];
extern const char D_3E0E20[];
extern const char D_3E0E40[];
extern const char D_3E0E58[];
extern const char D_3E0F00[];
extern const char D_3E1120[];
extern const char D_3E1138[];
extern const char D_3E11A0[];
extern const char D_3E11C0[];
extern const char D_3E11D0[];
extern const char D_3E11F0[];
extern const char D_3E1200[];
extern const char D_3E1220[];
extern const char D_3E1248[];
extern const char D_3E1258[];
extern const char D_3E1288[];
extern const char D_3E12B8[];
extern const char D_3E1400[];
extern const char D_3E1410[];
extern const char D_3E1448[];
extern const char D_3E1470[];
extern const char D_3E14B0[];
extern const char D_3E14D0[];
extern const char D_3E14F0[];
extern const char D_3E1530[];
extern const char D_3E1550[];
extern const char D_3E1570[];
extern const char D_3E15C0[];
extern const char D_3E15E0[];
extern const char D_3E1658[];
extern const char D_3E1730[];
extern const char D_3E1750[];
extern const char D_3E1770[];
extern const char D_3E1790[];
extern const char D_3E17B0[];
extern const char D_3E17D0[];
extern const char D_3E17F0[];
extern const char D_3E1900[];
extern const char D_3E1B20[];
extern const char D_3E1B48[];
extern const char D_3E1BC0[];
extern const char D_3E1BE0[];
extern const char D_3E1C20[];
extern const char D_3E1F60[];
extern const char D_3E1F80[];
extern const char D_3E1FC0[];
extern const char D_3E1FE0[];
extern const char D_3E2030[];
extern const char D_3E20C0[];
extern const char D_3E20E0[];
extern const char D_3E2100[];
extern const char D_3E2170[];
extern const char D_3E2190[];
extern const char D_3E21B0[];
extern const char D_3E21D0[];
extern const char D_3E21F0[];
extern const char D_3E22C0[];
extern const char D_3E22E0[];
extern const char D_3E2320[];
extern const char D_3E2330[];
extern const char D_3E2370[];
extern const char D_3E23C0[];
extern const char D_3E23D0[];
extern const char D_3E23F0[];
extern const char D_3E2430[];
extern const char D_3E2450[];
extern const char D_3E2490[];
extern const char D_3E24B0[];
extern const char D_3E24D0[];
extern const char D_3E24F0[];
extern const char D_3E2510[];
extern const char D_3E2530[];
extern const char D_3E2550[];
extern const char D_3E2570[];
extern const char D_3E2590[];
extern const char D_3E25B0[];
extern const char D_3E25D0[];
extern const char D_3E25F0[];
extern const char D_3E2610[];
extern const char D_3E2628[];
extern const char D_3E2660[];
extern const char D_3E2718[];
extern const char D_3E2730[];
extern const char D_3E2750[];
extern const char D_3E27C0[];
extern const char D_3E2840[];
extern const char D_3E2850[];
extern const char D_3E2870[];
extern const char D_3E2918[];
extern const char D_3E2930[];
extern const char D_3E2950[];
extern const char D_3E2970[];
extern const char D_3E2990[];
extern const char D_3E29C8[];
extern const char D_3E29E0[];
extern const char D_3E2A00[];
extern const char D_3E2A58[];
extern const char D_3E2A70[];
extern const char D_3E2A90[];
extern const char D_3E2AB0[];
extern const char D_3E2AD0[];
extern const char D_3E2B00[];
extern const char D_3E2B20[];
extern const char D_3E2B60[];
extern const char D_3E2B80[];
extern const char D_3E2BE0[];
extern const char D_3E2BF0[];
extern const char D_3E2C10[];
extern const char D_3E2C30[];
extern const char D_3E2C98[];
extern const char D_3E2CB0[];
extern const char D_3E2CD0[];
extern const char D_3E2DE8[];
extern const char D_3E2E00[];
extern const char D_3E2E20[];
extern const char D_3E2E40[];
extern const char D_3E2E60[];
extern const char D_3E2E80[];
extern const char D_3E2EA0[];
extern const char D_3E2F20[];
extern const char D_3E2F30[];
extern const char D_3E2F80[];
extern const char D_3E2FB0[];
extern const char D_3E2FF0[];
extern const char D_3E3010[];
extern const char D_3E3030[];
extern const char D_3E3050[];
extern const char D_3E3070[];
extern const char D_3E30D8[];
extern const char D_3E30F0[];
extern const char D_3E3168[];
extern const char D_3E3180[];
extern const char D_3E31C0[];
extern const char D_3E31E0[];
extern const char D_3E3240[];
extern const char D_3E3250[];
extern const char D_3E3290[];
extern const char D_3E32B0[];
extern const char D_3E32E8[];
extern const char D_3E3300[];
extern const char D_3E3350[];
extern const char D_3E33A0[];
extern const char D_3E33B0[];
extern const char D_3E33D0[];
extern const char D_3E3418[];
extern const char D_3E3430[];
extern const char D_3E34C8[];
extern const char D_3E34E0[];
extern const char D_3E3500[];
extern const char D_3E3558[];
extern const char D_3E3570[];
extern const char D_3E3588[];
extern const char D_3E35C0[];
extern const char D_3E35E0[];
extern const char D_3E3610[];
extern const char D_3E3650[];
extern const char D_3E3660[];
extern const char D_3E3670[];
extern const char D_3E3698[];
extern const char D_3E36A8[];
extern const char D_3E36B8[];
extern const char D_3E36D0[];
extern const char D_3E3710[];
extern const char D_3E3730[];
extern const char D_3E3750[];
extern const char D_3E3790[];
extern const char D_3E37B0[];
extern const char D_3E37F0[];
extern const char D_3E3830[];
extern const char D_3E3840[];
extern const char D_3E3880[];
extern const char D_3E38A0[];
extern const char D_3E3910[];
extern const char D_3E3930[];
extern const char D_3E3950[];
extern const char D_3E3970[];
extern const char D_3E3990[];
extern const char D_3E39B0[];
extern const char D_3E39D0[];
extern const char D_3E39F0[];
extern const char D_3E3A10[];
extern const char D_3E3A30[];
extern const char D_3E3A50[];
extern const char D_3E3A88[];
extern const char D_3E3AA0[];
extern const char D_3E3B80[];
extern const char D_3E3BA0[];
extern const char D_3E3BC0[];
extern const char D_3E3BE0[];
extern const char D_3E3C00[];
extern const char D_3E3C40[];
extern const char D_3E3C60[];
extern const char D_3E3C80[];
extern const char D_3E3CA0[];
extern const char D_3E3CC0[];
extern const char D_3E3CE0[];
extern const char D_3E3CF8[];
extern const char D_3E3D10[];
extern const char D_3E3D30[];
extern const char D_3E3D70[];
extern const char D_3E3D90[];
extern const char D_3E3DB0[];
extern const char D_3E3DD0[];
extern const char D_3E3DF0[];
extern const char D_3E3E30[];
extern const char D_3E3E40[];
extern const char D_3E3E70[];
extern const char D_3E3ED0[];
extern const char D_3E3EF0[];
extern const char D_3E3F10[];
extern const char D_3E3F50[];
extern const char D_3E3F70[];
extern const char D_3E3FE0[];
extern const char D_3E4000[];
extern const char D_3E4020[];
extern const char D_3E4040[];
extern const char D_3E4060[];
extern const char D_3E4080[];
extern const char D_3E40A0[];
extern const char D_3E4130[];
extern const char D_3E4140[];
extern const char D_3E4160[];
extern const char D_3E4180[];
extern const char D_3E41A0[];
extern const char D_3E41C0[];
extern const char D_3E41D0[];
extern const char D_3E4230[];
extern const char D_3E4250[];
extern const char D_3E4270[];
extern const char D_3E42A8[];
extern const char D_3E42C0[];
extern const char D_3E42E0[];
extern const char D_3E4310[];
extern const char D_3E4330[];
extern const char D_3E4370[];
extern const char D_3E4390[];
extern const char D_3E43B0[];
extern const char D_3E4430[];
extern const char D_3E4440[];
extern const char D_3E4478[];
extern const char D_3E4490[];
extern const char D_3E44C8[];
extern const char D_3E44E0[];
extern const char D_3E4520[];
extern const char D_3E4578[];
extern const char D_3E4590[];
extern const char D_3E45B0[];
extern const char D_3E45C8[];
extern const char D_3E45E0[];
extern const char D_3E46E0[];
extern const char D_3E4700[];
extern const char D_3E4720[];
extern const char D_3E4730[];
extern const char D_3E4750[];
extern const char D_3E4788[];
extern const char D_3E47A0[];
extern const char D_3E47D0[];
extern const char D_3E47F0[];
extern const char D_3E4810[];
extern const char D_3E4850[];
extern const char D_3E4870[];
extern const char D_3E4890[];
extern const char D_3E4908[];
extern const char D_3E4920[];
extern const char D_3E4960[];
extern const char D_3E4980[];
extern const char D_3E49A0[];
extern const char D_3E49C0[];
extern const char D_3E49E0[];
extern const char D_3E4A00[];
extern const char D_3E4A20[];
extern const char D_3E4A90[];
extern const char D_3E4AB0[];
extern const char D_3E4BC0[];
extern const char D_3E70C0[];
extern const char D_3E7120[];
extern const char D_3E7150[];
extern const char D_3E71B0[];
extern const char D_3E71C0[];
extern const char D_3E71E0[];
extern const char D_3E7220[];
extern const char D_3E7270[];
extern const char D_3E72B0[];
extern const char D_3E7380[];
extern const char D_3E7390[];
extern const char D_3E73E0[];
extern const char D_3E73F8[];
extern const char D_3E7440[];
extern const char D_3E7488[];
extern const char D_3E74A0[];
extern const char D_3E7548[];
extern const char D_3E7588[];
extern const char D_3E7598[];
extern const char D_3E75B0[];
extern const char D_3E75C0[];
extern const char D_3E75D8[];
extern const char D_3E7670[];
extern const char D_3E7680[];
extern const char D_3E7690[];
extern const char D_3E7708[];
extern const char D_3E7748[];
extern const char D_3E7758[];
extern const char D_3E7770[];
extern const char D_3E77B0[];
extern const char D_3E7840[];
extern const char D_3E7888[];
extern const char D_3E78A0[];
extern const char D_3E78D0[];
extern const char D_3E78E8[];
extern const char D_3E7900[];
extern const char D_3E7920[];
extern const char D_3E7938[];
extern const char D_3E7990[];
extern const char D_3E79A0[];
extern const char D_3E7A40[];
extern const char D_3E7A58[];
extern const char D_3E7A78[];
extern const char D_3E7AC8[];
extern const char D_3E7AD0[];
extern const char D_3E7AE0[];
extern const char D_3E7B90[];
extern const char D_3E7BA0[];
extern const char D_3E7D18[];
extern const char D_3E7D58[];
extern const char D_3E7D70[];
extern const char D_3E7D80[];
extern const char D_3E7DD0[];
extern const char D_3E7DE0[];
extern const char D_3E7E28[];
extern const char D_3E7E80[];
extern const char D_3E7EE8[];
extern const char D_3E7F08[];
extern const char D_3E7F90[];
extern const char D_3E8018[];
extern const char D_3E8058[];
extern const char D_3E8090[];
extern const char D_3E80C0[];
extern const char D_3E8170[];
extern const char D_3E81B0[];
extern const char D_3E81D0[];
extern const char D_3E81F0[];
extern const char D_3E8210[];
extern const char D_3E8230[];
extern const char D_3E8250[];
extern const char D_3E8270[];
extern const char D_3E8290[];
extern const char D_3E82B0[];
extern const char D_3E82D0[];
extern const char D_3E82F0[];
extern const char D_3E8310[];
extern const char D_3E8330[];
extern const char D_3E8370[];
extern const char D_3E8390[];
extern const char D_3E83B0[];
extern const char D_3E83D0[];
extern const char D_3E83F0[];
extern const char D_3E8410[];
extern const char D_3E8420[];
extern const char D_3E8440[];
extern const char D_3E8460[];
extern const char D_3E8490[];
extern const char D_3E84A0[];
extern const char D_3E84C0[];
extern const char D_3E84D8[];
extern const char D_3E84F0[];
extern const char D_3E8510[];
extern const char D_3E8528[];
extern const char D_3E8540[];
extern const char D_3E8560[];
extern const char D_3E8578[];
extern const char D_3E8590[];
extern const char D_3E85B0[];
extern const char D_3E85C8[];
extern const char D_3E85E0[];
extern const char D_3E8600[];
extern const char D_3E8630[];
extern const char D_3E8650[];
extern const char D_3E8678[];
extern const char D_3E8690[];
extern const char D_3E86A0[];
extern const char D_3E86A8[];
extern const char D_3E86C0[];
extern const char D_3E86D0[];
extern const char D_3E86E8[];
extern const char D_3E8700[];
extern const char D_3E8720[];
extern const char D_3E8740[];
extern const char D_3E8750[];
extern const char D_3E8760[];
extern const char D_3E8778[];
extern const char D_3E8788[];
extern const char D_3E87A0[];
extern const char D_3E87B8[];
extern const char D_3E87C8[];
extern const char D_3E87E0[];
extern const char D_3E8800[];
extern const char D_3E8890[];
extern const char D_3E88B0[];
extern const char D_3E88D0[];
extern const char D_3E88F0[];
extern const char D_3E8910[];
extern const char D_3E8930[];
extern const char D_3E8950[];
extern const char D_3E8970[];
extern const char D_3E8990[];
extern const char D_3E89A0[];
extern const char D_3E89C0[];
extern const char D_3E89E0[];
extern const char D_3E89F8[];
extern const char D_3E8A10[];
extern const char D_3E8A30[];
extern const char D_3E8A50[];
extern const char D_3E8A70[];
extern const char D_3E8AB0[];
extern const char D_3E8AC0[];
extern const char D_3E8AE0[];
extern const char D_3E8AF8[];
extern const char D_3E8B10[];
extern const char D_3E8B20[];
extern const char D_3E8B50[];
extern const char D_3E8B70[];
extern const char D_3E8BB0[];
extern const char D_3E8BC0[];
extern const char D_3E8BE0[];
extern const char D_3E8C00[];
extern const char D_3E8C10[];
extern const char D_3E8C30[];
extern const char D_3E8C80[];
extern const char D_3E8CE0[];
extern const char D_3E8D00[];
extern const char D_3E8D20[];
extern const char D_3E8D70[];
extern const char D_3E8D90[];
extern const char D_3E8DB0[];
extern const char D_3E8DC8[];
extern const char D_3E8DE0[];
extern const char D_3E8E00[];
extern const char D_3E8E50[];
extern const char D_3E8E70[];
extern const char D_3E8E80[];
extern const char D_3E8EA0[];
extern const char D_3E8EC0[];
extern const char D_3E8ED8[];
extern const char D_3E8EF0[];
extern const char D_3E8F10[];
extern const char D_3E8F40[];
extern const char D_3E8F60[];
extern const char D_3E8F80[];
extern const char D_3E8FA0[];
extern const char D_3E8FE0[];
extern const char D_3E8FF0[];
extern const char D_3E9010[];
extern const char D_3E9028[];
extern const char D_3E9040[];
extern const char D_3E9060[];
extern const char D_3E9078[];
extern const char D_3E9090[];
extern const char D_3E90B0[];
extern const char D_3E90C8[];
extern const char D_3E90E0[];
extern const char D_3E9100[];
extern const char D_3E9120[];
extern const char D_3E9150[];
extern const char D_3E9170[];
extern const char D_3E9190[];
extern const char D_3E91B0[];
extern const char D_3E91D0[];
extern const char D_3E91F0[];
extern const char D_3E9210[];
extern const char D_3E9230[];
extern const char D_3E9240[];
extern const char D_3E9260[];
extern const char D_3E9278[];
extern const char D_3E9290[];
extern const char D_3E92B0[];
extern const char D_3E92D0[];
extern const char D_3E92F0[];
extern const char D_3E9310[];
extern const char D_3E9330[];
extern const char D_3E9350[];
extern const char D_3E9370[];
extern const char D_3E9390[];
extern const char D_3E93B0[];
extern const char D_3E93C0[];
extern const char D_3E93E0[];
extern const char D_3E93F8[];
extern const char D_3E9D70[];
extern const char D_3E9D90[];
extern const char D_3E9DB0[];
extern const char D_3E9DC0[];
extern const char D_3E9DF0[];
extern const char D_3E9E10[];
extern const char D_3E9E40[];
extern const char D_3E9E60[];
extern const char D_3E9E80[];
extern const char D_3E9EA0[];
extern const char D_3E9EC0[];
extern const char D_3E9EE0[];
extern const char D_3E9F00[];
extern const char D_3E9F20[];
extern const char D_3E9F40[];
extern const char D_3E9F60[];
extern const char D_3E9F80[];
extern const char D_3E9FA0[];
extern const char D_3E9FC0[];
extern const char D_3E9FE0[];
extern const char D_3EA000[];
extern const char D_3EA010[];
extern const char D_3EA030[];
extern const char D_3EA050[];
extern const char D_3EA0A0[];
extern const char D_3EA0D0[];
extern const char D_3EA0F0[];
extern const char D_3EA110[];
extern const char D_3EA130[];
extern const char D_3EA150[];
extern const char D_3EA180[];
extern const char D_3EA1A0[];
extern const char D_3EA1C0[];
extern const char D_3EA1E0[];
extern const char D_3EA200[];
extern const char D_3EA220[];
extern const char D_3EA240[];
extern const char D_3EA260[];
extern const char D_3EA280[];
extern const char D_3EA2A0[];
extern const char D_3EA2C0[];
extern const char D_3EA2E0[];
extern const char D_3EA300[];
extern const char D_3EA320[];
extern const char D_3EA340[];
extern const char D_3EA370[];
extern const char D_3EA3A0[];
extern const char D_3EA3D0[];
extern const char D_3EA3F0[];
extern const char D_3EA420[];
extern const char D_3EA440[];
extern const char D_3EA460[];
extern const char D_3EA490[];
extern const char D_3EA4B0[];
extern const char D_3EA4E0[];
extern const char D_3EA530[];
extern const char D_3EA550[];
extern const char D_3EA570[];
extern const char D_3EA590[];
extern const char D_3EA5A8[];
extern const char D_3EA5C0[];
extern const char D_3EA5E0[];
extern const char D_3EA600[];
extern const char D_3EA620[];
extern const char D_3EA640[];
extern const char D_3EA660[];
extern const char D_3EA680[];
extern const char D_3EA6A0[];
extern const char D_3EA6C0[];
extern const char D_3EA6E0[];
extern const char D_3EA700[];
extern const char D_3EA720[];
extern const char D_3EA740[];
extern const char D_3EA760[];
extern const char D_3EA780[];
extern const char D_3EA7C0[];
extern const char D_3EA810[];
extern const char D_3EA830[];
extern const char D_3EA848[];
extern const char D_3EA860[];
extern const char D_3EA880[];
extern const char D_3EA8A0[];
extern const char D_3EA8C0[];
extern const char D_3EA8E0[];
extern const char D_3EA900[];
extern const char D_3EA918[];
extern const char D_3EA930[];
extern const char D_3EA948[];
extern const char D_3EA958[];
extern const char D_3EA970[];
extern const char D_3EAAD0[];

/**
 * @brief Allocate and construct a widget, recording where the allocation was made.
 * @param line Source line of the allocation.
 * @param file Source file name.
 * @return The widget, or null when out of memory.
 */
template<class T> inline T* allocate_widget(s32 line, const char* file)
{
    return new (line, file) T;
}

/**
 * @brief Create a widget, recording where the allocation was made.
 * @param line Source line of the allocation.
 * @param file Source file name.
 * @return The widget, or null when out of memory.
 */
template<class T> inline T* construct_widget(s32 line, const char* file)
{
    return allocate_widget<T>(line, file);
}

/**
 * @brief Create a widget, recording where the allocation was made.
 * @param line Source line of the allocation.
 * @param file Source file name.
 * @return The widget, or null when out of memory.
 */
// TODO: the callers only match with the new three calls deep; I haven't worked out what the original did.
template<class T> inline T* create_widget(s32 line, const char* file)
{
    return construct_widget<T>(line, file);
}

/** Text shown on the screen for a while by the debug text layer, with vtable D_15A4A8 in main data. */
class BattleDebugText : public LibListSentinel
{
public:
    /** @brief Start with no text, in grey. */
    BattleDebugText()
    {
        memset(text, 0, sizeof(text));
        color = 0x80808080;
        time = 0.0f;
        is_finished = 0;
    }

    virtual ~BattleDebugText()
    {
    }

    /**
     * @brief Draw the text and count its time. It fades out after a while and is then finished.
     * @param line Line above the lower edge of the screen, zero for the lowest one.
     */
    void draw(s32 line);

    char text[0x40];
    u32 color;
    float time;
    u8 is_finished;
};

/** Screen layer that draws the debug texts. */
class BattleDebugTextLayer : public LibListObject
{
public:
    /** @brief Start without texts. */
    BattleDebugTextLayer()
    {
        first = 0;
    }

    virtual ~BattleDebugTextLayer();

    /** @brief Draw the texts, the newest one lowest, and delete the finished ones. */
    virtual void update();

    LibListSentinel* first;
};

/**
 * @brief Put a text at the head of the debug text layer's list.
 * @param layer Layer that shows the text.
 * @param text Text to add.
 */
static inline void battle_add_debug_text(BattleDebugTextLayer* layer, BattleDebugText* text)
{
    if (layer->first != 0)
    {
        layer->first->previous = text;
        text->next = layer->first;
    }

    layer->first = text;
}

/**
 * @brief Show an orange message on the debug text layer.
 * @param message Text object to use.
 * @param text Message.
 */
static inline void battle_show_debug_text(BattleDebugText* message, const char* text)
{
    message->color = 0x802A5AFF;
    memcpy(message->text, text, strlen(text));
    battle_add_debug_text(g_battle->app->clut_changer->debug_texts, message);
}

/**
 * @brief Move the debug text printer to a position in the battle's 640 by 428 screen area.
 * @param x Horizontal position.
 * @param y Vertical position in the doubled height.
 */
static inline void battle_place_debug_print(float x, float y)
{
    func_004D9980(D_1B6644, x * static_cast<float>(g_battle->area_scale_x), y * static_cast<float>(g_battle->area_scale_y) / 2.0f);
}

/**
 * @brief Count a taunt of the player, and award the trophies for taunting ten times against certain bosses.
 * @param self Trophies of the battle.
 * @param actor Actor that taunted.
 */
void count_taunt(BattleTrophies* self, BattleActor* actor);

#endif
