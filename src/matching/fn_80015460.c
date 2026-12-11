typedef signed char s8;
typedef signed short s16;

typedef struct BattleItemMappedValueEntry {
    int key;
    int value;
} BattleItemMappedValueEntry;

extern const BattleItemMappedValueEntry battle_route_key_values[];

/* Scans the {key, value} table battle_route_key_values (negative key terminates) for
   key - 0xF0 == value and returns the entry value as s16, or 0 when absent. */
int battle_item_mapped_value(s16 value) {
    s16 key;
    int index;

    key = value;
    index = 0;

    while (battle_route_key_values[index].key >= 0) {
        if (key == battle_route_key_values[index].key - 0xF0) {
            return (s16)battle_route_key_values[(s8)index].value;
        }
        index++;
    }

    return 0;
}
