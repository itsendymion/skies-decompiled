typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;

extern u8 render_state_current[];
extern s32 primitive_preset_current;
extern s32 primitive_preset_enabled;
extern u32 z_compare_before_texture;
extern s32 alpha_compare_0;
extern s32 alpha_compare_1;
extern s32 z_compare_before_texture_no_alpha;
extern s32 alpha_compare_0_no_alpha;
extern s32 alpha_compare_1_no_alpha;
extern u8 alpha_ref_0;
extern u8 alpha_ref_1;
extern u8 alpha_ref_0_no_alpha;
extern u32 alpha_compare_op;
extern u32 alpha_compare_op_no_alpha;
extern u8 alpha_ref_1_no_alpha;

extern void fn_8024DA9C(u32, u32, u32, u32, u32, u32);
extern void fn_8024D25C(void);
extern void fn_8024CD94(u32, s32);
extern void fn_8024D294(u32, u32, s32, u32, u8);
extern void fn_8024FA9C(u32);
extern void fn_8024FAE0(u32, u32, u32, u32, u32, u32, u32);
extern void fn_8024DD6C(u32);
extern void fn_80251778(u32);
extern void fn_802515A0(u32, u32, u32, u32);
extern void fn_80251138(u32, u32, u32, u32, u32);
extern void fn_802511C0(u32, u32, u32, u32, u32, u32);
extern void fn_8025117C(u32, u32, u32, u32, u32);
extern void fn_80251228(u32, u32, u32, u32, u32, u32);
extern void fn_80251B38(u32);
extern void fn_802514C8(u32, u8, u32, u32, u8);

#define SHARED_ALPHA_SETUP(effective_enabled)                                \
    do {                                                                     \
        if (effective_enabled) {                                             \
            fn_8025117C(0, 7, 4, 5, 7);                                    \
            fn_80251B38(z_compare_before_texture & 0xFF);                               \
            fn_802514C8(alpha_compare_0, alpha_ref_0, alpha_compare_op,           \
                        alpha_compare_1, alpha_ref_1);                         \
        } else {                                                             \
            fn_8025117C(0, 6, 7, 7, 7);                                    \
            fn_80251B38(z_compare_before_texture_no_alpha & 0xFF);                               \
            fn_802514C8(alpha_compare_0_no_alpha, alpha_ref_0_no_alpha, alpha_compare_op_no_alpha,           \
                        alpha_compare_1_no_alpha, alpha_ref_1_no_alpha);                         \
        }                                                                    \
        fn_80251228(0, 0, 0, 0, 1, 0);                                     \
    } while (0)

#define DIRECT_ALPHA_SETUP(enabled)                                          \
    do {                                                                     \
        if (enabled) {                                                       \
            fn_8025117C(0, 5, 7, 7, 7);                                    \
        } else {                                                             \
            fn_8025117C(0, 6, 7, 7, 7);                                    \
        }                                                                    \
        fn_80251228(0, 0, 0, 0, 1, 0);                                     \
    } while (0)

