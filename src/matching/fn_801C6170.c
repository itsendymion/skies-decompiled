typedef unsigned char u8;

typedef struct {
    char pad[0x18];
    u8 flags;
} TaskFlagFinishedSetUnk;

/* Sets bit 0x40 in a task's flag byte (+0x18). */
void task_flag_finished_set(TaskFlagFinishedSetUnk *arg0) {
    arg0->flags |= 0x40;
}
