typedef unsigned char u8;

typedef struct BattleTaskListAnchorCallbackRecord {
    u8 pad0[0x18];
    u8 flags;
    u8 marker;
} BattleTaskListAnchorCallbackRecord;

/* Callback of the battle task-list anchor: on its release call (state
   0xFF) it marks itself with task flag 0x40. */
void battle_task_list_anchor_callback(BattleTaskListAnchorCallbackRecord* record) {
    if (record->marker != 0xFF) {
        return;
    }

    record->flags |= 0x40;
}
