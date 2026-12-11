typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef float f32;
typedef unsigned char u8;

struct ShipCommandRecordsProcess6475State {
    u8 pad_00[0x2C];
    s16 kind_2C;
    u8 pad_2E[0x10];
};

extern struct ShipCommandRecordsProcess6475State *ship_battle_table;
extern struct ShipCommandRecordsProcess6475Source *ship_route_entry;
extern s16 game_progress[][0x2E];
extern s16 ship_templates[][0x3C];
extern s32 game_rand(void);
extern s32 ship_roll_card_miss(s8 *record, s32 index);
extern void (*card_effect_handlers[])(s8 *record, s32 index);

struct ShipCommandRecordsProcess6475Source {
    u8 pad_00[0x34];
    f32 limit_34;
    f32 limit_38;
    f32 limit_3C;
    f32 limit_40;
};

void ship_command_records_process_64_75(s8 *record, s32 index) {
    s32 code;
    s32 dispatch_index;
    s32 limit;
    s32 percent;
    s32 threshold;
    u8 *state;
    s8 subtype;
    s16 state_kind;

    code = *(s16 *)(record + 0x0A);
    switch (code) {
    case 0x23:
        code = 0x67;
        break;
    case 0x30:
        code = 0x75;
        break;
    }

    if (code >= 0x64 && code < 0x76) {
        switch (record[0]) {
        case 5:
            if (record[1] == 0) {
                state = (u8 *)ship_battle_table;
            } else {
                state = (u8 *)ship_battle_table + 2;
            }
            if ((*(s16 *)state) & 8) {
                record[7] = 0;
                return;
            }
            break;
        case 4:
            subtype = record[4];
            if (subtype != 2 && subtype != 1) {
                break;
            }

            state_kind = ship_battle_table[index].kind_2C;
            if (record[1] == 0) {
                if (state_kind == 1) {
                    limit = (s32)ship_route_entry->limit_34;
                } else {
                    limit = (s32)ship_route_entry->limit_38;
                }
            } else {
                if (state_kind == 2) {
                    limit = (s32)ship_route_entry->limit_3C;
                } else {
                    limit = (s32)ship_route_entry->limit_40;
                }
            }

            if (subtype == 2) {
                if (ship_roll_card_miss(record, index) != 0) {
                    percent = game_rand() % 100;
                    if (record[1] == 0) {
                        threshold = game_progress[(s8)record[3]][0x20];
                    } else {
                        threshold = ship_templates[(s8)record[3]][0x10];
                    }
                    if (percent <= threshold) {
                        record[7] = 2;
                    }
                }
            } else {
                if (limit & 1) {
                    record[7] = 4;
                    return;
                }
                if (ship_roll_card_miss(record, index) != 0) {
                    percent = game_rand() % 100;
                    if (record[1] == 0) {
                        threshold = game_progress[(s8)record[3]][0x20];
                    } else {
                        threshold = ship_templates[(s8)record[3]][0x10];
                    }
                    if (percent <= threshold) {
                        record[7] = 2;
                    }
                }
            }
            break;
        }

        dispatch_index = code - 0x64;
        card_effect_handlers[dispatch_index](record, index);
    }
}
