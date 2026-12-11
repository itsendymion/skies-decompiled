typedef signed short s16;
typedef unsigned char u8;

typedef struct BattleMatchBuildTreeEntry {
    s16 unk0;
    u8 pad2[0xA];
    s16* points;
} BattleMatchBuildTreeEntry;

typedef struct BattleMatchBuildTreeNode {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    struct BattleMatchBuildTreeNode* child;
    struct BattleMatchBuildTreeNode* next;
} BattleMatchBuildTreeNode;

extern int battle_match_find_next_run(BattleMatchBuildTreeEntry* entries, s16 arg1, s16 arg2, s16* first, s16* second, int start);
extern int arena_allocate_filled(void ** out, int size, u8 value);

/* Splits an entry table into runs of entries matching a key pair and
   returns a list of 16-byte nodes {key pair, first, second, forward
   link +0x8, back link +0xC}. */
BattleMatchBuildTreeNode* battle_match_build_tree(BattleMatchBuildTreeEntry* entries) {
    BattleMatchBuildTreeNode* root = 0;
    BattleMatchBuildTreeNode* tail = 0;
    int index;
    s16 first;
    s16 second;
    s16* points;

    if (entries != 0) {
        if (entries->unk0 < 0) {
            return 0;
        }

        points = entries->points;
        index = battle_match_find_next_run(entries, points[0], points[2], &first, &second, 0);

        while ((s16)index != 0) {
            if (root == 0) {
                /* Zeroed allocation; spins forever on failure. */
                arena_allocate_filled((void **)&root, 0x10, 0);
                tail = root;
            } else {
                arena_allocate_filled((void **)&tail->child, 0x10, 0);
                {
                    BattleMatchBuildTreeNode* previous = tail;
                    tail = tail->child;
                    tail->next = previous;
                }
            }

            tail->unk0 = points[0];
            tail->unk2 = points[2];
            tail->unk4 = first;
            tail->unk6 = second;

            {
                int entry_value = entries[(s16)index].unk0;
                if ((s16)entry_value < 0) {
                    break;
                }
            }

            points = entries[(s16)index].points;
            index = battle_match_find_next_run(entries, points[0], points[2], &first, &second, index);
        }

        return root;
    }

    return 0;
}
