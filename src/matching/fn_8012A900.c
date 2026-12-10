typedef float f32;
typedef unsigned int u32;

typedef struct Fn8012A900Arg {
    void *list;
    f32 field04;
    f32 field08;
    u32 flags;
    u32 mode;
    f32 field14;
    f32 field18;
} Fn8012A900Arg;

typedef struct Fn8012A900Holder {
    void *field00;
    void *field04;
} Fn8012A900Holder;

typedef struct Fn8012A900Draw {
    unsigned char pad00[0x20];
    void *field20;
} Fn8012A900Draw;

extern Fn8012A900Holder *ship_hud_model6;
extern const f32 lbl_8034A3A8;

extern void sprite_group_emit_to_ring_logo(void *, f32, f32, f32, f32, u32, u32, f32, f32, void *);

void ship_draw_sprite_group_context_f8(Fn8012A900Arg *arg) {
    f32 zero = lbl_8034A3A8;
    Fn8012A900Draw *draw = ship_hud_model6->field04;

    sprite_group_emit_to_ring_logo(arg->list, zero, zero, arg->field04, arg->field08, arg->flags,
                arg->mode, arg->field14, arg->field18, draw->field20);
}
