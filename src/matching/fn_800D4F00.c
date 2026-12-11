typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;
typedef float f32;

typedef struct FootprintQuadTaskGlobal FootprintQuadTaskGlobal;
typedef struct FootprintQuadTaskPayload FootprintQuadTaskPayload;
typedef struct FootprintQuadTaskTask FootprintQuadTaskTask;

struct FootprintQuadTaskGlobal {
    u8 pad_00[0x38];
    f32 x_38;
    u8 pad_3C[4];
    f32 z_40;
    u8 pad_44[0xC0];
    f32 x_104;
    u8 pad_108[4];
    f32 z_10C;
};

struct FootprintQuadTaskPayload {
    u8 render_00[0x5C];
    u32 *color_5C;
    u8 pad_60[0x08];
    f32 x_68;
    f32 y_6C;
    f32 z_70;
    u8 pad_74[0x18];
    f32 velocity_x_8C;
    f32 velocity_y_90;
    f32 velocity_z_94;
    s32 frame_98;
    s32 fade_in_9C;
    s32 fade_out_A0;
    s32 end_A4;
    s32 alpha_A8;
    u32 *counter_AC;
};

struct FootprintQuadTaskTask {
    u8 pad_00[0x08];
    void *owner_08;
    u8 pad_0C[0x0C];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A[0x06];
    f32 value_20;
    FootprintQuadTaskPayload *payload_24;
};

extern FootprintQuadTaskGlobal *player_actor;
extern f32 view_near;
extern f32 fog_near;
extern f32 fog_far;
extern const f32 lbl_80349468;
extern const f32 lbl_80349498;
extern const f32 lbl_8034949C;
extern const f32 lbl_803494A0;
extern const f32 lbl_803494A4;
extern const f32 lbl_803494A8;
extern const f32 lbl_803494AC;
extern const f32 lbl_803494B0;
extern const f32 lbl_803494B4;
extern const f32 lbl_803494B8;

extern void render_matrix_transform_point(s32 matrix, f32 *input, f32 *output);
extern void view_set_near_far(f32 x, f32 z);
extern void render_set_depth_test(s32 enabled, s32 mode, s32 update);
extern void effect_quad_draw(s32 mode, void *render);

void footprint_quad_task(FootprintQuadTaskTask *task) {
    FootprintQuadTaskPayload *payload;
    f32 output[3];
    s32 alpha;
    u32 color;

    payload = task->payload_24;
    if ((*(u8 *)((char *)task->owner_08 + 0x18) & 0x40) != 0) {
        task->flags_18 |= 0x40;
        return;
    }
    if (player_actor == 0) {
        return;
    }

    switch (task->state_19) {
    case 0:
        payload->x_68 += payload->velocity_x_8C;
        payload->y_6C += payload->velocity_y_90;
        payload->z_70 += payload->velocity_z_94;
        render_matrix_transform_point(0, &payload->x_68, output);
        task->value_20 = output[2] * lbl_8034949C + lbl_80349498;
        if (task->value_20 > lbl_80349498) {
            task->value_20 = lbl_80349498;
        }

        if (player_actor->x_38 - player_actor->x_104 > lbl_803494A0) {
            payload->x_68 += lbl_803494A4;
        } else if (player_actor->x_38 - player_actor->x_104 < lbl_803494A8) {
            payload->x_68 -= lbl_803494A4;
        }
        if (player_actor->z_40 - player_actor->z_10C > lbl_803494AC) {
            payload->z_70 += lbl_803494B0;
        } else if (player_actor->z_40 - player_actor->z_10C < lbl_803494B4) {
            payload->z_70 -= lbl_803494B0;
        }

        fog_near = view_near;
        fog_far = lbl_803494B8;
        view_set_near_far(fog_near, fog_far);
        render_set_depth_test(1, 3, 0);
        effect_quad_draw(0, (void *)((char *)payload + 4));
        render_set_depth_test(1, 3, 1);

        if (payload->frame_98 < payload->fade_in_9C) {
            alpha = payload->alpha_A8 * payload->frame_98 /
                    payload->fade_in_9C;
        } else if (payload->frame_98 > payload->fade_out_A0) {
            alpha = payload->alpha_A8;
            alpha += (-payload->alpha_A8 *
                      (payload->frame_98 - payload->fade_out_A0)) /
                     (payload->end_A4 - payload->fade_out_A0);
        } else {
            alpha = payload->alpha_A8;
        }
        color = ((u32)alpha << 24) | 0x00FFFFFF;
        payload->color_5C[0] = color;
        payload->color_5C[1] = color;
        payload->color_5C[2] = color;
        payload->color_5C[3] = color;
        payload->frame_98++;
        if (payload->frame_98 >= payload->end_A4) {
            task->state_19 = 0xFF;
            task->value_20 = lbl_80349468;
        }
        break;
    case 0xFF:
        (*payload->counter_AC)--;
        task->flags_18 |= 0x40;
        break;
    }
}
