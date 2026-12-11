typedef signed char s8;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct DeferredReplayFieldListsRoute {
    s32 id_00;
    char pad_04[0x04];
    s8 letter_08;
} DeferredReplayFieldListsRoute;

extern s32 deferred_field_list_count;
extern u8 *video_next_framebuffer;
extern void *deferred_field_lists[];
extern DeferredReplayFieldListsRoute party_route;
extern u8 event_flag_bits[];
extern const f32 route127b_filter_tint;
extern const f32 route116e_filter_tint;
extern const f32 lbl_8034BD60;

extern void screen_filter_set_buffers(u8 *start, u8 *end, s32 mode);
extern void screen_filter_clear_and_copy(void);
/* display_list_play_block draws a recorded ("NGDL") display list. */
extern void display_list_play_block(void *display_list);
extern void screen_filter_set_inverted(s32 mode);
extern void screen_filter_apply(f32 x, f32 y, f32 z);

void deferred_replay_field_lists(void)
{
    s32 i;

    if (deferred_field_list_count == 0) {
        return;
    }
    screen_filter_set_buffers(video_next_framebuffer, video_next_framebuffer + 0x4B000, 1);
    screen_filter_clear_and_copy();
    for (i = 0; i < deferred_field_list_count; i++) {
        if (deferred_field_lists[i] != 0) {
            display_list_play_block(deferred_field_lists[i]);
            deferred_field_lists[i] = 0;
        }
    }
    if (party_route.id_00 == 0x7F && party_route.letter_08 == 0x62) {
        screen_filter_set_inverted(0);
        screen_filter_apply(route127b_filter_tint, route127b_filter_tint, route127b_filter_tint);
    } else if (party_route.id_00 == 0x74 && party_route.letter_08 == 0x65 && (*(u32 *)(event_flag_bits + 0x88) & 0x2000)) {
        screen_filter_set_inverted(0);
        screen_filter_apply(route116e_filter_tint, route116e_filter_tint, route116e_filter_tint);
    } else {
        screen_filter_set_inverted(1);
        screen_filter_apply(lbl_8034BD60, lbl_8034BD60, lbl_8034BD60);
    }
    deferred_field_list_count = 0;
}
