typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct Fn8000A3FCAnimation {
    u8 pad_00[0x4];
    u32 length_04;
} Fn8000A3FCAnimation;

typedef struct Fn8000A3FCEntry {
    void *model_00;
    Fn8000A3FCAnimation *animation_04;
    void *handle_08;
    Vec3f position_0C;
    Vec3f rotation_18;
    Vec3f scale_24;
    u32 flag_30;
} Fn8000A3FCEntry;

typedef struct Fn8000A3FCSlot {
    u8 pad_00[0x4];
    void **data_04;
} Fn8000A3FCSlot;

typedef struct Fn8000A3FCNode {
    u8 pad_00[0x14];
    Fn8000A3FCSlot *model_14;
    u8 pad_18[0x4];
    Fn8000A3FCSlot *animation_1C;
    void *extra_20;
} Fn8000A3FCNode;

typedef struct Fn8000A3FCRoot {
    u8 pad_00[0x4];
    Fn8000A3FCNode *node_04;
} Fn8000A3FCRoot;

typedef struct Fn8000A3FCOwner {
    Fn8000A3FCRoot *root_00;
    Fn8000A3FCEntry *entry_04;
    f32 time_08;
} Fn8000A3FCOwner;

typedef struct Fn8000A3FCTask {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A[0xA];
    Fn8000A3FCOwner *owner_24;
} Fn8000A3FCTask;

typedef struct Fn8000A3FCActor {
    u8 pad_00[0xAC];
    s8 width_AC;
    s8 height_AD;
} Fn8000A3FCActor;

extern Fn8000A3FCActor *battle_members[];
extern Fn8000A3FCRoot *portrait_model_file;
extern u32 portrait_task;
extern s32 battle_previous_selected_slot;
extern s32 battle_selected_slot;
extern s32 current_battle_phase;
extern u8 battle_portrait_textures[8];
extern const f32 lbl_803480E0;
extern const f32 lbl_803480E4;
extern const f32 lbl_803480E8;
extern const f32 lbl_803480EC;

extern void *arena_allocate_tracked(u32 size);
extern void *texture_slot_acquire(void *manager, void *key, void *resource, void *other, void *point);
extern void battle_character_local_position_to_world(Vec3f *output, s8 index);
extern void battle_character_copy_rotation(Vec3f *output, s8 index);
extern void render_matrix_push(void);
extern void light_bank1_to_view_space(void);
extern void light_bank2_to_view_space(void);
extern void render_matrix_translate(s32 matrix, f32 x, f32 y, f32 z);
extern void render_matrix_rotate_zyx(s32 matrix, s32 x, s32 y, s32 z);
extern void render_matrix_scale(s32 matrix, f32 x, f32 y, f32 z);
extern void texture_slot_draw_model_with_motion(u16 field_176, void *field_1AC, s16 value, void *field_0E8, f32 frame);
extern void render_matrix_pop(void);
extern void arena_free_list0_clone(void *resource);

static inline void fn_8000A3FC_place(Fn8000A3FCTask *task, s32 index, Vec3f *point) {
    task->owner_24->entry_04->flag_30 = 1;
    battle_character_local_position_to_world(point, (s8)index);
    task->owner_24->entry_04->position_0C.x = point->x;
    task->owner_24->entry_04->position_0C.y = point->y;
    task->owner_24->entry_04->position_0C.z = point->z;
    battle_character_copy_rotation(point, (s8)index);
    task->owner_24->entry_04->rotation_18.y = point->x;
    task->owner_24->entry_04->rotation_18.y = point->y;
    task->owner_24->entry_04->rotation_18.y = point->z;
    task->owner_24->entry_04->scale_24.x = (f32)battle_members[index]->width_AC;
    task->owner_24->entry_04->scale_24.y = lbl_803480E8;
    task->owner_24->entry_04->scale_24.z = (f32)battle_members[index]->height_AD;
}

static inline void fn_8000A3FC_draw_current(Fn8000A3FCTask *task) {
    f32 frame;
    Fn8000A3FCEntry *entry;
    s32 z;
    s32 y;
    s32 x;
    void *handle;

    entry = task->owner_24->entry_04;
    frame = task->owner_24->time_08;
    x = (s32)(lbl_803480EC * entry->rotation_18.x);
    y = (s32)(lbl_803480EC * entry->rotation_18.y);
    z = (s32)(lbl_803480EC * entry->rotation_18.z);
    handle = entry->handle_08;
    render_matrix_push();
    light_bank1_to_view_space();
    light_bank2_to_view_space();
    render_matrix_translate(0, entry->position_0C.x, entry->position_0C.y, entry->position_0C.z);
    render_matrix_rotate_zyx(0, x, y, z);
    render_matrix_scale(0, entry->scale_24.x, entry->scale_24.y, entry->scale_24.z);
    texture_slot_draw_model_with_motion(0x5002, handle, 0, entry->animation_04, frame);
    render_matrix_pop();
}

