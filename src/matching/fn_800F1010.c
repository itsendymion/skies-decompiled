typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct RouteOwner {
    char pad_000[0x5C];
    f32 field_05C;
    char pad_060[0xA0];
    s32 *field_100;
    char pad_104[0x54];
    char field_158[0x0C];
    f32 field_164;
    char pad_168[0x18];
    s32 field_180;
    char pad_184[4];
    u32 flags;
    char pad_18C[0x70];
    s16 field_1FC;
    s16 field_1FE;
    s16 field_200;
    s16 field_202;
    char pad_204[2];
    s16 field_206;
    s16 field_208;
    char pad_20A[0x4A];
    f32 field_254;
    f32 field_258;
    char pad_25C[0xC];
    s32 *field_268;
} RouteOwner;

typedef struct RoutePacket {
    u8 field_00;
    u8 field_01;
    u8 field_02;
    s8 field_03;
    s16 field_04;
    s16 field_06;
    f32 field_08;
    f32 field_0C;
    u16 field_10;
    u16 field_12;
    f32 field_14;
    f32 field_18;
} RoutePacket;

extern void rotation_turn_fixed_vector(void *arg0, void *arg1);

/* Message kind 8 of route_actor_message_handler: applies a 7-word route setup packet
   (flags, counters, floats and a rotated vector at +0x158); returns 1, or 0
   when the size is not 7. The third parameter is the size in words. */
s32 route_actor_setup_route(RouteOwner *owner, RoutePacket *packet, s16 kind) {
    s32 local[3];
    s16 value;

    /* Cleared even when the packet is rejected. */
    owner->flags &= ~0x11;

    if ((u32)kind == 7) {
        owner->flags |= 0x10;

        if (packet->field_03 < 0) {
            /* Flag 1 makes route_path_update skip the route. */
            owner->flags |= 1;
        }

        owner->field_208 = packet->field_03 & 0x7F;

        if (owner->field_208 != 0) {
            if (owner->field_268[1] < owner->field_208 + owner->field_100[1]) {
                owner->field_208 = 0;
            }
        }

        owner->field_200 = packet->field_02;
        owner->field_202 = packet->field_01;
        owner->field_206 = packet->field_00;
        value = packet->field_06;
        owner->field_1FC = value;
        owner->field_180 = value;
        owner->field_1FE = packet->field_04;
        owner->field_05C = packet->field_08;
        owner->field_254 = packet->field_0C;
        local[0] = packet->field_12;
        local[1] = packet->field_10;
        local[2] = 0;
        rotation_turn_fixed_vector(owner->field_158, local);
        owner->field_164 = packet->field_14;
        owner->field_258 = packet->field_18;
        return 1;
    }

    return 0;
}
