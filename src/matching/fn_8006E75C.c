typedef signed short s16;

typedef struct BattleRegistryRegisterNameEntry {
    int kind;
    void *payload;
    char name[0x10];
    void *owner;
} BattleRegistryRegisterNameEntry;

extern int fn_8025EF88(char *left, char *right);
extern char *fn_8025F120(char *destination, char *source);

void battle_registry_register_name(BattleRegistryRegisterNameEntry *entries, char *name, void *owner)
{
    s16 index;

    index = 0;

    while (entries[index].kind > 0) {
        if (fn_8025EF88(name, entries[index].name) == 0) {
            return;
        }

        index++;
        if (index >= 128) {
            return;
        }
    }

    fn_8025F120(entries[index].name, name);
    entries[index].kind = 9999999;
    entries[index].payload = 0;
    entries[index].owner = owner;
    entries[index + 1].kind = -1;
}
