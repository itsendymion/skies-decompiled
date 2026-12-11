typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct MinimapTaskObject MinimapTaskObject;
typedef struct MinimapTaskOwner MinimapTaskOwner;

typedef struct MinimapTaskPixels {
    u8 pad_00[0x0C];
    u32 width_0C;
    u32 height_10;
} MinimapTaskPixels;

typedef struct MinimapTaskImage {
    u32 header_00;
    MinimapTaskPixels pixels_04;
} MinimapTaskImage;

typedef struct MinimapTaskHeader {
    u8 pad_00[0x0C];
    MinimapTaskImage *image_0C;
} MinimapTaskHeader;

typedef struct MinimapTaskBuffer {
    u8 pad_00[0x0C];
    u32 *words_0C;
} MinimapTaskBuffer;

typedef struct MinimapTaskPayload {
    u8 pad_00[0x18];
    u32 size_18;
} MinimapTaskPayload;

typedef struct MinimapTaskSlot {
    u8 pad_00[0x0C];
    MinimapTaskPayload *payload_0C;
} MinimapTaskSlot;

typedef struct MinimapTaskResource {
    u8 pad_00[0x08];
    MinimapTaskHeader *header_08;
    u8 pad_0C[0x08];
    MinimapTaskSlot *slot_14;
} MinimapTaskResource;

typedef struct MinimapTaskTable {
    MinimapTaskResource *resource_00;
    u32 state_04;
} MinimapTaskTable;

typedef struct MinimapTaskInput {
    u32 frame_00;
    u8 pad_04[0x34];
    s32 value_38;
} MinimapTaskInput;

typedef struct MinimapTaskMid {
    u8 pad_00[0x10];
    MinimapTaskInput *input_10;
    u8 pad_14[0x0C];
    MinimapTaskTable *table_20;
} MinimapTaskMid;

struct MinimapTaskOwner {
    u8 pad_000[0x17A];
    u16 id_17A;
    u8 pad_17C[0x4C];
    MinimapTaskMid *mid_1C8;
    u8 pad_1CC[0x40];
    u32 width_20C;
    u32 size_210;
    u8 pad_214[0x28];
    MinimapTaskPixels *pixels_23C;
    u8 pad_240[0x1C];
    void *field_25C;
    u32 *front_260;
    u32 *back_264;
};

struct MinimapTaskObject {
    u8 pad_00[0x19];
    u8 state_19;
    u8 pad_1A[6];
    f32 priority_20;
    MinimapTaskOwner *owner_24;
};

typedef struct MinimapTaskGlobal {
    u8 pad_00[0x88];
    u32 flags_88;
} MinimapTaskGlobal;

typedef struct MinimapTaskVec3 {
    f32 x;
    f32 y;
    f32 z;
} MinimapTaskVec3;

extern MinimapTaskOwner *minimap_slots[10];
extern MinimapTaskVec3 minimap_destination;
extern MinimapTaskGlobal event_flag_bits;
extern s32 minimap_registered_count;
extern s32 minimap_destination_colour;
extern MinimapTaskObject *minimap_active_task;
extern u16 ship_map_shown;
extern void *player_actor;
extern s32 minimap_hidden;

extern s32 texture_cache_register_list(MinimapTaskTable *table);
extern void *arena_allocate_tracked(u32 size);
extern s32 render_texture_select_list(void *resource);
extern void render_texture_copy_image_out(s32 index, void *buffer);
extern void *words_copy_block(void *destination, void *source, u32 count);
extern void map_texture_copy_visited(MinimapTaskOwner *owner);
extern s32 render_texture_upload_part(s32 index, void *source, u32 width, u32 size);
extern void debug_print_compiled_out(char *format, ...);
extern s32 message_window_is_showing(void);
extern s32 map_cells_mark_visited(MinimapTaskOwner *owner);
extern void minimap_layer_draw(MinimapTaskOwner *owner, f32 depth, s32 value);
extern void map_marker_draw_oriented(MinimapTaskOwner *owner, f32 depth);
extern void minimap_point_from_world(f32 x, f32 y, f32 z, s32 mode, MinimapTaskOwner *owner, f32 *out_x, f32 *out_y);
extern void screen_rect_draw_flat(u32 arg0, s32 left, s32 top, s32 right, s32 bottom, f32 depth);
extern s32 texture_cache_release_list(MinimapTaskTable *table, s32 force);
extern void arena_free_list0_clone(void *value);
extern void route_task_release(MinimapTaskObject *self);

