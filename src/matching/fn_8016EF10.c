typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef float f32;

typedef struct PartyPanelDrawMemberEntry {
    u8 pad_00[0x0B];
    u8 field_0B;
    u8 pad_0C[0x01];
    s8 field_0D;
    s8 field_0E;
    u8 pad_0F[0x09];
    s16 field_18;
    s16 field_1A;
} PartyPanelDrawMemberEntry;

typedef struct PartyPanelDrawMemberChild {
    u8 pad_00[0x05];
    u8 index_05;
    u8 pad_06[0x02];
    PartyPanelDrawMemberEntry *entry_08;
    s8 value_0C;
    u8 pad_0D[0x03];
    s32 value_10;
    s32 value_14;
    s32 value_18;
    s32 value_1C;
} PartyPanelDrawMemberChild;

typedef struct PartyPanelDrawMemberPayload {
    char pad_00[0x2C];
    f32 x_2C;
    f32 y_30;
    char pad_34[0x40];
    f32 offset_74;
    char pad_78[0x44];
    PartyPanelDrawMemberChild *child_BC;
} PartyPanelDrawMemberPayload;

extern u8 game_progress[];
extern const f32 lbl_8034AD08;
__declspec(section ".sdata2") extern const char party_panel_draw_member_text1[];
__declspec(section ".sdata2") extern const char party_panel_draw_member_number_format1[];
__declspec(section ".sdata2") extern const char party_panel_draw_member_text2[];
__declspec(section ".sdata2") extern const char party_panel_draw_member_number_format2[];
__declspec(section ".sdata2") extern const char party_panel_draw_member_text3[];

/* Retail passes the record and its raw index byte (r3/r4 live into this call,
 * `lbz r4 / extsb r3, r4` at 0x8016EF38); text_style_get_depth never reads them.
 * Standing allowance. */
extern f32 text_style_get_depth(PartyPanelDrawMemberEntry *entry, u8 index);
extern void text_style_set_depth(f32 value);
extern void text_colour_stack_push(void);
extern void text_style_set_colour(s32 value);
extern void text_colour_stack_pop(s32 value);
extern void *text_queue_at_position(s16 x, s16 y, const void *text);
extern void *text_add_debug_line(s16 x, s16 y, const char *format, ...);

void party_panel_draw_member(PartyPanelDrawMemberPayload *arg0)
{
    PartyPanelDrawMemberChild *child = arg0->child_BC;
    PartyPanelDrawMemberEntry *entry;
    u8 index;
    s16 x;
    s16 y;
    f32 saved;

    index = child->index_05;
    entry = (PartyPanelDrawMemberEntry *)(game_progress + (s8)index * 0x5C);
    child->entry_08 = entry;
    child->value_0C = entry->field_0B;
    child->value_10 = entry->field_18;
    child->value_14 = entry->field_1A;
    child->value_18 = entry->field_0D;
    child->value_1C = entry->field_0E;

    x = (s16)arg0->x_2C;
    y = (s16)arg0->y_30;
    saved = text_style_get_depth(entry, index);
    text_colour_stack_push();
    text_style_set_colour(0xFF201008);
    text_style_set_depth(lbl_8034AD08 + arg0->offset_74);

    text_queue_at_position((s16)(x + 0x56), (s16)(y + 6), child->entry_08);
    text_queue_at_position((s16)(x + 0xE0), (s16)(y + 6), party_panel_draw_member_text1);
    text_add_debug_line((s16)(x + 0xF8), (s16)(y + 6), party_panel_draw_member_number_format1, child->value_0C);
    text_queue_at_position((s16)(x + 0x56), (s16)(y + 0x1E), party_panel_draw_member_text2);
    text_add_debug_line((s16)(x + 0x6E), (s16)(y + 0x1E), party_panel_draw_member_number_format2, child->value_10);
    text_add_debug_line((s16)(x + 0xAC), (s16)(y + 0x1E), party_panel_draw_member_number_format2, child->value_14);
    text_queue_at_position((s16)(x + 0xE0), (s16)(y + 0x1E), party_panel_draw_member_text3);
    text_add_debug_line((s16)(x + 0xF8), (s16)(y + 0x1E), party_panel_draw_member_number_format1, child->value_18);
    text_add_debug_line((s16)(x + 0x11C), (s16)(y + 0x1E), party_panel_draw_member_number_format1, child->value_1C);

    text_colour_stack_pop(1);
    text_style_set_depth(saved);
}
