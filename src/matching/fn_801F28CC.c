typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;

typedef struct CupilChangeFormMember {
    u8 pad_00[0x10];
    s16 weapon_10;
    u8 pad_12[0x4A];
} CupilChangeFormMember;

typedef struct CupilChangeFormGame {
    CupilChangeFormMember members_000[8];
    u8 pad_2E0[0x4E];
    u8 cursor_32E;
    s8 count_32F;
    s8 count_330;
    u8 pad_331[0x81E];
    s8 mode_B4F;
    s8 flags_B50;
} CupilChangeFormGame;

extern CupilChangeFormGame game_progress;
extern void inventory_take_category0(s16 value);
extern void inventory_add_category0(s16 value);

typedef struct Row { s8 need; s8 up; s8 pad; s8 down; } Row;
extern Row cupil_form_rows[];

static inline void select_next(s32 command)
{
    s32 next = -1;
    s32 current;
    Row *row;
    s8 candidate;

    game_progress.mode_B4F = 0;
    current = game_progress.cursor_32E;
    if (game_progress.count_32F >= 3 && game_progress.count_330 >= 0x1E) {
        game_progress.mode_B4F = 2;
        next = 0x2F;
    } else if (command == 0x103) {
        row = &cupil_form_rows[current - 0x20];
        if (row->need <= game_progress.count_330) {
            candidate = row->up;
            if (candidate != -1) {
                next = candidate + 0x20;
                game_progress.mode_B4F = 1;
            }
        }
    } else {
        row = &cupil_form_rows[current - 0x20];
        candidate = row->down;
        if (candidate != -1) {
            next = candidate + 0x20;
            game_progress.mode_B4F = 1;
        }
    }
    if (next != -1) {
        game_progress.cursor_32E = next;
        inventory_take_category0(current);
        inventory_add_category0(next);
        game_progress.members_000[2].weapon_10 = next;
    }
    game_progress.flags_B50 &= ~0x40;
    if (cupil_form_rows[next - 0x20].up != cupil_form_rows[next - 0x20].down) {
        game_progress.flags_B50 |= 0x40;
    }
}

void cupil_change_form(s32 command)
{
    select_next(command);
}
