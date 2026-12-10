typedef float f32;
typedef unsigned int u32;

typedef struct Fn8022975CResource {
    char pad_00[0x20];
    void *field_20;
} Fn8022975CResource;

typedef struct Fn8022975CHolder {
    char pad_00[0x4];
    Fn8022975CResource *resource;
} Fn8022975CHolder;

typedef struct Fn8022975CRoot {
    char pad_00[0x35c];
    Fn8022975CHolder *holder;
} Fn8022975CRoot;

extern Fn8022975CRoot *lbl_8034784C;
extern const f32 lbl_8034C640;
extern const f32 lbl_8034C65C;

extern void sprite_group_emit_to_ring_logo(void *, f32, f32, f32, f32, u32, u32, f32, f32,
                        void *);

f32 title_submit_sprite(void *list, f32 first, f32 second, f32 third, f32 fourth,
                 u32 flags, u32 mode) {
    sprite_group_emit_to_ring_logo(list, lbl_8034C640, lbl_8034C640, first, second, flags, mode,
                third, fourth,
                lbl_8034784C->holder->resource->field_20);
    return lbl_8034C65C + first;
}
