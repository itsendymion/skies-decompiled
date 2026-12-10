typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;

typedef struct Cell {
    s8 x;
    s8 y;
} Cell;

typedef struct Work {
    s16 index_00;
    char pad_02[0xA];
    s8 x_0C;
    s8 y_0D;
    char pad_0E[6];
    s8 count_14;
    char pad_15;
    s8 mode_16;
    Cell path_17[0x1E];
    u8 grid_53[0x79];
} Work;

typedef struct Object {
    void (*callback)(struct Object *);
    char pad_04[0x15];
    u8 state_19;
} Object;

typedef struct Runtime {
    char pad_00[0xD];
    s8 value_0D;
    char pad_0E[2];
} Runtime;

extern Runtime battle_slots[];
extern Object *battle_piece_tasks[];
extern u8 acting_battle_slot;

extern int battle_piece_validate_candidate(int index, int value);
extern s32 battle_target_is_selectable(s32 value);
extern void battle_slot_task_paired_action(Object *object);
extern void battle_piece_task_idle_then_release(Object *object);
extern s32 battle_piece_task_interrupt(Object *object);
extern int battle_board_pick_neighbour_by_direction(s8 *position, s8 value, u8 *grid, u8 *direction);
extern s32 battle_board_formation_fits(s8 x, s8 y, u8 *grid, s32 index);
extern s32 battle_piece_try_move_footprint(Work *work, s8 x, s8 y, s16 slot);
extern void battle_slot_state_reset_to_4(s16 index);

/* Places a queued piece by mode: modes 1/2 hand the slot to a follow-up
 * handler (or run it immediately when the runtime value differs from the
 * active one and the validity check fails); modes 3/4 walk the preferred
 * direction path back from the origin cell, then commit the first cell. */
s32 battle_piece_place_queued(s16 index, Work *work, Object *object)
{
    s8 position[2];
    u8 direction[2];
    u8 *grid;
    s8 count;
    int value;
    s8 n;
    int i;

    value = battle_slots[index].value_0D;
    battle_piece_validate_candidate(index, value);

    switch (work->mode_16) {
    case 1:
    case 2:
        value = battle_slots[index].value_0D;
        if ((s8)acting_battle_slot != value && battle_target_is_selectable(value) == 0) {
            battle_piece_tasks[index]->callback = battle_slot_task_paired_action;
            battle_piece_tasks[index]->state_19 = 0;
            battle_slot_task_paired_action(object);
        } else {
            battle_piece_tasks[index]->callback = battle_piece_task_idle_then_release;
            battle_piece_tasks[index]->state_19 = 0;
        }
        break;

    case 3:
    case 4:
        count = work->count_14;
        grid = work->grid_53;
        if (count == 0) {
            battle_piece_task_interrupt(object);
            return 0;
        }
        position[0] = work->x_0C;
        position[1] = work->y_0D;
        direction[0] = 0;
        direction[1] = 0;
        for (n = count, i = 0; n > 0; n--, i++) {
            if (battle_board_pick_neighbour_by_direction(position, n, grid, direction) == 0) {
                battle_piece_task_interrupt(object);
                return 0;
            }
            work->path_17[i].x = position[0];
            work->path_17[i].y = position[1];
        }
        if (battle_board_formation_fits(work->path_17[0].x, work->path_17[0].y, grid, index) == 0) {
            battle_piece_task_interrupt(object);
            return 0;
        }
        battle_piece_try_move_footprint(work, work->path_17[0].x, work->path_17[0].y, index);
        battle_slot_state_reset_to_4(index);
        object->state_19 = 2;
        break;

    default:
        battle_piece_task_interrupt(object);
        return 0;
    }
    return 1;
}
