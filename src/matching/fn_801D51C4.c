typedef unsigned char u8;

typedef struct Fn801D51C4Nested {
    u8 pad_00[0x20];
    void *resource_20;
} Fn801D51C4Nested;

typedef struct Fn801D51C4Owner {
    u8 pad_00[4];
    Fn801D51C4Nested *nested_04;
} Fn801D51C4Owner;

extern const float lbl_8034BDC0;
extern Fn801D51C4Owner *field_menu_status_model;

extern void sprite_group_emit_to_ring_state2(void *arg0, void *arg1, void *arg2, void *arg3,
                        float value0, float value1, float value2,
                        float value3, float value4, float value5, float value6);

void sprite_group_emit_shared_textures(void *arg0, void *arg1, void *arg2,
                 float value0, float value1, float value2, float value3) {
    sprite_group_emit_to_ring_state2(arg0, arg1, arg2, field_menu_status_model->nested_04->resource_20,
                 lbl_8034BDC0, lbl_8034BDC0, value0, value1, value2, value3,
                 value0);
}
