typedef float f32;
typedef unsigned int u32;

typedef struct ShipDrawSpriteGroupContextF8Arg {
    void *list;
    f32 field04;
    f32 field08;
    u32 flags;
    u32 mode;
    f32 field14;
    f32 field18;
} ShipDrawSpriteGroupContextF8Arg;

typedef struct ShipDrawSpriteGroupContextF8Holder {
    void *field00;
    void *field04;
} ShipDrawSpriteGroupContextF8Holder;

typedef struct ShipDrawSpriteGroupContextF8Draw {
    unsigned char pad00[0x20];
    void *field20;
} ShipDrawSpriteGroupContextF8Draw;

extern ShipDrawSpriteGroupContextF8Holder *ship_hud_model6;
extern const f32 lbl_8034A3A8;

extern void sprite_group_emit_to_ring_logo(void *, f32, f32, f32, f32, u32, u32, f32, f32, void *);

void ship_draw_sprite_group_context_f8(ShipDrawSpriteGroupContextF8Arg *arg) {
    f32 zero = lbl_8034A3A8;
    ShipDrawSpriteGroupContextF8Draw *draw = ship_hud_model6->field04;

    sprite_group_emit_to_ring_logo(arg->list, zero, zero, arg->field04, arg->field08, arg->flags,
                arg->mode, arg->field14, arg->field18, draw->field20);
}