static inline void fn_8000A3FC_draw_previous(Fn8000A3FCTask *task, s16 mode) {
    f32 frame;
    void *handle;
    s32 z;
    s32 y;
    s32 x;
    Fn8000A3FCEntry *entry;

    entry = task->owner_24->entry_04;
    frame = task->owner_24->time_08;
    x = (s32)(lbl_803480EC * entry->rotation_18.x);
    y = (s32)(lbl_803480EC * entry->rotation_18.y);
    z = (s32)(lbl_803480EC * entry->rotation_18.z);
    handle = entry->handle_08;
    render_matrix_push();
    light_bank1_to_view_space();
    light_bank2_to_view_space();
    render_matrix_translate(0, entry->position_0C.x, entry->position_0C.y, entry->position_0C.z);
    render_matrix_rotate_zyx(0, x, y, z);
    render_matrix_scale(0, entry->scale_24.x, entry->scale_24.y, entry->scale_24.z);
    texture_slot_draw_model_with_motion(0x5002, handle, mode, entry->animation_04, frame);
    render_matrix_pop();
}

void battle_portrait_task(Fn8000A3FCTask *task) {
    Vec3f point;
    s32 current;
    s32 previous;
    s32 mode;

    switch (task->state_19) {
    case 0:
    case 0xFE:
        task->owner_24->entry_04 = arena_allocate_tracked(sizeof(Fn8000A3FCEntry));
        task->owner_24->entry_04->handle_08 = arena_allocate_tracked(0x20);
        task->owner_24->entry_04->model_00 = *task->owner_24->root_00->node_04->model_14->data_04;
        task->owner_24->entry_04->animation_04 = (Fn8000A3FCAnimation *)task->owner_24->root_00->node_04->animation_1C->data_04;
        task->owner_24->entry_04->flag_30 = 0;
        task->owner_24->entry_04->position_0C.x = lbl_803480E0;
        task->owner_24->entry_04->position_0C.y = lbl_803480E0;
        task->owner_24->entry_04->position_0C.z = lbl_803480E0;
        task->owner_24->entry_04->rotation_18.x = lbl_803480E0;
        task->owner_24->entry_04->rotation_18.y = lbl_803480E4;
        task->owner_24->entry_04->rotation_18.z = lbl_803480E0;
        task->owner_24->entry_04->scale_24.x = lbl_803480E8;
        task->owner_24->entry_04->scale_24.x = lbl_803480E8;
        task->owner_24->entry_04->scale_24.x = lbl_803480E8;
        task->owner_24->time_08 = lbl_803480E0;
        task->owner_24->entry_04->handle_08 =
            texture_slot_acquire(battle_portrait_textures, task->owner_24->entry_04->model_00,
                        (u8 *)portrait_model_file->node_04->model_14->data_04 + 8, portrait_model_file->node_04->extra_20, 0);
        task->state_19 = 2;
        break;
    case 1:
    case 2:
        switch (current_battle_phase) {
        case 1:
            current = battle_selected_slot;
            previous = battle_previous_selected_slot;
            fn_8000A3FC_place(task, current, &point);
            if (previous != current) {
                fn_8000A3FC_draw_current(task);
            }
            if (previous != -1) {
                fn_8000A3FC_place(task, previous, &point);
                if (previous >= 0 && previous <= 3) {
                    mode = 1;
                } else {
                    mode = 2;
                }
                fn_8000A3FC_draw_previous(task, mode);
            }
            task->owner_24->time_08 += lbl_803480E8;
            if (task->owner_24->time_08 >= (f32)task->owner_24->entry_04->animation_04->length_04) {
                task->owner_24->time_08 -= (f32)task->owner_24->entry_04->animation_04->length_04;
            }
            break;
        case 4:
            break;
        }
        break;
    case 3:
        arena_free_list0_clone(task->owner_24->entry_04);
        arena_free_list0_clone(task->owner_24->entry_04->handle_08);
        task->state_19 = 0xFF;
        break;
    case 0xFF:
        task->flags_18 |= 0x40;
        portrait_task = 0;
        break;
    }
}
