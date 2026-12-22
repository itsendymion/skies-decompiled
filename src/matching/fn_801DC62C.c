extern int boot_first_session;
extern void OSInit();
extern void DVDInit();
extern void fn_8023DFB0();
extern void fn_80245758();
extern void OSGetArenaLo();
extern int boot_arena_lo;
extern void OSGetArenaHi();
extern int boot_arena_hi;
extern void fn_80235DF8();
extern void fn_80235E04();
extern int reset_combo_wait_release;
extern void aram_cache_save_directory();
extern void boot_clear_static_data_band();
extern void aram_cache_restore_directory();
extern int devkit_report_enabled;
extern void controller_clear_state();
extern void video_pick_render_mode();
extern int boot_arena_cursor;
extern int boot_arena_end;
extern int framebuffer_0;
extern int framebuffer_1;
extern int video_next_framebuffer;
extern void OSSetArenaLo();
extern int gx_fifo;
extern void heap_init_descriptors();
extern void heap_create();
extern int deferred_heap;
extern int arena_heap;
extern int sound_heap;
extern int text_heap;
extern int main_heap;
extern void heap_set_current();
extern long long heap_current_index;
extern void heap_allocate_zeroed();
extern int render_matrix_stack_buffer;
extern int effect_system_buffer;
extern int texture_cache_records;
extern int texture_slot_buffer;
extern int vertex_stream_buffer;
extern void GXInit();
extern void video_give_render_mode();
extern int video_render_mode;
extern void fn_80251B70();
extern void fn_80251D00();
extern void fn_80251A58();
extern void fn_80251B04();
extern void fn_80251AAC();
extern long long boot_clear_colour;
extern void fn_8024EEE8();
extern void fn_8024F194();
extern void fn_8024F178();
extern void video_show_frame();
extern void reset_button_track_copy();
extern void fn_8023DCCC();
extern void video_install_watchdog();
extern void video_reset_fifo_pointers();
extern void render_setup_for_screen_size();
extern void render_matrix_stack_setup();
extern void effect_system_reset();
extern void shape_set_output_buffer();
extern void render_set_depth_test();
extern const float lbl_8034BED8;
extern const float lbl_8034BEB4;
extern void view_set_aspect_scales();
extern void render_texture_install_tables();
extern const float lbl_8034BEDC;
extern void chunk_cpu_set_word_7ed8();
extern void motion_set_unwrapped_blend();
extern void model_draw_install_default_config();
extern void render_set_clear_colour();
extern void render_camera_clear_view_slot();
extern void heap_check();
extern unsigned char game_boot_message[];
extern void debug_print_compiled_out();
extern int boot_heap_check_result;
extern int lbl_80347554;
extern int lbl_80347558;
extern int lbl_80347688;
extern int lbl_80347680;
extern void text_setup_console_font();
extern void fade_discard_overlay_quads();
extern void boot_hook_stub();
extern unsigned char video_unblank_pending;
extern void deferred_setup_arena();
extern void deferred_forget_model_lists_copy();
extern void deferred_enable_sorting();
extern void fade_wipe_clear_globals();
extern int main_mode;
extern unsigned char main_mode_states[];
extern void title_front_reset_state_words();

/* Whole-function asm: the boot path programs the
   fast-cast quantisation registers GQR2..GQR5 with mtspr, which C cannot emit.
   */
