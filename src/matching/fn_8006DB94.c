typedef unsigned char u8;
typedef unsigned int u32;

extern u8 battle_state[];
extern u8 *battle_resource_registry;

/* Returns 1 when every listed entry has its resource loaded and no loader
   task holds the claim bit (bit 31 of battle_state + 0x6C). */
int battle_registry_resources_loaded(void) {
    u8 *record = battle_resource_registry;

    while (*(int *)record > 0) {
        if (*(void **)(record + 4) == 0) {
            return 0;
        }
        record += 0x1C;
    }

    /* 1 when the claim bit is clear. */
    return (u32)__cntlzw(*(u32 *)(battle_state + 0x6C) & 0x80000000) >> 5;
}
