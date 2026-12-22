#include "battle/boot/scene_frame.h"

void game_shut_down(void) {
    const char *mode;

    frame_pacing_wait();
    fn_8023F688(1);
    fn_8023F4E4();
    fn_8023E460();
    camera_request_reset_and_rearm();
    chunk_draw_free_ring();
    shutdown_hook_stub();
    texture_cache_free_loaded_list();
    deferred_free_arena();
    arena_clear_list_heads();
    font_free_all();
    render_texture_reset_cache();
    play_time_cancel_alarm();
    save_menu_teardown();
    controller_stop_motor_and_reset();
    audio_system_shutdown();

    if (vertex_stream_buffer != 0) {
        heap_free(heap_current_index, vertex_stream_buffer);
    }
    if (texture_cache_records != 0) {
        heap_free(heap_current_index, texture_cache_records);
    }
    if (texture_slot_buffer != 0) {
        heap_free(heap_current_index, texture_slot_buffer);
    }
    if (effect_system_buffer != 0) {
        heap_free(heap_current_index, effect_system_buffer);
    }
    if (render_matrix_stack_buffer != 0) {
        heap_free(heap_current_index, render_matrix_stack_buffer);
    }

    heap_destroy(main_heap);
    heap_destroy(text_heap);
    heap_destroy(sound_heap);
    heap_destroy(arena_heap);
    heap_destroy(deferred_heap);

    if (devkit_report_enabled != 0) {
        mode = session_loop_running != 0 ? shut_down_mode_running : shut_down_mode_idle;
        OSReport(shut_down_message, mode, boot_source_name, 0x4BA);
    }
}
