typedef signed char s8;
typedef signed short s16;

typedef struct ShopPanelDrawIndexedVariantPair {
    void *first;
    void *second;
} ShopPanelDrawIndexedVariantPair;

extern s8 script_byte_variables[];
extern ShopPanelDrawIndexedVariantPair indexed_variant_texts[];
extern char shop_panel_draw_indexed_variant_text[];

extern void text_queue_at_position(s16 x, s16 y, void *data);

void shop_panel_draw_indexed_variant(s16 x, s16 y, s16 index)
{
    switch (script_byte_variables[index + 0x64]) {
    case 1:
    case 2:
        text_queue_at_position(x, y, indexed_variant_texts[index].first);
        break;
    case 3:
        text_queue_at_position(x, y, indexed_variant_texts[index].second);
        break;
    default:
        text_queue_at_position(x, y, shop_panel_draw_indexed_variant_text);
        break;
    }
}
