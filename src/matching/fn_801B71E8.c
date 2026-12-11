typedef signed char s8;
typedef signed short s16;

typedef struct ShopPanelDrawIndexedVariantPair {
    void *first;
    void *second;
} ShopPanelDrawIndexedVariantPair;

extern s8 script_byte_variables[];
extern ShopPanelDrawIndexedVariantPair lbl_802EBFDC[];
extern char lbl_802B8F80[];

extern void text_queue_at_position(s16 x, s16 y, void *data);

void shop_panel_draw_indexed_variant(s16 x, s16 y, s16 index)
{
    switch (script_byte_variables[index + 0x64]) {
    case 1:
    case 2:
        text_queue_at_position(x, y, lbl_802EBFDC[index].first);
        break;
    case 3:
        text_queue_at_position(x, y, lbl_802EBFDC[index].second);
        break;
    default:
        text_queue_at_position(x, y, lbl_802B8F80);
        break;
    }
}
