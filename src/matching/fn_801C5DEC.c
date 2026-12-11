typedef unsigned int u32;
typedef float f32;

typedef struct ActorPublishCollisionTransformF32Vector {
    f32 x;
    f32 y;
    f32 z;
} ActorPublishCollisionTransformF32Vector;

typedef struct ActorPublishCollisionTransformU32Vector {
    u32 x;
    u32 y;
    u32 z;
} ActorPublishCollisionTransformU32Vector;

#define PUBLISHER(route) (*(void **)((char *)(route) + 0x1BC))
#define ROUTE_F32_VECTOR(route) \
    ((ActorPublishCollisionTransformF32Vector *)((char *)(route) + 0x38))
#define ROUTE_U32_VECTOR(route) \
    ((ActorPublishCollisionTransformU32Vector *)((char *)(route) + 0x44))
#define PUBLISHED_F32_VECTOR(route) \
    (*(ActorPublishCollisionTransformF32Vector **)((char *)PUBLISHER(route) + 0x18))
#define PUBLISHED_U32_VECTOR(route) \
    (*(ActorPublishCollisionTransformU32Vector **)((char *)PUBLISHER(route) + 0x20))

extern void collision_list_update_world(void *publisher);

void actor_publish_collision_transform(void *route) {
    if (route != 0 && PUBLISHER(route) != 0) {
        PUBLISHED_F32_VECTOR(route)->x = ROUTE_F32_VECTOR(route)->x;
        PUBLISHED_F32_VECTOR(route)->y = ROUTE_F32_VECTOR(route)->y;
        PUBLISHED_F32_VECTOR(route)->z = ROUTE_F32_VECTOR(route)->z;
        PUBLISHED_U32_VECTOR(route)->x = ROUTE_U32_VECTOR(route)->x;
        PUBLISHED_U32_VECTOR(route)->y = ROUTE_U32_VECTOR(route)->y;
        PUBLISHED_U32_VECTOR(route)->z = ROUTE_U32_VECTOR(route)->z;
        collision_list_update_world(PUBLISHER(route));
    }
}
