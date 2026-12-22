extern char settings_vm_option_available_stub_message[];
extern void debug_print_compiled_out(char* message, ...);

/*
 * Unused availability callback (settings_option_available entry 3): prints "What is VM?"
 * twice through the no-op sink debug_print_compiled_out and reports "not available".
 */
int settings_vm_option_available_stub(void) {
    debug_print_compiled_out(settings_vm_option_available_stub_message);
    debug_print_compiled_out(settings_vm_option_available_stub_message);
    return 0;
}
