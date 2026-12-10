typedef unsigned int u32;
typedef short s16;

extern void *battle_members[];
extern void *battle_piece_tasks[];

extern void battle_action_status_roll(void *context, s16 index, void *arg2, void *arg3);

static inline unsigned char *object_state(void *object) {
    return *(unsigned char **)((unsigned char *)object + 0x24);
}

void battle_action_status_roll_unless_2150(void *context, s16 index, void *arg2, void *arg3) {
    unsigned char *data = (unsigned char *)battle_members[index];

    if ((*(u32 *)(data + 0x1C) & 0x2150) != 0) {
        unsigned char *state = object_state(battle_piece_tasks[index]);

        *(s16 *)(state + 0x44) = -1;
        state = object_state(battle_piece_tasks[index]);
        *(int *)(state + 0x3C) = -1;
    } else {
        battle_action_status_roll(context, index, arg2, arg3);
    }
}
