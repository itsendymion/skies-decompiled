typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct Fn801F2ED4Record {
    u8 pad_00[0x2C];
    u8 learned_2C[8];
    s8 grades_34[6];
    u8 pad_3A[0x0A];
    s32 values_44[6];
} Fn801F2ED4Record;

typedef struct Fn801F2ED4Grades {
    s16 thresholds_00[6][6];
} Fn801F2ED4Grades;

typedef struct Fn801F2ED4Table {
    u8 pad_00[0x948];
    Fn801F2ED4Grades grades_948[6];
    s8 pairs_AF8[0x24][2];
} Fn801F2ED4Table;

typedef struct Fn801F2ED4State {
    u8 pad_00[0x60];
    s32 remaining_60[6];
} Fn801F2ED4State;

extern u8 game_progress[];
extern u8 party_derived_stats[];
extern Fn801F2ED4Table *growth_tables;

void party_member_set_magic_experience(s32 member, s32 index, s32 value)
{
    s16 *thresholds;
    Fn801F2ED4Grades *grades;
    s32 k;
    s32 old;
    s32 n;
    s8 *pairs;
    s8 bit;
    s8 first;
    s8 second;
    Fn801F2ED4State *state;
    Fn801F2ED4Record *record;
    Fn801F2ED4Table *table;

    record = (Fn801F2ED4Record *)(game_progress + member * 0x5C);
    state = (Fn801F2ED4State *)(party_derived_stats + member * 0x78);
    table = growth_tables;
    old = record->values_44[index];
    if (value > 9999) {
        value = 9999;
    }
    record->values_44[index] = value;
    record->grades_34[index] = 6;
    grades = &table->grades_948[member];
    thresholds = grades->thresholds_00[index];
    for (k = 0; k < 7; k++) {
        if (thresholds[k] > value) {
            record->grades_34[index] = k;
            state->remaining_60[index] = thresholds[k] - value;
            break;
        }
        if (thresholds[k] > old) {
            pairs = table->pairs_AF8[0];
            n = 0;
            do {
                first = pairs[0];
                second = pairs[1];
                pairs += 2;
                if (first == index && second == k + 1) {
                    bit = n;
                    record->learned_2C[bit / 8] |= 1 << (bit % 8);
                    break;
                }
                n++;
            } while (n < 0x24);
        }
    }
    if (record->grades_34[index] == 6) {
        state->remaining_60[index] = 0;
    }
}
