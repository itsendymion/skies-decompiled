typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct RouteDefaults {
    u16 field_74;
    u16 field_76;
    f32 field_78;
    f32 field_7C;
    f32 field_80;
    u32 field_84;
    u32 field_88;
    u32 field_8C;
    u32 field_90;
    f32 field_94;
    f32 field_98;
    f32 field_9C;
    f32 field_A0;
    u32 field_A4;
    u32 field_A8;
    u32 field_AC;
    u32 field_B0;
} RouteDefaults;

typedef struct RouteObject {
    u8 pad_00[0x74];
    RouteDefaults defaults;
} RouteObject;

extern RouteDefaults camera_default_request;
extern const f32 lbl_80349E38;
extern const f32 lbl_80349E50;
extern const f32 lbl_80349E60;
extern const f32 lbl_80349E70;
extern const f32 lbl_80349E74;
extern const f32 lbl_80349E78;
extern const f32 lbl_80349E7C;
extern const f32 lbl_80349E80;
extern const f32 lbl_80349E84;
extern const f32 lbl_80349E88;
extern const f32 lbl_80349E8C;

void object_param_block_set_defaults(s32 type, RouteObject *route) {
    route->defaults = camera_default_request;
    route->defaults.field_74 = 4;

    if (type == 0) {
        route->defaults.field_76 = 4;
        route->defaults.field_78 = lbl_80349E70;
        route->defaults.field_78 = lbl_80349E74;
        route->defaults.field_80 = lbl_80349E78;
        route->defaults.field_84 = 0xE71C;
        route->defaults.field_94 = lbl_80349E7C;
        route->defaults.field_A0 = lbl_80349E80;
        route->defaults.field_A4 = 0x8000;
        route->defaults.field_A8 = 0x8000;
    } else if (type == 1) {
        route->defaults.field_76 = 7;
        route->defaults.field_78 = lbl_80349E70;
        route->defaults.field_78 = lbl_80349E60;
        route->defaults.field_80 = lbl_80349E84;
        route->defaults.field_84 = (u32)-0x71C;
        route->defaults.field_94 = lbl_80349E38;
        route->defaults.field_A0 = lbl_80349E88;
    } else if (type == 2) {
        route->defaults.field_76 = 8;
        route->defaults.field_78 = lbl_80349E50;
        route->defaults.field_80 = lbl_80349E8C;
        route->defaults.field_84 = 0;
        route->defaults.field_94 = lbl_80349E38;
        route->defaults.field_A0 = lbl_80349E88;
    }
}
