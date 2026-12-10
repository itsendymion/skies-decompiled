typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct PrimaryEntry {
    u8 pad_00[0x0C];
    u32 field_0C;
    u32 field_10;
    u8 pad_14[0x04];
} PrimaryEntry;

typedef struct SecondaryEntry {
    u8 pad_00[0x04];
    u32 field_04;
} SecondaryEntry;

typedef struct PackedTables {
    u32 primary_00;
    u32 secondary_04;
    u8 pad_08[0x10];
    s16 primary_count_18;
    s16 secondary_count_1A;
} PackedTables;

void model_file_relocate_packed_tables(PackedTables *tables) {
    PrimaryEntry *primary;
    SecondaryEntry *secondary;
    u32 address;
    s32 count;

    if (tables->primary_00 != 0) {
        address = tables->primary_00 + (u32)tables;
        tables->primary_00 = address;
        primary = (PrimaryEntry *)address;
        count = tables->primary_count_18;
        do {
            if (primary->field_0C != 0) {
                primary->field_0C += (u32)&primary->field_0C;
            }
            if (primary->field_10 != 0) {
                primary->field_10 += (u32)&primary->field_10;
            }
            count--;
            primary++;
        } while (count > 0);
    }

    if (tables->secondary_04 == 0) {
        return;
    }

    secondary = (SecondaryEntry *)(
        tables->secondary_04 += (u32)&tables->secondary_04);
    count = tables->secondary_count_1A;
    do {
        if (secondary->field_04 != 0) {
            secondary->field_04 += (u32)&secondary->field_04;
        }
        count--;
        secondary++;
    } while (count > 0);
}
