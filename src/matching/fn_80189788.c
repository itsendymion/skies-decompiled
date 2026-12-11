typedef unsigned char u8;
typedef unsigned int u32;

typedef struct CommandListSetupOneEntryStateObject {
    float field_00;
    float field_04;
    u32 field_08;
    u32 field_0C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    void **field_20;
    float *field_24;
    u8 pad_28[0x1C];
    u32 field_44;
} CommandListSetupOneEntryStateObject;

extern const float lbl_8034B334;
extern const float lbl_8034B31C;
extern const float lbl_8034B320;
extern const float lbl_8034B340;
extern void *field_menu_sprites2;
extern void *sprite_file_find_group(void *owner, u32 size);
extern void menu_draw_state_allocate_layers(CommandListSetupOneEntryStateObject *object, u32 arg1, u32 arg2,
                        u32 arg3);

void command_list_setup_one_entry_state(void *unused, CommandListSetupOneEntryStateObject *object, float value)
{
    void *resource;

    object->field_00 = lbl_8034B334;
    object->field_04 = lbl_8034B31C;
    object->field_10 = lbl_8034B320;
    object->field_14 = value;
    object->field_18 = lbl_8034B320;
    object->field_1C = lbl_8034B31C;
    object->field_08 = 0;
    object->field_0C = 0;

    resource = sprite_file_find_group(field_menu_sprites2, 0x20);
    menu_draw_state_allocate_layers(object, 1, 0, 0);
    *object->field_20 = resource;
    object->field_24[0] = lbl_8034B31C;
    object->field_24[1] = lbl_8034B340;
    object->field_44 = 0;
    (void)unused;
}
