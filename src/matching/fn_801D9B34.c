typedef signed int s32;
typedef unsigned char u8;

extern s32 scene_light_save_depth;
extern u8 scene_lights[];
extern u8 scene_light_set_stack[];
extern const char scene_light_restore_set_message[];

extern void debug_print_compiled_out(const char *format, ...);
extern void scene_light_give_record(void *record, s32 index, s32 active);
extern void words_copy_block(void *destination, const void *source, s32 length);

void scene_light_restore_set(void)
{
    s32 index;

    if (scene_light_save_depth == 0) {
        debug_print_compiled_out(scene_light_restore_set_message);
    }

    scene_light_save_depth--;
    for (index = 0; index < 12; index++) {
        if (*(s32 *)(scene_lights + index * 0x28) == 1) {
            scene_light_give_record(
                scene_light_set_stack + scene_light_save_depth * 0x1E0,
                index,
                1);
        }
    }

    words_copy_block(
        scene_lights,
        scene_light_set_stack + scene_light_save_depth * 0x1E0,
        0x1E0);
}
