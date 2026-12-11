typedef signed char s8;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct BattleQueueEndOfTurnTaskRecord {
    char pad_00[0x1C];
    u32 flags_1C;
} BattleQueueEndOfTurnTaskRecord;

typedef struct BattleQueueEndOfTurnTaskObject {
    s8 index_00;
} BattleQueueEndOfTurnTaskObject;

typedef struct BattleQueueEndOfTurnTaskInner {
    char pad_00[0x4C];
    BattleQueueEndOfTurnTaskObject *object_4C;
} BattleQueueEndOfTurnTaskInner;

typedef struct BattleQueueEndOfTurnTaskRoot {
    char pad_00[0x24];
    BattleQueueEndOfTurnTaskInner *inner_24;
} BattleQueueEndOfTurnTaskRoot;

typedef struct BattleQueueEndOfTurnTaskPayload {
    char pad_00[4];
    void *value_04;
    u8 group_08;
} BattleQueueEndOfTurnTaskPayload;

typedef struct BattleQueueEndOfTurnTaskNode {
    char pad_00[0x24];
    BattleQueueEndOfTurnTaskPayload *payload_24;
} BattleQueueEndOfTurnTaskNode;

extern BattleQueueEndOfTurnTaskRecord *battle_members[];
extern BattleQueueEndOfTurnTaskRoot *battle_character_find_by_id(s32 index);
extern BattleQueueEndOfTurnTaskNode *battle_task_node_create_counted(void (*callback)(void));
extern void arena_allocate_filled(void *out, int size, int value);
extern void battle_end_of_turn_drain_task(void);
extern void battle_end_of_turn_regeneration_task(void);

s32 battle_queue_end_of_turn_task(s32 mask, void *value, u8 group)
{
    s32 start;
    s8 end;
    s32 start_temp;
    s8 end_temp;
    s32 matched;

    if (group != 0) {
        start_temp = 4;
        end_temp = 12;
    } else {
        start_temp = 0;
        end_temp = 4;
    }

    start = start_temp;
    end = end_temp;

    for (; (s8)start < end; start++) {
        BattleQueueEndOfTurnTaskRoot *root = battle_character_find_by_id(start);

        if (root != 0) {
            BattleQueueEndOfTurnTaskObject *object = root->inner_24->object_4C;

            if (object->index_00 < 12) {
                matched = battle_members[object->index_00]->flags_1C & mask;
            } else {
                matched = 0;
            }

            if (matched != 0) {
                BattleQueueEndOfTurnTaskNode *node;
                BattleQueueEndOfTurnTaskPayload *payload;

                switch (mask) {
                case 0x00000080:
                    node = battle_task_node_create_counted(battle_end_of_turn_drain_task);
                    arena_allocate_filled(&node->payload_24, 0x0C, 0);
                    payload = node->payload_24;
                    payload->group_08 = group;
                    payload->value_04 = value;
                    return 1;
                case 0x00040000:
                    node = battle_task_node_create_counted(battle_end_of_turn_regeneration_task);
                    arena_allocate_filled(&node->payload_24, 0x0C, 0);
                    payload = node->payload_24;
                    payload->group_08 = group;
                    payload->value_04 = value;
                    return 1;
                default:
                    break;
                }
            }
        }
    }

    return 0;
}
