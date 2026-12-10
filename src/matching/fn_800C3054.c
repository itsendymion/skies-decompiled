typedef unsigned char u8;
typedef struct Resource {
    u8 pad0[0x14];
    float x;
} Resource;
typedef struct Model {
    u8 pad0[0x20];
    void *model;
} Model;
typedef struct Owner {
    u8 pad0[4];
    Model *owner;
} Owner;
extern void *route_archive_sprites;
extern Owner *route_archive_model;

extern Resource *sprite_file_find_group(void *, int);
extern void sprite_group_draw_quads_state_default(Resource *, int, int, int, float, float, float, float);
extern void sprite_group_emit_to_ring_state2(Resource *, int, int, void *, float, float, float, float, float,
                        float);
float resource_strip_draw_shifted(float offset, float scale)
{
    float position = -2.0f;
    Resource *resource;
    int i;
    resource = sprite_file_find_group(route_archive_sprites, 0);
    resource->x = (float)((int)resource->x + (int)offset);
    sprite_group_draw_quads_state_default(resource, 0, 0, 1, position, 0.0f, 1.0f, scale);
    resource->x = (float)((int)resource->x - (int)offset);
    position += 0.010000001f;
    resource = sprite_file_find_group(route_archive_sprites, 1);
    resource->x = (float)((int)resource->x + (int)offset);
    sprite_group_draw_quads_state_default(resource, 0, 0, 1, position, 0.0f, 1.0f, scale);
    resource->x = (float)((int)resource->x - (int)offset);
    position += 0.010000001f;
    for (i = 2; i < 10; i++) {
        resource = sprite_file_find_group(route_archive_sprites, i);
        resource->x = (float)((int)resource->x + (int)offset);
        sprite_group_emit_to_ring_state2(resource, 0, 0, route_archive_model->owner->model, 1.0f, 1.0f, position,
                    0.0f, 1.0f, scale);
        resource->x = (float)((int)resource->x - (int)offset);
        position += 0.010000001f;
    }
    return position;
}
