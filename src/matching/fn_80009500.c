typedef signed short s16;
typedef unsigned char u8;

typedef struct BattleResourceRegisterIdEntry {
    int key;
    int unk4;
    u8 pad8[0x10];
    void* payload;
} BattleResourceRegisterIdEntry;

extern void* battle_resource_node_find_by_id(int key);

/* Appends a unique key with its payload to a 0x1C-byte record list
   (at most 0x80 entries) unless battle_resource_node_find_by_id already resolves it.
   Returns 1 when added. */
int battle_resource_register_id(BattleResourceRegisterIdEntry* entries, int key, void* payload) {
    BattleResourceRegisterIdEntry* current;
    s16 index = 0;

    if (battle_resource_node_find_by_id(key) == 0) {
        goto start_scan;
    }
    return 0;

scan_next:
    if (key == current->key) {
        return 0;
    }
    index++;
    current++;
    if (index >= 0x80) {
        return 0;
    }

scan_check:
    if (current->key > 0) {
        goto scan_next;
    }

    entries[index].key = key;
    entries[index].unk4 = 0;
    entries[index].payload = payload;
    /* Terminator after the new record; the buffer needs 0x81 records. */
    entries[index + 1].key = -1;
    return 1;

start_scan:
    current = entries;
    goto scan_check;
}
