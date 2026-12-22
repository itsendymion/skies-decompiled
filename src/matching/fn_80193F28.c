extern char vm_exploration_count_stub_message[];
extern void debug_print_compiled_out(const char* format, ...);

/*
 * Stubbed VM-exploration counter: prints "Nothing VM Tanken." through the
 * empty debug print and returns 0 (shown in sequence_panel_draw_item_page's footer).
 */
int vm_exploration_count_stub(void) {
    debug_print_compiled_out(vm_exploration_count_stub_message);
    return 0;
}
