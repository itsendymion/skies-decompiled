typedef signed short s16;
typedef signed int s32;

typedef struct Fn8006DAF8Slot {
    s32 count;
    void *payload;
    char name[0x14];
} Fn8006DAF8Slot;

extern Fn8006DAF8Slot *battle_resource_registry;

extern s32 fn_8025EF88(char *left, char *right);

void *battle_record_table_find_named_payload(char *name) {
    s32 offset = 0;
    s16 index = 0;
    s32 count;

    while ((count = *(s32 *)((char *)battle_resource_registry + offset)) > 0) {
        Fn8006DAF8Slot *slot = (Fn8006DAF8Slot *)((char *)battle_resource_registry + offset);

        if (count == 9999999 && fn_8025EF88(name, slot->name) == 0) {
            return battle_resource_registry[index].payload;
        }
        offset += sizeof(Fn8006DAF8Slot);
        index++;
    }

    return 0;
}
