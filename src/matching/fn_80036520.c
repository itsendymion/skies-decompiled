typedef unsigned char u8;

extern void battle_resource_id_format_name(int arg0, void* arg1);
extern void battle_resource_directory_prefix(void* arg0, void* arg1);
extern void battle_model_reference_fill(void* arg0, void* arg1, int arg2, int arg3, int arg4);

/* Loads the model with numeric ID arg0 into the caller's output record
   arg1: formats "E%02d%03d%02d.MLD"/"M%c%03d.MLD", picks "/BCHARA/" or
   "/BEFF/" and resolves it through battle_model_reference_fill. Always returns 1. */
int battle_model_reference_load_by_id(int arg0, int arg1) {
    u8 stack_28[0x20];
    u8 stack_08[0x20];

    /* Retail no-op. */
    if (arg0 == 0) {
        arg0 = 0;
    }

    /* File name; ID 9999999 returns 0 and leaves stack_28 unwritten. */
    battle_resource_id_format_name(arg0, stack_28);
    /* Directory chosen from the name. */
    battle_resource_directory_prefix(stack_08, stack_28);
    battle_model_reference_fill(stack_08, stack_28, arg1, 0, 1);
    return 1;
}
