typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct BattleCharacterSwapTextureEntry {
    s8 *name_00;
    u32 words_04[2];
} BattleCharacterSwapTextureEntry;

typedef struct BattleCharacterSwapTextureTable {
    BattleCharacterSwapTextureEntry *entries_00;
    u32 count_04;
} BattleCharacterSwapTextureTable;

typedef struct BattleCharacterSwapTextureRecord {
    u8 pad_00[0x0E];
    s16 value_0E;
    u8 pad_10[8];
} BattleCharacterSwapTextureRecord;

typedef struct BattleCharacterSwapTextureState {
    s8 id_00;
    u8 pad_01[0xDB];
    BattleCharacterSwapTextureRecord *records_DC;
    u8 pad_E0[4];
    s16 current_E4;
    u8 pad_E6[0x1AE];
    s16 slot_294;
} BattleCharacterSwapTextureState;

typedef struct BattleCharacterSwapTextureMiddle {
    u8 pad_00[8];
    BattleCharacterSwapTextureTable *names_08;
    u8 pad_0C[0x3C];
    BattleCharacterSwapTextureTable *table_48;
    BattleCharacterSwapTextureState *state_4C;
} BattleCharacterSwapTextureMiddle;

typedef struct BattleCharacterSwapTextureObject {
    u8 pad_00[0x24];
    BattleCharacterSwapTextureMiddle *middle_24;
} BattleCharacterSwapTextureObject;

typedef struct BattleCharacterSwapTexturePlayer {
    u8 pad_00[0x1C];
    u32 flags_1C;
} BattleCharacterSwapTexturePlayer;

extern BattleCharacterSwapTexturePlayer *battle_members[];
extern void *battle_debug_root;

extern s8 battle_actor_classify_state_record(BattleCharacterSwapTextureState *state);
extern void battle_texture_list_copy_entry(BattleCharacterSwapTextureTable *dst, u16 dst_index, BattleCharacterSwapTextureTable *src, u16 src_index);

static inline s32 fn_80014D1C_has_choices(BattleCharacterSwapTextureTable *table)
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

static inline s16 fn_80014D1C_find(BattleCharacterSwapTextureTable *names)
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

void battle_character_swap_texture(BattleCharacterSwapTextureObject *object, s16 value)
{
    BattleCharacterSwapTextureMiddle *middle;
    BattleCharacterSwapTextureState *state;
    BattleCharacterSwapTextureTable *table;
    BattleCharacterSwapTextureTable *names;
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
    if (battle_debug_root == 0) {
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
