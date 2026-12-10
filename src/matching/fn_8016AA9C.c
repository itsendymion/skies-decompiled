typedef float f32;
typedef unsigned int u32;

typedef struct Unk8016AA9CArg {
    void* list;
    f32 field04;
    f32 field08;
    u32 flags;
    u32 mode;
    f32 field14;
    f32 field18;
} Unk8016AA9CArg;

typedef struct Unk8016AA9CHolder {
    void* field00;
    void* field04;
} Unk8016AA9CHolder;

typedef struct Unk8016AA9CDraw {
    unsigned char pad00[0x20];
    void* field20;
} Unk8016AA9CDraw;

extern Unk8016AA9CHolder* resource_slot3;
extern const f32 lbl_8034ABAC;

extern void sprite_group_emit_to_ring_logo(void*, f32, f32, f32, f32, u32, u32, f32, f32, void*);

void sprite_group_draw_slot3(Unk8016AA9CArg* arg) {
    f32 zero = lbl_8034ABAC;
    Unk8016AA9CDraw* draw = resource_slot3->field04;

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
