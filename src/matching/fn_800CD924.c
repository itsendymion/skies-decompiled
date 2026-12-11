typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct LobbedProjectileTrailTaskRoute LobbedProjectileTrailTaskRoute;

typedef struct LobbedProjectileTrailTaskState {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 pad_19[0x0B];
    LobbedProjectileTrailTaskRoute *route_24;
} LobbedProjectileTrailTaskState;

typedef struct LobbedProjectileTrailTaskObject {
    u8 pad_00[0x08];
    LobbedProjectileTrailTaskState *state_08;
    u8 pad_0C[0x0D];
    u8 status_19;
    u8 pad_1A[0x0A];
    LobbedProjectileTrailTaskRoute *route_24;
} LobbedProjectileTrailTaskObject;

struct LobbedProjectileTrailTaskRoute {
    u8 pad_00[0x38];
    float field_38;
    float field_3C;
    float field_40;
    u32 field_44;
    u32 field_48;
    u8 pad_4C[0x98];
    void *field_E4;
    u8 pad_E8[0x86];
    s16 field_16E;
    u8 pad_170[0x14];
    s32 field_184;
};

extern void route_task_release_models(LobbedProjectileTrailTaskObject *object);
extern void object_textures_register(LobbedProjectileTrailTaskRoute *route);
extern void field_object_select_model(LobbedProjectileTrailTaskRoute *route, int index);
extern void route_object_draw_plain_wrapped(LobbedProjectileTrailTaskRoute *route);
extern void texcoord_clear_tree_flags(void *object);
extern void texcoord_translate_tree(void *object, int first, int second, int mode);

void lobbed_projectile_trail_task(LobbedProjectileTrailTaskObject *object) {
    LobbedProjectileTrailTaskState *state = object->state_08;
    LobbedProjectileTrailTaskRoute *route = object->route_24;
    LobbedProjectileTrailTaskRoute *source;

    if ((state->flags_18 & 0x40) == 0) {
        source = state->route_24;
        if (source->field_184 != 0) {
            object->status_19 = 0xFF;
        }
    } else {
        source = 0;
        object->status_19 = 0xFF;
    }

    switch (object->status_19) {
    case 0:
    case 0xFE:
        field_object_select_model(route, 7);
        object_textures_register(route);
        route->field_16E = 0;
        texcoord_clear_tree_flags(route->field_E4);
        object->status_19 = 1;
        break;
    case 1:
        route->field_38 = source->field_38;
        route->field_3C = source->field_3C;
        route->field_40 = source->field_40;
        route->field_44 = source->field_44;
        route->field_48 = source->field_48;
        route_object_draw_plain_wrapped(route);
        texcoord_translate_tree(route->field_E4, 0, -8, 1);
        break;
    default:
        route_task_release_models(object);
        break;
    }
}
