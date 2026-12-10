typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef struct Task Task;
typedef void (*Callback)(Task *);
typedef struct List {
    int count;
    u32 words[];
} List;
typedef struct Descriptor {
    u32 kind;
    int id;
    u8 rest08[8];
    List *list;
    u8 rest14[0x10];
    char name[0x14];
    union {
        Callback callback;
        Task *task;
    } owner;
    u8 rest3c[0x2c];
} Descriptor;
typedef struct Group {
    int count;
    Descriptor *records;
    int flags, index, state;
} Group;
typedef struct Payload {
    u16 original_id;
    u8 rest02[0x178];
    u16 id;
    u8 rest17c[0x4c];
    Descriptor *descriptor;
    Group *group;
    u8 rest1d0[0x0c];
    int delta;
    u8 rest1e0[0x8c];
    u8 enabled;
} Payload;
struct Task {
    Callback callback;
    u8 rest04[0x20];
    Payload *payload;
};
extern Task *effect_copy_child_tasks[64];
extern Task *window_task_layer;
static const char same_id[] = "EFFECT COPY: TASKNUM SAME #%d";
static const char missing[] = "EFFECT COPY: NO EFF_MAN #%d";
/* Retail string pool ends at 0x802B0FD0, including three trailing alignment bytes. */
static const char manager_name[12] = "eff_man2";
extern void *field_index_spawned_object(u32);
extern void debug_print_compiled_out(const char *, ...);
extern void *arena_allocate_list0(u32);
extern void *words_copy_block(void *, const void *, unsigned int);
extern char *fn_8025F120(char *, const char *);
extern void sync_sequence_task(Task *);
extern Task *effect_actor_task_create(Task *, Callback, u16, Descriptor *);
extern void field_data_register_mode0(void *, void *, void *);

/* Clone the effect manager and its enabled child effects into a new ID range. */
Task *effect_manager_copy(u16 from, u16 to) {
    Task *root;
    Task *child;
    Task **saved;
    Payload *payload;
    int i;
    int length;
    int delta;
    int count;
    u32 *words;
    Group *group;
    Descriptor *record;
    Descriptor *first;
    if (from == to)
        debug_print_compiled_out(same_id, from);
    root = field_index_spawned_object(from);
    if (!root)
        debug_print_compiled_out(missing, from);
    delta = to - from;
    payload = root->payload;
    length = payload->descriptor->list->count;
    saved = effect_copy_child_tasks;
    count = 0;
    words = payload->descriptor->list->words;
    for (i = 1; i < length - 1; i += 2) {
        u32 key = words[i];
        child = field_index_spawned_object(key);
        if (child && child->payload->enabled == 1)
            count++;
        *saved++ = child;
    }
    group = arena_allocate_list0(sizeof(Group) + (count + 1) * sizeof(Descriptor));
    group->count = count + 1;
    first = record = group->records = (Descriptor *)(group + 1);
    group->flags = group->index = group->state = 0;
    words_copy_block(record, payload->descriptor, sizeof(*record));
    record->id = payload->id + delta;
    record->owner.callback = root->callback;
    record++;
    saved = effect_copy_child_tasks;
    for (i = 1; i < length - 1; i += 2) {
        child = *saved++;
        if (child) {
            Payload *child_payload = child->payload;
            if (child_payload->enabled == 1) {
                Descriptor *source = child_payload->descriptor;
                words_copy_block(record, source, sizeof(*source));
                record->id = source->id + delta;
                record->owner.callback = child->callback;
                record++;
            }
        }
    }
    record = first + 1;
    fn_8025F120(first->name, manager_name);
    first->owner.task = 0;
    root = effect_actor_task_create(window_task_layer, sync_sequence_task, 0, first);
    payload = root->payload;
    payload->delta = to - from;
    payload->original_id = from;
    payload->id = to;
    for (i = 1; i < count + 1; record++, i++) {
        Callback callback = record->owner.callback;
        record->owner.task = 0;
        effect_actor_task_create(root, callback, 0, record);
    }
    field_data_register_mode0((void *)0x7fff, group, 0);
    record = group->records;
    i = group->count;
    do {
        payload = record->owner.task->payload;
        payload->delta = delta;
        payload->original_id = payload->id;
        payload->id += delta;
        record++;
    } while (--i);
    root->payload->group = group;
    return root;
}
