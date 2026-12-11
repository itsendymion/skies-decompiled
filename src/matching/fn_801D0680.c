typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;
typedef signed char s8;
typedef float f32;

typedef struct SceneSetAreaExceptionsState {
    s32 field_00;
    char pad_04[4];
    s8 field_08;
    char pad_09[0xB];
} SceneSetAreaExceptionsState;

extern SceneSetAreaExceptionsState party_route;
extern s32 scene_far_plane_override;
extern s32 main_mode;
extern u8 draw_alpha_threshold;
extern u32 event_flag_bits[];
extern f32 view_frustum[];
extern f32 lbl_8034BD38;
extern f32 lbl_8034BD40;
extern f32 lbl_8034BD44;
extern f32 lbl_8034BD48;

extern void view_set_near_far(f32 first, f32 second);

void scene_set_area_exceptions(void) {
    scene_far_plane_override = 0;

    if (party_route.field_00 == 0x74 && main_mode != 7) {
        if (party_route.field_08 == 'f') {
            scene_far_plane_override = 1;
            view_set_near_far(lbl_8034BD38, lbl_8034BD40);
        } else if (party_route.field_08 == 'a') {
            scene_far_plane_override = 2;
            view_frustum[0] = lbl_8034BD44;
        } else if (party_route.field_08 == 'c' &&
                   (event_flag_bits[0x59] & 0x200) != 0) {
            scene_far_plane_override = 3;
            view_set_near_far(lbl_8034BD38, lbl_8034BD48);
        }
    }

    if (party_route.field_00 == 0x11 && party_route.field_08 == 'a') {
        draw_alpha_threshold = 0xC0;
    }
}
