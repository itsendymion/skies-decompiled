typedef signed char s8;
typedef signed short s16;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct BattleNinjaTreesSwapModelsNode {
    u32 word0;
    struct BattleNinjaTreesSwapModelsNode *word4;
    u8 pad8[0x24];
    struct BattleNinjaTreesSwapModelsNode *child2c;
    struct BattleNinjaTreesSwapModelsNode *child30;
} BattleNinjaTreesSwapModelsNode;

/* Walks two node trees in parallel (children +0x2C, then +0x30). For each
   pair where both nodes have an attachment (+0x04), it saves or restores
   one attachment word through scratch[*count] and increments *count.
   Caller: battle_ninja_trees_swap_models_with_scratch. */
void battle_ninja_trees_swap_models(BattleNinjaTreesSwapModelsNode *left, BattleNinjaTreesSwapModelsNode *right, s8 mode, u32 *scratch, s16 *count) {
    BattleNinjaTreesSwapModelsNode *left_child;
    BattleNinjaTreesSwapModelsNode *right_child;
    s16 index;

    if (right->word4 != 0 && left->word4 != 0) {
        switch (mode) {
            /* Modes 0/1 save the right word and copy the left one; 2/3 restore. */
            case 0:
                /* Stores a pointer in a u32 slot (32-bit only). */
                scratch[*count] = (u32)right->word4->word4;
                right->word4->word4 = left->word4->word4;
                break;
            case 1:
                scratch[*count] = right->word4->word0;
                right->word4->word0 = left->word4->word0;
                break;
            case 2:
                right->word4->word4 = (BattleNinjaTreesSwapModelsNode *)scratch[*count];
                break;
            case 3:
                right->word4->word0 = scratch[*count];
                break;
        }

        index = *count;
        *count = index + 1;
    }

    left_child = left->child2c;
    if (left_child != 0) {
        right_child = right->child2c;
        if (right_child != 0) {
            battle_ninja_trees_swap_models(left_child, right_child, mode, scratch, count);
        }
    }

    left_child = left->child30;
    if (left_child != 0) {
        right_child = right->child30;
        if (right_child != 0) {
            battle_ninja_trees_swap_models(left_child, right_child, mode, scratch, count);
        }
    }
}
