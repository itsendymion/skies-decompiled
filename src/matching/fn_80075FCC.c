typedef signed short s16;
typedef unsigned int u32;

typedef struct {
    char pad_00[0x08];
    u32 flags_08;
    char pad_0C[0x0C];
} Record80075FCC;

typedef struct {
    char pad_00[0xDC];
    Record80075FCC *records_DC;
    char pad_E0[0x04];
    s16 index_E4;
} Inner80075FCC;

typedef struct {
    char pad_00[0x4C];
    Inner80075FCC *inner_4C;
} Middle80075FCC;

typedef struct {
    char pad_00[0x24];
    Middle80075FCC *middle_24;
} Root80075FCC;

/* Returns bit 19 of flags_08 of the current record
   (records_DC[index_E4], stride 0x18) of the task's state block. */
u32 battle_character_record_flag_80000(Root80075FCC *root) {
    Inner80075FCC *inner = root->middle_24->inner_4C;

    return (inner->records_DC[inner->index_E4].flags_08 >> 19) & 1;
}
