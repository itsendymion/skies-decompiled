typedef unsigned char u8;

extern int scene_light_save_depth;
extern u8 scene_light_set_stack[8][0x1E0];
extern u8 scene_lights[0x1E0];
extern const char lbl_802C44A8[];

extern void debug_print_compiled_out(const char* format, ...);
extern void words_copy_block(void* destination, const void* source, unsigned int length);

void scene_light_save_set(void)
{
    if (scene_light_save_depth == 8) {
        debug_print_compiled_out(lbl_802C44A8);
    }

    words_copy_block(scene_light_set_stack[scene_light_save_depth], scene_lights, 0x1E0);
    scene_light_save_depth++;
}
