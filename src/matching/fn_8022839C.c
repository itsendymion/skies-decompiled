typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;

typedef struct InterpSetCreateHeader {
    s32 active_00;
    unsigned char pad_04[0x10];
    s16 count_14;
    unsigned char pad_16[2];
    void *records_18;
} InterpSetCreateHeader;

extern void *arena_allocate_tracked(u32 size);
extern void *memset(void *destination, int value, u32 size);

InterpSetCreateHeader *interp_set_create(s32 count) {
    u32 records_size = count * 0x5C;
    InterpSetCreateHeader *header = arena_allocate_tracked(records_size + 0x1C);

    memset(header, 0, 0x1C);
    memset(header, 0, records_size);
    header->active_00 = 1;
    header->records_18 = (unsigned char *)header + 0x1C;
    header->count_14 = count;
    return header;
}
