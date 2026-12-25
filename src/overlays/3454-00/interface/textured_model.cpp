extern s32 D_1B6480;
extern s32 D_1B6484;
extern u8 D_3E6610[];
extern u8 D_3E6650[];

/**
 * @brief Build the camera's stepped matrices once per frame, then build the model's packet.
 * @param matrix Matrix supplied by the caller; a LibCamera.
 * @param context Opaque caller context.
 */
void BattleClass15E490::build_packet(const void* matrix, void* context)
{
    if (D_1B6484 != g_battle->app->frame_count)
    {
        ((LibCamera*)matrix)->build_stepped_matrices(D_1B6480, (LibMatrix44Value*)D_3E6610, (LibMatrix44Value*)D_3E6650);
        D_1B6484 = g_battle->app->frame_count;
    }

    LibModel::build_packet(matrix, context);
}

struct Battle23E580Object2
{
    s64 unk00;
    u8 unk08[0x8];
    u8 unk10[1];
};

/**
 * @brief Write a jump behind the draw packet, unless stepped drawing is off.
 * @param block Block address (uncached).
 * @param address Address of the model's draw packet.
 * @return End of what was written.
 */
s32 BattleClass15E490::build_after_packet(s32 block, s32 address)
{
    Battle23E580Object2* tag = (Battle23E580Object2*)block;

    if ((s32)this->display_manager != 0)
    {
        return block;
    }

    tag->unk00 = (s64)((u32)address + 0x780) << 0x20 | 0x3000000A;
    return (s32)tag->unk10;
}

struct Battle23E5D0Object2
{
    s64 unk00;
    u8 unk08[0x8];
    FieldVec4A unk10;
    FieldVec4A unk20;
    FieldVec4A unk30;
    FieldVec4A unk40;
    FieldVec4A unk50;
    FieldVec4A unk60;
    FieldVec4A unk70;
    FieldVec4A unk80;
    FieldVec4A unk90;
    FieldVec4A unka0;
    u8 unkb0[1];
};

/**
 * @brief Write the stepped matrices in front of the draw packet, unless stepped drawing is off.
 * @param block Block address (uncached).
 * @param address Address of the model's draw packet.
 * @return End of what was written.
 */
s32 BattleClass15E490::build_before_packet(s32 block, s32 address)
{
    Battle23E5D0Object2* packet = (Battle23E5D0Object2*)block;

    if ((s32)this->display_manager != 0)
    {
        return block;
    }

    packet->unk00 = 0x1000000A;
    clear_vector((LibVector4*)&packet->unk10);
    *(s32*)((u8*)packet + 0x1C) = 0x6C040034;
    packet->unk20 = *(FieldVec4A*)0x3E6610;
    packet->unk30 = *(FieldVec4A*)0x3E6620;
    packet->unk40 = *(FieldVec4A*)0x3E6630;
    packet->unk50 = *(FieldVec4A*)0x3E6640;
    clear_vector((LibVector4*)&packet->unk60);
    *(s32*)((u8*)packet + 0x6C) = 0x6C04003D;
    packet->unk70 = *(FieldVec4A*)0x3E6650;
    packet->unk80 = *(FieldVec4A*)0x3E6660;
    packet->unk90 = *(FieldVec4A*)0x3E6670;
    packet->unka0 = *(FieldVec4A*)0x3E6680;
    return (s32)packet->unkb0;
}

/**
 * @brief Swap a texture record for the one the model supplies.
 * @param image Image header the record draws.
 * @param index Record's index.
 * @return The replacement, or zero for none.
 */
s32 BattleTexturedModel::replace_texture(void* image, s32 index)
{
    BattleModelTextureSet* set = texture_sets[(s16)index];

    if (set != 0)
    {
        BattleModelTexture* texture = set->textures;

        if (texture != 0)
        {
            s32 count = set->count;
            s32 i = 0;

            if (0 < count)
            {
                do
                {
                    if (texture->image == image)
                    {
                        return (s32)texture->replacement;
                    }

                    i++;
                    texture++;
                } while (i < count);
            }
        }
    }

    return 0;
}

struct Battle23E6F0Object2
{
    u8 unk00[0x14];
    s32 unk14;
};

/**
 * @brief Find a texture of the model and its palette.
 * @param image Image header the record draws.
 * @param index Record's index.
 * @param palette Receives the palette packet.
 * @return VRAM address, or zero to skip the texture.
 */
s32 BattleTexturedModel::place_texture(void* image, s16 index, void** palette)
{
    BattleModelTextureSet* set = texture_sets[index];
    Battle23E6F0Object2* found = 0;

    if (set != 0)
    {
        BattleModelTexture* texture = set->textures;

        if (texture != 0)
        {
            s32 count = set->count;
            s32 i = 0;

            if (0 < count)
            {
            loop_3:

                if (texture->image == image)
                {
                    found = (Battle23E6F0Object2*)texture->replacement;
                }
                else
                {
                    i++;
                    texture++;

                    if (i < count)
                    {
                        goto loop_3;
                    }
                }
            }
        }
    }

    if (found != 0)
    {
        *palette = (void*)((s32)found + found->unk14 | 0x20000000);
        return g_texture_cache->acquire_clut((struct LibImageHeader*)found, index, 1);
    }

    return 0;
}
