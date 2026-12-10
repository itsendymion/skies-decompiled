extern int font_loader_state;

int font_is_loaded(void) {
    return font_loader_state >= 3;
}
