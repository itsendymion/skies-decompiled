typedef signed int s32;
typedef unsigned int u32;

extern void **ship_shared_table;

extern void *field_index_get(s32 offset);
extern void ship_node_destroy_chain(void *entry);

void ship_shared_table_release_finished(void)
{
    u32 i;
    s32 k;

    if (ship_shared_table == 0) {
        return;
    }
    for (i = 0; i < 500; i++) {
        if (ship_shared_table[i] != 0 && field_index_get(i * 100) == 0) {
            k = i;
            if (ship_shared_table != 0) {
                if (ship_shared_table[k] != 0) {
                    ship_node_destroy_chain(ship_shared_table[k]);
                }
                ship_shared_table[k] = 0;
            }
        }
    }
}
