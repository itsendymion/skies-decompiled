extern void field_data_register(int mode, void* first, void* second, void* third);

/*
 * Register a mode-1 lookup node (field_data_register). Retail leaves the new node in r3;
 * this void wrapper drops it.
 */
void field_data_register_mode1(void* first, void* second, void* third) {
    field_data_register(1, first, second, third);
}
