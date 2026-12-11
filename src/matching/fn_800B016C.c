typedef signed int s32;
typedef unsigned int u32;

typedef struct ScreenTransitionCreateCaptureTriple {
    void *field_0;
    s32 field_4;
    s32 field_8;
} ScreenTransitionCreateCaptureTriple;

typedef struct ScreenTransitionCreateCaptureQuad {
    void *field_0;
    s32 field_4;
    char pad_8[8];
    s32 field_10;
    s32 field_14;
} ScreenTransitionCreateCaptureQuad;

typedef struct ScreenTransitionCreateCaptureState {
    char pad_00[0x2C];
    s32 error_2C;
    char pad_30[4];
    void *resource_34;
    s32 id_38;
    ScreenTransitionCreateCaptureTriple registration_3C;
    void *list_48;
    s32 list_count_4C;
    ScreenTransitionCreateCaptureQuad descriptor_50;
} ScreenTransitionCreateCaptureState;

extern ScreenTransitionCreateCaptureState screen_transition_render;
extern void *arena_allocate_counted_list0(s32 heap, u32 size);
extern s32 texture_cache_next_serial(void);
extern void render_texture_fill_descriptor(ScreenTransitionCreateCaptureQuad *arg0, void *arg1, s32 arg2,
                        s32 arg3, s32 arg4);
extern void render_texture_fill_name(ScreenTransitionCreateCaptureTriple *arg0, void *arg1, s32 arg2,
                        s32 arg3);
extern s32 texture_list_load_all(void *arg0);
extern unsigned char *render_texture_get_error(void);
extern s32 render_texture_release_by_key(void *owner);
extern void arena_free_list0(void *resource);

void screen_transition_create_capture(void) {
    screen_transition_render.resource_34 = arena_allocate_counted_list0(1, 0x100000);
    if (screen_transition_render.resource_34 != 0) {
        screen_transition_render.id_38 = texture_cache_next_serial();
        render_texture_fill_descriptor(&screen_transition_render.descriptor_50,
                    screen_transition_render.resource_34, 6, 0x400, 0x200);
        render_texture_fill_name(&screen_transition_render.registration_3C,
                    &screen_transition_render.descriptor_50,
                    screen_transition_render.id_38, 0x08800000);
        screen_transition_render.list_48 = &screen_transition_render.registration_3C;
        screen_transition_render.list_count_4C = 1;

        if (texture_list_load_all(&screen_transition_render.list_48) < 0) {
            screen_transition_render.error_2C = ((s32 *)render_texture_get_error())[2];
            render_texture_release_by_key((void *)screen_transition_render.id_38);
            if (screen_transition_render.resource_34 != 0) {
                arena_free_list0(screen_transition_render.resource_34);
                screen_transition_render.resource_34 = 0;
            }
        } else {
            screen_transition_render.error_2C = 0;
        }
    }
}
