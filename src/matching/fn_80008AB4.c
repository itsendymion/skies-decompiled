typedef signed char s8;
typedef signed short s16;
typedef unsigned int u32;

typedef struct Node {
    s16 first00;
    s16 second02;
    s16 start04;
    s16 end06;
    struct Node *next08;
} Node;

typedef struct Entry {
    s16 first00;
    s16 second02;
    char unknown04[8];
    void *payload0C;
} Entry;

extern int battle_kind_sub_match(s16, s16, int, int);
extern int battle_match_table_find(Entry *object, int first, int second, s16 third, s16 fourth, s8 slot, Entry **out);

int battle_match_list_predicate(Entry *object, int first, int second, s16 third, s16 fourth, s8 kind, Node *list) {
    /* Retail mode 1 forwards slot uninitialised: mode is fixed per call, so no mode 2 scan assigns it first. */
    int mode;
    int result;
    Node *node;
    s16 slot;
    Entry *out;

    node = list;
    result = 0;
    if (list == 0) {
        return battle_match_table_find(object, first, second, third, fourth, kind, &out);
    }
    mode = kind;

    for (; node != 0; node = node->next08) {
        switch (mode) {
        case 0:
            if (battle_kind_sub_match(node->first00, node->second02, first, second) != 0) {
                return 1;
            }
            break;
        case 1:
            return battle_match_table_find(object, first, second, third, fourth, slot, &out);
        case 2: {
            result = 0;
            if (battle_kind_sub_match(node->first00, node->second02, first, second) != 0) {
                int end;
                s16 index;

                end = node->end06;

                for (index = node->start04; index < end; index++) {
                    Entry *entry = &object[index];

                    slot = entry->second02;
                    if ((((u32)slot << 16) | entry->first00) == (((u32)fourth << 16) | (s16)third)) {
                        return 1;
                    }
                }
            }
            break;
        }
        }
    }

    return result;
}
