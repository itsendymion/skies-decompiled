typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct BattleResourceAppendTableEntry {
    s16 kind_00;
    s16 field_02;
    u32 field_04;
    u32 size_08;
    u8 *data_0C;
} BattleResourceAppendTableEntry;

extern BattleResourceAppendTableEntry *arena_allocate_tracked(s32 size);
extern void arena_free_list0_clone(void *value);
extern s32 battle_command_allocate_payload(BattleResourceAppendTableEntry *entry);
extern s32 battle_command_allocate_payload_second(BattleResourceAppendTableEntry *entry);
extern void *memcpy(void *destination, const void *source, u32 length);

BattleResourceAppendTableEntry *battle_resource_append_table(BattleResourceAppendTableEntry *first, BattleResourceAppendTableEntry *second)
{
    s16 second_count;
    BattleResourceAppendTableEntry *result;
    s16 i;
    s16 first_count;
    BattleResourceAppendTableEntry *source;
    BattleResourceAppendTableEntry *target;
    s16 j;
    s32 found;
    s32 n;
    BattleResourceAppendTableEntry *walker;

    for (n = 0, walker = second;; walker++, n++) {
        if (walker->kind_00 < 0) {
            second_count = n + 1;
            break;
        }
    }
    for (n = 0, walker = first;; walker++, n++) {
        if (walker->kind_00 < 0) {
            first_count = n + 1;
            break;
        }
    }

    result = arena_allocate_tracked((second_count + first_count - 1) * sizeof(BattleResourceAppendTableEntry));

    for (i = 0; i < first_count - 1; i++) {
        result[i] = first[i];
    }
    arena_free_list0_clone(first);

    target = &result[i];
    source = second;
    for (j = 0; j < second_count; source++, j++, target++) {
        *target = *source;
        found = battle_command_allocate_payload(target);
        if (found == 0) {
            found = battle_command_allocate_payload_second(target);
        }
        if (found != 0) {
            memcpy(target->data_0C, (u8 *)second + (u32)source->data_0C, target->size_08);
        }
    }

    return result;
}
