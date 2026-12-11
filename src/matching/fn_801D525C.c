typedef unsigned char u8;

typedef struct SpriteGroupEmitMenuSecondInner {
    u8 pad_00[0x20];
    void *value_20;
} SpriteGroupEmitMenuSecondInner;

typedef struct SpriteGroupEmitMenuSecondOwner {
    u8 pad_00[4];
    SpriteGroupEmitMenuSecondInner *inner_04;
} SpriteGroupEmitMenuSecondOwner;

extern const float lbl_8034BDC0;
extern SpriteGroupEmitMenuSecondOwner *menu_sprite_model;

extern void sprite_group_emit_to_ring_state(void *arg0, void *arg1, void *arg2, void *arg3,
                        float value0, float value1, float value2,
                        float value3, float value4, float value5,
                        float value6);

void sprite_group_emit_menu_second(void *arg0, void *arg1, void *arg2, void *arg3,
                 float value0, float value1, float value2, float value3) {
    sprite_group_emit_to_ring_state(arg0, arg1, arg2, menu_sprite_model->inner_04->value_20,
                 lbl_8034BDC0, lbl_8034BDC0, value0, value1, value2, value3,
                 value0);
}
