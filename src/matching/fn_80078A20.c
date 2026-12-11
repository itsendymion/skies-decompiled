typedef int s32;
typedef unsigned char u8;

typedef struct BattleLogMessageSubmitForCategoryState {
    u8 pad_00[0x0A];
    u8 field_0A;
} BattleLogMessageSubmitForCategoryState;

extern BattleLogMessageSubmitForCategoryState *battle_log_message;
extern u8 enemy_moves[];
extern u8 magic_records[];
extern u8 item_records[];

extern void battle_message_banner_text(char *message);

void battle_log_message_submit_for_category(s32 arg0, s32 arg1, s32 arg2) {
    char *message;

    switch (arg2) {
    case 11:
        message = (char *)(enemy_moves + (arg1 + 0x24) * 0x24);
        break;
    case 12:
        if (arg0 <= 3) {
            message = (char *)(magic_records + arg1 * 0x30);
            battle_log_message->field_0A = 1;
        } else {
            message = (char *)(enemy_moves + arg1 * 0x24);
        }
        break;
    case 13:
    default:
        if (arg0 <= 3) {
            battle_log_message->field_0A = 1;
        }
        message = (char *)(item_records + arg1 * 0x24);
        break;
    }

    battle_message_banner_text(message);
}
