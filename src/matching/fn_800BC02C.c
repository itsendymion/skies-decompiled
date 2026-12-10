typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct SourceObject SourceObject;
typedef struct SourceOwner SourceOwner;
typedef struct SourceSettings SourceSettings;
typedef struct DestinationState DestinationState;

#define U8_AT(base, offset) (*(u8 *)((u8 *)(base) + (offset)))
#define U16_AT(base, offset) (*(u16 *)((u8 *)(base) + (offset)))
#define U32_AT(base, offset) (*(u32 *)((u8 *)(base) + (offset)))
#define PTR_AT(type, base, offset) (*(type **)((u8 *)(base) + (offset)))

void snapshot_fill_draw_input(SourceObject *source, DestinationState *destination) {
    SourceOwner *owner = PTR_AT(SourceOwner, source, 0x1C8);
    SourceSettings *settings = PTR_AT(SourceSettings, owner, 0x10);

    U32_AT(destination, 0x8C) = U32_AT(source, 0x100);
    U8_AT(destination, 0x85) = U32_AT(settings, 0x54);
    U8_AT(destination, 0x86) = U32_AT(settings, 0x58);
    U8_AT(destination, 0x87) = U32_AT(settings, 0x5C);

    if (U8_AT(destination, 0x85) != 0 ||
        U8_AT(destination, 0x86) != 0 ||
        U8_AT(destination, 0x87) != 0) {
        U32_AT(destination, 0x80) = 1;
    } else {
        U32_AT(destination, 0x80) = 0;
    }

    U16_AT(destination, 0x7A) = U32_AT(settings, 0xE8);

    if (U32_AT(settings, 0x50) == 3) {
        U32_AT(destination, 0x7C) = 1;
    } else {
        U32_AT(destination, 0x7C) = 0;
    }
}
