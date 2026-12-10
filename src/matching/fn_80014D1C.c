typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct Fn80014D1CEntry {
    s8 *name_00;
    u32 words_04[2];
} Fn80014D1CEntry;

typedef struct Fn80014D1CTable {
    Fn80014D1CEntry *entries_00;
    u32 count_04;
} Fn80014D1CTable;

typedef struct Fn80014D1CRecord {
    u8 pad_00[0x0E];
    s16 value_0E;
    u8 pad_10[8];
} Fn80014D1CRecord;

typedef struct Fn80014D1CState {
    s8 id_00;
    u8 pad_01[0xDB];
    Fn80014D1CRecord *records_DC;
    u8 pad_E0[4];
    s16 current_E4;
    u8 pad_E6[0x1AE];
    s16 slot_294;
} Fn80014D1CState;

typedef struct Fn80014D1CMiddle {
    u8 pad_00[8];
    Fn80014D1CTable *names_08;
    u8 pad_0C[0x3C];
    Fn80014D1CTable *table_48;
    Fn80014D1CState *state_4C;
} Fn80014D1CMiddle;

typedef struct Fn80014D1CObject {
    u8 pad_00[0x24];
    Fn80014D1CMiddle *middle_24;
} Fn80014D1CObject;

typedef struct Fn80014D1CPlayer {
    u8 pad_00[0x1C];
    u32 flags_1C;
} Fn80014D1CPlayer;

extern Fn80014D1CPlayer *battle_members[];
extern void *lbl_80347394;

extern s8 battle_actor_classify_state_record(Fn80014D1CState *state);
extern void battle_texture_list_copy_entry(Fn80014D1CTable *dst, u16 dst_index, Fn80014D1CTable *src, u16 src_index);

static inline s32 fn_80014D1C_has_choices(Fn80014D1CTable *table)
{
    if (table == 0) {
        return 0;
    }
    if (table->entries_00 == 0) {
        return 0;
    }
    if (table->count_04 <= 1) {
        return 0;
    }
    return 1;
}

static inline s16 fn_80014D1C_find(Fn80014D1CTable *names)
{
    s16 i;

    for (i = 0; i < names->count_04; i++) {
        if ((names->entries_00[i].name_00[0] == 't' || names->entries_00[i].name_00[0] == 'T') &&
            (names->entries_00[i].name_00[1] == 'k' || names->entries_00[i].name_00[1] == 'K' ||
             names->entries_00[i].name_00[1] == 'x' || names->entries_00[i].name_00[1] == 'X')) {
            return i;
        }
    }
    return -1;
}

void battle_character_swap_texture(Fn80014D1CObject *object, s16 value)
{
    Fn80014D1CMiddle *middle;
    Fn80014D1CState *state;
    Fn80014D1CTable *table;
    Fn80014D1CTable *names;
    s32 locked;
    s16 index;
    s16 slot;

    if (value >= 12) {
        return;
    }
    middle = object->middle_24;
    state = middle->state_4C;
    if (battle_actor_classify_state_record(state) == 2) {
        return;
    }
    table = middle->table_48;
    if (!fn_80014D1C_has_choices(table)) {
        return;
    }
    names = middle->names_08;
    index = fn_80014D1C_find(names);
    if (index < 0) {
        return;
    }
    if (value < 0) {
        slot = state->records_DC[state->current_E4].value_0E;
    } else {
        slot = value;
    }
    if (lbl_80347394 == 0) {
        if (state->id_00 < 12) {
            locked = battle_members[state->id_00]->flags_1C & 0x800;
        } else {
            locked = 0;
        }
        if (locked && slot == 0) {
            return;
        }
    }
    battle_texture_list_copy_entry(names, index, table, slot);
    state->slot_294 = slot;
}
