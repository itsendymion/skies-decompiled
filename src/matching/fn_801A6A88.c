typedef signed short s16;
typedef signed int s32;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    char pad_0C[0x10];
    f32 add_y;
    f32 sub_z;
} ListWindowDrawQuantityLabelCoords;

typedef struct {
    char pad_00[0x28];
    ListWindowDrawQuantityLabelCoords *coords;
} ListWindowDrawQuantityLabelNode;

typedef struct {
    char pad_000[4];
    s16 field_004;
    char pad_006[0x1F2];
    ListWindowDrawQuantityLabelNode *nodes[];
} ListWindowDrawQuantityLabelState;

typedef struct {
    char pad_00[0x24];
    ListWindowDrawQuantityLabelState *state;
} ListWindowDrawQuantityLabelObj;

extern f32 lbl_8034B7B0;
extern f32 lbl_8034B7B4;
__declspec(section ".sdata2") extern char shop_quantity_label_text[];
extern f32 lbl_8034B7BC;

extern f32 text_style_get_depth(void);
extern void text_colour_stack_push(void);
extern void text_style_set_colour(s32 arg0);
extern void text_style_set_depth(f32 arg0);
extern void text_queue_at_position(s32 arg0, s32 arg1, void *arg2);
extern void text_queue_number(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
extern void text_colour_stack_pop(s32 arg0);

/* Draws the "x quantity" label (Shift-JIS multiplication sign plus a
 * 2-wide number) beside list node arg1 of the item transaction menu.
 */
void list_window_draw_quantity_label(ListWindowDrawQuantityLabelObj *arg0, u32 arg1, f32 arg2) {
    f32 saved = text_style_get_depth();
    ListWindowDrawQuantityLabelCoords *coords;

    text_colour_stack_push();
    /* text colour */
    text_style_set_colour(0xFF2222F0);

    arg1 = (u16)arg1;
    /* panel record: +0 depth, +4 x, +8 y, +0x1C/+0x20 half extents
       (the x/y/z member names are historical) */
    coords = arg0->state->nodes[arg1]->coords;
    text_style_set_depth(lbl_8034B7B0 + coords->x);

    coords = arg0->state->nodes[arg1]->coords;
    text_queue_at_position(
        (s32)(lbl_8034B7B4 + (coords->y + coords->add_y)),
        (s32)(arg2 + (coords->z - coords->sub_z)),
        shop_quantity_label_text);

    coords = arg0->state->nodes[arg1]->coords;
    text_queue_number(
        (s32)(lbl_8034B7BC + (coords->y + coords->add_y)),
        (s32)(arg2 + (coords->z - coords->sub_z)),
        arg0->state->field_004,
        0xC002);

    text_colour_stack_pop(1);
    text_style_set_depth(saved);
}
