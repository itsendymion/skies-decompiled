typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

typedef struct Fn80153DC8Stream {
    s32 count;
    char pad_004[0x38];
    u32 field_03c;
    u32 field_040;
    u32 field_044;
    u32 field_048;
    u32 field_04c;
    u32 field_050;
} Fn80153DC8Stream;

typedef struct Fn80153DC8StreamOwner {
    char pad_000[0x10];
    Fn80153DC8Stream *stream;
} Fn80153DC8StreamOwner;

typedef struct Fn80153DC8ResourceData {
    char pad_000[0x17a];
    u16 id;
} Fn80153DC8ResourceData;

typedef struct Fn80153DC8Resource {
    char pad_000[0x24];
    Fn80153DC8ResourceData *data;
} Fn80153DC8Resource;

typedef struct Fn80153DC8Work {
    s32 active;
    u32 field_004;
    u32 field_008;
    f32 field_00c;
    f32 field_010;
    u32 table_index;
    Fn80153DC8ResourceData *data;
    void *field_01c;
    void *field_020;
    s32 field_024;
} Fn80153DC8Work;

typedef struct Fn80153DC8TableEntry {
    char pad_000[4];
    void *field_004;
    char pad_008[0xc];
    void *field_014;
    void *field_018;
} Fn80153DC8TableEntry;

typedef struct Fn80153DC8Context {
    char pad_000[0x17a];
    u16 id;
    char pad_17c[0x4c];
    Fn80153DC8StreamOwner *stream_owner;
    char pad_1cc[0x1c];
    Fn80153DC8Resource *resource;
    char pad_1ec[0x50];
    Fn80153DC8Work *work;
} Fn80153DC8Context;

typedef struct Fn80153DC8Self {
    char pad_000[0x19];
    u8 state;
    char pad_01a[0xa];
    Fn80153DC8Context *context;
} Fn80153DC8Self;

extern Fn80153DC8TableEntry *route_owners[2];
extern char ship_follow_side_error[];
extern char ship_follow_side_leader_error[];
extern Fn80153DC8Resource *field_index_spawned_object(u32 id);
extern void debug_print_compiled_out(char *format, ...);
extern Fn80153DC8Work *arena_allocate_counted_flagged_list0(u32 count, u32 size);
extern void *memset(void *dest, int value, unsigned long size);
extern u32 ship_entry_index_by_id(u16 id);
extern void ship_route_owner_register_motion(u32, u32, u32, Fn80153DC8Context *, f32, f32);
extern void ship_context_build_matrix(void *, Fn80153DC8Context *, u32, u32, void *);
extern void arena_free_list0_clone(void *ptr);
extern void route_task_release(Fn80153DC8Self *self);

void ship_follow_side_transform(Fn80153DC8Self *self) {
    Fn80153DC8Context *context = self->context;
    Fn80153DC8Stream *stream;
    Fn80153DC8Work *work;
    Fn80153DC8Resource *resource;
    char *table;
    void *selected;
    u32 table_index;
    u32 value;
    char scratch[0x40];

    switch (self->state) {
    case 0:
    case 0xfe:
        self->state = 1;
        break;

    case 1:
        stream = context->stream_owner->stream;
        resource = field_index_spawned_object(stream->count > 14 ? stream->field_03c : 0);
        context->resource = resource;
        if (resource == 0) {
            debug_print_compiled_out(ship_follow_side_error, context->id);
        }

        self->state = 2;
        work = arena_allocate_counted_flagged_list0(1, 0x28);
        context->work = work;
        memset(work, 0, 0x28);

        table_index = ship_entry_index_by_id(context->resource->data->id);
        table = (char *)route_owners;
        if ((*(Fn80153DC8TableEntry **)(table + (table_index << 2)))->field_004 == 0) {
            debug_print_compiled_out(ship_follow_side_leader_error, context->id, context->resource->data->id);
        }

        work->table_index = table_index;
        work->data = context->resource->data;
        work->field_020 = (*(Fn80153DC8TableEntry **)(table + (table_index << 2)))->field_018;
        work->field_01c = (*(Fn80153DC8TableEntry **)(table + (table_index << 2)))->field_014;

        if (context->stream_owner->stream->count >= 19) {
            work->active = 1;
            stream = context->stream_owner->stream;
            work->field_004 = stream->count > 15 ? stream->field_040 : 0;
            stream = context->stream_owner->stream;
            work->field_008 = stream->count > 16 ? stream->field_044 : 0;
            stream = context->stream_owner->stream;
            value = stream->count > 17 ? stream->field_048 : 0;
            work->field_00c = (f32)value;
            stream = context->stream_owner->stream;
            value = stream->count > 18 ? stream->field_04c : 0;
            work->field_010 = (f32)value;
            work->field_00c = work->field_00c > 1.0f ? work->field_00c : 1.0f;
            work->field_010 = work->field_010 > 1.0f ? work->field_010 : 1.0f;
            if (context->stream_owner->stream->count >= 20) {
                stream = context->stream_owner->stream;
                work->field_024 = stream->count > 19 ? stream->field_050 : 0;
            } else {
                work->field_024 = 0;
            }

            ship_route_owner_register_motion(table_index, work->field_004, work->field_008, context,
                        work->field_00c, work->field_010);
        }
        /* fall through */
    case 2:
        work = context->work;
        selected = work->field_024 != 0 ? work->field_020 : work->field_01c;
        if (work->active != 0) {
            ship_context_build_matrix(selected, context, 0, 0, scratch);
        }
        break;

    case 0xff:
        arena_free_list0_clone(context->work);
        route_task_release(self);
        break;
    }
}
