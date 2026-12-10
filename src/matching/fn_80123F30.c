typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

typedef struct Fn80123F30Stream {
    s32 kind;
    u8 pad_004[0x38];
    u32 value_03c;
} Fn80123F30Stream;

typedef struct Fn80123F30StreamOwner {
    u8 pad_000[0x10];
    Fn80123F30Stream *stream;
} Fn80123F30StreamOwner;

typedef struct Fn80123F30ResourceData {
    u8 pad_000[0x17a];
    u16 id;
    u8 pad_17c[0xc0];
    void *object_23c;
} Fn80123F30ResourceData;

typedef struct Fn80123F30Resource {
    u8 pad_000[0x24];
    Fn80123F30ResourceData *data;
} Fn80123F30Resource;

typedef struct Fn80123F30Work {
    s32 active;
    void *object_004;
} Fn80123F30Work;

typedef struct Fn80123F30Context {
    u8 pad_000[0x100];
    void *resource_100;
    u8 pad_104[0x76];
    u16 id_17a;
    u8 pad_17c[0x4c];
    Fn80123F30StreamOwner *stream_owner_1c8;
    u8 pad_1cc[0x1c];
    Fn80123F30Resource *resource_1e8;
    u8 pad_1ec[0x50];
    Fn80123F30Work *work_23c;
} Fn80123F30Context;

typedef struct Fn80123F30Self {
    u8 pad_000[0x19];
    u8 state_19;
    u8 pad_01a[0xa];
    Fn80123F30Context *context_24;
} Fn80123F30Self;

extern const f32 lbl_8034A75C;

extern void texture_cache_register_list(void *resource);
extern void actor_script_state_create(Fn80123F30Self *self);
extern void *field_record_spawned_object(u32 id);
extern void debug_print_compiled_out(char *format, ...);
extern void *arena_allocate_counted_flagged_list0(u32 count, u32 size);
extern void *memset(void *dest, int value, unsigned long size);
extern void actor_switch_motion(s32 target, Fn80123F30Context *context, f32 phase);
extern void ship_context_build_matrix(void *destination, Fn80123F30Context *context,
                        void *position_offset, void *rotation_offset,
                        void *callback);
extern s32 script_actor_step(Fn80123F30Context *context);
extern void ship_actor_draw_static(Fn80123F30Context *context, void *nested);
extern void arena_free_list0_clone(void *resource);
extern void actor_script_state_free(Fn80123F30Context *context);
extern void texture_cache_release_list(void *resource, s32 mode);
extern void route_task_release(Fn80123F30Self *self);

extern int fn_8025EF48(const char *, const char *, u32);
extern void ship_actor_draw_animated(Fn80123F30Context *, void *);
void ship_escort_task(Fn80123F30Self *self)
{
    Fn80123F30Context *context;
    Fn80123F30Stream *stream;
    Fn80123F30Resource *resource;
    Fn80123F30Work *work;
    u8 callback[0x40];

    context = self->context_24;
    switch (self->state_19) {
    case 0:
    case 0xfe:
        texture_cache_register_list(context->resource_100);
        actor_script_state_create(self);
        self->state_19 = 1;
        return;

    case 1:
        stream = context->stream_owner_1c8->stream;
        resource = field_record_spawned_object(stream->kind > 14 ? stream->value_03c : 0);
        context->resource_1e8 = resource;
        if (resource == 0) {
            debug_print_compiled_out("Leader Ship Is Nothing %d", context->id_17a);
        }

        self->state_19 = 2;
        if (fn_8025EF48((char *)*(void **)((u8 *)context->resource_1e8->data + 0x1C8) + 0x24, "sb_enemy", 8) != 0) {
            debug_print_compiled_out("Leader Ship Is Miss Match %s", (char *)*(void **)((u8 *)context->resource_1e8->data + 0x1C8) + 0x24);
        }
        work = arena_allocate_counted_flagged_list0(1, 8);
        memset(work, 0, 8);
        context->work_23c = work;
        work->object_004 = context->resource_1e8->data->object_23c;

        /* fall through */
    case 2:
        work = context->work_23c;
        ship_context_build_matrix((u8 *)work->object_004 + 0xb0,
                    context, 0, 0, callback);
        if (script_actor_step(self->context_24) != 0) {
            return;
        }
        if (*(u32 *)((u8 *)context + 0xE8) != 0) {
            ship_actor_draw_animated(context, callback);
        } else {
            ship_actor_draw_static(context, callback);
        }
        return;

    case 0xff:
        arena_free_list0_clone(context->work_23c);
        actor_script_state_free(self->context_24);
        if (context->resource_100 != 0) {
            texture_cache_release_list(context->resource_100, 0);
        }
        route_task_release(self);
        return;

    default:
        return;
    }
}
