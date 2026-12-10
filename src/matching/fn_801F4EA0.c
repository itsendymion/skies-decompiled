typedef signed short s16;
typedef unsigned int u32;
typedef struct IndexTable {
    s16 values[8];
} IndexTable;
typedef int (*CompareFunction)(const void *, const void *);
extern IndexTable lbl_802D4618;
extern IndexTable lbl_802D4628;
extern unsigned char game_progress[];
extern int inventory_compare_first_key(s16 *, s16 *);
extern int inventory_compare_second_key(s16 *, s16 *);
extern void game_qsort(void *, unsigned long, unsigned long, CompareFunction);

static inline void fn_801f4ea0_body(int index, u32 flags)
{
    IndexTable offsets;
    IndexTable counts;
    CompareFunction compare;
    int offset;
    int count;
    unsigned char *base;
    counts = lbl_802D4618;
    offsets = lbl_802D4628;
    compare = (CompareFunction)inventory_compare_first_key;
    if (flags & 1) {
        compare = (CompareFunction)inventory_compare_second_key;
    }
    offset = offsets.values[index];
    count = counts.values[index];
    base = game_progress + 0x354;
    base += offset * 4;
    game_qsort(base, count, 4, compare);
}

void inventory_sort_category(int index, u32 flags)
{
    fn_801f4ea0_body(index, flags);
}
