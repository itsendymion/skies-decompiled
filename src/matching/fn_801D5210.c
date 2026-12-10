typedef unsigned int u32;
typedef float f32;
typedef unsigned char u8;

typedef struct Fn801D5210Holder {
    u8 pad_00[0x20];
    void *resource_20;
} Fn801D5210Holder;

typedef struct Fn801D5210Owner {
    u8 pad_00[4];
    Fn801D5210Holder *holder_04;
} Fn801D5210Owner;

extern const f32 lbl_8034BDC0;
extern Fn801D5210Owner *menu_sprite_model;

extern void sprite_group_emit_to_ring(void *arg0, u32 arg1, u32 arg2,
                         f32 value0, f32 value1, f32 value2,
                         f32 value3, f32 value4, f32 value5,
                         f32 value6, void *draw_arg);

void sprite_group_emit_menu(void *arg0, u32 arg1, u32 arg2,
                 f32 value0, f32 value1, f32 value2, f32 value3)
{
    sprite_group_emit_to_ring(arg0, arg1, arg2,
                lbl_8034BDC0, lbl_8034BDC0,
                value0, value1, value2, value3,
                value0,
                menu_sprite_model->holder_04->resource_20);
}
