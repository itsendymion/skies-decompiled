typedef float f32;
typedef unsigned int u32;

typedef struct TitleSubmitSpriteResource {
    char pad_00[0x20];
    void *field_20;
} TitleSubmitSpriteResource;

typedef struct TitleSubmitSpriteHolder {
    char pad_00[0x4];
    TitleSubmitSpriteResource *resource;
} TitleSubmitSpriteHolder;

typedef struct TitleSubmitSpriteRoot {
    char pad_00[0x35c];
    TitleSubmitSpriteHolder *holder;
} TitleSubmitSpriteRoot;

extern TitleSubmitSpriteRoot *title_screen_root;
extern const f32 lbl_8034C640;
extern const f32 lbl_8034C65C;

extern void sprite_group_emit_to_ring_logo(void *, f32, f32, f32, f32, u32, u32, f32, f32,
                        void *);

f32 title_submit_sprite(void *list, f32 first, f32 second, f32 third, f32 fourth,
                 u32 flags, u32 mode) {
    sprite_group_emit_to_ring_logo(list, lbl_8034C640, lbl_8034C640, first, second, flags, mode,
                third, fourth,
                title_screen_root->holder->resource->field_20);
    return lbl_8034C65C + first;
}
