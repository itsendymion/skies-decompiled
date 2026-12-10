typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef unsigned long u32;

typedef struct MacroStep {
    u32 parameters[2];
} MacroStep;

typedef struct LayerEntry {
    u16 id;
    u8 key_low;
    u8 key_high;
    s8 transpose;
    u8 volume;
    s16 priority_offset;
    u8 panning;
    u8 reserved[3];
} LayerEntry;

typedef struct KeymapEntry {
    u16 id;
    s8 transpose;
    u8 panning;
    s16 priority_offset;
    u8 reserved[2];
} KeymapEntry;

typedef struct MemoryData {
    u32 next_offset;
    u16 id;
    u16 reserved;
    union {
        struct {
            u32 count;
            LayerEntry entries[1];
        } layer;
        KeymapEntry keymap[128];
        u8 curve[1];
        MacroStep commands[1][2];
    } data;
} MemoryData;

typedef struct PoolData {
    u32 macro_offset;
    u32 curve_offset;
    u32 keymap_offset;
    u32 layer_offset;
} PoolData;

extern u32 fn_80271ED8(u16 id, void* keymap_data);
extern u32 fn_802720C8(u16 id);
extern u32 fn_80272244(u16 id, void* layer_data, u16 count);
extern u32 fn_8027248C(u16 id);
extern u32 fn_80272650(u16 id, void* curve_data);
extern u32 fn_80272854(u16 id);
extern u32 fn_80272E20(u16 id);
extern u32 fn_80272EF8(u16 id);
extern u32 fn_80273208(u16 id, void* macro_data);
extern u32 fn_8027350C(u16 id);

static inline MemoryData* GetPoolAddr(u16 id, MemoryData* m) {
    while (m->next_offset != (u32)-1) {
        if (m->id == id) {
            return m;
        }

        m = (MemoryData*)((u8*)m + m->next_offset);
    }
    return 0;
}

static inline MemoryData* GetMacroAddr(u16 id, PoolData* pool) {
    return pool == 0 ? 0 : GetPoolAddr(
        id, (MemoryData*)((u8*)pool + pool->macro_offset));
}

static inline MemoryData* GetCurveAddr(u16 id, PoolData* pool) {
    return pool == 0 ? 0 : GetPoolAddr(
        id, (MemoryData*)((u8*)pool + pool->curve_offset));
}

static inline MemoryData* GetKeymapAddr(u16 id, PoolData* pool) {
    return pool == 0 ? 0 : GetPoolAddr(
        id, (MemoryData*)((u8*)pool + pool->keymap_offset));
}

static inline MemoryData* GetLayerAddr(u16 id, PoolData* pool) {
    return pool == 0 ? 0 : GetPoolAddr(
        id, (MemoryData*)((u8*)pool + pool->layer_offset));
}

void fn_8027B4DC(u16 id, void* data, u8 data_type, u32 remove) {
    MemoryData* m;

    switch (data_type) {
    case 0:
        if (!remove) {
            if ((m = GetMacroAddr(id, data)) != 0) {
                fn_80273208(id, &m->data.commands);
            } else {
                fn_80273208(id, 0);
            }
        } else {
            fn_8027350C(id);
        }
        break;
    case 2:
        id |= 0x4000;
        if (!remove) {
            if ((m = GetKeymapAddr(id, data)) != 0) {
                fn_80271ED8(id, &m->data.keymap);
            } else {
                fn_80271ED8(id, 0);
            }
        } else {
            fn_802720C8(id);
        }
        break;
    case 3:
        id |= 0x8000;
        if (!remove) {
            if ((m = GetLayerAddr(id, data)) != 0) {
                fn_80272244(id, &m->data.layer.entries,
                            m->data.layer.count);
            } else {
                fn_80272244(id, 0, 0);
            }
        } else {
            fn_8027248C(id);
        }
        break;
    case 4:
        if (!remove) {
            if ((m = GetCurveAddr(id, data)) != 0) {
                fn_80272650(id, &m->data.curve);
            } else {
                fn_80272650(id, 0);
            }
        } else {
            fn_80272854(id);
        }
        break;
    case 1:
        if (!remove) {
            fn_80272E20(id);
        } else {
            fn_80272EF8(id);
        }
        break;
    }
}
