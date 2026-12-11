typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct EventFlagsCountSetSaveMember {
    u8 level_00;
    u8 pad_01[0x5B];
} EventFlagsCountSetSaveMember;

typedef struct EventFlagsCountSetSaveData {
    u8 pad_000[0x0C];
    EventFlagsCountSetSaveMember members_00C[6];
    u8 pad_234[0xF9];
    u8 field_32D;
    u8 pad_32E[0x16];
    s16 field_344;
    s16 field_346;
    u8 pad_348[8];
    u32 field_350;
} EventFlagsCountSetSaveData;

typedef struct EventFlagsCountSetRuntime {
    u8 pad_0000[0x163C];
    s32 field_163C;
    u32 field_1640;
    s32 field_1644;
    u32 levels_1648[6];
    s32 rate_1660;
    u32 field_1664;
    u32 field_1668;
    u8 pad_166C[0x134];
    u32 word_17A0;
    u32 word_17A4;
} EventFlagsCountSetRuntime;

extern EventFlagsCountSetSaveData game_progress;
extern EventFlagsCountSetRuntime field_script_state;
extern u8 script_byte_variables[];
extern u32 event_flag_bits[];
extern const f32 lbl_8034C264; /* 100.0f */
extern const f32 lbl_8034C268; /* 119.0f */

/* Number of the 119 event flags 0x800..0x876 that are set. */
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

/* Copies save-file summary fields (counters, party levels, completion rate
 * of the 0x800 flag block, and two little-endian words from script_byte_variables)
 * into the runtime record. */
void event_flags_count_set(void)
{
    field_script_state.field_163C = game_progress.field_344;
    field_script_state.field_1640 = game_progress.field_350;
    field_script_state.field_1644 = game_progress.field_346;
    field_script_state.levels_1648[0] = game_progress.members_00C[0].level_00;
    field_script_state.levels_1648[1] = game_progress.members_00C[1].level_00;
    field_script_state.levels_1648[2] = game_progress.members_00C[2].level_00;
    field_script_state.levels_1648[3] = game_progress.members_00C[3].level_00;
    field_script_state.levels_1648[4] = game_progress.members_00C[4].level_00;
    field_script_state.levels_1648[5] = game_progress.members_00C[5].level_00;
    field_script_state.rate_1660 = (s32)(lbl_8034C264 * ((f32)count_flags() / lbl_8034C268));
    field_script_state.field_1664 = game_progress.field_32D;
    field_script_state.word_17A0 = script_byte_variables[0x4E];
    field_script_state.word_17A0 |= script_byte_variables[0x4F] << 8;
    field_script_state.word_17A0 |= script_byte_variables[0x50] << 16;
    field_script_state.word_17A0 |= script_byte_variables[0x51] << 24;
    field_script_state.word_17A4 = script_byte_variables[0x52];
    field_script_state.word_17A4 |= script_byte_variables[0x53] << 8;
    field_script_state.word_17A4 |= script_byte_variables[0x54] << 16;
    field_script_state.word_17A4 |= script_byte_variables[0x55] << 24;
    field_script_state.field_1668 = field_script_state.word_17A0;
}
