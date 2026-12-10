extern unsigned char camera_view[];
extern unsigned char camera_saved_view[];
extern void words_copy_block(void* destination, const void* source, unsigned int length);

/* Restore the 0x20-byte view record camera_view from its saved copy. */
void camera_restore_view(void) {
    words_copy_block(camera_view, camera_saved_view, 0x20);
}
