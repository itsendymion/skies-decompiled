typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct Fn800E23B0Object Fn800E23B0Object;
typedef struct Fn800E23B0Owner Fn800E23B0Owner;

typedef struct Fn800E23B0Pixels {
    u8 pad_00[0x0C];
    u32 width_0C;
    u32 height_10;
} Fn800E23B0Pixels;

typedef struct Fn800E23B0Image {
    u32 header_00;
    Fn800E23B0Pixels pixels_04;
} Fn800E23B0Image;

typedef struct Fn800E23B0Header {
    u8 pad_00[0x0C];
    Fn800E23B0Image *image_0C;
} Fn800E23B0Header;

typedef struct Fn800E23B0Buffer {
    u8 pad_00[0x0C];
    u32 *words_0C;
} Fn800E23B0Buffer;

typedef struct Fn800E23B0Payload {
    u8 pad_00[0x18];
    u32 size_18;
} Fn800E23B0Payload;

typedef struct Fn800E23B0Slot {
    u8 pad_00[0x0C];
    Fn800E23B0Payload *payload_0C;
} Fn800E23B0Slot;

typedef struct Fn800E23B0Resource {
    u8 pad_00[0x08];
    Fn800E23B0Header *header_08;
    u8 pad_0C[0x08];
    Fn800E23B0Slot *slot_14;
} Fn800E23B0Resource;

typedef struct Fn800E23B0Table {
    Fn800E23B0Resource *resource_00;
    u32 state_04;
} Fn800E23B0Table;

typedef struct Fn800E23B0Input {
    u32 frame_00;
    u8 pad_04[0x34];
    s32 value_38;
} Fn800E23B0Input;

typedef struct Fn800E23B0Mid {
    u8 pad_00[0x10];
    Fn800E23B0Input *input_10;
    u8 pad_14[0x0C];
    Fn800E23B0Table *table_20;
} Fn800E23B0Mid;

struct Fn800E23B0Owner {
    u8 pad_000[0x17A];
    u16 id_17A;
    u8 pad_17C[0x4C];
    Fn800E23B0Mid *mid_1C8;
    u8 pad_1CC[0x40];
    u32 width_20C;
    u32 size_210;
    u8 pad_214[0x28];
    Fn800E23B0Pixels *pixels_23C;
    u8 pad_240[0x1C];
    void *field_25C;
    u32 *front_260;
    u32 *back_264;
};

struct Fn800E23B0Object {
    u8 pad_00[0x19];
    u8 state_19;
    u8 pad_1A[6];
    f32 priority_20;
    Fn800E23B0Owner *owner_24;
};

typedef struct Fn800E23B0Global {
    u8 pad_00[0x88];
    u32 flags_88;
} Fn800E23B0Global;

typedef struct Fn800E23B0Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Fn800E23B0Vec3;

extern Fn800E23B0Owner *minimap_slots[10];
extern Fn800E23B0Vec3 minimap_destination;
extern Fn800E23B0Global event_flag_bits;
extern s32 minimap_registered_count;
extern s32 minimap_destination_colour;
extern Fn800E23B0Object *minimap_active_task;
extern u16 ship_map_shown;
extern void *player_actor;
extern s32 minimap_hidden;

extern s32 texture_cache_register_list(Fn800E23B0Table *table);
extern void *arena_allocate_tracked(u32 size);
extern s32 render_texture_select_list(void *resource);
extern void render_texture_copy_image_out(s32 index, void *buffer);
extern void *words_copy_block(void *destination, void *source, u32 count);
extern void map_texture_copy_visited(Fn800E23B0Owner *owner);
extern s32 render_texture_upload_part(s32 index, void *source, u32 width, u32 size);
extern void debug_print_compiled_out(char *format, ...);
extern s32 message_window_is_showing(void);
extern s32 map_cells_mark_visited(Fn800E23B0Owner *owner);
extern void minimap_layer_draw(Fn800E23B0Owner *owner, f32 depth, s32 value);
extern void map_marker_draw_oriented(Fn800E23B0Owner *owner, f32 depth);
extern void minimap_point_from_world(f32 x, f32 y, f32 z, s32 mode, Fn800E23B0Owner *owner, f32 *out_x, f32 *out_y);
extern void screen_rect_draw_flat(u32 arg0, s32 left, s32 top, s32 right, s32 bottom, f32 depth);
extern s32 texture_cache_release_list(Fn800E23B0Table *table, s32 force);
extern void arena_free_list0_clone(void *value);
extern void route_task_release(Fn800E23B0Object *self);

void minimap_task(Fn800E23B0Object *self)
{
    Fn800E23B0Owner *owner = self->owner_24;
    s32 size;
    f32 out_y;
    f32 out_x;

    switch (self->state_19) {
    case 0:
    case 0xFE:
        self->priority_20 = -1.0799999f;
        if (owner->mid_1C8->table_20 != 0) {
            Fn800E23B0Table *table;
            Fn800E23B0Pixels *pixels;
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
                    Fn800E23B0Owner **slot = minimap_slots;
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
            Fn800E23B0Owner **slot = minimap_slots;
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
