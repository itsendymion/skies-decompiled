#pragma fp_contract on
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct BattleAfterimageCommandTaskResource {
    u8 pad_00[0x12];
    s16 value_12;
} BattleAfterimageCommandTaskResource;

typedef struct BattleAfterimageCommandTaskNested {
    u8 pad_00[0x1C];
    s32 value_1C;
    s32 value_20;
    s32 value_24;
    s32 value_28;
    s32 value_2C;
    s32 value_30;
    u8 pad_34[0x28];
    s32 value_5C;
    u8 pad_5C[0x08];
    float value_68;
    u8 pad_6C[0xE8];
    s32 value_154;
    u8 pad_158[0x3C];
    s32 value_194;
    s32 value_198;
    float value_19C;
} BattleAfterimageCommandTaskNested;

typedef struct BattleAfterimageCommandTaskInner {
    u8 pad_00[0x1C];
    float position[3];
    s32 rotation[3];
    u8 pad_34[0x18];
    BattleAfterimageCommandTaskNested *nested_4C;
} BattleAfterimageCommandTaskInner;

typedef struct BattleAfterimageCommandTaskState {
    u8 pad_00[0x24];
    BattleAfterimageCommandTaskInner *inner_24;
} BattleAfterimageCommandTaskState;

typedef struct BattleAfterimageCommandTaskPayload {
    BattleAfterimageCommandTaskState *state_00;
    BattleAfterimageCommandTaskResource *resource_04;
    void *optional_08;
    u8 pad_0C[0x04];
    void *value_10;
    u8 pad_14[0x10];
    float vector_24[3];
    s32 value_30;
    s32 value_34;
    s32 value_38;
    float vector_3C[3];
    u8 pad_48[0x04];
    u8 flag_4C;
    u8 pad_4D[0x07];
    u8 value_54[0x40];
    s32 value_94;
    u8 pad_98[0x30];
    s32 value_C8;
    s32 value_CC;
    float value_D0;
    u32 flags_D4;
    u8 pad_D8[0x04];
    u32 flags_DC;
    float value_E0;
    u8 pad_E4[0x18];
    s16 value_FC;
    s16 value_FE;
} BattleAfterimageCommandTaskPayload;

typedef struct BattleAfterimageCommandTaskObject {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A[0x0A];
    BattleAfterimageCommandTaskPayload *payload_24;
} BattleAfterimageCommandTaskObject;

extern const float lbl_80348AE8;
extern const float lbl_80348AEC;

extern void battle_mld_add_reference(s32 arg0);
extern void battle_mld_file_id_release(s32 arg0);
extern void battle_vector_copy(void *arg0, void *arg1);
extern void battle_motion_matrix_push(void *arg0, s32 arg1, s32 arg2, s32 arg3);
extern void battle_motion_matrix_remove_by_node(void *arg0, s32 arg1, s32 arg2);
extern void battle_object_submit_glow(void *arg0);
extern void draw_context_init_default(void *);
extern void draw_context_push(void *arg0);
extern void draw_context_pop(void *arg0);
extern void ninja_tree_show_or_hide_forward(void *arg0, s32 arg1);
extern void battle_object_bind_texture_list(void *arg0);
extern void render_matrix_push(void);
extern void light_bank1_to_view_space(void);
extern void light_bank2_to_view_space(void);
extern void render_matrix_translate(s32 arg0, float arg1, float arg2, float arg3);
extern void render_matrix_rotate_zyx(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
extern void render_matrix_scale(s32 arg0, float arg1, float arg2, float arg3);
extern void battle_model_dispatch_op2_scalar_alt(void *arg0, s32 arg1, float arg2, u8 arg3);
extern void render_matrix_pop(void);
extern void fog_turn_off(void);

void battle_afterimage_command_task(BattleAfterimageCommandTaskObject *object) {
    BattleAfterimageCommandTaskPayload *payload = object->payload_24;
    const BattleAfterimageCommandTaskState *state = payload->state_00;
    BattleAfterimageCommandTaskInner *inner = state->inner_24;
    BattleAfterimageCommandTaskNested *nested = inner->nested_4C;
    const BattleAfterimageCommandTaskResource *resource = payload->resource_04;

    switch (object->state_19) {
    case 0:
        battle_mld_add_reference(1);
        if (payload->resource_04->value_12 != 0) {
            object->state_19 = 1;
        } else {
            object->state_19 = 2;
            break;
        }
        payload->value_FC = 0;
    case 1:
        if (payload->value_FC >= resource->value_12) {
            payload->value_FC = 0;
            object->state_19 = 2;
            battle_motion_matrix_push(&payload->value_54, nested->value_154, 0, 0);
        } else {
            payload->value_FC++;
        }
        break;
    case 2:
        if (payload->optional_08 != 0) {
            battle_vector_copy(inner->position, &payload->vector_24);
            payload->value_30 = inner->rotation[0];
            payload->value_34 = inner->rotation[1];
            payload->value_38 = inner->rotation[2];
            payload->value_94 = nested->value_5C;
            payload->value_FE = (s16)nested->value_68;
            draw_context_init_default(&payload->flags_D4);
            object->state_19 = 3;
        } else {
            object->state_19 = 4;
        }
    case 3:
        payload->vector_3C[0] -= lbl_80348AE8;
        payload->vector_3C[1] += lbl_80348AEC * (float)payload->value_FC;
        payload->vector_3C[2] -= lbl_80348AE8;
        payload->value_E0 = -(lbl_80348AE8 * (float)payload->value_FC);
        payload->flags_D4 |= 0x800;
        payload->flags_DC |= 0x800;
        if (payload->value_E0 <= -1.0f) {
            payload->value_E0 = -1.0f;
            payload->value_FC = 0;
            object->state_19 = 4;
        }
        payload->value_C8 = nested->value_194;
        payload->value_CC = nested->value_198;
        payload->value_D0 = nested->value_19C;
        if (payload->value_C8 == 1) {
            battle_object_submit_glow(&payload->pad_98);
        }
        payload->value_FC++;
        draw_context_push(&payload->flags_D4);
        if (payload->optional_08 != 0) {
            ninja_tree_show_or_hide_forward(payload->optional_08, 1);
            battle_object_bind_texture_list(payload->value_10);
            render_matrix_push();
            light_bank1_to_view_space();
            light_bank2_to_view_space();
            render_matrix_translate(0, payload->vector_24[0], payload->vector_24[1],
                        payload->vector_24[2]);
            render_matrix_rotate_zyx(0, payload->value_30, payload->value_34, payload->value_38);
            render_matrix_scale(0, payload->vector_3C[0], payload->vector_3C[1],
                        payload->vector_3C[2]);
            battle_model_dispatch_op2_scalar_alt(payload->optional_08, payload->value_94,
                        (float)payload->value_FE, payload->flag_4C);
            render_matrix_pop();
            ninja_tree_show_or_hide_forward(payload->optional_08, 0);
        }
        draw_context_pop(&payload->flags_D4);
        if (payload->value_C8 == 1) {
            fog_turn_off();
        }
        break;
    case 4:
        battle_mld_file_id_release(1);
        battle_motion_matrix_remove_by_node(&payload->value_54, nested->value_154, 0);
        object->state_19 = 5;
        break;
    case 5:
        object->flags_18 |= 0x40;
        break;
    }
}
