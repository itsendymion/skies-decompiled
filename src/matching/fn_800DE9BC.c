#define NULL ((void *)0)

typedef unsigned char u8;
typedef signed char s8;
typedef signed short s16;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;

typedef struct Payload {
    s32 mode;
} Payload;

typedef struct Request {
    s8 status;
    u8 first;
    u8 second;
    u8 pad3;
    s32 epoch;
} Request;

typedef struct Resource {
    u32 count;
} Resource;

/* Common 16-byte table record; search keys initialise only the first three words. */
typedef struct Record {
    u32 kind;
    u32 id;
    u32 value;
    Payload *payload;
} Record;

typedef struct Lookup {
    u8 pad0[0x24];
    u32 id;
} Lookup;

typedef struct Controller {
    u8 pad0[0x10];
    Lookup *data;
} Controller;

typedef struct Route {
    u8 pad0[0x1c];
    float progress;
    u8 pad20[0x148];
    s16 state;
    u8 pad16a[0x5e];
    Controller *controller;
    u8 pad1cc[0x20];
    u8 flag;
    u8 first;
    u8 second;
    u8 pad1ef[0x4d];
    Request *request;
    u8 pad240[0x10];
    float delta;
    u8 pad254[8];
    void *pending;
    Resource *resource;
    void **list;
    Payload *payload;
} Route;

typedef struct Task {
    u8 pad0[0x24];
    Route *route;
} Task;

typedef struct NameContext {
    s32 number;
    u32 pad4;
    s8 letter;
} NameContext;

extern NameContext party_route;
extern char *field_directory;
extern s32 main_frame_count;
extern s8 route_file_suffix_letters[];
extern char route_file_name_format[];

extern s32 route_parameter_count_at_least(Route *route, u32 threshold);
extern Record *field_record_find_matching(int (*predicate)(const Record *, const Record *), void *key);
extern int gate_records_same_group_other_id(const Record *, const Record *);
extern int gate_records_same(const Record *, const Record *);
extern void menu_release_route_task(void *task);
extern void arena_free_list0(void *value);
extern void arena_free_list0_clone(void *value);
extern void *arena_allocate_list0(u32 size);
extern void route_file_drop_node(int id, void *target);
extern void texture_cache_release_archive(void *resource, s32 value);
extern s16 collision_pool_release(u16 selector);
extern u16 route_loader_next_state(Route *route);
extern s32 model_load_background_status(void *handle);
extern s32 model_load_background_flag(void);
extern Resource *model_load_take_background(void *handle);
extern void model_load_cancel_background(void *handle);
extern void *model_load_start_background(void *owner, char *name);
extern int fn_8025CB24(char *destination, const char *format, ...);
extern s16 ground_links_wire(s32 pool, void *block);
extern int light_area_file_register(int id, void *value);
extern void *route_script_spawn_new(void *allocator, s32 selector, Resource *table);
extern int unit_value_step_to_end(float *value, float delta);
extern int field_message_post(u32 field0, u32 field4, u32 field8, u32 fieldC);
extern int field_record_remove(u32 kind, u32 id, u32 value);

static inline Record *lookup(Route *r, u32 category,
                             int (*predicate)(const Record *, const Record *)) {
    Record *found = NULL;
    Record key;

    if (route_parameter_count_at_least(r, 9)) {
        u32 id = r->controller->data->id;
        key.kind = 7;
        key.id = id;
        key.value = category << 16;
        found = field_record_find_matching(predicate, &key);
    }
    return found;
}

static inline Record *search(int (*predicate)(const Record *, const Record *), u32 id,
                             u32 category) {
    Record key;

    key.kind = 7;
    key.id = id;
    key.value = category << 16;
    return field_record_find_matching(predicate, &key);
}

static inline Record *find_record(Route *r, u32 category) {
    Record *found = NULL;

    if (route_parameter_count_at_least(r, 9)) {
        found = search(gate_records_same, r->controller->data->id, category);
    }
    return found;
}

