typedef signed int s32;
typedef signed short s16;
typedef unsigned int u32;
typedef unsigned char u8;

extern char reset_poll_strings[];
extern s32 default_warp_reset_request;
extern s32 devkit_report_enabled;
extern s32 card_write_in_progress;
extern s32 reset_in_progress;
extern s32 boot_first_session;
extern s32 reset_combo_wait_release;
extern s32 reset_requested;
extern s32 reset_waiting_for_card;
extern u32 reset_combo_start_tick;
extern volatile u32 reset_button_state;
extern s32 frame_loop_running;
extern s32 session_loop_running;
extern const char reset_disc_ready_text[4];
extern const char boot_source_name[7];
extern void *pad_record_table[];

extern s32 fn_8023D160(void);
extern void audio_manager_stream_shutdown(void);
extern s32 disc_error_message_for_status(void);
extern void game_shut_down(void);
extern u32 OSGetTick(void);
extern void OSReport(const char *format, ...);
extern void OSResetSystem(s32 reset, s32 reset_code, s32 force_menu);

void system_poll_reset_and_disc(s32 reset)
{
    char *strings = reset_poll_strings;
    s32 result = 0;
    s32 dvd_ready = fn_8023D160();

    if (reset_waiting_for_card != 0) {
        reset_requested = 1;
    } else {
        reset_requested = 0;

        if (reset_combo_wait_release != 0) {
            if (*(u32 *)pad_record_table[0] != 0x1600) {
                reset_combo_wait_release = 0;
            }
        }

        if (default_warp_reset_request != 0) {
            reset_requested = 1;
        } else if ((reset_button_state & 2) != 0 && card_write_in_progress == 0) {
            reset_requested = 1;
        } else if (reset_combo_wait_release == 0) {
            if (*(u32 *)pad_record_table[0] == 0x1600 &&
                *(s16 *)((u8 *)pad_record_table[0] + 0x18) == 0 &&
                *(s16 *)((u8 *)pad_record_table[0] + 0x1A) == 0) {
                if (reset_combo_start_tick == 0) {
                    reset_combo_start_tick = OSGetTick();
                } else {
                    u32 elapsed = OSGetTick() - reset_combo_start_tick;
                    u32 milliseconds = elapsed / ((*(u32 *)0x800000F8 >> 2) / 1000);
                    if (milliseconds >= 500) {
                        reset_requested = 1;
                    }
                }
            } else {
                reset_combo_start_tick = 0;
            }
        }
    }

    if (reset_requested != 0) {
        if (reset != 0) {
            if (card_write_in_progress != 0) {
                reset_waiting_for_card = 1;
            } else {
                audio_manager_stream_shutdown();
                if (dvd_ready == 0) {
                    goto set_result_one;
                }
                if (disc_error_message_for_status() == -1) {
                    goto set_result_two;
                }
set_result_one:
                result = 1;
                goto result_done;
set_result_two:
                result = 2;
result_done:
                ;
            }
        } else if (dvd_ready == 0) {
            result = 1;
        }
    }

    if (result == 1) {
        frame_loop_running = 0;
        session_loop_running = 0;
        game_shut_down();
        if (devkit_report_enabled != 0) {
            const char *format = strings + 0x9C;
            const char *message = reset_disc_ready_text;
            if (dvd_ready == 0) {
                message = strings + 0xB8;
            }
            OSReport(format, message);
            OSReport(strings + 0xD4, boot_source_name, 0x6F8);
        }
        OSResetSystem(1, 0, 0);
        for (;;) {
        }
    } else if (result == 2) {
        s32 had_error = devkit_report_enabled;
        boot_first_session = 0;
        reset_in_progress = 1;
        reset_combo_wait_release = 1;
        reset_waiting_for_card = 0;
        reset_button_state = 0;
        session_loop_running = 1;
        frame_loop_running = 0;
        if (had_error != 0) {
            OSReport(strings + 0xF4);
        }
    }
}
