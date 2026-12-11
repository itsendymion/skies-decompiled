typedef float f32;
typedef unsigned int u32;

typedef struct SpriteGroupDrawSlot2UnkArg {
    void* list;
    f32 field04;
    f32 field08;
    u32 flags;
    u32 mode;
    f32 field14;
    f32 field18;
} SpriteGroupDrawSlot2UnkArg;

typedef struct SpriteGroupDrawSlot2UnkHolder {
    void* field00;
    void* field04;
} SpriteGroupDrawSlot2UnkHolder;

typedef struct SpriteGroupDrawSlot2UnkDraw {
    unsigned char pad00[0x20];
    void* field20;
} SpriteGroupDrawSlot2UnkDraw;

extern SpriteGroupDrawSlot2UnkHolder* resource_slot2;
extern const f32 lbl_8034ABAC;

extern void sprite_group_emit_to_ring_logo(void*, f32, f32, f32, f32, u32, u32, f32, f32, void*);

void sprite_group_draw_slot2(SpriteGroupDrawSlot2UnkArg* arg) {
    f32 zero = lbl_8034ABAC;
    SpriteGroupDrawSlot2UnkDraw* draw = resource_slot2->field04;

    sprite_group_emit_to_ring_logo(
        arg->list,
        zero,
        zero,
        arg->field04,
        arg->field08,
        arg->flags,
        arg->mode,
        arg->field14,
        arg->field18,
        draw->field20);
}
