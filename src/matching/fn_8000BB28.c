typedef unsigned char u8;
typedef unsigned int u32;
typedef signed short s16;
typedef struct Record {
    void *model;
    u32 field4;
    u32 *animation;
    void *extra;
    u8 pad10[6];
    s16 resource;
    s16 type;
    u8 pad1A[0x26];
    void *handle;
    u8 pad44[8];
} Record;
typedef struct Extra {
    u8 pad[0x4C];
    void *nested;
    u32 flags;
} Extra;
typedef struct Payload {
    Record record;
    Extra *extra;
    u32 flags;
    u32 field54;
} Payload;
typedef struct Resource {
    u8 pad[8];
    void *data;
} Resource;
typedef struct Entry {
    Record *records;
    Resource *resource;
    Payload **runtime;
    u32 fieldC;
    void *extra;
} Entry;
typedef struct State {
    u8 pad[0x20];
    int selected;
    u32 field24;
    Entry *entries;
} State;
typedef struct Object {
    u8 pad[0x24];
    Payload *payload;
} Object;
extern State battle_stage_state;
extern void *task_layer4;
extern void battle_model_record_first_chunk_item(void *, u32 **, int), battle_model_record_read_chunk_value(void *, void **, int, int);
extern void *battle_stage_task_kind_callback(int);
extern Object *task_set_task(void *, void *);
extern void arena_allocate_filled(void *, u32, int);
extern void *texture_cache_register_list(void *);
extern void chunk_edit_set_flag_4000_file(void *);
extern int battle_ninja_has_chunk_tag_2a(void *);
extern void battle_model_tree_build_alpha_table(void *, void *);
void battle_stage_object_create(u8 index) {
    u32 *resource;
    void *extra;
    State *state = &battle_stage_state;
    Object *object = 0;
    Payload *p;
    int resource_index = state->entries[state->selected].records[index].resource;
    int type = state->entries[state->selected].records[index].type;
    battle_model_record_first_chunk_item(state->entries[state->selected].resource->data, &resource, resource_index);
    switch (type) {
    case 7:
    case 8:
    case 15:
    case 16:
    case 17:
    case 18:
    case 19:
    case 20:
        battle_model_record_read_chunk_value(state->entries[state->selected].resource->data, &extra, 0, resource_index);
        break;
    }
    switch (type) {
    case 1:
    case 7:
    case 15:
        object = task_set_task(task_layer4, battle_stage_task_kind_callback(0));
        break;
    case 2:
    case 3:
    case 4:
    case 5:
    case 13:
    case 17:
    case 18:
    case 19:
    case 20:
        object = task_set_task(task_layer4, battle_stage_task_kind_callback(1));
        break;
    case 6:
    case 8:
    case 16:
        object = task_set_task(task_layer4, battle_stage_task_kind_callback(2));
        break;
    case 9:
    case 10:
    case 11:
    case 12:
    case 14:
        object = task_set_task(task_layer4, battle_stage_task_kind_callback(3));
        break;
    }
    arena_allocate_filled(&object->payload, 0x58, 0);
    p = object->payload;
    p->record = state->entries[state->selected].records[index];
    p->record.animation = resource + 2;
    state->entries[state->selected].runtime[index] = p;
    if (*p->record.animation)
        p->record.handle = texture_cache_register_list(p->record.animation);
    else
        p->record.animation = 0;
    p->record.model = (void *)resource[0];
    switch (type) {
    case 7:
    case 8:
    case 15:
    case 16:
    case 17:
    case 18:
    case 19:
    case 20:
        p->record.extra = extra;
        break;
    }
    state->entries[state->selected].records[index] = p->record;
    if (type != 255) {
        arena_allocate_filled(&p->extra, 0x54, 0);
        state->entries[state->selected].extra = p->extra;
        chunk_edit_set_flag_4000_file(p->record.model);
    }
    switch (type) {
    case 6:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 14:
    case 16:
        if (battle_ninja_has_chunk_tag_2a(*(void **)(*(u8 **)((u8 *)p->record.model + 0x2C) + 0x2C)) == 1) {
            Extra *x = p->extra;
            arena_allocate_filled(&x->nested, 12, 0);
            battle_model_tree_build_alpha_table(x->nested, p->record.model);
            p->extra->flags |= 0x40000000u;
        }
        break;
    }
}
