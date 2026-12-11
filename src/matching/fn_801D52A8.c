typedef struct SpriteGroupEmitMenuFourthResource {
    unsigned char pad_00[0x20];
    void *resource_20;
} SpriteGroupEmitMenuFourthResource;

typedef struct SpriteGroupEmitMenuFourthOwner {
    unsigned char pad_00[4];
    SpriteGroupEmitMenuFourthResource *resource_04;
} SpriteGroupEmitMenuFourthOwner;

extern const float lbl_8034BDC0;
extern SpriteGroupEmitMenuFourthOwner *menu_sprite_model;

extern void sprite_group_emit_to_ring_state2(void *arg0, void *arg1, void *arg2, void *arg3,
                        float value0, float value1, float value2, float value3,
                        float value4, float value5, float value6);

void sprite_group_emit_menu_fourth(void *arg0, void *arg1, void *arg2,
                 float value0, float value1, float value2, float value3) {
    sprite_group_emit_to_ring_state2(arg0, arg1, arg2,
                menu_sprite_model->resource_04->resource_20,
                lbl_8034BDC0, lbl_8034BDC0, value0, value1, value2, value3,
                value0);
}
