typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef signed short s16;

typedef struct Fn800A39E0Entry {
    u32 offset;
    u32 index;
} Fn800A39E0Entry;

typedef struct Fn800A39E0List {
    s32 count;
    u32 value_04;
    Fn800A39E0Entry entries[1];
} Fn800A39E0List;

typedef struct Fn800A39E0Group {
    u8 pad_00[0x04];
    u32 value_04;
    u8 pad_08[0x08];
    Fn800A39E0List *list_10;
} Fn800A39E0Group;

typedef struct Fn800A39E0Child {
    u8 pad_000[0x1C8];
    Fn800A39E0Group *group_1C8;
    void *resource_1CC;
    u8 pad_1D0[0x2C];
    s16 index_1FC;
    u16 limit_1FE;
    u8 pad_200[0x6C];
    u8 payload_26C;
} Fn800A39E0Child;

typedef struct Fn800A39E0Object {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A[0x0A];
    Fn800A39E0Child *child_24;
} Fn800A39E0Object;

typedef struct Fn800A39E0RecordPayload {
    s32 mode_00;
    void *value_04;
} Fn800A39E0RecordPayload;

typedef struct Fn800A39E0Record {
    u32 kind_00;
    u32 id_04;
    u32 packed_08;
    Fn800A39E0RecordPayload *payload_0C;
} Fn800A39E0Record;

typedef struct Fn800A39E0Global {
    s32 previous_route_id_00;
    s32 route_id_04;
    u8 route_letter_08;
    u8 pad_09[0xB];
} Fn800A39E0Global;

extern void actor_script_state_create(Fn800A39E0Object *object);
extern Fn800A39E0Record *field_record_find_lowest(s32 kind, u32 id);
extern void script_task_destruct(void *value);
extern void switch_objects_restart(Fn800A39E0Child *child);
extern void script_actor_step(Fn800A39E0Child *child);
extern s32 switch_objects_advance(Fn800A39E0Child *child, s32 value);
extern s32 actor_poll_sync_record(Fn800A39E0Child *child);
extern void actor_script_state_free(Fn800A39E0Child *child);
extern Fn800A39E0Global party_route;
extern void switch_objects_kill_restart(Fn800A39E0Child *child);
extern void field_data_drop_node(void *resource);
extern void arena_free_list0(void *resource);

static inline void initialize_sequence_bounds(Fn800A39E0Child *child) {
    Fn800A39E0List *list;
    Fn800A39E0Entry *entry;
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

void sync_sequence_task(Fn800A39E0Object *object) {
    Fn800A39E0Object *self = object;
    Fn800A39E0Child *child = self->child_24;
    switch (self->state_19) {
    case 0: {
        initialize_sequence_bounds(self->child_24);
        actor_script_state_create(self);
        child->payload_26C = 1;
        self->state_19 = 1;
    }
    /* Initialization falls through to resource setup. */
    case 1: {
        Fn800A39E0Record *record;
        Fn800A39E0RecordPayload *payload;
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
