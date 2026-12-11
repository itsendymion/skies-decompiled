typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef signed short s16;

typedef struct SyncSequenceTaskTwinEntry {
    u32 offset;
    u32 index;
} SyncSequenceTaskTwinEntry;

typedef struct SyncSequenceTaskTwinList {
    s32 count;
    u32 value_04;
    SyncSequenceTaskTwinEntry entries[1];
} SyncSequenceTaskTwinList;

typedef struct SyncSequenceTaskTwinGroup {
    u8 pad_00[0x04];
    u32 value_04;
    u8 pad_08[0x08];
    SyncSequenceTaskTwinList *list_10;
} SyncSequenceTaskTwinGroup;

typedef struct SyncSequenceTaskTwinChild {
    u8 pad_000[0x1C8];
    SyncSequenceTaskTwinGroup *group_1C8;
    u8 pad_1CC[0x30];
    s16 index_1FC;
    u16 limit_1FE;
    u8 pad_200[0x6C];
    u8 payload_26C;
} SyncSequenceTaskTwinChild;

typedef struct SyncSequenceTaskTwinObject {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A[0x0A];
    SyncSequenceTaskTwinChild *child_24;
} SyncSequenceTaskTwinObject;

typedef struct SyncSequenceTaskTwinRecordPayload {
    s32 mode_00;
    void *value_04;
} SyncSequenceTaskTwinRecordPayload;

typedef struct SyncSequenceTaskTwinRecord {
    u32 kind_00;
    u32 id_04;
    u32 packed_08;
    SyncSequenceTaskTwinRecordPayload *payload_0C;
} SyncSequenceTaskTwinRecord;

typedef struct SyncSequenceTaskTwinGlobal {
    s32 previous_route_id_00;
    s32 route_id_04;
    u8 route_letter_08;
    u8 pad_09[0xB];
} SyncSequenceTaskTwinGlobal;

extern void actor_script_state_create(SyncSequenceTaskTwinObject *object);
extern SyncSequenceTaskTwinRecord *field_record_find_lowest(s32 kind, u32 id);
extern void script_task_destruct(void *value);
extern void switch_objects_restart(SyncSequenceTaskTwinChild *child);
extern void script_actor_step(SyncSequenceTaskTwinChild *child);
extern s32 switch_objects_advance_twin(SyncSequenceTaskTwinChild *child, s32 value);
extern s32 actor_poll_sync_record(SyncSequenceTaskTwinChild *child);
extern void actor_script_state_free(SyncSequenceTaskTwinChild *child);
extern SyncSequenceTaskTwinGlobal party_route;

static inline void initialize_sequence_bounds(SyncSequenceTaskTwinChild *child) {
    SyncSequenceTaskTwinList *list;
    SyncSequenceTaskTwinEntry *entry;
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

void sync_sequence_task_twin(SyncSequenceTaskTwinObject *object) {
    SyncSequenceTaskTwinObject *self = object;
    SyncSequenceTaskTwinChild *child = self->child_24;
    switch (self->state_19) {
    case 0: {
        initialize_sequence_bounds(self->child_24);
        actor_script_state_create(self);
        child->payload_26C = 1;
        self->state_19 = 1;
    }
    /* Initialization falls through to resource setup. */
    case 1: {
        SyncSequenceTaskTwinRecord *record;
        SyncSequenceTaskTwinRecordPayload *payload;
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
        if (switch_objects_advance_twin(child, 0) == 0) {
            self->state_19 = 1;
        }
        if (actor_poll_sync_record(child) == 2) {
            switch_objects_restart(child);
            self->state_19 = 1;
        }
        break;

    case 3:
    case 0xFE:
        break;
    case 4:
    case 0xFF:
        switch_objects_restart(child);
        actor_script_state_free(child);
        self->flags_18 |= 0x40;

        break;
    }

}