#define APPLY_PRESET(preset, enabled)                                        \
    do {                                                                     \
        s32 effective_enabled;                                               \
        switch (preset) {                                                    \
        case 0:                                                              \
            fn_8024DA9C(0, 1, 4, 60, 0, 125);                              \
            fn_8024D25C();                                                   \
            fn_8024CD94(9, 1);                                              \
            fn_8024CD94(11, 1);                                             \
            fn_8024CD94(13, 1);                                             \
            fn_8024D294(0, 9, 1, 4, 0);                                    \
            fn_8024D294(0, 11, 1, 5, 0);                                   \
            fn_8024D294(0, 13, 1, 4, 0);                                   \
            fn_8024FA9C(1);                                                 \
            fn_8024FAE0(4, 0, 1, 1, 0, 0, 2);                              \
            fn_8024DD6C(1);                                                 \
            effective_enabled = enabled;                                    \
            if (*(u16 *)(render_state_current + 0x2A) == 1)                         \
                effective_enabled = 0;                                      \
            fn_80251778(1);                                                 \
            fn_802515A0(0, 0, 0, 4);                                       \
            fn_80251138(0, 15, 8, 10, 15);                                 \
            fn_802511C0(0, 0, 0, 0, 1, 0);                                 \
            SHARED_ALPHA_SETUP(effective_enabled);                           \
            break;                                                           \
        case 1:                                                              \
            fn_8024DA9C(0, 1, 4, 60, 0, 125);                              \
            fn_8024D25C();                                                   \
            fn_8024CD94(9, 1);                                              \
            fn_8024CD94(11, 1);                                             \
            fn_8024CD94(12, 1);                                             \
            fn_8024CD94(13, 1);                                             \
            fn_8024D294(0, 9, 1, 4, 0);                                    \
            fn_8024D294(0, 11, 1, 5, 0);                                   \
            fn_8024D294(0, 12, 1, 5, 0);                                   \
            fn_8024D294(0, 13, 1, 4, 0);                                   \
            fn_8024FA9C(2);                                                 \
            fn_8024FAE0(4, 0, 1, 1, 0, 0, 2);                              \
            fn_8024FAE0(5, 0, 1, 1, 0, 0, 2);                              \
            fn_8024DD6C(1);                                                 \
            effective_enabled = enabled;                                    \
            if (*(u16 *)(render_state_current + 0x2A) == 1)                         \
                effective_enabled = 0;                                      \
            fn_80251778(2);                                                 \
            fn_802515A0(0, 0, 0, 4);                                       \
            fn_802515A0(1, 0xFF, 0xFF, 5);                                 \
            fn_80251138(0, 15, 8, 10, 15);                                 \
            fn_802511C0(0, 0, 0, 0, 1, 0);                                 \
            fn_80251138(1, 10, 15, 15, 0);                                 \
            fn_802511C0(1, 0, 0, 0, 1, 0);                                 \
            SHARED_ALPHA_SETUP(effective_enabled);                           \
            fn_8025117C(1, 7, 7, 7, 0);                                    \
            fn_80251228(1, 0, 0, 0, 1, 0);                                 \
            break;                                                           \
        case 2:                                                              \
            fn_8024DA9C(0, 1, 4, 60, 0, 125);                              \
            fn_8024D25C();                                                   \
            fn_8024CD94(9, 1);                                              \
            fn_8024CD94(13, 1);                                             \
            fn_8024D294(0, 9, 1, 4, 0);                                    \
            fn_8024D294(0, 11, 1, 5, 0);                                   \
            fn_8024D294(0, 13, 1, 4, 0);                                   \
            fn_8024FA9C(1);                                                 \
            fn_8024FAE0(4, 0, 1, 0, 0, 0, 2);                              \
            fn_8024DD6C(1);                                                 \
            effective_enabled = enabled;                                    \
            if (*(u16 *)(render_state_current + 0x2A) == 1)                         \
                effective_enabled = 0;                                      \
            fn_80251778(1);                                                 \
            fn_802515A0(0, 0, 0, 4);                                       \
            fn_80251138(0, 15, 8, 10, 15);                                 \
            fn_802511C0(0, 0, 0, 0, 1, 0);                                 \
            SHARED_ALPHA_SETUP(effective_enabled);                           \
            break;                                                           \
        case 3:                                                              \
            fn_8024DA9C(0, 1, 4, 60, 0, 125);                              \
            fn_8024D25C();                                                   \
            fn_8024CD94(9, 1);                                              \
            fn_8024CD94(13, 1);                                             \
            fn_8024D294(0, 9, 1, 4, 0);                                    \
            fn_8024D294(0, 11, 1, 5, 0);                                   \
            fn_8024D294(0, 12, 1, 5, 0);                                   \
            fn_8024D294(0, 13, 1, 4, 0);                                   \
            fn_8024FA9C(2);                                                 \
            fn_8024FAE0(4, 0, 1, 0, 0, 0, 2);                              \
            fn_8024FAE0(5, 0, 0, 1, 0, 0, 2);                              \
            fn_8024DD6C(1);                                                 \
            effective_enabled = enabled;                                    \
            if (*(u16 *)(render_state_current + 0x2A) == 1)                         \
                effective_enabled = 0;                                      \
            fn_80251778(2);                                                 \
            fn_802515A0(0, 0, 0, 4);                                       \
            fn_802515A0(1, 0xFF, 0xFF, 5);                                 \
            fn_80251138(0, 15, 8, 10, 15);                                 \
            fn_802511C0(0, 0, 0, 0, 1, 0);                                 \
            fn_80251138(1, 10, 15, 15, 0);                                 \
            fn_802511C0(1, 0, 0, 0, 1, 0);                                 \
            SHARED_ALPHA_SETUP(effective_enabled);                           \
            fn_8025117C(1, 7, 7, 7, 0);                                    \
            fn_80251228(1, 0, 0, 0, 1, 0);                                 \
            break;                                                           \
        case 4:                                                              \
            fn_8024D25C();                                                   \
            fn_8024CD94(9, 1);                                              \
            fn_8024CD94(11, 1);                                             \
            fn_8024D294(0, 9, 1, 4, 0);                                    \
            fn_8024D294(0, 11, 1, 5, 0);                                   \
            fn_8024FA9C(1);                                                 \
            fn_8024FAE0(4, 0, 1, 1, 0, 0, 2);                              \
            fn_8024DD6C(0);                                                 \
            fn_802515A0(0, 0xFF, 0xFF, 4);                                 \
            fn_80251778(1);                                                 \
            fn_80251138(0, 10, 15, 15, 15);                                \
            fn_802511C0(0, 0, 0, 0, 1, 0);                                 \
            DIRECT_ALPHA_SETUP(enabled);                                    \
            break;                                                           \
        case 5:                                                              \
            fn_8024D25C();                                                   \
            fn_8024CD94(9, 1);                                              \
            fn_8024D294(0, 9, 1, 4, 0);                                    \
            fn_8024D294(0, 11, 1, 5, 0);                                   \
            fn_8024FA9C(1);                                                 \
            fn_8024FAE0(4, 0, 1, 0, 0, 0, 2);                              \
            fn_8024DD6C(0);                                                 \
            fn_802515A0(0, 0xFF, 0xFF, 4);                                 \
            fn_80251778(1);                                                 \
            fn_80251138(0, 10, 15, 15, 15);                                \
            fn_802511C0(0, 0, 0, 0, 1, 0);                                 \
            DIRECT_ALPHA_SETUP(enabled);                                    \
            break;                                                           \
        }                                                                    \
    } while (0)

void primitive_apply_pipeline_preset(s32 preset, s32 enabled) {
    if (primitive_preset_current != preset) {
        APPLY_PRESET(preset, enabled);
        primitive_preset_current = preset;
        primitive_preset_enabled = enabled;
    } else {
        APPLY_PRESET(preset, enabled);
        primitive_preset_enabled = enabled;
    }
}
