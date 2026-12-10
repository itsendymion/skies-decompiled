typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct Fn80298FE4Desc {
    u32 header_00;
    u8 data_04[1];
} Fn80298FE4Desc;

typedef struct Fn80298FE4Sub {
    u8 pad_00[0x08];
    u32 count_08;
    Fn80298FE4Desc *desc_0C;
} Fn80298FE4Sub;

typedef struct Fn80298FE4Entry {
    u8 pad_00[0x08];
    Fn80298FE4Sub *sub_08;
} Fn80298FE4Entry;

typedef struct Fn80298FE4Table {
    Fn80298FE4Entry *entries_00;
} Fn80298FE4Table;

typedef struct Fn80298FE4State {
    u8 pad_00[0x44];
    Fn80298FE4Table *resource;
    u32 header;
    u32 count;
} Fn80298FE4State;

extern Fn80298FE4State render_state_current;

extern void render_texture_init_gx_object(void *data, s32 mode);

/* Select resource entry index: publish its descriptor header and count, then load its data. */
s32 render_texture_bind_current_list(s32 index)
{
    Fn80298FE4Sub *sub;
    Fn80298FE4Desc *desc;

    sub = render_state_current.resource->entries_00[index].sub_08;
    desc = sub->desc_0C;
    render_state_current.header = desc->header_00;
    render_state_current.count = sub->count_08;
    render_texture_init_gx_object(desc->data_04, 0);
    return 1;
}
