typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct { s16 x; s16 y; } Point;
typedef struct { u8 pad[2]; s16 frame; void *table; u8 pad2[8]; s16 step; } Animation;
typedef struct { u8 pad[0xE4]; void *key; u8 pad2[0x18]; void *resource; u8 pad3[0xA8]; void *allocation; Animation *animation; } Route;
__declspec(section ".sdata") extern u8 uv_manager[];
extern void *texture_slot_acquire(void *, void *, void *, void *, void *);
extern void *texture_slot_allocate_placeholder(void);
extern void texture_slot_free_allocation(void *);
extern s32 texture_slot_release(void *, void *);
extern void route_object_set_animation_direction(Route *, s16);

s32 route_object_start_texture_animation(Route *route, Point *point, u32 frame, s32 step, void *table, void *other) {
    if (route == 0 || table == 0 || other == 0 || frame == 0) goto invalid;
    if (route->allocation == 0) {
        if (point != 0 && point->x == 0 && point->y == 0) point = 0;
        route->allocation = texture_slot_acquire(&uv_manager, route->key, other, route->resource, point);
        if (route->allocation == 0) {
            if (route != 0) {
                if (route->animation != 0) { route->animation->table = 0; texture_slot_free_allocation(route->animation); route->animation = 0; }
                if (route->allocation != 0) { texture_slot_release(&uv_manager, route->allocation); route->allocation = 0; }
            }
            return 0;
        }
    }
    if (route->animation == 0) {
        route->animation = texture_slot_allocate_placeholder();
        if (route->animation == 0) {
            if (route != 0) {
                if (route->animation != 0) { route->animation->table = 0; texture_slot_free_allocation(route->animation); route->animation = 0; }
                if (route->allocation != 0) { texture_slot_release(&uv_manager, route->allocation); route->allocation = 0; }
            }
            return 0;
        }
    }
    if (route->animation->table != 0) goto invalid;
    route->animation->table = table;
    if (route->animation->table == 0) {
        if (route != 0) {
            if (route->animation != 0) { route->animation->table = 0; texture_slot_free_allocation(route->animation); route->animation = 0; }
            if (route->allocation != 0) { texture_slot_release(&uv_manager, route->allocation); route->allocation = 0; }
        }
        return 0;
    }
    route->animation->frame = frame;
    route->animation->step = step;
    route_object_set_animation_direction(route, 1);
    return 1;
invalid:
    return 0;
}
