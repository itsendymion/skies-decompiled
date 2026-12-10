typedef unsigned long size_t;

extern unsigned char ship_file_loader[];
extern void *memset(void *dest, int value, size_t count);

/* Clears the 0x50-byte model-loader state. */
void ship_model_loader_clear_state(void) {
    memset(ship_file_loader, 0, 0x50);
}