asm int game_boot(void) {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    lwz r31, boot_first_session
    cmpwi r31, 0x0
    beq L_801DC6CC
    bl OSInit
    bl DVDInit
    bl fn_8023DFB0
    bl fn_80245758
    li r3, 0x4
    oris r3, r3, 0x4
    mtspr 914, r3 /* GQR2 */
    li r3, 0x5
    oris r3, r3, 0x5
    mtspr 915, r3 /* GQR3 */
    li r3, 0x6
    oris r3, r3, 0x6
    mtspr 916, r3 /* GQR4 */
    li r3, 0x7
    oris r3, r3, 0x7
    mtspr 917, r3 /* GQR5 */
    bl OSGetArenaLo
    stw r3, boot_arena_lo
    bl OSGetArenaHi
    stw r3, boot_arena_hi
    bl fn_80235DF8
    lis r0, 0x180
    cmplw r3, r0
    ble L_801DC6E4
    bl fn_80235E04
    lis r0, 0x180
    cmplw r3, r0
    ble L_801DC6E4
    lwz r4, boot_arena_hi
    subis r0, r4, 0x180
    stw r0, boot_arena_hi
    b L_801DC6E4
L_801DC6CC:
    lwz r30, reset_combo_wait_release
    bl aram_cache_save_directory
    bl boot_clear_static_data_band
    bl aram_cache_restore_directory
    stw r31, boot_first_session
    stw r30, reset_combo_wait_release
L_801DC6E4:
    bl fn_80235DF8
    lis r0, 0x180
    subf r4, r3, r0
    subf r0, r0, r3
    or r0, r4, r0
    srwi r0, r0, 31
    stw r0, devkit_report_enabled
    bl controller_clear_state
    bl video_pick_render_mode
    lwz r4, boot_arena_lo
    lwz r5, boot_arena_hi
    addi r0, r4, 0x1f
    stw r4, boot_arena_cursor
    clrrwi r6, r0, 5
    addis r4, r6, 0xa
    stw r5, boot_arena_end
    addi r0, r4, 0x501f
    clrrwi r5, r0, 5
    stw r6, framebuffer_0
    addis r4, r5, 0xa
    addi r0, r4, 0x501f
    stw r5, framebuffer_1
    clrrwi r3, r0, 5
    stw r5, video_next_framebuffer
    stw r3, boot_arena_cursor
    bl OSSetArenaLo
    lwz r4, boot_arena_cursor
    addi r0, r4, 0x1f
    clrrwi r5, r0, 5
    addis r4, r5, 0x4
    stw r5, gx_fifo
    addi r0, r4, 0x1f
    clrrwi r3, r0, 5
    stw r3, boot_arena_cursor
    bl OSSetArenaLo
    lwz r3, boot_arena_cursor
    li r5, 0x5
    lwz r4, boot_arena_end
    bl heap_init_descriptors
    stw r3, boot_arena_cursor
    bl OSSetArenaLo
    lwz r3, boot_arena_cursor
    addis r4, r3, 0x18
    bl heap_create
    lwz r4, boot_arena_cursor
    stw r3, deferred_heap
    addis r4, r4, 0x18
    addi r0, r4, 0x1f
    clrrwi r3, r0, 5
    stw r3, boot_arena_cursor
    bl OSSetArenaLo
    lwz r3, boot_arena_cursor
    addis r4, r3, 0x60
    bl heap_create
    lwz r4, boot_arena_cursor
    stw r3, arena_heap
    addis r4, r4, 0x60
    addi r0, r4, 0x1f
    clrrwi r3, r0, 5
    stw r3, boot_arena_cursor
    bl OSSetArenaLo
    lwz r3, boot_arena_cursor
    addis r4, r3, 0x6
    addi r4, r4, 0x4000
    bl heap_create
    lwz r4, boot_arena_cursor
    stw r3, sound_heap
    addis r4, r4, 0x6
    addi r0, r4, 0x401f
    clrrwi r3, r0, 5
    stw r3, boot_arena_cursor
    bl OSSetArenaLo
    lwz r3, boot_arena_cursor
    addis r4, r3, 0x7
    bl heap_create
    lwz r4, boot_arena_cursor
    stw r3, text_heap
    addis r4, r4, 0x7
    addi r0, r4, 0x1f
    clrrwi r3, r0, 5
    stw r3, boot_arena_cursor
    bl OSSetArenaLo
    lwz r3, boot_arena_cursor
    lwz r4, boot_arena_end
    bl heap_create
    stw r3, main_heap
    bl heap_set_current
    lwz r3, boot_arena_end
    bl OSSetArenaLo
    lwz r3, heap_current_index
    li r4, 0x1000
    bl heap_allocate_zeroed
    stw r3, render_matrix_stack_buffer
    lis r4, 0x8
    lwz r3, heap_current_index
    bl heap_allocate_zeroed
    stw r3, effect_system_buffer
    li r4, 0x6000
    lwz r3, heap_current_index
    bl heap_allocate_zeroed
    stw r3, texture_cache_records
    lis r4, 0x1
    lwz r3, heap_current_index
    addi r4, r4, 0x2000
    bl heap_allocate_zeroed
    stw r3, texture_slot_buffer
    lis r4, 0x7
    lwz r3, heap_current_index
    bl heap_allocate_zeroed
    lwz r0, render_matrix_stack_buffer
    stw r3, vertex_stream_buffer
    cmplwi r0, 0x0
    beq L_801DC8D4
    lwz r0, effect_system_buffer
    cmplwi r0, 0x0
    beq L_801DC8D4
    lwz r0, texture_cache_records
    cmplwi r0, 0x0
    beq L_801DC8D4
    lwz r0, texture_slot_buffer
    cmplwi r0, 0x0
    beq L_801DC8D4
    cmplwi r3, 0x0
    bne L_801DC8DC
L_801DC8D4:
    li r3, 0x0
    b L_801DCB10
L_801DC8DC:
    lwz r3, gx_fifo
    lis r4, 0x4
    bl GXInit
    bl video_give_render_mode
    lwz r4, video_render_mode
    li r3, 0x0
    lbz r0, 0x19(r4)
    cmplwi r0, 0x0
    beq L_801DC904
    li r3, 0x2
L_801DC904:
    li r4, 0x0
    bl fn_80251B70
    lwz r5, video_render_mode
    lhz r4, 0x8(r5)
    lhz r0, 0x10(r5)
    cmplw r4, r0
    bge L_801DC928
    li r4, 0x1
    b L_801DC92C
L_801DC928:
    li r4, 0x0
L_801DC92C:
    lbz r3, 0x18(r5)
    bl fn_80251D00
    li r3, 0x1
    li r4, 0x4
    li r5, 0x5
    li r6, 0x0
    bl fn_80251A58
    li r3, 0x1
    li r4, 0x3
    li r5, 0x1
    bl fn_80251B04
    li r3, 0x1
    bl fn_80251AAC
    lwz r0, boot_clear_colour
    lis r4, 0x100
    addi r3, r1, 0x8
    stw r0, 0x8(r1)
    subi r4, r4, 0x1
    bl fn_8024EEE8
    lwz r3, video_next_framebuffer
    li r4, 0x1
    bl fn_8024F194
    li r3, 0x0
    bl fn_8024F178
    bl video_show_frame
    lis r4, reset_button_track_copy@ha
    addi r3, r4, reset_button_track_copy@l
    bl fn_8023DCCC
    bl video_install_watchdog
    lis r5, 0x4
    lis r4, 0x1
    subi r3, r5, 0x4000
    bl video_reset_fifo_pointers
    lwz r3, video_render_mode
    lis r5, 0x60
    lwz r4, arena_heap
    bl render_setup_for_screen_size
    lwz r3, render_matrix_stack_buffer
    li r4, 0x40
    bl render_matrix_stack_setup
    lis r4, 0x1
    lwz r3, effect_system_buffer
    addi r4, r4, -0x8000
    bl effect_system_reset
    lwz r3, vertex_stream_buffer
    bl shape_set_output_buffer
    li r3, 0x1
    li r4, 0x3
    li r5, 0x1
    bl render_set_depth_test
    lfs f1, lbl_8034BED8
    lfs f2, lbl_8034BEB4
    bl view_set_aspect_scales
    lwz r3, texture_cache_records
    li r4, 0x400
    lwz r5, texture_slot_buffer
    li r6, 0x400
    bl render_texture_install_tables
    lfs f1, lbl_8034BEDC
    bl chunk_cpu_set_word_7ed8
    li r3, 0x1
    bl motion_set_unwrapped_blend
    bl model_draw_install_default_config
    li r3, 0x0
    li r4, 0x0
    li r5, 0x0
    bl render_set_clear_colour
    bl render_camera_clear_view_slot
    lwz r3, main_heap
    bl heap_check
    mr r31, r3
    cmpwi r31, -0x1
    bne L_801DCA60
    lis r4, game_boot_message@ha
    addi r3, r4, game_boot_message@l
    crclr 6
    bl debug_print_compiled_out
L_801DCA60:
    li r0, 0x0
    stw r31, boot_heap_check_result
    stw r0, lbl_80347554
    stw r0, lbl_80347558
    stw r0, lbl_80347688
    stw r0, lbl_80347680
    bl text_setup_console_font
    bl fade_discard_overlay_quads
    bl boot_hook_stub
    li r0, 0x1
    stb r0, video_unblank_pending
    bl deferred_setup_arena
    bl deferred_forget_model_lists_copy
    bl deferred_enable_sorting
    bl fade_wipe_clear_globals
    li r8, 0x0
    li r6, 0x0
    cmpwi r8, 0xb
    stw r6, main_mode
    bge L_801DCB08
    lis r4, main_mode_states@ha
    li r8, 0xa
    addi r5, r4, main_mode_states@l
    stw r6, 0x0(r5)
    slwi r4, r8, 2
    subfic r0, r8, 0xb
    stw r6, 0x4(r5)
    add r4, r5, r4
    stw r6, 0x8(r5)
    stw r6, 0xc(r5)
    stw r6, 0x10(r5)
    stw r6, 0x14(r5)
    stw r6, 0x18(r5)
    stw r6, 0x1c(r5)
    stw r6, 0x20(r5)
    stw r6, 0x24(r5)
    mtctr r0
    cmpwi r8, 0xb
    bge L_801DCB08
L_801DCAFC:
    stw r6, 0x0(r4)
    addi r4, r4, 0x4
    bdnz L_801DCAFC
L_801DCB08:
    bl title_front_reset_state_words
    li r3, 0x1
L_801DCB10:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}
