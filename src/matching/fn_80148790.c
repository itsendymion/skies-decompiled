typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct ShipScriptPlaceEnemyActionRecord {
    u8 pad_00[0x48];
    s32 kind_48;
    s32 mode_4C;
    s32 value_50;
    s32 extent_54;
} ShipScriptPlaceEnemyActionRecord;

typedef struct ShipScriptPlaceEnemyActionSlot {
    u8 pad_00[8];
    ShipScriptPlaceEnemyActionRecord *records_08;
} ShipScriptPlaceEnemyActionSlot;

extern char ship_route_strings[];
extern ShipScriptPlaceEnemyActionSlot ship_route_table[];
extern s32 ship_pending_route;
extern s32 ship_rounds_per_turn;
extern u32 ship_round_limit;

extern void debug_print_compiled_out(char *format, ...);

#define FN80148790_RECORD(index) (&ship_route_table[ship_pending_route].records_08[index])

void ship_script_place_enemy_action(s32 index, s32 kind, s32 mode, s32 value, s32 extent)
{
    char *strings;
    s32 column;

    strings = ship_route_strings;
    if (ship_pending_route == -1) {
        debug_print_compiled_out(strings + 0x124);
    }
    column = index % ship_rounds_per_turn;
    if ((u32)index >= ship_round_limit) {
        debug_print_compiled_out(strings + 0x168);
    }
    if (FN80148790_RECORD(index)->kind_48 != -1) {
        debug_print_compiled_out(strings + 0x190, ship_pending_route, index);
    }
    if (kind == 0) {
        if (mode < 0) {
            debug_print_compiled_out(strings + 0x1C4, ship_pending_route, index);
        }
        if (mode == 1) {
            if (extent < 0) {
                extent = 1;
            } else if (extent + column > ship_rounds_per_turn) {
                extent = ship_rounds_per_turn - column;
            }
        } else if (mode == 2) {
            if (extent < column) {
                extent = column;
            } else if (extent >= ship_rounds_per_turn) {
                extent = ship_rounds_per_turn - 1;
            }
        }
    }
    if (kind == 0) {
        kind = 4;
    } else if (kind == 1) {
        kind = 5;
    } else if (kind == 2) {
        kind = 6;
    } else if (kind == 3) {
        kind = 3;
    }
    FN80148790_RECORD(index)->kind_48 = kind;
    FN80148790_RECORD(index)->mode_4C = mode;
    FN80148790_RECORD(index)->value_50 = value;
    FN80148790_RECORD(index)->extent_54 = extent;
}
