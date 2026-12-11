typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct ShipCameraBlocksAllocatePoolEntry {
    u8 pad_000[0x1C8];
    u8 body_1C8[0x4C];
} ShipCameraBlocksAllocatePoolEntry;

typedef struct ShipCameraBlocksAllocateState {
    u8 pad_00[0x10];
    ShipCameraBlocksAllocatePoolEntry *pool_10;
    void *slots_14[0x80];
    u8 pad_214[0x4C];
} ShipCameraBlocksAllocateState;

typedef struct ShipCameraBlocksAllocateTable {
    ShipCameraBlocksAllocatePoolEntry *pool_00;
    u8 pad_04[0x1A10];
} ShipCameraBlocksAllocateTable;

extern u8 ship_camera_pose_history[];
extern ShipCameraBlocksAllocatePoolEntry *ship_camera_slots;
extern ShipCameraBlocksAllocateTable *ship_auto_camera_table;
extern void *ship_camera_table_entries;
extern void *ship_camera_selection;
extern ShipCameraBlocksAllocateState *ship_camera_manager;
extern void *ship_camera_block;

extern void *arena_allocate_tracked(s32 size);
extern void *memset(void *destination, int value, u32 size);
extern void ship_level_lookup_table_build(void);

static inline void fn_8014FDFC_body(void)
{
    ShipCameraBlocksAllocatePoolEntry *pool;
    ShipCameraBlocksAllocateTable *table;
    void *buffer;
    ShipCameraBlocksAllocateState *state;
    s32 i;

    pool = arena_allocate_tracked(0x10A00);
    memset(pool, 0, 0x10A00);
    ship_camera_slots = pool;
    table = arena_allocate_tracked(0x1A14);
    memset(table, 0, 0x1A14);
    table->pool_00 = pool;
    ship_auto_camera_table = table;
    buffer = arena_allocate_tracked(0x19000);
    memset(buffer, 0, 0x19000);
    ship_level_lookup_table_build();
    ship_camera_table_entries = buffer;
    buffer = arena_allocate_tracked(0x6C);
    memset(buffer, 0, 0x6C);
    ship_camera_selection = buffer;
    pool = ship_camera_slots;
    state = arena_allocate_tracked(0x260);
    memset(state, 0, 0x260);
    state->pool_10 = pool;
    for (i = 1; i < 0x80; i++) {
        state->slots_14[i] = pool[i].body_1C8;
    }
    state->slots_14[0] = ship_camera_pose_history;
    ship_camera_manager = state;
    buffer = arena_allocate_tracked(0x1616);
    memset(buffer, 0, 0x1616);
    ship_camera_block = buffer;
}

void ship_camera_blocks_allocate(void)
{
    fn_8014FDFC_body();
}
