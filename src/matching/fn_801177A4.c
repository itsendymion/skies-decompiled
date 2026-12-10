typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef signed short s16;
typedef float f32;

typedef struct RouteDescriptor {
    u8 pad_00[0x12];
    u16 type_12;
    u8 pad_14[0x4];
    void *field_18;
    u8 pad_1C[0x4];
    void *field_20;
} RouteDescriptor;

typedef struct RouteLink {
    u8 pad_00[0x10];
    void *field_10;
} RouteLink;

typedef struct RouteState {
    u8 pad_00[0x38];
    u8 field_38[0xC];
    u8 pad_44[0xB4 - 0x44];
    f32 field_B4;
    f32 field_B8;
    f32 field_BC;
    s32 field_C0;
    s32 field_C4;
    s32 field_C8;
    u8 pad_CC[0x164 - 0xCC];
    f32 field_164;
    u8 pad_168[0x16C - 0x168];
    s16 field_16C;
    u8 pad_16E[0x170 - 0x16E];
    u16 field_170;
    u16 field_172;
    u8 pad_174[0x1C4 - 0x174];
    RouteLink *field_1C4;
} RouteState;

typedef struct RouteRuntime {
    u8 pad_00[0x88];
    u32 flags_88;
} RouteRuntime;

extern f32 lbl_80349E18;
extern RouteRuntime event_flag_bits;
extern RouteDescriptor *player_climb_volume;

extern s32 player_action_class(void);
extern s32 player_variant_index(void);
extern s32 point_sector_from_facing_origin(void *arg0, void *arg1, void *arg2);

s32 player_climb_begin(RouteState *state, RouteDescriptor *descriptor) {
    s32 mode;

    switch (descriptor->type_12) {
    case 0x30:
        if (player_action_class() == 3) {
            goto fail;
        }

        state->field_164 = lbl_80349E18;
        state->field_170 = 0xF;
        state->field_172 = 0;
        state->field_B4 = state->field_B8 = state->field_BC =
            state->field_C0 = state->field_C4 = state->field_C8 =
                state->field_16C = 0;
        state->field_1C4->field_10 = descriptor;
        player_climb_volume = descriptor;
        return 1;

    case 0x22:
    case 0x23:
        mode = player_variant_index();
        if (mode == 0 || mode == 1) {
            goto mode_ok_22;
        }
        goto fail;
    mode_ok_22:
        if (player_action_class() == 2) {
            goto fail;
        }

        state->field_164 = lbl_80349E18;
        state->field_170 = 0xA;
        state->field_172 = 0;
        state->field_B4 = state->field_B8 = state->field_BC =
            state->field_C0 = state->field_C4 = state->field_C8 =
                state->field_16C = 0;
        state->field_1C4->field_10 = descriptor;
        player_climb_volume = descriptor;
        return 1;

    case 0x0E:
    case 0x0F:
    case 0x10:
        mode = player_variant_index();
        if (mode == 0 || mode == 1) {
            goto mode_ok_0E;
        }
        goto fail;
    mode_ok_0E:
        if (player_action_class() == 1) {
            goto fail;
        }
        if (point_sector_from_facing_origin(descriptor->field_18, descriptor->field_20,
                        state->field_38) != 2) {
            goto fail;
        }

        event_flag_bits.flags_88 |= 1;
        state->field_164 = lbl_80349E18;
        state->field_170 = 5;
        state->field_172 = 0;
        state->field_B4 = state->field_B8 = state->field_BC =
            state->field_C0 = state->field_C4 = state->field_C8 =
                state->field_16C = 0;
        state->field_1C4->field_10 = descriptor;
        player_climb_volume = descriptor;
        return 1;

    default:
        goto fail;
    }

fail:
    return 0;
}
