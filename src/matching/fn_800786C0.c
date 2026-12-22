typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;

typedef struct BattleLogMessageStepSlot {
    s32 action_00;
    s8 kind_04;
    u8 pad_05;
    s16 target_06;
    s8 mode_08;
    u8 pad_09[7];
} BattleLogMessageStepSlot;

typedef struct BattleLogMessageStepMessage {
    s16 state_00;
    u8 pad_02[2];
    s16 action_04;
    s16 target_06;
    s16 timer_08;
    u8 flag_0A;
} BattleLogMessageStepMessage;

extern BattleLogMessageStepMessage *battle_log_message;
extern s8 acting_battle_slot;
extern s32 current_battle_phase;
extern s16 battle_step_wait_bits;
extern BattleLogMessageStepSlot battle_slots[];

extern void battle_message_banner_text(char *message);
extern void battle_log_message_submit_for_category(s32 index, s32 target, s32 action);
extern s32 battle_slot_payload_value_06(s32 kind);
extern s32 battle_registry_resources_loaded(void);
extern s32 battle_resources_ready(void);

BattleLogMessageStepMessage *battle_log_message_step(void)
{
    s32 index;
    s32 action;

    if (current_battle_phase != 4) {
        return 0;
    }
    index = acting_battle_slot;
    if (battle_step_wait_bits & 0x2000) {
        battle_log_message->action_04 = battle_slots[index].action_00;
        battle_log_message->target_06 = battle_slots[index].target_06;
        battle_log_message->flag_0A = 0;
        battle_message_banner_text("Do nothing");
        return battle_log_message;
    }
    switch (battle_log_message->state_00) {
    case 0:
        battle_log_message->state_00 = 10;
        return 0;
    case 10:
        if (battle_registry_resources_loaded() == 0) {
            return 0;
        }
        action = battle_slots[index].action_00;
        battle_log_message->action_04 = action;
        battle_log_message->target_06 = battle_slots[index].target_06;
        battle_log_message->flag_0A = 0;
        switch (action) {
        case 5:
            battle_log_message->state_00 = 1;
            battle_message_banner_text("    Attack    ");
            break;
        case 6:
            battle_log_message->state_00 = 1;
            battle_message_banner_text("Critical Hit");
            break;
        case 7:
            battle_log_message->state_00 = 1;
            battle_message_banner_text("    Attack    ");
            break;
        case 9:
            battle_log_message->state_00 = 2;
            battle_log_message->flag_0A = 1;
            battle_message_banner_text("Focus");
            break;
        case 10:
            battle_log_message->state_00 = 2;
            battle_message_banner_text("      Run      ");
            break;
        case 12:
            battle_log_message->state_00 = 2;
            battle_log_message->flag_0A = 0;
            switch (battle_slots[index].mode_08) {
            case 0:
            case 6:
                battle_log_message->state_00 = 3;
                battle_log_message->timer_08 = 60;
                break;
            }
            battle_log_message_submit_for_category(index, battle_log_message->target_06, action);
            break;
        case 11:
        case 13:
            battle_log_message->state_00 = 2;
            battle_log_message->flag_0A = 0;
            battle_log_message_submit_for_category(index, battle_log_message->target_06, action);
            break;
        default:
            return 0;
        }
        break;
    case 1:
        switch (battle_slot_payload_value_06(battle_slots[index].kind_04)) {
        case 4:
            battle_message_banner_text("Counter Attack");
            break;
        case 5:
            battle_message_banner_text("Counter Attack");
            break;
        default:
            if (battle_log_message->action_04 != battle_slots[index].action_00) {
                return 0;
            }
            break;
        }
        break;
    case 2:
        if (battle_log_message->action_04 != battle_slots[index].action_00) {
            if (battle_resources_ready() != 0) {
                return 0;
            }
        }
        break;
    case 3:
        if (battle_log_message->timer_08-- <= 0) {
            if (battle_log_message->target_06 < 36) {
                battle_message_banner_text("Magic failure");
            } else {
                battle_message_banner_text("S.Move failure");
            }
            battle_log_message->state_00 = 2;
        }
        break;
    default:
        return 0;
    }
    return battle_log_message;
}
