typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct Fn800184F0Actor {
    s8 id_00;
    u8 pad_01[0xEB];
    u32 flags_EC;
} Fn800184F0Actor;

typedef struct Fn800184F0Owner {
    u8 pad_00[0x10];
    u8 *record_10;
    u8 pad_14[8];
    f32 y_1C;
    u8 pad_20[4];
    f32 x_24;
    u8 pad_28[0x24];
    Fn800184F0Actor *actor_4C;
} Fn800184F0Owner;

typedef struct Fn800184F0Task {
    u8 pad_00[0x24];
    Fn800184F0Owner *owner_24;
} Fn800184F0Task;

typedef struct Fn800184F0Grid {
    u8 pad_00[0x14];
    s8 cells[9][9];
} Fn800184F0Grid;

extern Fn800184F0Grid battle_state;

extern s8 battle_name_classify_six_pairs(u8 *record);

static inline void clear_cells(s8 id) {
    s16 i;
    s16 j;

    for (i = 0; i < 9; i++) {
        for (j = 0; j < 9; j++) {
            if (battle_state.cells[i][j] == id) {
                battle_state.cells[i][j] = -1;
            }
        }
    }
}

void battle_character_mark_grid_cells(Fn800184F0Task *task) {
    Fn800184F0Actor *actor;
    Fn800184F0Owner *owner;
    s16 row;
    s16 col;

    owner = task->owner_24;
    actor = owner->actor_4C;

    if ((actor->flags_EC & 0x100) != 0 && battle_name_classify_six_pairs(owner->record_10 + 0xC) < 0) {
        return;
    }

    row = (67.5f + owner->y_1C) / 15.0f;
    col = (67.5f + owner->x_24) / 15.0f;
    clear_cells(actor->id_00);

    battle_state.cells[row][col] = actor->id_00;
    if ((actor->flags_EC & 0x200000) != 0) {
        if (row >= 1) {
            battle_state.cells[row - 1][col] = actor->id_00;
            if (col >= 1) {
                battle_state.cells[row - 1][col - 1] = actor->id_00;
            }
            if (col < 8) {
                battle_state.cells[row - 1][col + 1] = actor->id_00;
            }
        }
        if (col >= 1) {
            battle_state.cells[row][col - 1] = actor->id_00;
        }
        if (col < 8) {
            battle_state.cells[row][col + 1] = actor->id_00;
        }
        if (row < 8) {
            battle_state.cells[row + 1][col] = actor->id_00;
            if (col >= 1) {
                battle_state.cells[row + 1][col - 1] = actor->id_00;
            }
            if (col < 8) {
                battle_state.cells[row + 1][col + 1] = actor->id_00;
            }
        }
    }
}