void minimap_task(MinimapTaskObject *self)
{
    MinimapTaskOwner *owner = self->owner_24;
    s32 size;
    f32 out_y;
    f32 out_x;

    switch (self->state_19) {
    case 0:
    case 0xFE:
        self->priority_20 = -1.0799999f;
        if (owner->mid_1C8->table_20 != 0) {
            MinimapTaskTable *table;
            MinimapTaskPixels *pixels;
            texture_cache_register_list(owner->mid_1C8->table_20);
            pixels = &owner->mid_1C8->table_20->resource_00->header_08->image_0C->pixels_04;
            owner->pixels_23C = pixels;
            table = owner->mid_1C8->table_20;
            size = table->resource_00->slot_14->payload_0C->size_18;
            if (table->state_04 > 2) {
                if (size < pixels->width_0C * pixels->height_10 * 2) {
                    owner->front_260 = 0;
                } else {
                    u32 *front;
                    u32 first;
                    u32 second;
                    u32 *cursor;
                    owner->front_260 = arena_allocate_tracked(size);
                    render_texture_select_list(owner->mid_1C8->table_20);
                    render_texture_copy_image_out(1, owner->front_260);
                    owner->size_210 = size;
                    owner->back_264 = arena_allocate_tracked(size);
                    words_copy_block(owner->back_264, owner->front_260, size);
                    size /= 8;
                    front = owner->front_260;
                    first = front[0];
                    second = front[1];
                    cursor = front;
                    while (size-- > 0) {
                        *cursor++ = first;
                        *cursor++ = second;
                    }
                    map_texture_copy_visited(owner);
                    render_texture_upload_part(1, owner->front_260, owner->width_20C, owner->size_210);
                }
                {
                    MinimapTaskOwner **slot = minimap_slots;
                    s32 i;
                    for (i = 0; i < 10; slot++, i++) {
                        if (*slot == 0) {
                            minimap_slots[i] = owner;
                            minimap_registered_count++;
                            goto registered;
                        }
                    }
                    debug_print_compiled_out("kmap is too many !!");
                }
            } else {
                owner->field_25C = 0;
            }
        } else {
            owner->field_25C = 0;
            owner->back_264 = 0;
        }
    registered:
        self->state_19 = 1;
        break;
    case 1:
        if (ship_map_shown != owner->id_17A || player_actor == 0) {
            break;
        }
        self->state_19 = 2;
        /* fallthrough */
    case 2:
        if (player_actor != 0 && (event_flag_bits.flags_88 & 0x40) == 0 && message_window_is_showing() != 1 && ship_map_shown == owner->id_17A) {
            f32 step;
            for (step = 0.0f; step < 2.0f; step += 1.0f) {
                if (step == 1.0f && owner->back_264 != 0 && owner->front_260 != 0 && map_cells_mark_visited(owner) == 1) {
                    render_texture_select_list(owner->mid_1C8->table_20);
                    render_texture_upload_part(1, owner->front_260, owner->width_20C, owner->size_210);
                }
                if (minimap_hidden == 0) {
                    minimap_layer_draw(owner, step / 100.0f, (s32)step);
                }
            }
            minimap_active_task = self;
            if (minimap_hidden == 0) {
                s32 value;
                map_marker_draw_oriented(owner, 0.02f);
                if ((s32)owner->mid_1C8->input_10->frame_00 > 0xD) {
                    value = owner->mid_1C8->input_10->value_38;
                } else {
                    value = 0;
                }
                minimap_point_from_world(minimap_destination.x, minimap_destination.y, minimap_destination.z, value, minimap_active_task->owner_24, &out_x, &out_y);
                screen_rect_draw_flat(minimap_destination_colour, (s32)(out_x - 2.0f), (s32)(out_y - 2.0f), (s32)(2.0f + out_x), (s32)(2.0f + out_y), 0.55f);
            }
        } else if (minimap_active_task == self) {
            minimap_active_task = 0;
        }
        break;
    case 0xFF:
        if (owner->mid_1C8->table_20 != 0) {
            texture_cache_release_list(owner->mid_1C8->table_20, 0);
        }
        if (owner->mid_1C8->table_20->state_04 > 2 && owner->front_260 != 0) {
            MinimapTaskOwner **slot = minimap_slots;
            s32 i;
            for (i = 0; i < 10; slot++, i++) {
                if (*slot == owner) {
                    minimap_slots[i] = 0;
                    minimap_registered_count--;
                    goto released;
                }
            }
            debug_print_compiled_out("kmap is not found !!");
        }
    released:
        if (owner->front_260 != 0) {
            arena_free_list0_clone(owner->front_260);
        }
        if (owner->back_264 != 0) {
            arena_free_list0_clone(owner->back_264);
        }
        route_task_release(self);
        break;
    }
}
