extern unsigned int lbl_802B6810[];

/* Sets the save-menu help window text to message lbl_802B6810[index]
 * (entry 0 is null) when the help window exists.
 */
void card_menu_set_help_text(void* object, unsigned char index) {
    void* state = *(void**)((unsigned char*)object + 0x24);
    void* entry = *(void**)((unsigned char*)state + 0x20C);

    if (entry != 0) {
        void* output = *(void**)((unsigned char*)entry + 0x28);
        *(unsigned int*)((unsigned char*)output + 0x4C) = lbl_802B6810[index];
    }
}
