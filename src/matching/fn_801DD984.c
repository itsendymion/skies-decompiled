typedef signed int s32;

extern void *arena_allocate_counted_flagged_list0(s32 heap, s32 size);

/*
 * Allocates the one-byte placeholder handle that field objects keep at
 * +0x1B0 after acquiring a resource slot.
 */
void *texture_slot_allocate_placeholder(void) {
    return arena_allocate_counted_flagged_list0(0x14, 1);
}
