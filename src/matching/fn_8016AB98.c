typedef float f32;
typedef unsigned int u32;

typedef struct SpriteGroupDrawSlot0UnkArg {
    void* list;
    f32 field04;
    f32 field08;
    u32 flags;
    u32 mode;
    f32 field14;
    f32 field18;
} SpriteGroupDrawSlot0UnkArg;

typedef struct SpriteGroupDrawSlot0UnkHolder {
    void* field00;
    void* field04;
} SpriteGroupDrawSlot0UnkHolder;

typedef struct SpriteGroupDrawSlot0UnkDraw {
    unsigned char pad00[0x20];
    void* field20;
} SpriteGroupDrawSlot0UnkDraw;

extern SpriteGroupDrawSlot0UnkHolder* resource_slot0;
extern const f32 lbl_8034ABAC;

extern void sprite_group_emit_to_ring_logo(void*, f32, f32, f32, f32, u32, u32, f32, f32, void*);

/*
 * Sky HUD item draw callback (record visible_00 == 0): as sprite_group_draw_slot1
 * but with the model of resource slot 0 (resource_slot0).
 */
void sprite_group_draw_slot0(SpriteGroupDrawSlot0UnkArg* arg) {
    /* lbl_8034ABAC is 1.0f despite the local's name. */
    f32 zero = lbl_8034ABAC;
    SpriteGroupDrawSlot0UnkDraw* draw = resource_slot0->field04;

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
