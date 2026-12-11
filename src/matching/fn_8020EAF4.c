typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct QuestLogLayoutLinesBlock {
    f32 x_00;
    f32 y_04;
    s32 state_08;
    void *payload_0C;
    s16 index_10;
    s16 threshold_12;
    s16 shown_14;
    s16 progress_16;
    s16 lines_18;
} QuestLogLayoutLinesBlock;

typedef struct QuestLogLayoutLinesColor {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} QuestLogLayoutLinesColor;

extern u32 event_flag_bits[];
extern s8 script_byte_variables[];
extern s16 quest_log_entries[];
extern char vyse_titles[];
extern const f32 lbl_8034C2B0;

extern s8 party_work_out_vyse_title(void);
extern QuestLogLayoutLinesColor *text_queue_at_position(s32 x, s16 y, const char *text);

static inline s32 bit_is_set(u32 bit)
{
    u32 flag;
    u32 mask;

    mask = 1 << (bit & 0x1F);
    flag = event_flag_bits[bit >> 5] & mask;
    flag = flag != 0;
    return flag;
}

void quest_log_layout_lines(QuestLogLayoutLinesBlock *block)
{
    QuestLogLayoutLinesColor *color;
    s16 *entry;
    s32 row;
    s32 i;
    s32 match;

    for (row = 0; row < 8; row++) {
        if (block->progress_16 >= block->threshold_12 && block->shown_14 == 0 && (event_flag_bits[3] & 0x04000000)) {
            color = text_queue_at_position((s32)(lbl_8034C2B0 + block->x_00), (s16)(row * 0x18 + 0x52), vyse_titles + party_work_out_vyse_title() * 0x22);
            color->r = 0xFF;
            color->g = 0x20;
            color->b = 0x10;
            color->a = 8;
            row++;
            block->shown_14 = 1;
            block->lines_18++;
        }
        if (block->lines_18 >= 8) {
            continue;
        }
        i = block->index_10;
        while (i < 0x11) {
            entry = &quest_log_entries[i * 0x14];
            match = 0;
            if (entry[0x10] >= block->threshold_12) {
                switch (entry[0x11]) {
                case 0:
                    match = 1;
                    break;
                case 1:
                    if (entry[0x13] != bit_is_set(entry[0x12])) {
                        match = 1;
                    }
                    break;
                case 2:
                    if (script_byte_variables[entry[0x12]] == entry[0x13]) {
                        match = 1;
                    }
                    break;
                }
            }
            i++;
            block->index_10 = i;
            block->threshold_12 = entry[0x24];
            if (match) {
                block->lines_18++;
                color = text_queue_at_position((s32)(lbl_8034C2B0 + block->x_00), (s16)(row * 0x18 + 0x52), (const char *)entry);
                color->r = 0xFF;
                color->g = 0x20;
                color->b = 0x10;
                color->a = 8;
                break;
            }
            row--;
            break;
        }
    }
    block->index_10 = 0;
    block->threshold_12 = quest_log_entries[0x10];
    block->shown_14 = 0;
    block->lines_18 = 0;
}
