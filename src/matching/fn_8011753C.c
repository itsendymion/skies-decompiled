typedef unsigned char u8;
typedef unsigned short u16;
typedef float f32;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct CollisionResource CollisionResource;
typedef struct CollisionOwner CollisionOwner;

#define OWNER_POSITION(owner) ((Vec3f *)((u8 *)(owner) + 0x38))
#define OWNER_RESOURCE(owner) (*(CollisionResource **)((u8 *)(owner) + 0x1BC))
#define RESOURCE_FLAGS(resource) (*(u16 *)((u8 *)(resource) + 0x10))
#define RESOURCE_POSITION(resource) (*(Vec3f **)((u8 *)(resource) + 0x18))

extern u8 collision_match_context[];

#define GLOBAL_FIELD_10 (*(void **)(collision_match_context + 0x10))
#define GLOBAL_FIELD_1C (*(void **)(collision_match_context + 0x1C))

extern void player_floor_test_dispatch(CollisionOwner *owner);
extern void collision_list_update_world(CollisionResource *resource);
extern CollisionResource *collision_list_touch_notify(CollisionResource *source);
extern void volume_push_out(Vec3f *result, void *field_10, void *field_1c);
extern CollisionResource *collision_list_notify_next(CollisionResource *source,
                                      CollisionResource *after);

void field_player_volume_push(CollisionOwner *owner)
{
    CollisionResource *node;
    CollisionResource *resource;
    Vec3f delta;

    player_floor_test_dispatch(owner);
    if (OWNER_RESOURCE(owner) != 0) {
        RESOURCE_POSITION(OWNER_RESOURCE(owner))->x = OWNER_POSITION(owner)->x;
        RESOURCE_POSITION(OWNER_RESOURCE(owner))->y = OWNER_POSITION(owner)->y;
        RESOURCE_POSITION(OWNER_RESOURCE(owner))->z = OWNER_POSITION(owner)->z;
        collision_list_update_world(OWNER_RESOURCE(owner));

        resource = OWNER_RESOURCE(owner);
        if (resource != 0) {
            node = collision_list_touch_notify(resource);
            if (node != 0) {
                do {
                    if ((RESOURCE_FLAGS(node) & 0x4800) == 0x4800) {
                        volume_push_out(&delta, GLOBAL_FIELD_10, GLOBAL_FIELD_1C);
                        RESOURCE_POSITION(resource)->x += delta.x;
                        RESOURCE_POSITION(resource)->y += delta.y;
                        RESOURCE_POSITION(resource)->z += delta.z;
                        collision_list_update_world(resource);
                    }
                } while ((node = collision_list_notify_next(resource, node)) != 0);
            }
        }

        OWNER_POSITION(owner)->x = RESOURCE_POSITION(OWNER_RESOURCE(owner))->x;
        OWNER_POSITION(owner)->y = RESOURCE_POSITION(OWNER_RESOURCE(owner))->y;
        OWNER_POSITION(owner)->z = RESOURCE_POSITION(OWNER_RESOURCE(owner))->z;
    }
}
