typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct Fn800D57E8Task Fn800D57E8Task;
typedef struct Fn800D57E8Owner Fn800D57E8Owner;
typedef struct Fn800D57E8Resource Fn800D57E8Resource;
typedef struct Fn800D57E8Table Fn800D57E8Table;
typedef struct Fn800D57E8Entry Fn800D57E8Entry;

typedef union Fn800D57E8Cursor {
    Fn800D57E8Table* table;
    Fn800D57E8Entry* entry;
} Fn800D57E8Cursor;

struct Fn800D57E8Task {
    u8 pad_00[0x19];
    u8 state_19;
    u8 pad_1A[0xA];
    Fn800D57E8Owner* owner_24;
};

struct Fn800D57E8Resource {
    void* parser_00;
    u8 pad_04[0xC];
    void* model_10;
    u8 pad_14[6];
    s16 field_1A;
};

struct Fn800D57E8Entry {
    s16 value_00;
    s16 frame_02;
};

struct Fn800D57E8Table {
    s16 count_00;
    s16 mode_02;
    Fn800D57E8Entry entries_04[1];
};

struct Fn800D57E8Owner {
    u8 pad_000[0x1AC];
    Fn800D57E8Resource* resource_1AC;
    void* model_1B0;
    u8 pad_1B4[0x48];
    s16 parser_mode_1FC;
    s16 table_index_1FE;
    s16 table_frame_200;
    s16 value_202;
    u8 pad_204[0x58];
    Fn800D57E8Entry* table_25C;
    void* animation_260;
};

extern void animated_texture_actor_setup(Fn800D57E8Owner* owner);
extern s32 fade_layer_object_shown(Fn800D57E8Owner* owner);
extern void route_object_draw_scroll_slot(Fn800D57E8Owner* owner);
extern void texcoord_scroll_v_tree(void* parser, s16 value);
extern void texcoord_scroll_u_tree(void* parser, s16 value);
extern void keyframe_animation_advance(void* model);
extern void fn_8024DA8C(void);
extern void texture_cache_release_list(void* model, s32 mode);
extern void texture_slot_free_buffers(void* resource);
extern void arena_free_list0_clone(void* resource);
extern void texture_slot_free_allocation(void* model);
extern void route_task_release(Fn800D57E8Task* task);

void animated_texture_actor_task(Fn800D57E8Task* task) {
    Fn800D57E8Owner* owner = task->owner_24;
    s32 state = task->state_19;
    Fn800D57E8Cursor cursor;

    if (state == 2) {
        goto done;
    }
    if (state < 2) {
        if (state == 0) {
            goto initialize;
        }
        if (state >= 0) {
            goto active;
        }
        goto cleanup;
    }
    switch (state) {
    case 0xFE:
        goto initialize;
    default:
        goto cleanup;
    }

initialize:
    animated_texture_actor_setup(owner);
    if (owner->resource_1AC != 0) {
        task->state_19 = 1;
    } else {
        task->state_19 = 2;
    }
    goto done;

active:
    if (fade_layer_object_shown(owner) == 0) {
        goto done;
    }
    route_object_draw_scroll_slot(owner);
    if (owner->resource_1AC != 0 && owner->value_202 != 0) {
        owner->resource_1AC->field_1A = -1;
        if (owner->parser_mode_1FC == 0) {
            texcoord_scroll_u_tree(owner->resource_1AC->parser_00,
                        owner->value_202);
        } else {
            texcoord_scroll_v_tree(owner->resource_1AC->parser_00,
                        owner->value_202);
        }
    }
    if (owner->animation_260 != 0) {
        keyframe_animation_advance(owner->model_1B0);
    }
    cursor.table = (Fn800D57E8Table*)owner->table_25C;
    if (cursor.table != 0) {
        if (owner->table_frame_200 <= 1) {
            cursor.entry++;
            owner->table_index_1FE++;
            if (((Fn800D57E8Table*)owner->table_25C)->count_00 >
                owner->table_index_1FE) {
                goto table_selected;
            } else {
                if (((Fn800D57E8Table*)owner->table_25C)->mode_02 == 0) {
                    owner->table_index_1FE = 0;
                } else {
                    owner->table_index_1FE =
                        ((Fn800D57E8Table*)owner->table_25C)->count_00 - 1;
                }
            }
table_selected:
            cursor.entry += owner->table_index_1FE;
            owner->value_202 = cursor.entry->value_00;
            owner->table_frame_200 = cursor.entry->frame_02;
        } else {
            owner->table_frame_200--;
        }
    }
    fn_8024DA8C();

done:
    return;

cleanup:
    if (owner->resource_1AC != 0) {
        texture_cache_release_list(owner->resource_1AC->model_10, 0);
        texture_slot_free_buffers(owner->resource_1AC);
        arena_free_list0_clone(owner->resource_1AC);
        owner->resource_1AC = 0;
    }
    if (owner->model_1B0 != 0) {
        texture_slot_free_allocation(owner->model_1B0);
        owner->model_1B0 = 0;
    }
    route_task_release(task);
}
