#include "battle/boot/transition_loop.h"

typedef struct {
    s16 x;
    s16 y;
    u8 data[0x40];
} DiscErrorShowUntilRecoveredEntry;

typedef struct {
    DiscErrorShowUntilRecoveredEntry entries[3];
} DiscErrorShowUntilRecoveredRecord;

/*
 * Modal disc-error screen: each frame shows the three-line message for
 * the current drive state until the drive recovers (-1), or destroys the
 * heaps and hot-resets the console when a reset is requested.
 */
s32 disc_error_show_until_recovered(void) {
    DiscErrorShowUntilRecoveredEntry* entry;
    s32 running = 1;
    float saved = text_style_get_depth();

    text_style_set_depth(lbl_8034BD58);
    text_colour_stack_push();
    text_style_set_colour(-1);
    rumble_stop_and_clear(0);

    while (running != 0) {
        s32 status;

        frame_pacing_wait();
        boot_store_three_words(0xFF000000, 0xFF000000, 0xFF000000);
        controller_read_pads();
        controller_update_directions();
        pad_rows_update();
        system_poll_reset_and_disc(1);
        loader_cache_drive_status();
        loader_cached_drive_status();

        status = disc_error_message_for_status();
        if (status != -1) {
            s32 i;

            /* five messages: fatal, no disc, cover open, wrong disc, read retry */
            entry = ((DiscErrorShowUntilRecoveredRecord*)disc_error_messages)[status].entries;
            for (i = 0; i < 3; i++, entry++) {
                text_queue_at_position(entry->x, entry->y, entry->data);
            }
            text_draw_queued_records();
        }

        if (status == -1) {
            running = 0;
        }

        /* reset requested: shut down and restart */
        if (game_is_running() == 0) {
            fn_8024E020();
            fn_8024E020();
            fn_8024E020();
            shutdown_hook_stub();
            controller_stop_motor_and_reset();
            audio_manager_stream_shutdown();
            fn_80281464();
            heap_destroy(main_heap);
            heap_destroy(text_heap);
            heap_destroy(sound_heap);
            heap_destroy(arena_heap);
            heap_destroy(deferred_heap);
            OSResetSystem(1, 0, 0);
            for (;;) {
            }
        }
    }

    text_colour_stack_pop(1);
    text_style_set_depth(saved);
    return 0;
}
