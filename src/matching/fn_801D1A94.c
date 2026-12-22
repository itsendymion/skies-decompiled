typedef unsigned int u32;
typedef float f32;

extern unsigned char deferred_field_lists[];
extern u32 lbl_80347270;
extern u32 deferred_field_list_count;
extern f32 lbl_8034BD74;
extern f32 deferred_model_color[];

extern void *memset(void *dest, int value, unsigned int size);

void deferred_forget_model_lists_copy(void)
{
    u32 count = 1;
    f32 *cursor;

    lbl_80347270 = 0;
    deferred_field_list_count = 0;
    memset(deferred_field_lists, 0, 0x100);

    cursor = deferred_model_color;
    while (count != 0) {
        *cursor++ = lbl_8034BD74;
        --count;
    }
    *cursor++ = lbl_8034BD74;
    cursor[0] = lbl_8034BD74;
    cursor[1] = lbl_8034BD74;
}
