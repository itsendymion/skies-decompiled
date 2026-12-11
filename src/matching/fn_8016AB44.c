typedef float f32;
typedef unsigned int u32;

typedef struct SpriteGroupDrawSlot1UnkArg {
    void* list;
    f32 field04;
    f32 field08;
    u32 flags;
    u32 mode;
    f32 field14;
    f32 field18;
} SpriteGroupDrawSlot1UnkArg;

typedef struct SpriteGroupDrawSlot1UnkHolder {
    void* field00;
    void* field04;
} SpriteGroupDrawSlot1UnkHolder;

typedef struct SpriteGroupDrawSlot1UnkDraw {
    unsigned char pad00[0x20];
    void* field20;
} SpriteGroupDrawSlot1UnkDraw;

extern SpriteGroupDrawSlot1UnkHolder* resource_slot1;
extern const f32 lbl_8034ABAC;

extern void sprite_group_emit_to_ring_logo(void*, f32, f32, f32, f32, u32, u32, f32, f32, void*);

/*
 * Sky HUD item draw callback (record visible_00 == 1): emits the item
 * sprites through sprite_group_emit_to_ring_logo with the model of resource slot 1
 * (resource_slot1, loaded by resource_slot_load_model).
 */
void sprite_group_draw_slot1(SpriteGroupDrawSlot1UnkArg* arg) {
    /* lbl_8034ABAC is 1.0f despite the local's name. */
    f32 zero = lbl_8034ABAC;
    SpriteGroupDrawSlot1UnkDraw* draw = resource_slot1->field04;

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
