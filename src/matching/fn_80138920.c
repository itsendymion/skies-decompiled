typedef signed int s32;
typedef signed short s16;

typedef struct {
    char pad[2];
    s16 value;
} Unk80138920;

/* qsort comparator for ship_skill_collect_learned_sorted: ascending by the s16 cost at +2. */
s32 ship_skill_compare_cost(Unk80138920 *arg0, Unk80138920 *arg1) {
    s32 rhs = arg1->value;
    s32 lhs = arg0->value;

    return lhs - rhs;
}
