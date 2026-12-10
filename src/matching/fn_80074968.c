typedef signed short s16;

extern void battle_tree_count_nodes(void *source, s16 *count);
extern void *arena_allocate_counted_flagged_list0(s16 count, int stride);
extern void battle_ninja_tree_copy_to_array(void *records, void *source, s16 *completed);

void ninja_records_allocate_from_object(void *source, void **records_out)
{
    s16 completed;
    s16 count;

    completed = 0;
    battle_tree_count_nodes(source, &count);
    *records_out = arena_allocate_counted_flagged_list0(count, 0x34);
    battle_ninja_tree_copy_to_array(*records_out, source, &completed);

    while (count != completed) {
    }
}