static inline void mark_record(Route *r, u32 category) {
    if (r) {
        Record *rec = find_record(r, category);
        if (rec && rec->payload) {
            rec->payload->mode = 2;
        }
    }
}

static inline int conflict(Route *r) {
    int found = 0;

    if (lookup(r, 0, gate_records_same_group_other_id) || lookup(r, 2, gate_records_same_group_other_id) ||
        lookup(r, 3, gate_records_same_group_other_id)) {
        found = 1;
    }
    return found;
}

static inline void clear_payload(Route *r, Payload *payload) {
    if (r) {
        r->payload = NULL;
    }
    if (payload) {
        payload->mode = 2;
    }
}

static inline void release_payload(Route *r) {
    if (r) {
        Payload *payload = r->payload;
        clear_payload(r, payload);
    }
}

static inline void destroy_list(void **list) {
    if (list) {
        int i;
        for (i = 0; list[i]; i++) {
            menu_release_route_task(list[i]);
        }
        arena_free_list0(list);
    }
}

static inline void release_list(Route *r) {
    if (r && r->list) {
        destroy_list(r->list);
        r->list = NULL;
    }
}

static inline s32 resource_id(Route *r) {
    u32 count = 0;

    if (route_parameter_count_at_least(r, 9)) {
        count = r->controller->data->id + 1U;
    }
    return (s32)count;
}

static inline void release_resource(Route *r) {
    if (r) {
        s32 count;

        release_list(r);
        count = resource_id(r);
        if (count > 0) {
            collision_pool_release((u16)count);
        }
        if (r->resource) {
            route_file_drop_node(-1, r->resource);
            texture_cache_release_archive(r->resource, 0);
            arena_free_list0_clone(r->resource);
            r->resource = NULL;
        }
    }
}

static inline int finish_pending(Route *r) {
    int complete = 1;

    if (r && r->pending) {
        complete = 0;
        if (model_load_background_status(r->pending)) {
            r->resource = model_load_take_background(r->pending);
            r->pending = NULL;
            complete = 1;
        }
    }
    return complete;
}

static inline s32 filename_suffix(u32 id) {
    if ((s32)id < 0 || id >= 27) {
        return 0;
    }
    return route_file_suffix_letters[id];
}

static inline char *format_name(char *buffer, u32 id, s32 number, s32 letter) {
    char *name = buffer;

    if (buffer != NULL) {
        s8 suffix = filename_suffix(id);
        if (!suffix) {
            name = NULL;
        } else {
            fn_8025CB24(buffer, route_file_name_format, field_directory, number, letter, suffix);
        }
    }
    return name;
}

static inline char *route_name(Route *r, char *buffer) {
    char *name = NULL;

    if (route_parameter_count_at_least(r, 9)) {
        if (buffer != NULL) {
            u32 id = r->controller->data->id;
            s8 letter = party_route.letter;
            s32 number = party_route.number;
            name = format_name(buffer, id, number, letter);
        }
    }
    return name;
}

static inline int start_pending(Task *task) {
    Route *r;
    int success = 1;
    char filename[64];

    if (task) {
        r = task->route;
        if (r) {
            char *name = route_name(r, filename);
            if (name) {
                success = 0;
                if (!model_load_background_flag()) {
                    r->pending = model_load_start_background(task, filename);
                    if (r->pending) {
                        success = 1;
                    }
                }
            }
        }
    }
    return success;
}

static inline void **build_resource_list(Task *task, Resource *resource) {
    u32 index;
    void **list = NULL;

    if (resource) {
        if (resource->count) {
            list = arena_allocate_list0((resource->count + 1U) * 4U);
        }
        if (list) {
            for (index = 0; index < resource->count; index++) {
                list[index] = route_script_spawn_new(task, index, resource);
                if (!list[index]) {
                    break;
                }
            }
            list[index] = NULL;
        }
    }
    return list;
}

static inline void create_list(Task *task, Route *r) {
    if (r && r->resource && !r->list) {
        r->list = build_resource_list(task, r->resource);
    }
}

