typedef float f32;
typedef unsigned int u32;

typedef struct ShipDrawSpriteGroupContextF0Arg {
    void *list;
    f32 field04;
    f32 field08;
    u32 flags;
    u32 mode;
    f32 field14;
    f32 field18;
} ShipDrawSpriteGroupContextF0Arg;

typedef struct ShipDrawSpriteGroupContextF0Holder {
    void *field00;
    void *field04;
} ShipDrawSpriteGroupContextF0Holder;

typedef struct ShipDrawSpriteGroupContextF0Draw {
    unsigned char pad00[0x20];
    void *field20;
} ShipDrawSpriteGroupContextF0Draw;

extern ShipDrawSpriteGroupContextF0Holder *ship_hud_model4;
extern const f32 lbl_8034A3A8;

extern void sprite_group_emit_to_ring_logo(void *, f32, f32, f32, f32, u32, u32, f32, f32, void *);

void ship_draw_sprite_group_context_f0(ShipDrawSpriteGroupContextF0Arg *arg) {
    f32 zero = lbl_8034A3A8; /* 1.0f: both scales */
    ShipDrawSpriteGroupContextF0Draw *draw = ship_hud_model4->field04;

    sprite_group_emit_to_ring_logo(arg->list, zero, zero, arg->field04, arg->field08, arg->flags,
                arg->mode, arg->field14, arg->field18, draw->field20);
}
