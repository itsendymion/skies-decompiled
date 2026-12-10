typedef signed char s8;
typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;

#define FN_80124C68_POINTER(base, offset) \
    (*(void **)((u8 *)(base) + (offset)))
#define FN_80124C68_WORD(base, offset) \
    (*(u32 *)((u8 *)(base) + (offset)))
#define FN_80124C68_SIGNED_WORD(base, offset) \
    (*(s32 *)((u8 *)(base) + (offset)))
#define FN_80124C68_BYTE(base, offset) \
    (*(s8 *)((u8 *)(base) + (offset)))

extern void ship_actor_draw_static(void *context, void *nested);
extern void ship_actor_draw_animated(void *context, void *nested);
extern void route_object_draw_blended(void *context, void *object);
extern void route_object_draw_with_textures(void *context, void *object);

void ship_selector_draw_actor(void *context, void **object_ref) {
    void *object = *object_ref;

    if ((FN_80124C68_WORD(object, 0x24) & 0x2000) != 0) {
        void *nested = FN_80124C68_POINTER(object, 0x13C);

        if (FN_80124C68_SIGNED_WORD(object, 0) != 0) {
            if (FN_80124C68_POINTER(context, 0xE8) != 0) {
                ship_actor_draw_animated(context, nested);
            } else {
                ship_actor_draw_static(context, nested);
            }
        }
    } else if (FN_80124C68_SIGNED_WORD(object, 0) != 0) {
        if (FN_80124C68_BYTE(object, 7) != 0) {
            route_object_draw_blended(context, object);
        } else {
            route_object_draw_with_textures(context, object);
        }
    }
}
