typedef signed int s32;
typedef unsigned int u32;

typedef struct TextureListLoadAllUnkEntry {
    u32 field_0;
    u32 field_4;
    u32 field_8;
} TextureListLoadAllUnkEntry;

typedef struct TextureListLoadAllUnk {
    TextureListLoadAllUnkEntry* entries;
    u32 count;
} TextureListLoadAllUnk;

typedef s32 (*Unk80007528Handler)(TextureListLoadAllUnk*, u32);

extern Unk80007528Handler texture_list_handlers[];
extern s32 texture_cache_error[];

/* Loads every entry of a resource table through the type handler chosen
   from its flag bits. Returns 1, or -1 with the error block set. */
s32 texture_list_load_all(TextureListLoadAllUnk* arg0) {
    u32 i;
    u32 offset;
    u32 type;
    s32 result;

    if (arg0->count == 0) {
        /* Error code 1: empty table. */
        texture_cache_error[2] = 1;
        return -1;
    }

    offset = 0;
    for (i = 0; i < arg0->count; i++) {
        /* Handler table texture_list_handlers: 0 texture_list_load_gvr (DVD archive), 1 texture_list_load_from_memory
           (in-memory GCIX), 2 texture_list_load_descriptor (descriptor), 3 texture_list_load_by_key. */
        switch (arg0->entries[i].field_4 & 0x5C000000) {
            case 0x00000000:
                type = 0;
                break;
            case 0x40000000:
                type = 1;
                break;
            case 0x08000000:
                type = 2;
                break;
            case 0x04000000:
                type = 3;
                break;
            default:
                type = 2;
                break;
        }

        result = texture_list_handlers[type](arg0, i);
        if (result < 0) {
            /* Records the failing entry index. */
            texture_cache_error[0] = i;
            return -1;
        }
        offset += sizeof(TextureListLoadAllUnkEntry);
    }

    return 1;
}
