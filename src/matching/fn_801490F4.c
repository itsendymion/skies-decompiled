extern void *ship_shared_table;

extern void *arena_allocate_counted_flagged_list0(int count, int size);
extern void *memset(void *destination, int value, unsigned long length);

void ship_shared_table_allocate(void) {
    void *allocation = arena_allocate_counted_flagged_list0(0x1F4, 4);

    ship_shared_table = allocation;
    memset(allocation, 0, 0x7D0);
}
