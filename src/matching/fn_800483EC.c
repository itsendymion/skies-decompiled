typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;

typedef struct BattleFragmentsCountInTreeSource BattleFragmentsCountInTreeSource;

struct BattleFragmentsCountInTreeSource {
    u32 value_00;
    void *value_04;
    u8 padding_08[0x24];
    BattleFragmentsCountInTreeSource *child_2C;
    BattleFragmentsCountInTreeSource *child_30;
};

typedef struct BattleFragmentsCountInTreeNode {
    u32 count;
    void *records;
} BattleFragmentsCountInTreeNode;

extern s32 chunk_edit_find_next_chunk(u8 kind, void *source, void **cursor,
                       void **next_cursor, s32 first, s32 arg5, s32 arg6);
extern s32 battle_fragments_count_strip_triangles(void *entry);

void battle_fragments_count_in_tree(BattleFragmentsCountInTreeSource *source, BattleFragmentsCountInTreeNode *node)
{
    s16 count;
    s16 index;
    u16 scan_kind;
    u8 kind;
    void *entry_next_cursor;
    void *entry_cursor;
    void *cursor;
    void *next_cursor;

    kind = 0x40;
    if (source->value_04 != 0) {
        count = 0;
        if (chunk_edit_find_next_chunk(8, source, &cursor, &next_cursor,
                        1, 0, 0) != 0) {
            count = 1;
            cursor = next_cursor;
            while (chunk_edit_find_next_chunk(8, source, &cursor, &next_cursor,
                               0, 0, 0) != 0) {
                cursor = next_cursor;
                count++;
            }
        }

        if (count != 0) {
            scan_kind = 0x40;
            while (scan_kind < 0xFF) {
                if (chunk_edit_find_next_chunk((u8)scan_kind, source,
                                &entry_cursor, &entry_next_cursor,
                                1, 0, 0) != 0) {
                    kind = (u8)scan_kind;
                    break;
                }
                scan_kind++;
            }

        }

        for (index = 0; index < count; index++) {
            if (chunk_edit_find_next_chunk(kind, source, &entry_cursor,
                            &entry_next_cursor,
                            0, 0, 0) != 0) {
                node->count += battle_fragments_count_strip_triangles(entry_cursor);
                entry_cursor = entry_next_cursor;
            }
        }
    }

    if (source->child_2C != 0) {
        battle_fragments_count_in_tree(source->child_2C, node);
    }
    if (source->child_30 != 0) {
        battle_fragments_count_in_tree(source->child_30, node);
    }
}
