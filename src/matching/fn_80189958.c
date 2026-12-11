typedef signed char s8;
typedef signed short s16;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct CommandListEntryFillQuery {
    u8 bytes[0x88];
} CommandListEntryFillQuery;

typedef struct CommandListEntryFillDescriptor {
    u8 bytes[0x64];
} CommandListEntryFillDescriptor;

extern void inventory_query_run(CommandListEntryFillQuery *entry, s8 arg1, int arg2,
                        int arg3, int mode);

void command_list_entry_fill(CommandListEntryFillDescriptor *descriptor, void *work, s8 arg1,
                 int arg2, u8 mode, int arg3)
{
    CommandListEntryFillQuery query;
    u8 *source;
    u8 *destination;

    (void)work;
    (void)mode;

    inventory_query_run(&query, arg1, arg2, arg3, descriptor->bytes[0]);
    if (arg2 != *(int *)(query.bytes + 4)) {
        descriptor->bytes[3] = 0;
        return;
    }

    descriptor->bytes[3] = 1;
    source = query.bytes;
    destination = descriptor->bytes;
    {
        int i;
        for (i = 0; i < 2; i++) {
            destination[5] = source[0x11];
            *(u32 *)(destination + 0x0C) = *(u32 *)(source + 0x1C);
            *(u32 *)(destination + 0x10) = *(u32 *)(source + 0x20);
            destination[6] = source[0x10];
            destination[7] = source[0x12];
            *(int *)(destination + 0x08) = *(s16 *)(source + 0x16);
            destination[0x15] = source[0x25];
            *(u32 *)(destination + 0x1C) = *(u32 *)(source + 0x30);
            *(u32 *)(destination + 0x20) = *(u32 *)(source + 0x34);
            destination[0x16] = source[0x24];
            destination[0x17] = source[0x26];
            *(int *)(destination + 0x18) = *(s16 *)(source + 0x2A);
            destination[0x25] = source[0x39];
            *(u32 *)(destination + 0x2C) = *(u32 *)(source + 0x44);
            *(u32 *)(destination + 0x30) = *(u32 *)(source + 0x48);
            destination[0x26] = source[0x38];
            destination[0x27] = source[0x3A];
            *(int *)(destination + 0x28) = *(s16 *)(source + 0x3E);
            source += 0x3C;
            destination += 0x30;
        }
    }
}
