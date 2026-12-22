typedef signed short s16;

typedef struct BattleCupilModelIndexRecord {
    unsigned char pad_00[0xB6];
    s16 model_index;
} BattleCupilModelIndexRecord;

extern BattleCupilModelIndexRecord *battle_members[];
extern char battle_cut_texture_prefixes[];
extern char battle_cupil_name;

extern int fn_8025CB24(char *destination, const char *format, ...);
extern void debug_error_screen_stub(const char *message, const char *detail,
                       const char *source, const char *fallback);

int battle_cupil_model_index(s16 object_index)
{
    char detail[0x100];
    char *strings = battle_cut_texture_prefixes;
    s16 source_model = battle_members[object_index]->model_index;
    int model_index;

    model_index = source_model - 22;

    if ((s16)model_index < 10 || (s16)model_index > 25) {
        model_index = 10;
        fn_8025CB24(detail, strings + 0x160, source_model);
        debug_error_screen_stub(strings + 0x174, detail,
                    strings + 0x188, &battle_cupil_name);
    }

    return model_index;
}
