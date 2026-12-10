extern unsigned char camera_view[];
extern unsigned char camera_saved_view[];
extern void words_copy_block(void* destination, const void* source, unsigned int length);

/* Save the 0x20-byte view record camera_view into camera_saved_view. */
void camera_save_view(void) {
    words_copy_block(camera_saved_view, camera_view, 0x20);
}
