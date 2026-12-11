typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct BattleBoardCreateGridPieceShip {
    u8 pad_00[0xAC];
    s8 size_x_AC;
    s8 size_y_AD;
} BattleBoardCreateGridPieceShip;

typedef struct BattleBoardCreateGridPiecePiece {
    s16 index_00;
    s16 kind_02;
    u8 pad_04[4];
    BattleBoardCreateGridPieceShip *ship_08;
    s8 x_0C;
    s8 y_0D;
    s8 previous_x_0E;
    s8 previous_y_0F;
    s32 state_10;
} BattleBoardCreateGridPiecePiece;

typedef struct BattleBoardCreateGridPieceTask {
    u8 pad_00[0x24];
    BattleBoardCreateGridPiecePiece *piece_24;
} BattleBoardCreateGridPieceTask;

typedef struct BattleBoardCreateGridPiecePlacement {
    u8 pad_00;
    s8 x_01;
    s8 y_02;
    u8 pad_03;
    f32 x_04;
    f32 y_08;
    s32 field_0C;
} BattleBoardCreateGridPiecePlacement;

typedef struct BattleBoardCreateGridPieceBoard {
    u8 pad_00[0x18];
    BattleBoardCreateGridPiecePlacement slots_18[12];
} BattleBoardCreateGridPieceBoard;

typedef struct BattleBoardCreateGridPieceMotion {
    u8 pad_00[0x10];
    u32 field_10;
    u8 field_14;
    u8 pad_15;
    u16 field_16;
    u8 field_18;
    u8 pad_19;
    u16 field_1A;
    u8 field_1C;
    u8 pad_1D[3];
} BattleBoardCreateGridPieceMotion;

typedef struct BattleBoardCreateGridPieceRuntime {
    u8 pad_00[4];
    s8 index_04;
    u8 pad_05[0x0B];
} BattleBoardCreateGridPieceRuntime;

extern s16 battle_slot_characters[];
extern BattleBoardCreateGridPieceTask *battle_piece_tasks[];
extern BattleBoardCreateGridPieceShip *battle_members[];
extern BattleBoardCreateGridPieceBoard battle_setup;
extern BattleBoardCreateGridPieceMotion battle_command_records[];
extern BattleBoardCreateGridPieceRuntime battle_slots[];
extern void *task_layer4;
extern f32 lbl_80348AC8;
extern f32 lbl_80348AD8;

extern void battle_piece_task_idle(void);
extern BattleBoardCreateGridPieceTask *task_set_task(void *owner, void (*callback)(void));
extern void *arena_allocate_counted_flagged_list0(s32 size, s32 count);
extern void battle_slot_update_low_value_flag(s16 index);
extern void battle_slot_pick_idle_state(s16 index, s32 mode);

static inline f32 battle_board_cell_position(s32 value, s32 mode)
{
    f32 result;

    switch ((s8)mode) {
    case 1:
        result = (f32)((s8)value * 15 - 75);
        break;
    case 2:
        result = (f32)((s8)value * 15 - 75);
        result += lbl_80348AD8;
        break;
    case 3:
        result = (f32)((s8)value * 15 - 75);
        result += lbl_80348AC8;
        break;
    }

    return result;
}

static inline f32 battle_board_cell_coordinate(s32 value, s32 mode)
{
    f32 result;

    switch ((s8)mode) {
    case 1:
        result = (f32)((s8)value * 15 - 75);
        break;
    case 2:
        result = (f32)((s8)value * 15 - 75);
        result += lbl_80348AD8;
        break;
    case 3:
        result = (f32)((s8)value * 15 - 75);
        result += lbl_80348AC8;
        break;
    }

    return result;
}

void battle_board_create_grid_piece(s16 index)
{
    BattleBoardCreateGridPieceTask *task;
    BattleBoardCreateGridPiecePiece *piece;
    BattleBoardCreateGridPieceShip *ship;
    s32 kind;
    s8 size_x;
    s8 size_y;
    s8 x;
    s8 y;
    f32 position_x;
    f32 position_y;

    battle_piece_tasks[index] = 0;
    kind = battle_slot_characters[index];
    if (kind == -1) {
        return;
    }
    task = task_set_task(task_layer4, battle_piece_task_idle);
    battle_piece_tasks[index] = task;
    piece = arena_allocate_counted_flagged_list0(0xD4, 1);
    task->piece_24 = piece;
    piece->index_00 = index;
    piece->ship_08 = battle_members[index];
    piece->kind_02 = kind;
    battle_piece_tasks[index]->piece_24->state_10 = 0;
    ship = piece->ship_08;
    size_x = ship->size_x_AC;
    size_y = ship->size_y_AD;
    x = battle_setup.slots_18[index].x_01;
    y = battle_setup.slots_18[index].y_02;
    position_x = battle_board_cell_position(x, size_x);
    position_y = battle_board_cell_coordinate(y, size_y);
    battle_setup.slots_18[index].x_04 = position_x;
    battle_setup.slots_18[index].y_08 = position_y;
    piece->x_0C = x;
    piece->y_0D = y;
    piece->previous_x_0E = 0;
    piece->previous_y_0F = 0;
    battle_command_records[index].field_10 = 0;
    battle_command_records[index].field_14 = 0;
    battle_command_records[index].field_16 = 0;
    battle_command_records[index].field_18 = 0;
    battle_command_records[index].field_1A = 0;
    battle_command_records[index].field_1C = 0;
    battle_slot_update_low_value_flag(index);
    battle_slot_pick_idle_state(index, 0);
    battle_slots[index].index_04 = index;
}
