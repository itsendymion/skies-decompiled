typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct RouteActorMessageHandlerHeader {
    s16 count_00;
} RouteActorMessageHandlerHeader;

typedef struct RouteActorMessageHandlerPacket {
    s32 count_00;
    u8 data_04[1];
} RouteActorMessageHandlerPacket;

typedef struct RouteActorMessageHandlerObject {
    u8 pad_000[0x188];
    u32 flags_188;
    u8 pad_18C[0xC4];
    f32 speed_250;
    u8 pad_254[8];
    void *path_25C;
    void *packet_260;
} RouteActorMessageHandlerObject;

extern void arena_free_list0_clone(void *resource);
extern void *route_path_build_from_curve_record(void *packet, s32 mode);
extern void route_path_fill_scales(void *path, void *points, s32 count);
extern void *arena_allocate_tracked(u32 size);
extern void words_copy_block(void *destination, const void *source, u32 size);
extern void route_path_fill_rotations(void *path, void *points, s32 count);
extern s32 route_actor_setup_route(RouteActorMessageHandlerObject *object, RouteActorMessageHandlerPacket *packet, s16 size);

s32 route_actor_message_handler(RouteActorMessageHandlerObject *object, s16 kind, s16 size, RouteActorMessageHandlerPacket *packet)
{
    s32 result;
    s32 ret;
    s32 count;
    s32 words;
    void *block;
    u32 bytes;

    switch (kind) {
    case 1:
        /* Retail leaves ret unassigned: kind 1 returns whatever r3 holds (the object). */
        break;
    case 4:
        count = ((RouteActorMessageHandlerHeader *)packet)->count_00;
        count = (count - 1) * 0x14 + 0x18;
        count /= 4;
        if (count != size) {
            result = 0;
        } else {
            if (object->path_25C != 0) {
                arena_free_list0_clone(object->path_25C);
                object->path_25C = 0;
            }
            object->path_25C = route_path_build_from_curve_record(packet, 1);
            result = 1;
        }
        ret = result;
        break;
    case 5:
        result = 0;
        bytes = packet->count_00 * 8 + 4;
        if (size == bytes / 4 && object->path_25C != 0) {
            route_path_fill_scales(object->path_25C, packet->data_04, packet->count_00);
            result = 1;
            block = arena_allocate_tracked(bytes);
            if (block != 0) {
                if (object->packet_260 != 0) {
                    arena_free_list0_clone(object->packet_260);
                }
                object->packet_260 = block;
                words_copy_block(block, packet, bytes);
            }
        }
        ret = result;
        break;
    case 6:
        count = packet->count_00;
        words = count * 8 + 4;
        words /= 4;
        if (words == size && object->path_25C != 0) {
            route_path_fill_rotations(object->path_25C, packet->data_04, count);
        }
        ret = 0;
        break;
    case 7:
        if (size >= 1) {
            object->speed_250 = *(f32 *)packet;
            object->flags_188 |= 4;
            ret = 1;
        } else {
            ret = 0;
        }
        break;
    case 8:
        ret = route_actor_setup_route(object, packet, size);
        break;
    default:
        ret = 0;
        break;
    }
    return ret;
}
