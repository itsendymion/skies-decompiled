typedef signed int s32;
typedef signed short s16;

typedef struct {
    unsigned char pad[0xA];
    s16 priority;
} EffectTargetPriority;

s32 inventory_query_compare_priority(EffectTargetPriority *arg0, EffectTargetPriority *arg1) {
    s32 rhs = arg1->priority;
    s32 lhs = arg0->priority;

    return lhs - rhs;
}
