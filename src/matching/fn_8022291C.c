typedef unsigned int u32;
typedef unsigned short u16;

extern u16 collision_volume_count;
extern u32 collision_volume_list_tail;
extern u32 collision_volume_list;

/*
 * Empties the sorted node list: tail collision_volume_list_tail, head collision_volume_list,
 * count collision_volume_count (see collision_sorted_node_insert / collision_list_unlink).
 */
void collision_sorted_list_empty(void) {
    collision_volume_list_tail = 0;
    collision_volume_list = 0;
    collision_volume_count = 0;
}
