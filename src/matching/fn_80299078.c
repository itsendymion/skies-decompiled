extern void render_texture_install_record_table(void *arg0, void *arg1, void *arg2);
extern void render_texture_install_slot_table(void *arg0, void *arg1);

void render_texture_install_tables(void *arg0, void *arg1, void *arg2, void *arg3) {
    render_texture_install_record_table(arg0, arg1, arg2);
    render_texture_install_slot_table(arg2, arg3);
}
