typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct CollisionPoolTableResetSlot {
    u32 handle_00;
    u8 pad_04[4];
    u16 id_08;
    u8 pad_0A[6];
} CollisionPoolTableResetSlot;

extern CollisionPoolTableResetSlot collision_pool_slots[];
extern s32 lbl_803474C4;
extern s32 lbl_803474C0;
extern CollisionPoolTableResetSlot *collision_pool_table;
extern s16 collision_pool_count;
extern s16 collision_pools_registered;

extern void collision_sorted_list_empty(void);

static inline void reset_pool_table(void)
{
    s32 i;

    lbl_803474C4 = 0;
    lbl_803474C0 = 0;
    collision_pool_table = collision_pool_slots;
    collision_pool_count = 8;
    for (i = 0; i < collision_pool_count; i++) {
        collision_pool_table[i].handle_00 = 0;
        collision_pool_table[i].id_08 = 0xFFFF;
    }
    collision_pools_registered = 0;
    collision_sorted_list_empty();
}

void collision_pool_table_reset(void)
{
    reset_pool_table();
}
