typedef signed char s8;
typedef signed short s16;
typedef unsigned char u8;
typedef struct Record { int state; s8 selector; u8 reserved5; s16 value; char reserved8[0x18]; } Record;
typedef struct Body { char reserved[0x37]; u8 active; } Body;
typedef struct Object { char reserved[0x24]; Body *body; } Object;
typedef struct Action { u8 reserved[0x18]; u8 kind; u8 reserved19[0x17]; } Action;
extern Record battle_command_records[];
extern Object *battle_piece_tasks[];
extern Action magic_records[];
extern s8 acting_battle_slot;
extern int battle_slot_command_resource_byte(s16);
extern int battle_slot_is_able(s8);
extern void battle_board_attack_resolve(s16,s16),battle_slot_apply_pending_effect(s16,s16);
extern s16 battle_action_begin_on_target(s16,s16);
extern void battle_action_dispatch(s16,s16,int,int);
void battle_slot_apply_command_to_target(s16 index) {
    struct { s16 target; int value; } selection;
    selection.target = index;
    selection.value = battle_slot_command_resource_byte(acting_battle_slot);
    if ((s8)selection.value == 27 || (s8)selection.value == 28 || (s8)selection.value == 47 || (s8)selection.value == 39 || battle_slot_is_able((s8)selection.target)) {
        int current;
        battle_piece_tasks[selection.target]->body->active = 1;
        current = acting_battle_slot;
        switch(battle_command_records[current].state) {
        case 3:
            if (current != selection.target) battle_board_attack_resolve(selection.target,current);
            else battle_action_begin_on_target(selection.target,battle_command_records[selection.target].selector);
            break;
        case 1: battle_action_dispatch(current,selection.target,1,selection.value); break;
        case 2:
            battle_action_dispatch(current,selection.target,1,selection.value);
            if (current <= 3) {
                s16 action = battle_command_records[current].value;
                int kind = magic_records[action].kind;
                if (kind == 2 && action != 56) battle_slot_apply_pending_effect(selection.target,10);
            }
            break;
        case 5: battle_action_dispatch(current,selection.target,4,selection.value); break;
        case 8:
            if (battle_command_records[current].value == 61) battle_action_dispatch(current,selection.target,2,selection.value);
            else battle_action_dispatch(current,selection.target,3,selection.value);
            break;
        case 12:
            battle_action_dispatch(current,selection.target,5,selection.value);
            if ((s8)selection.value == 39) battle_slot_apply_pending_effect(selection.target,10);
            break;
        }
    }
}
