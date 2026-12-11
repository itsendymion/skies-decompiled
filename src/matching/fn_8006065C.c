typedef signed short s16;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct BattleCommandFreezeNodeChannelsTaskResource {
    u8 pad_00[0x14];
    s16 threshold_14;
    s16 threshold_16;
    s16 index_18;
} BattleCommandFreezeNodeChannelsTaskResource;

typedef struct BattleCommandFreezeNodeChannelsTaskInner {
    u8 pad_00[0x4C];
    struct BattleCommandFreezeNodeChannelsTaskOwner *owner_4C;
} BattleCommandFreezeNodeChannelsTaskInner;

typedef struct BattleCommandFreezeNodeChannelsTaskArg1 {
    u8 pad_00[0x24];
    BattleCommandFreezeNodeChannelsTaskInner *inner_24;
} BattleCommandFreezeNodeChannelsTaskArg1;

typedef struct BattleCommandFreezeNodeChannelsTaskOwner {
    u8 pad_00[0x154];
    struct BattleCommandFreezeNodeChannelsTaskEntry *table_154;
} BattleCommandFreezeNodeChannelsTaskOwner;

typedef struct BattleCommandFreezeNodeChannelsTaskEntry {
    u8 pad_00[0x34];
} BattleCommandFreezeNodeChannelsTaskEntry;

typedef struct BattleCommandFreezeNodeChannelsTaskPayload {
    s16 count_00;
    u8 pad_02[0x02];
    BattleCommandFreezeNodeChannelsTaskArg1 *arg1_04;
    void *data_08;
    s16 count_0C;
    s16 count_0E;
    BattleCommandFreezeNodeChannelsTaskResource *resource_10;
} BattleCommandFreezeNodeChannelsTaskPayload;

typedef struct BattleCommandFreezeNodeChannelsTaskTask {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A[0x0A];
    BattleCommandFreezeNodeChannelsTaskPayload *payload_24;
} BattleCommandFreezeNodeChannelsTaskTask;

typedef struct BattleCommandFreezeNodeChannelsTaskGlobals {
    u8 pad_00[0x1C4];
    int pending_1C4;
} BattleCommandFreezeNodeChannelsTaskGlobals;

extern BattleCommandFreezeNodeChannelsTaskGlobals battle_state;
extern s16 chunk_edit_material_words_count_save_restore(BattleCommandFreezeNodeChannelsTaskEntry *entry, void *buffer, int channel, int mode);
extern void chunk_edit_write_material_words(BattleCommandFreezeNodeChannelsTaskEntry *entry, int value, int channel, int mode,
                        int layer, int unused);
extern void chunk_edit_strip_header_bits(BattleCommandFreezeNodeChannelsTaskEntry *entry, int value, u8 mode);
extern int arena_allocate_filled(void **out, int size, u8 value);
extern void battle_command_task_abort_check(BattleCommandFreezeNodeChannelsTaskResource *resource, u8 *state);
extern void arena_free_list0_clone(void *value);

void battle_command_freeze_node_channels_task(BattleCommandFreezeNodeChannelsTaskTask *task) {
    BattleCommandFreezeNodeChannelsTaskPayload *payload = task->payload_24;
    BattleCommandFreezeNodeChannelsTaskEntry *entry = payload->arg1_04->inner_24->owner_4C->table_154 +
                             payload->resource_10->index_18;

    switch (task->state_19) {
    case 0:
        payload->count_0C = chunk_edit_material_words_count_save_restore(entry, 0, 0, 0);
        payload->count_0E += chunk_edit_material_words_count_save_restore(entry, 0, 1, 0);
        if ((payload->count_0C + payload->count_0E) == 0) {
            task->state_19 = 0xFA;
            return;
        }

        arena_allocate_filled(&payload->data_08,
                    (payload->count_0C + payload->count_0E) * 4, 0);
        chunk_edit_material_words_count_save_restore(entry, payload->data_08, 0, 0);
        chunk_edit_material_words_count_save_restore(entry, (u8 *)payload->data_08 + payload->count_0C * 4, 1, 0);
        task->state_19 = 1;
        break;

    case 1:
        if (payload->count_00 >= payload->resource_10->threshold_14) {
            chunk_edit_strip_header_bits(entry, 0x800, 0);
            chunk_edit_write_material_words(entry, -0x100, 0, 1, 0, 0);
            chunk_edit_write_material_words(entry, -0x100, 0, 1, 1, 0);
            task->state_19 = 2;
            break;
        }
        break;

    case 2:
        if (payload->count_00 >= payload->resource_10->threshold_16) {
            chunk_edit_material_words_count_save_restore(entry, payload->data_08, 0, 1);
            chunk_edit_material_words_count_save_restore(entry, (u8 *)payload->data_08 + payload->count_0C * 4, 1, 1);
            task->state_19 = 0xFA;
            break;
        }
        break;

    case 0xF9:
        chunk_edit_material_words_count_save_restore(entry, payload->data_08, 0, 1);
        chunk_edit_material_words_count_save_restore(entry, (u8 *)payload->data_08 + payload->count_0C * 4, 1, 1);
        /* fall through */
    case 0xFA:
        if (payload->data_08 != 0) {
            arena_free_list0_clone(payload->data_08);
        }
        task->flags_18 |= 0x40;
        battle_state.pending_1C4--;
        return;

    default:
        break;
    }

    payload->count_00++;
    battle_command_task_abort_check(payload->resource_10, &task->state_19);
}
