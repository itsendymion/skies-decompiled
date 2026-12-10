typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;

extern u32 magic_descriptions[];
extern s32 item_category(s32 value);

u32 item_description_text(s32 arg0)
{
    u32 *metadata;

    metadata = magic_descriptions;
    if ((s16)arg0 == -1) {
        return 0;
    }

    switch (item_category(arg0)) {
    case 0: {
        u32 *entry = metadata + 0x3E;
        entry += (s16)arg0;
        return entry[0];
    }
    case 1: {
        u32 *entry = metadata + 0x8E;
        entry += (s16)arg0;
        return entry[-0x50];
    }
    case 2: {
        u32 *entry = metadata + 0xDE;
        entry += (s16)arg0;
        return entry[-0xA0];
    }
    case 3: {
        u32 *entry = metadata + 0x12E;
        entry += (s16)arg0;
        return entry[-0xF0];
    }
    case 4: {
        u32 *entry = metadata + 0x17E;
        entry += (s16)arg0;
        return entry[-0x140];
    }
    case 5: {
        u32 *entry = metadata + 0x1CE;
        entry += (s16)arg0;
        return entry[-0x190];
    }
    case 6: {
        u32 *entry = metadata + 0x1F6;
        entry += (s16)arg0;
        return entry[-0x1B8];
    }
    case 7: {
        u32 *entry = metadata + 0x21E;
        entry += (s16)arg0;
        return entry[-0x1E0];
    }
    }

    return 0;
}
