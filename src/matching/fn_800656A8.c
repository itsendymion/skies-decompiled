typedef signed short s16;
typedef unsigned int u32;

typedef struct Fn800656A8List {
    char pad_00[8];
    u32 field_08;
} Fn800656A8List;

typedef struct Fn800656A8Handle {
    Fn800656A8List* entries;
} Fn800656A8Handle;

typedef struct Fn800656A8Slot {
    char pad_00[8];
    Fn800656A8Handle* dst;
    char pad_0C[0x3c];
    Fn800656A8Handle* source;
} Fn800656A8Slot;

typedef struct Fn800656A8Root {
    char pad_00[0x24];
    Fn800656A8Slot* slot;
} Fn800656A8Root;

typedef struct Fn800656A8State {
    Fn800656A8Root* root;
} Fn800656A8State;

extern Fn800656A8State* battle_cut_record;
extern char battle_cut_texture_prefixes[];

s16 battle_texture_find_by_prefix(Fn800656A8Handle* handle, char* text);

/*
 * Look up the "tw01000x" entry selected by `arg0` in the slot's source
 * list and copy its +0x08 word into the destination's first entry.
 */
void battle_cut_copy_texture_entry(s16 arg0) {
    char* base = battle_cut_texture_prefixes;
    Fn800656A8Slot* slot = battle_cut_record->root->slot;
    s16 index;

    switch (arg0) {
        /* Prefixes at battle_cut_texture_prefixes + 0x100..0x13C: "tw010003", "tw010000", "tw010001", "tw010004", "tw010002", "tw010005". */
        case 0:
            index = battle_texture_find_by_prefix(slot->source, base + 0x100);
            break;
        case 1:
            index = battle_texture_find_by_prefix(slot->source, base + 0x10c);
            break;
        case 2:
            index = battle_texture_find_by_prefix(slot->source, base + 0x118);
            break;
        case 3:
            index = battle_texture_find_by_prefix(slot->source, base + 0x124);
            break;
        case 4:
            index = battle_texture_find_by_prefix(slot->source, base + 0x130);
            break;
        case 5:
        default:
            index = battle_texture_find_by_prefix(slot->source, base + 0x13c);
            break;
    }

    if (slot->source != 0) {
        /* index is -1 when no name matches (out-of-bounds read). */
        slot->dst->entries->field_08 = slot->source->entries[index].field_08;
    }
}
