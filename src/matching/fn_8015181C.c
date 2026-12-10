extern void* memcpy(void* destination, const void* source, unsigned int length);

/* Restores the twelve-float working block (+0x04) from parameter bank 0 (+0x34). */
void ship_camera_restore_working_block(void* object) {
    unsigned char* bytes = object;
    memcpy(bytes + 4, bytes + 0x34, 0x30);
}
