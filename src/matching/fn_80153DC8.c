typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

typedef struct ShipFollowSideTransformStream {
    s32 count;
    char pad_004[0x38];
    u32 field_03c;
    u32 field_040;
    u32 field_044;
    u32 field_048;
    u32 field_04c;
    u32 field_050;
} ShipFollowSideTransformStream;

typedef struct ShipFollowSideTransformStreamOwner {
    char pad_000[0x10];
    ShipFollowSideTransformStream *stream;
} ShipFollowSideTransformStreamOwner;

typedef struct ShipFollowSideTransformResourceData {
    char pad_000[0x17a];
    u16 id;
} ShipFollowSideTransformResourceData;

typedef struct ShipFollowSideTransformResource {
    char pad_000[0x24];
    ShipFollowSideTransformResourceData *data;
} ShipFollowSideTransformResource;

typedef struct ShipFollowSideTransformWork {
    s32 active;
    u32 field_004;
    u32 field_008;
    f32 field_00c;
    f32 field_010;
    u32 table_index;
    ShipFollowSideTransformResourceData *data;
    void *field_01c;
    void *field_020;
    s32 field_024;
} ShipFollowSideTransformWork;

typedef struct ShipFollowSideTransformTableEntry {
    char pad_000[4];
    void *field_004;
    char pad_008[0xc];
    void *field_014;
    void *field_018;
} ShipFollowSideTransformTableEntry;

typedef struct ShipFollowSideTransformContext {
    char pad_000[0x17a];
    u16 id;
    char pad_17c[0x4c];
    ShipFollowSideTransformStreamOwner *stream_owner;
    char pad_1cc[0x1c];
    ShipFollowSideTransformResource *resource;
    char pad_1ec[0x50];
    ShipFollowSideTransformWork *work;
} ShipFollowSideTransformContext;

typedef struct ShipFollowSideTransformSelf {
    char pad_000[0x19];
    u8 state;
    char pad_01a[0xa];
    ShipFollowSideTransformContext *context;
} ShipFollowSideTransformSelf;

extern ShipFollowSideTransformTableEntry *route_owners[2];
extern char ship_follow_side_error[];
extern char ship_follow_side_leader_error[];
extern ShipFollowSideTransformResource *field_index_spawned_object(u32 id);
extern void debug_print_compiled_out(char *format, ...);
extern ShipFollowSideTransformWork *arena_allocate_counted_flagged_list0(u32 count, u32 size);
extern void *memset(void *dest, int value, unsigned long size);
extern u32 ship_entry_index_by_id(u16 id);
extern void ship_route_owner_register_motion(u32, u32, u32, ShipFollowSideTransformContext *, f32, f32);
extern void ship_context_build_matrix(void *, ShipFollowSideTransformContext *, u32, u32, void *);
extern void arena_free_list0_clone(void *ptr);
extern void route_task_release(ShipFollowSideTransformSelf *self);

void ship_follow_side_transform(ShipFollowSideTransformSelf *self) {
    ShipFollowSideTransformContext *context = self->context;
    ShipFollowSideTransformStream *stream;
    ShipFollowSideTransformWork *work;
    ShipFollowSideTransformResource *resource;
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
        if ((*(ShipFollowSideTransformTableEntry **)(table + (table_index << 2)))->field_004 == 0) {
            debug_print_compiled_out(ship_follow_side_leader_error, context->id, context->resource->data->id);
        }

        work->table_index = table_index;
        work->data = context->resource->data;
        work->field_020 = (*(ShipFollowSideTransformTableEntry **)(table + (table_index << 2)))->field_018;
        work->field_01c = (*(ShipFollowSideTransformTableEntry **)(table + (table_index << 2)))->field_014;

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
