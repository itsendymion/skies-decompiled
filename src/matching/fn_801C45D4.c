typedef signed int s32;
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef float f32;
typedef struct Source {
    u32 texture;
    f32 u0,v0,u1,v1;
} Source;
typedef struct Model {
    u32 source;
    f32 x0,y0,x1,y1;
    u32 color;
    u8 rest[0x1c];
} Model;
typedef struct List {
    Source *sources;
    Model *models;
    u32 count;
} List;
typedef struct Texture {
    u8 pad[0xc];
    void **data;
} Texture;
typedef struct TextureEntry {
    u32 unknown[2];
    Texture *texture;
} TextureEntry;
typedef struct Resource {
    TextureEntry *entries;
} Resource;
typedef struct Context {
    u32 a,b,flags;
    u8 unknown[0x10];
    u32 mode,operation,other;
} Context;
extern u8 menu_sprite_output[];
extern const f32 lbl_8034BBD4;
extern void draw_context_init_default(Context *),draw_context_push(Context *);
extern void draw_context_pop(int),draw_context_reapply_full(void);
extern void render_texture_select_list(Resource *),render_texture_bind_by_key(void *);
extern void packed_colour_scale_bytes(u32,u8 *,f32,f32);
extern void menu_sprite_quad_fill(void *,Source *,Model *,u32,f32,f32,f32);
extern void primitive_textured_strip_2d(void *,u32,u32);
/*
 * Draws every model of a sprite list at (x, y, z + 0.05 * i) with colours
 * scaled by rgb/alpha; returns the list count (0 for a null list).
 * Flags 2/4 push a temporary render state; flag 1 goes to the vertex submit.
 */
s32 menu_sprites_draw_list_state(List *list, Resource *resource, u16 flags, f32 x, f32 y, f32 z, f32 rgb, f32 alpha) {
    Context context;
    u8 bytes[4];
    u32 original;
    int blend;
    int i;
    void *output;
    Source *source;
    Model *model;
    if(list!=0) {
    blend=flags&6;
    if(blend) {
    draw_context_init_default(&context);
    /* Flag 4 sets bit 0 of the render-state flags; flag 2 selects mode 8/op 10. */
    context.flags|=(flags>>2)&1;
    if(flags&2){context.mode=8;context.operation=10;}
    draw_context_push(&context);
    }
    render_texture_select_list(resource);
    output=menu_sprite_output;
    for(i=0;(u32)i<list->count;i++) {
    model=&list->models[i];
    source=&list->sources[model->source];
    original=model->color;
    packed_colour_scale_bytes(original,bytes,rgb,alpha);
    menu_sprite_quad_fill(output,source,model,((u32)bytes[0]<<24)+((u32)bytes[1]<<16)+((u32)bytes[2]<<8)+bytes[3],x,y,lbl_8034BBD4*(f32)i+z);
    render_texture_bind_by_key(*resource->entries[source->texture].texture->data);
    primitive_textured_strip_2d(output,4,flags&1);
    model->color=original;
    }
    if(blend){draw_context_pop(0);draw_context_reapply_full();}
    return list->count;
    }
    return (s32)list;
}
