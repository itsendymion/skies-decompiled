typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
extern s32 board_grid;
extern s32 board_grid_empty;
extern u8 battle_round_counter;
extern void battle_board_build_collision_grid(void);
extern void battle_roll_start_mode(void);
extern void battle_board_place_all_pieces(void);
extern void battle_board_create_grid_piece(s16 index);

void battle_board_setup_grid_and_pieces(void)
{
    s16 i;
    board_grid = 0;
    board_grid_empty = 0;
    battle_board_build_collision_grid();
    battle_roll_start_mode();
    battle_board_place_all_pieces();
    i = 0;
    do {
        battle_board_create_grid_piece(i);
        i++;
    } while (i < 12);
    battle_round_counter = 1;
}