static inline u16 refresh_state(Route *r) {
    u16 next = 1;

    if (r) {
        next = route_loader_next_state(r);
        switch (next) {
        case 10:
            release_payload(r);
            next = 1;
            break;
        }
    }
    return next;
}

static inline u16 refresh_active_state(Route *r) {
    u16 next = 9;

    if (r) {
        next = route_loader_next_state(r);
        switch (next) {
        case 7:
            release_payload(r);
            next = 9;
            break;
        case 2:
        case 4:
        case 6:
            release_payload(r);
            next = 9;
            break;
        case 1:
            next = 9;
            break;
        }
    }
    return next;
}

static inline void set_transition_delta(Route *r, float delta) {
    if (r) {
        r->delta = delta;
    }
}

static inline Request *create_request(Route *r) {
    Request *request = NULL;

    if (route_parameter_count_at_least(r, 9)) {
        request = arena_allocate_list0(8);
        if (request) {
            u32 id = r->controller->data->id;
            request->first = r->second;
            request->second = r->first;
            request->epoch = main_frame_count;
            request->status = 0;
            if (!field_message_post(10, id, (u32)request, 0)) {
                arena_free_list0(request);
                request = NULL;
            }
        }
    }
    return request;
}

static inline s32 remove_request(Route *r, Request *request) {
    s32 result = 0;

    if (request) {
        if (route_parameter_count_at_least(r, 9)) {
            result = field_record_remove(10, r->controller->data->id, (u32)request);
            if (result == 1) {
                arena_free_list0(request);
            }
        }
    }
    return result;
}

void route_loader_machine(Task *task) {
    Route *r;

    if (!task) {
        return;
    }
    r = task->route;
    if (!r) {
        return;
    }

    mark_record(r, 4);
    switch (r->state) {
    case 0:
        r->state = 1;
    case 1: {
        u16 next;
        if (conflict(r)) {
            release_resource(r);
        }
        next = refresh_state(r);
        r->state = (s16)next;
        break;
    }
    case 2:
    case 3:
    case 4:
    case 5:
        mark_record(r, 3);
        if (conflict(r)) {
            if (r->pending && !finish_pending(r)) {
                model_load_cancel_background(r->pending);
                r->pending = NULL;
            }
            release_resource(r);
            release_payload(r);
            r->state = 1;
            break;
        }
        switch (r->state) {
        case 2:
        case 4:
            if (start_pending(task)) {
                r->state++;
            }
            break;
        case 3:
        case 5:
            if (finish_pending(r)) {
                s32 count = resource_id(r);
                if (count > 0 && r->resource) {
                    ground_links_wire((u16)count, r->resource);
                    light_area_file_register(count, r->resource);
                }
                release_payload(r);
                r->state = 1;
            }
            break;
        }
        break;
    case 6:
        create_list(task, r);
        release_payload(r);
        r->state = 1;
        break;
    case 7:
        create_list(task, r);
        set_transition_delta(r, -0.04f);
        r->flag = 1;
        r->state = 8;
        break;
    case 8:
        if (unit_value_step_to_end(&r->progress, r->delta)) {
            release_payload(r);
            r->state = 9;
        }
        break;
    case 9:
        r->state = (s16)refresh_active_state(r);
        break;
    case 10:
        set_transition_delta(r, 0.04f);
        if (!r->request) {
            r->request = create_request(r);
        }
        r->state = 11;
        break;
    case 11:
        if (unit_value_step_to_end(&r->progress, r->delta)) {
            int complete = 1;
            Request *request = r->request;
            if (request) {
                s8 status = request->status;
                if ((status == 0 && main_frame_count == request->epoch) ||
                    (status == 1 && main_frame_count != request->epoch)) {
                    complete = 0;
                }
            }
            if (complete) {
                s32 result;
                release_payload(r);
                release_list(r);
                result = remove_request(r, r->request);
                if (result) {
                    r->request = NULL;
                }
                r->state = 1;
            }
        }
        break;
    case 12:
        break;
    }
}
