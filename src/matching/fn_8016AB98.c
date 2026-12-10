typedef float f32;
typedef unsigned int u32;

typedef struct Unk8016AB98Arg {
    void* list;
    f32 field04;
    f32 field08;
    u32 flags;
    u32 mode;
    f32 field14;
    f32 field18;
} Unk8016AB98Arg;

typedef struct Unk8016AB98Holder {
    void* field00;
    void* field04;
} Unk8016AB98Holder;

typedef struct Unk8016AB98Draw {
    unsigned char pad00[0x20];
    void* field20;
} Unk8016AB98Draw;

extern Unk8016AB98Holder* resource_slot0;
extern const f32 lbl_8034ABAC;

extern void sprite_group_emit_to_ring_logo(void*, f32, f32, f32, f32, u32, u32, f32, f32, void*);

/*
 * Sky HUD item draw callback (record visible_00 == 0): as sprite_group_draw_slot1
 * but with the model of resource slot 0 (resource_slot0).
 */
void sprite_group_draw_slot0(Unk8016AB98Arg* arg) {
    /* lbl_8034ABAC is 1.0f despite the local's name. */
    f32 zero = lbl_8034ABAC;
    Unk8016AB98Draw* draw = resource_slot0->field04;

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
