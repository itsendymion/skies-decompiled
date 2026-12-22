typedef signed int s32;
typedef unsigned int u32;

extern u32 storage_screen_state[];
extern void *memset(void *dest, int value, unsigned long count);

void storage_screen_clear_record(void) {
    memset(storage_screen_state, 0, 0x20);
    storage_screen_state[1] = (u32)-1;
}
