typedef unsigned char u8;
typedef signed char s8;

typedef struct BattleWheelMenuHelpTextsRecord {
    u8 pad_00[5];
    s8 field_05;
    u8 pad_06[2];
    s8 field_08;
} BattleWheelMenuHelpTextsRecord;

typedef struct BattleWheelMenuHelpTextsState {
    u8 pad_00[0x24];
    BattleWheelMenuHelpTextsRecord **record_24;
} BattleWheelMenuHelpTextsState;

extern void *battle_menu_sprites;
extern int battle_wheel_title_done;
extern int battle_wheel_turn_from;
extern void *sprite_file_find_group(void *, int);

void battle_wheel_menu_help_texts(BattleWheelMenuHelpTextsState *state, void **out0, void **out2,
                 void **out1, int selector) {
    switch ((*state->record_24)->field_05) {
    case 3:
        *out0 = sprite_file_find_group(battle_menu_sprites, 0x15);
        break;
    case 4:
        *out0 = sprite_file_find_group(battle_menu_sprites, 0x16);
        break;
    case 0:
        *out0 = sprite_file_find_group(battle_menu_sprites, 0x17);
        break;
    case 1:
        *out0 = sprite_file_find_group(battle_menu_sprites, 0x19);
        break;
    case 6:
        if (battle_wheel_title_done == 1 && (*state->record_24)->field_08 == 0) {
            *out0 = sprite_file_find_group(battle_menu_sprites, 0x1C);
        } else {
            *out0 = sprite_file_find_group(battle_menu_sprites, 0x1A);
        }
        break;
    case 5:
        *out0 = sprite_file_find_group(battle_menu_sprites, 0x18);
        break;
    case 2:
        *out0 = sprite_file_find_group(battle_menu_sprites, 0x1B);
        break;
    case -1:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    default:
        switch (battle_wheel_turn_from) {
        case 3:
            *out0 = sprite_file_find_group(battle_menu_sprites, 0x15);
            *out1 = sprite_file_find_group(battle_menu_sprites, 0x32);
            if (selector == 1) {
                *out2 = sprite_file_find_group(battle_menu_sprites, 0x16);
            } else if (selector == -1) {
                *out2 = sprite_file_find_group(battle_menu_sprites, 0x1B);
            }
            break;
        case 4:
            *out0 = sprite_file_find_group(battle_menu_sprites, 0x16);
            *out1 = sprite_file_find_group(battle_menu_sprites, 0x33);
            if (selector == 1) {
                *out2 = sprite_file_find_group(battle_menu_sprites, 0x18);
            } else if (selector == -1) {
                *out2 = sprite_file_find_group(battle_menu_sprites, 0x15);
            }
            break;
        case 0:
            *out0 = sprite_file_find_group(battle_menu_sprites, 0x17);
            *out1 = sprite_file_find_group(battle_menu_sprites, 0x34);
            if (selector == 1) {
                *out2 = sprite_file_find_group(battle_menu_sprites, 0x19);
            } else if (selector == -1) {
                if (battle_wheel_title_done == 1 && (*state->record_24)->field_08 == 0) {
                    *out2 = sprite_file_find_group(battle_menu_sprites, 0x1C);
                } else {
                    *out2 = sprite_file_find_group(battle_menu_sprites, 0x1A);
                }
            }
            break;
        case 1:
            *out0 = sprite_file_find_group(battle_menu_sprites, 0x19);
            *out1 = sprite_file_find_group(battle_menu_sprites, 0x36);
            if (selector == 1) {
                *out2 = sprite_file_find_group(battle_menu_sprites, 0x1B);
            } else if (selector == -1) {
                *out2 = sprite_file_find_group(battle_menu_sprites, 0x17);
            }
            break;
        case 6:
            if (battle_wheel_title_done == 1 && (*state->record_24)->field_08 == 0) {
                *out0 = sprite_file_find_group(battle_menu_sprites, 0x1C);
            } else {
                *out0 = sprite_file_find_group(battle_menu_sprites, 0x1A);
            }
            if (battle_wheel_title_done == 1 && (*state->record_24)->field_08 == 0) {
                *out1 = sprite_file_find_group(battle_menu_sprites, 0x39);
            } else {
                *out1 = sprite_file_find_group(battle_menu_sprites, 0x37);
            }
            if (selector == 1) {
                *out2 = sprite_file_find_group(battle_menu_sprites, 0x17);
            } else if (selector == -1) {
                *out2 = sprite_file_find_group(battle_menu_sprites, 0x18);
            }
            break;
        case 5:
            *out0 = sprite_file_find_group(battle_menu_sprites, 0x18);
            *out1 = sprite_file_find_group(battle_menu_sprites, 0x35);
            if (selector == 1) {
                if (battle_wheel_title_done == 1 && (*state->record_24)->field_08 == 0) {
                    *out2 = sprite_file_find_group(battle_menu_sprites, 0x1A);
                } else {
                    *out2 = sprite_file_find_group(battle_menu_sprites, 0x1C);
                }
            } else if (selector == -1) {
                *out2 = sprite_file_find_group(battle_menu_sprites, 0x16);
            }
            break;
        case 2:
            *out0 = sprite_file_find_group(battle_menu_sprites, 0x1B);
            *out1 = sprite_file_find_group(battle_menu_sprites, 0x38);
            if (selector == 1) {
                *out2 = sprite_file_find_group(battle_menu_sprites, 0x15);
            } else if (selector == -1) {
                *out2 = sprite_file_find_group(battle_menu_sprites, 0x19);
            }
            break;
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        default:
            *out0 = sprite_file_find_group(battle_menu_sprites, 0x15);
            *out1 = sprite_file_find_group(battle_menu_sprites, 0x32);
            if (selector == 1) {
                *out2 = sprite_file_find_group(battle_menu_sprites, 0x19);
            } else if (selector == -1) {
                *out2 = sprite_file_find_group(battle_menu_sprites, 0x16);
            }
            break;
        }
        break;
    }
}
