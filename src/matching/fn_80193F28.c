extern char lbl_802B4850[];
extern void debug_print_compiled_out(const char* format, ...);

/*
 * Stubbed VM-exploration counter: prints "Nothing VM Tanken." through the
 * empty debug print and returns 0 (shown in sequence_panel_draw_item_page's footer).
 */
int vm_exploration_count_stub(void) {
    debug_print_compiled_out(lbl_802B4850);
    return 0;
}
