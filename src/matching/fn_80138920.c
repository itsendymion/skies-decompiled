typedef signed int s32;
typedef signed short s16;

typedef struct {
    char pad[2];
    s16 value;
} ShipSkillCompareCostUnk;

/* qsort comparator for ship_skill_collect_learned_sorted: ascending by the s16 cost at +2. */
s32 ship_skill_compare_cost(ShipSkillCompareCostUnk *arg0, ShipSkillCompareCostUnk *arg1) {
    s32 rhs = arg1->value;
    s32 lhs = arg0->value;

    return lhs - rhs;
}
