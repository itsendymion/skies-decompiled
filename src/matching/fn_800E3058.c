typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct MapMarkerDrawOrientedTypeData {
    s32 type;
    u8 pad_04[0x28];
    u32 value_2C;
    u32 value_30;
    u8 pad_34[4];
    u32 value_38;
    u32 value_3C;
} MapMarkerDrawOrientedTypeData;

typedef struct MapMarkerDrawOrientedContainer {
    u8 pad_00[0x10];
    MapMarkerDrawOrientedTypeData *type_data;
    u8 pad_14[0x0C];
    void *resource;
} MapMarkerDrawOrientedContainer;

typedef struct MapMarkerDrawOrientedState {
    u8 pad_00[0x1C8];
    MapMarkerDrawOrientedContainer *container;
} MapMarkerDrawOrientedState;

typedef struct MapMarkerDrawOrientedGlobal {
    u8 pad_00[0x38];
    f32 x;
    f32 y;
    f32 z;
    u8 pad_44[4];
    u32 rotation;
} MapMarkerDrawOrientedGlobal;

typedef struct MapMarkerDrawOrientedVector {
    f32 x;
    f32 y;
    f32 z;
} MapMarkerDrawOrientedVector;

typedef struct MapMarkerDrawOrientedRenderCommand {
    f32 x;
    f32 y;
    u8 pad_08[4];
    f32 scale_x;
    f32 scale_y;
    s32 angle;
    void *resource;
    void *callback;
} MapMarkerDrawOrientedRenderCommand;

extern MapMarkerDrawOrientedGlobal *player_actor;
extern const f32 lbl_80349700;
extern const f32 lbl_80349704;
extern const f32 lbl_80349708;
extern const f32 lbl_8034970C;
extern const f32 lbl_80349720;
extern u8 minimap_marker_frame[];

extern void minimap_point_from_world(s32 mode, MapMarkerDrawOrientedState *state, f32 *out_x, f32 *out_y, f32 x,
                        f32 y, f32 z);
extern void render_matrix_set_identity(void *matrix);
extern void render_matrix_rotate_zyx(void *matrix, s32 x, s32 y, s32 z);
extern void render_matrix_transform_direction(void *matrix, const void *source, void *destination);
extern f32 screen_depth_map_range(f32 value);
extern void sprite_draw_record(void *sprite, s32 frame, s32 mode, f32 depth);

void map_marker_draw_oriented(MapMarkerDrawOrientedState *state, f32 depth)
{
    MapMarkerDrawOrientedVector transformed;
    MapMarkerDrawOrientedVector position;
    MapMarkerDrawOrientedRenderCommand command;
    f32 x_offset;
    f32 z_offset;
    f32 output_x;
    f32 output_y;
    u32 rotation;

    rotation = state->container->type_data->type > 13
                   ? state->container->type_data->value_38
                   : 0;

    minimap_point_from_world(rotation, state, &position.x, &position.z, player_actor->x,
                player_actor->y, player_actor->z);

    x_offset = lbl_80349700 + (f32)(state->container->type_data->type > 10
                                        ? state->container->type_data->value_2C
                                        : 0);
    z_offset = lbl_80349700 + (f32)(state->container->type_data->type > 11
                                        ? state->container->type_data->value_30
                                        : 0);
    position.x -= x_offset;
    position.y = lbl_80349704;
    position.z -= z_offset;

    if (state->container->type_data->type > 14) {
        rotation = state->container->type_data->value_3C;
    } else {
        rotation = 0;
    }

    {
        f32 matrix[4][4];

        render_matrix_set_identity(matrix);
        render_matrix_rotate_zyx(matrix, 0, (s32)(lbl_80349708 * (f32)rotation), 0);
        render_matrix_transform_direction(matrix, &position, &transformed);
    }

    command.angle = 0x8000 - (player_actor->rotation & 0xFFFF);
    output_x = transformed.x + x_offset;
    output_y = transformed.z + z_offset;
    rotation = state->container->type_data->type > 14
                   ? state->container->type_data->value_3C
                   : 0;
    command.angle -= (s32)(lbl_80349708 * (f32)rotation);
    command.angle &= 0xFFFF;

    if ((state->container->type_data->type > 13 ? state->container->type_data->value_38
                                                : 0) == 1) {
        if (command.angle < 0x8000) {
            command.angle = 0x4000;
        } else {
            command.angle = -0x4000;
        }
    } else if ((state->container->type_data->type > 13
                    ? state->container->type_data->value_38
                    : 0) == 2) {
        if (command.angle >= 0x4000 && command.angle <= 0xC000) {
            command.angle = 0x4000;
        } else {
            command.angle = -0x4000;
        }
    } else if ((state->container->type_data->type > 13
                    ? state->container->type_data->value_38
                    : 0) == 3) {
        if (command.angle < 0x8000) {
            command.angle = -0x4000;
        } else {
            command.angle = 0x4000;
        }
    } else if ((state->container->type_data->type > 13
                    ? state->container->type_data->value_38
                    : 0) == 4) {
        if (command.angle >= 0x4000 && command.angle <= 0xC000) {
            command.angle = -0x4000;
        } else {
            command.angle = 0x4000;
        }
    }

    command.resource = state->container->resource;
    command.callback = minimap_marker_frame;
    command.scale_x = lbl_8034970C;
    command.scale_y = lbl_8034970C;
    command.x = output_x;
    command.y = output_y;

    sprite_draw_record(&command, 0, 0x21, screen_depth_map_range(lbl_80349720 + depth));
}
