typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef signed short s16;

typedef struct SyncSequenceTaskEntry {
    u32 offset;
    u32 index;
} SyncSequenceTaskEntry;

typedef struct SyncSequenceTaskList {
    s32 count;
    u32 value_04;
    SyncSequenceTaskEntry entries[1];
} SyncSequenceTaskList;

typedef struct SyncSequenceTaskGroup {
    u8 pad_00[0x04];
    u32 value_04;
    u8 pad_08[0x08];
    SyncSequenceTaskList *list_10;
} SyncSequenceTaskGroup;

typedef struct SyncSequenceTaskChild {
    u8 pad_000[0x1C8];
    SyncSequenceTaskGroup *group_1C8;
    void *resource_1CC;
    u8 pad_1D0[0x2C];
    s16 index_1FC;
    u16 limit_1FE;
    u8 pad_200[0x6C];
    u8 payload_26C;
} SyncSequenceTaskChild;

typedef struct SyncSequenceTaskObject {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A[0x0A];
    SyncSequenceTaskChild *child_24;
} SyncSequenceTaskObject;

typedef struct SyncSequenceTaskRecordPayload {
    s32 mode_00;
    void *value_04;
} SyncSequenceTaskRecordPayload;

typedef struct SyncSequenceTaskRecord {
    u32 kind_00;
    u32 id_04;
    u32 packed_08;
    SyncSequenceTaskRecordPayload *payload_0C;
} SyncSequenceTaskRecord;

typedef struct SyncSequenceTaskGlobal {
    s32 previous_route_id_00;
    s32 route_id_04;
    u8 route_letter_08;
    u8 pad_09[0xB];
} SyncSequenceTaskGlobal;

extern void actor_script_state_create(SyncSequenceTaskObject *object);
extern SyncSequenceTaskRecord *field_record_find_lowest(s32 kind, u32 id);
extern void script_task_destruct(void *value);
extern void switch_objects_restart(SyncSequenceTaskChild *child);
extern void script_actor_step(SyncSequenceTaskChild *child);
extern s32 switch_objects_advance(SyncSequenceTaskChild *child, s32 value);
extern s32 actor_poll_sync_record(SyncSequenceTaskChild *child);
extern void actor_script_state_free(SyncSequenceTaskChild *child);
extern SyncSequenceTaskGlobal party_route;
extern void switch_objects_kill_restart(SyncSequenceTaskChild *child);
extern void field_data_drop_node(void *resource);
extern void arena_free_list0(void *resource);

static inline void initialize_sequence_bounds(SyncSequenceTaskChild *child) {
    SyncSequenceTaskList *list;
    SyncSequenceTaskEntry *entry;
    u32 max;
    s32 limit;
    s32 i;

    max = 0;
    child->index_1FC = 0;
    list = child->group_1C8->list_10;
    entry = list->entries;
    limit = list->count - 1;
    i = 1;
    for (; i < limit; i += 2) {
        if (entry->index > max) {
            max = entry->index;
        }
        entry++;
    }
    child->limit_1FE = max + 1;
}

void sync_sequence_task(SyncSequenceTaskObject *object) {
    SyncSequenceTaskObject *self = object;
    SyncSequenceTaskChild *child = self->child_24;
    switch (self->state_19) {
    case 0: {
        initialize_sequence_bounds(self->child_24);
        actor_script_state_create(self);
        child->payload_26C = 1;
        self->state_19 = 1;
    }
    /* Initialization falls through to resource setup. */
    case 1: {
        SyncSequenceTaskRecord *record;
        SyncSequenceTaskRecordPayload *payload;
        s32 state;

        record = field_record_find_lowest(9, child->group_1C8->value_04 & 0xFFFF);
        if (record != 0) {
            payload = record->payload_0C;
            payload->mode_00 = 2;
            state = record->packed_08 >> 16;
            if (state < 3) {
                script_task_destruct(payload->value_04);
            }
            switch (state) {
            case 1:
                self->state_19 = 2;
                break;
            case 2:
                switch_objects_restart(child);
                break;
            }
        }
    }
        {
            s32 in_special_range = 0;
            if (party_route.route_id_04 >= 500 && party_route.route_id_04 < 600) {
                in_special_range = 1;
            }
            if ((in_special_range ? 1 : 0) == 0) {
                script_actor_step(child);
            }
        }
        break;

    case 2:
        {
            s32 in_special_range = 0;
            if (party_route.route_id_04 >= 500 && party_route.route_id_04 < 600) {
                in_special_range = 1;
            }
            if ((in_special_range ? 1 : 0) == 0) {
                script_actor_step(child);
            }
        }
        if (switch_objects_advance(child, 0) == 0) {
            self->state_19 = 1;
        }
        switch (actor_poll_sync_record(child)) {
        case 2:
            switch_objects_restart(child);
            self->state_19 = 1;
            break;
        case 3:
            self->flags_18 |= 0x20;
            self->state_19 = 4;
            break;
        }
        break;

    case 3:
    case 0xFE:
        break;
    case 4:
        actor_script_state_free(self->child_24);
        switch_objects_kill_restart(child);
        self->flags_18 |= 0x40;
        field_data_drop_node(child->resource_1CC);
        if (child->resource_1CC != 0) {
            arena_free_list0(child->resource_1CC);
        }
        break;
    case 0xFF:
        actor_script_state_free(self->child_24);
        switch_objects_restart(child);
        self->flags_18 |= 0x40;

        break;
    }

}
