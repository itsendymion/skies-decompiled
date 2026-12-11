typedef unsigned char u8;
typedef unsigned int u32;
typedef signed short s16;

typedef struct BattleCommandMotionPauseTaskOwner BattleCommandMotionPauseTaskOwner;
typedef struct BattleCommandMotionPauseTaskChild BattleCommandMotionPauseTaskChild;
typedef struct BattleCommandMotionPauseTaskState BattleCommandMotionPauseTaskState;
typedef struct BattleCommandMotionPauseTaskPayload BattleCommandMotionPauseTaskPayload;
typedef struct BattleCommandMotionPauseTaskNode BattleCommandMotionPauseTaskNode;

struct BattleCommandMotionPauseTaskState {
    u8 pad_00[0x50];
    u32 flags_50;
    u8 pad_54[0x98];
    u32 flags_EC;
};

struct BattleCommandMotionPauseTaskOwner {
    u8 pad_00[0x24];
    BattleCommandMotionPauseTaskChild *child_24;
};

struct BattleCommandMotionPauseTaskChild {
    u8 pad_00[0x4C];
    BattleCommandMotionPauseTaskState *state_4C;
};

struct BattleCommandMotionPauseTaskPayload {
    s16 count_00;
    u8 pad_02[2];
    BattleCommandMotionPauseTaskOwner *owner_04;
    u8 pad_08[0x5C];
    u32 flags_64;
    s16 limit_68;
    s16 limit_6A;
    u8 pad_6C[0xB8];
};

struct BattleCommandMotionPauseTaskNode {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A[0xA];
    BattleCommandMotionPauseTaskPayload *payload_24;
};

typedef struct {
    u8 pad_00[0x1C4];
    u32 active_count_1C4;
} BattleCommandMotionPauseTaskGlobals;

extern BattleCommandMotionPauseTaskGlobals battle_state;
extern int battle_command_task_abort_check(void *object, u8 *state);

void battle_command_motion_pause_task(BattleCommandMotionPauseTaskNode *node) {
    switch (node->state_19) {
    case 0:
        if (node->payload_24->count_00 < node->payload_24->limit_68) {
            break;
        }
        {
            u32 flags = node->payload_24->owner_04->child_24->state_4C->flags_EC;
            flags |= 0x20000000;
            node->payload_24->owner_04->child_24->state_4C->flags_EC = flags;
        }
        if ((node->payload_24->flags_64 & 0x8000) != 0) {
            node->state_19 = 2;
            return;
        }
        node->state_19 = 1;
        /* fall through */
    case 1:
        if (node->payload_24->count_00 >= node->payload_24->limit_6A) {
            u32 flags = node->payload_24->owner_04->child_24->state_4C->flags_EC;
            flags &= ~0x20000000;
            node->payload_24->owner_04->child_24->state_4C->flags_EC = flags;
            node->state_19 = 250;
            break;
        }
        break;
    case 2:
        if (node->payload_24->count_00 >= node->payload_24->limit_6A) {
            u32 flags = node->payload_24->owner_04->child_24->state_4C->flags_50;
            flags |= 0x00010000;
            node->payload_24->owner_04->child_24->state_4C->flags_50 = flags;
            node->state_19 = 250;
            break;
        }
        break;
    case 249:
        {
            u32 flags = node->payload_24->owner_04->child_24->state_4C->flags_EC;
            flags &= ~0x20000000;
            node->payload_24->owner_04->child_24->state_4C->flags_EC = flags;
        }
        /* fall through */
    case 250:
        node->flags_18 |= 0x40;
        battle_state.active_count_1C4--;
        return;
    }

    node->payload_24->count_00++;
    battle_command_task_abort_check((u8 *)node->payload_24 + 0x54, &node->state_19);
}
