typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct ActorPollSyncRecordChild {
    u8 pad_00[0x04];
    u32 id_04;
} ActorPollSyncRecordChild;

typedef struct ActorPollSyncRecordRoot {
    u8 pad_000[0x1C8];
    ActorPollSyncRecordChild* child_1C8;
} ActorPollSyncRecordRoot;

typedef struct ActorPollSyncRecordPayload {
    s32 mode_00;
    void* value_04;
} ActorPollSyncRecordPayload;

typedef struct ActorPollSyncRecordRecord {
    u32 kind_00;
    u32 id_04;
    u32 packed_08;
    ActorPollSyncRecordPayload* payload_0C;
} ActorPollSyncRecordRecord;

extern ActorPollSyncRecordRecord* field_record_find_lowest(s32 kind, u32 id);
extern void script_task_destruct(void* value);

/*
 * Polls the kind-9 sync record of an actor's +0x1C8 context and returns its
 * status (high half of +0x08), or 0 when the actor, context or record is
 * missing. Statuses below 3 also destroy the record's script task.
 */
s32 actor_poll_sync_record(ActorPollSyncRecordRoot* root) {
    ActorPollSyncRecordChild* child;
    ActorPollSyncRecordRecord* record;
    ActorPollSyncRecordPayload* payload;
    s32 result;

    if (root == 0) {
        goto fail;
    }

    child = root->child_1C8;
    if (child == 0) {
        goto fail;
    }

    record = field_record_find_lowest(9, child->id_04 & 0xFFFF);
    if (record == 0) {
        goto fail;
    }

    payload = record->payload_0C;
    /* Always marks the payload with mode 2; payload_0C is not null-checked. */
    payload->mode_00 = 2;
    result = record->packed_08 >> 16;
    /* Statuses 0..2: destroy the script task (script_task_destruct = scptTskDestruct). */
    if (result < 3) {
        script_task_destruct(payload->value_04);
    }

    return result;

fail:
    return 0;
}
