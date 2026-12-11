typedef unsigned int u32;
typedef float f32;

typedef struct SpriteGroupEmitPartyWindowResource {
    unsigned char pad_00[0x20];
    void *resource_20;
} SpriteGroupEmitPartyWindowResource;

typedef struct SpriteGroupEmitPartyWindowOwner {
    unsigned char pad_00[4];
    SpriteGroupEmitPartyWindowResource *resource_04;
} SpriteGroupEmitPartyWindowOwner;

extern const f32 lbl_8034BDC0;
extern SpriteGroupEmitPartyWindowOwner *party_window_sprite_model;

extern void sprite_group_emit_to_ring_logo(void *arg0, u32 arg1, u32 arg2,
                        f32 value0, f32 value1, f32 value2, f32 value3,
                        f32 value4, f32 value5, f32 value6,
                        void *draw_arg);

void sprite_group_emit_party_window(void *arg0, u32 arg1, u32 arg2,
                 f32 value0, f32 value1, f32 value2, f32 value3) {
    sprite_group_emit_to_ring_logo(arg0, arg1, arg2,
                lbl_8034BDC0, lbl_8034BDC0,
                value0, value1, value2, value3, value0,
                party_window_sprite_model->resource_04->resource_20);
}
