typedef unsigned char u8;

typedef struct {
    u8 pad[0x19];
    u8 field_19;
} ByteFlagRecord;

/* Sets a battle menu task's state byte (+0x19) to 7, its finish state,
   when the task pointer is non-null. */
void battle_menu_task_finish(ByteFlagRecord *arg0) {
    if (arg0 != 0) {
        arg0->field_19 = 7;
    }
}
