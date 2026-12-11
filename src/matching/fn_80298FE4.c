typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct RenderTextureBindCurrentListDesc {
    u32 header_00;
    u8 data_04[1];
} RenderTextureBindCurrentListDesc;

typedef struct RenderTextureBindCurrentListSub {
    u8 pad_00[0x08];
    u32 count_08;
    RenderTextureBindCurrentListDesc *desc_0C;
} RenderTextureBindCurrentListSub;

typedef struct RenderTextureBindCurrentListEntry {
    u8 pad_00[0x08];
    RenderTextureBindCurrentListSub *sub_08;
} RenderTextureBindCurrentListEntry;

typedef struct RenderTextureBindCurrentListTable {
    RenderTextureBindCurrentListEntry *entries_00;
} RenderTextureBindCurrentListTable;

typedef struct RenderTextureBindCurrentListState {
    u8 pad_00[0x44];
    RenderTextureBindCurrentListTable *resource;
    u32 header;
    u32 count;
} RenderTextureBindCurrentListState;

extern RenderTextureBindCurrentListState render_state_current;

extern void render_texture_init_gx_object(void *data, s32 mode);

/* Select resource entry index: publish its descriptor header and count, then load its data. */
s32 render_texture_bind_current_list(s32 index)
{
    RenderTextureBindCurrentListSub *sub;
    RenderTextureBindCurrentListDesc *desc;

    sub = render_state_current.resource->entries_00[index].sub_08;
    desc = sub->desc_0C;
    render_state_current.header = desc->header_00;
    render_state_current.count = sub->count_08;
    render_texture_init_gx_object(desc->data_04, 0);
    return 1;
}
