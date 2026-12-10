extern char lbl_802B4864[];
extern void debug_print_compiled_out(char* message, ...);

/*
 * Unused availability callback (lbl_802E9418 entry 3): prints "What is VM?"
 * twice through the no-op sink debug_print_compiled_out and reports "not available".
 */
int settings_vm_option_available_stub(void) {
    debug_print_compiled_out(lbl_802B4864);
    debug_print_compiled_out(lbl_802B4864);
    return 0;
}
