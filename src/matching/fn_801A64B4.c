extern unsigned int card_menu_help_texts[];

/* Sets the save-menu help window text to message card_menu_help_texts[index]
 * (entry 0 is null) when the help window exists.
 */
void card_menu_set_help_text(void* object, unsigned char index) {
    void* state = *(void**)((unsigned char*)object + 0x24);
    void* entry = *(void**)((unsigned char*)state + 0x20C);

    if (entry != 0) {
        void* output = *(void**)((unsigned char*)entry + 0x28);
        *(unsigned int*)((unsigned char*)output + 0x4C) = card_menu_help_texts[index];
    }
}
