typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;

typedef struct RouteObjectDrawAnimatedModelMapState {
    s32 map_00;
    u32 field_04;
    char area_letter_08;
    u8 pad_09[0xB];
} RouteObjectDrawAnimatedModelMapState;

typedef struct RouteObjectDrawAnimatedModelObject {
    char pad_000[0x17A];
    u16 object_id_17A;
} RouteObjectDrawAnimatedModelObject;

extern RouteObjectDrawAnimatedModelMapState party_route;
extern int motion_angle_no_wrap;

extern void route_object_draw_animated(RouteObjectDrawAnimatedModelObject* object, int arg1, void* arg2, int arg3);
extern void motion_set_unwrapped_blend(int value);

/* Draws an animated model object through route_object_draw_animated. A few specific
   objects on specific maps (party_route holds the current map number and
   area letter) are drawn with motion_angle_no_wrap cleared via motion_set_unwrapped_blend(0), some
   of them with route_object_draw_animated's final flag set; the saved value is restored
   afterwards. */
void route_object_draw_animated_model(RouteObjectDrawAnimatedModelObject* object, int arg1, void* arg2) {
    int special;
    int flag;
    int saved;

    flag = 0;
    special = 0;

    if (party_route.map_00 == 0xD && party_route.area_letter_08 == 'a') {
        if (object->object_id_17A == 0x3F0) {
            special = 1;
        } else if (object->object_id_17A == 0x3F2) {
            special = 1;
        } else if (object->object_id_17A == 0x3F5) {
            special = 1;
        }
    }

    if (party_route.map_00 == 0xD &&
        party_route.area_letter_08 == 'd' &&
        object->object_id_17A == 0x3EE) {
        special = 1;
    }

    if (party_route.map_00 == 0x1C &&
        party_route.area_letter_08 == 'a') {
        if (object->object_id_17A == 0x1450) {
            special = 1;
        } else if (object->object_id_17A == 0x1455) {
            special = 1;
        } else if (object->object_id_17A == 0x1456) {
            special = 1;
        }
    }

    if (party_route.map_00 == 0x11 &&
        party_route.area_letter_08 == 'f' &&
        object->object_id_17A == 0x0BC6) {
        special = 1;
        flag = 1;
    }

    if (party_route.map_00 == 0x11 &&
        party_route.area_letter_08 == 'f' &&
        object->object_id_17A == 0x0BC6) {
        special = 1;
        flag = 1;
    }

    if (party_route.map_00 == 0x11 &&
        party_route.area_letter_08 == 'i' &&
        object->object_id_17A == 0x7594) {
        special = 1;
        flag = 1;
    }

    if (party_route.map_00 == 0xFA && party_route.area_letter_08 == 'a' &&
        (object->object_id_17A == 0x7D00 ||
         (u16)(object->object_id_17A - 0x7D01) <= 2 ||
         object->object_id_17A == 0x7D04)) {
        special = 1;
        flag = 1;
    }

    if (party_route.map_00 == 0x0A &&
        party_route.area_letter_08 == 'a' &&
        object->object_id_17A == 0x0DAF) {
        special = 1;
        flag = 1;
    }

    saved = motion_angle_no_wrap;

    if (special != 0) {
        motion_set_unwrapped_blend(0);
    }

    route_object_draw_animated(object, arg1, arg2, flag);
    motion_set_unwrapped_blend(saved);
}
