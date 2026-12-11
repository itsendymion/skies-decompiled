typedef unsigned char u8;

typedef struct SpriteGroupEmitSharedTexturesNested {
    u8 pad_00[0x20];
    void *resource_20;
} SpriteGroupEmitSharedTexturesNested;

typedef struct SpriteGroupEmitSharedTexturesOwner {
    u8 pad_00[4];
    SpriteGroupEmitSharedTexturesNested *nested_04;
} SpriteGroupEmitSharedTexturesOwner;

extern const float lbl_8034BDC0;
extern SpriteGroupEmitSharedTexturesOwner *field_menu_status_model;

extern void sprite_group_emit_to_ring_state2(void *arg0, void *arg1, void *arg2, void *arg3,
                        float value0, float value1, float value2,
                        float value3, float value4, float value5, float value6);

void sprite_group_emit_shared_textures(void *arg0, void *arg1, void *arg2,
                 float value0, float value1, float value2, float value3) {
    sprite_group_emit_to_ring_state2(arg0, arg1, arg2, field_menu_status_model->nested_04->resource_20,
                 lbl_8034BDC0, lbl_8034BDC0, value0, value1, value2, value3,
                 value0);
}
