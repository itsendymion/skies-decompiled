typedef unsigned char u8;
typedef signed short s16;
typedef float f32;

typedef struct BattleChainSumFirstChildrenNode BattleChainSumFirstChildrenNode;

struct BattleChainSumFirstChildrenNode {
    u8 pad_00[0x0C];
    f32 value_0C;
    u8 pad_10[0x1C];
    BattleChainSumFirstChildrenNode *child_2C;
    u8 pad_30[4];
};

void battle_chain_sum_first_children(s16 index, BattleChainSumFirstChildrenNode *nodes, f32 *total)
{
    BattleChainSumFirstChildrenNode *current;
    BattleChainSumFirstChildrenNode *previous;

    current = &nodes[index];
    *total = nodes[index].value_0C;
    while (index != 0) {
        previous = &nodes[index - 1];
        if (previous->child_2C != current) {
            return;
        }
        *total += previous->value_0C;
        index--;
        current = &nodes[index];
    }
}
