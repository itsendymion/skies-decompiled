extern unsigned char *ship_command_wheel;
extern void *ship_hud_sprites2;

void *sprite_file_find_group(void *arg0, int arg1);

/* Sets the wheel's entry-6 variant byte and points resource slot 6 at
 * resource 0x8C (byte 0) or 0x8D. */
void ship_command_wheel_set_entry6_variant(int arg0) {
    unsigned char *inner = *(unsigned char **)(ship_command_wheel + 0x24);
    void *resource;

    inner[4] = arg0;
    if ((signed char)(*(unsigned char **)(ship_command_wheel + 0x24))[4] == 0) {
        resource = sprite_file_find_group(ship_hud_sprites2, 0x8c);
    } else {
        resource = sprite_file_find_group(ship_hud_sprites2, 0x8d);
    }
    /* resources[6]; the previous pointer is not released. */
    *(void **)(*(unsigned char **)(ship_command_wheel + 0x28) + 0x18) = resource;
}
