typedef signed char s8;
typedef signed int s32;
typedef unsigned int u32;

typedef struct ShipRankPanelCacheWordsState {
    char pad0[0x24];
    s8 *field_24;
} ShipRankPanelCacheWordsState;

extern ShipRankPanelCacheWordsState *ship_rank_panel;

void ship_rank_panel_cache_words(u32 *arg0) {
    s32 start;
    s32 i;
    s32 dst_offset;

    *(u32 *)(ship_rank_panel->field_24 + 0xC8) = arg0[0];
    *(u32 *)(ship_rank_panel->field_24 + 0xCC) = arg0[1];
    *(u32 *)(ship_rank_panel->field_24 + 0xD0) = arg0[2];
    *(u32 *)(ship_rank_panel->field_24 + 0xD4) = arg0[3];
    *(u32 *)(ship_rank_panel->field_24 + 0xD8) = arg0[4];
    *(u32 *)(ship_rank_panel->field_24 + 0xDC) = arg0[5];
    *(u32 *)(ship_rank_panel->field_24 + 0xE0) = arg0[6];
    *(u32 *)(ship_rank_panel->field_24 + 0xE4) = arg0[7];

    start = ship_rank_panel->field_24[0x94];
    i = start;
    dst_offset = start * 4;
    for (; i < 8; dst_offset += 4, i++) {
        s8 *field_24 = ship_rank_panel->field_24;

        *(u32 *)(field_24 + 0xA8 + dst_offset) =
            *(u32 *)(field_24 + 0xC8 + ((i - start) * 4));
    }
}
