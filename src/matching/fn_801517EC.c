extern void* memcpy(void* destination, const void* source, unsigned int length);

/* Saves the twelve-float working block (+0x04) into parameter bank 0 (+0x34). */
void ship_camera_save_working_block(void* object) {
    unsigned char* bytes = object;
    memcpy(bytes + 0x34, bytes + 4, 0x30);
}
