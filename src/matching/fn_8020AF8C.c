typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

extern u8 game_progress[];
extern u8 field_script_state[];
extern u8 script_byte_variables[];
extern u32 event_flag_bits[];
extern const char *statistics_message_formats[];
extern const char *statistics_kind100_format;
extern const f32 lbl_8034C264;
extern const f32 lbl_8034C268;
__declspec(section ".sdata2") extern const char script_cmd_grant_pickup_format[];

typedef struct ScriptStatisticsTextBuildBuffers {
    char first[17];
    char second[17];
    char third[22];
} ScriptStatisticsTextBuildBuffers;

extern char *arena_allocate_counted_list0(s32 heap, u32 size);
extern s32 fn_8025CB24(char *destination, const char *format, ...);
extern s32 fn_8025A1A4(f32 value);

static inline s32 count_flags(void)
{
    s32 i;
    s32 total = 0;
    u32 bit;
    u8 flags;

    for (i = 0; i < 0x77; i++) {
        bit = (u32)(i + 0x800);
        flags = (event_flag_bits[bit >> 5] & (1U << (bit & 31))) != 0;
        if ((s32)flags == 1) {
            total++;
        }
    }
    return total;
}

char *script_statistics_text_build(s32 kind)
{
    char *text;
    ScriptStatisticsTextBuildBuffers buffers;

    text = arena_allocate_counted_list0(1, 0x96);
    switch (kind) {
    case 0:
        fn_8025CB24(buffers.first, script_cmd_grant_pickup_format, *(s16 *)(game_progress + 0x344));
        fn_8025CB24(text, statistics_message_formats[0], buffers.first);
        break;
    case 1:
        fn_8025CB24(buffers.first, script_cmd_grant_pickup_format, *(s16 *)(game_progress + 0x344));
        fn_8025CB24(text, statistics_message_formats[1], buffers.first);
        break;
    case 2:
        fn_8025CB24(buffers.first, script_cmd_grant_pickup_format, *(u32 *)(game_progress + 0x350));
        fn_8025CB24(text, statistics_message_formats[2], buffers.first);
        break;
    case 3:
        fn_8025CB24(buffers.first, script_cmd_grant_pickup_format, *(s16 *)(game_progress + 0x346));
        fn_8025CB24(text, statistics_message_formats[3], buffers.first);
        break;
    case 4:
        fn_8025CB24(buffers.first, script_cmd_grant_pickup_format, *(s16 *)(game_progress + 0x346));
        fn_8025CB24(text, statistics_message_formats[4], buffers.first);
        break;
    case 5:
        fn_8025CB24(buffers.first, script_cmd_grant_pickup_format, game_progress[0xC]);
        fn_8025CB24(buffers.second, script_cmd_grant_pickup_format, game_progress[0x68]);
        fn_8025CB24(buffers.third, script_cmd_grant_pickup_format, game_progress[0xC4]);
        fn_8025CB24(text, statistics_message_formats[5], buffers.first, buffers.second, buffers.third);
        break;
    case 6:
        fn_8025CB24(buffers.first, script_cmd_grant_pickup_format, game_progress[0x120]);
        fn_8025CB24(buffers.second, script_cmd_grant_pickup_format, game_progress[0x17C]);
        fn_8025CB24(buffers.third, script_cmd_grant_pickup_format, game_progress[0x1D8]);
        fn_8025CB24(text, statistics_message_formats[6], buffers.first, buffers.second, buffers.third);
        break;
    case 7:
        fn_8025CB24(buffers.first, script_cmd_grant_pickup_format,
                    fn_8025A1A4(lbl_8034C264 * ((f32)count_flags() / lbl_8034C268)));
        fn_8025CB24(text, statistics_message_formats[7], buffers.first);
        break;
    case 8:
        fn_8025CB24(buffers.first, script_cmd_grant_pickup_format,
                    fn_8025A1A4(lbl_8034C264 * ((f32)count_flags() / lbl_8034C268)));
        fn_8025CB24(text, statistics_message_formats[8], buffers.first);
        break;
    case 9:
        fn_8025CB24(buffers.first, script_cmd_grant_pickup_format, *(u32 *)(field_script_state + 0x17A0));
        fn_8025CB24(buffers.second, script_cmd_grant_pickup_format, *(u32 *)(field_script_state + 0x17A4));
        fn_8025CB24(text, statistics_message_formats[9], buffers.first, buffers.second);
        break;
    case 10:
        fn_8025CB24(buffers.first, script_cmd_grant_pickup_format, *(s16 *)(game_progress + 0x344));
        fn_8025CB24(text, statistics_message_formats[10], buffers.first);
        break;
    case 100:
        fn_8025CB24(buffers.first, script_cmd_grant_pickup_format, *(s8 *)(script_byte_variables + 0x33));
        fn_8025CB24(text, statistics_kind100_format, buffers.first);
        break;
    }
    return text;
}
