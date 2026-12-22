typedef signed short s16;

typedef struct BattleCupilModelNameInner {
    s16 type;
    s16 state;
} BattleCupilModelNameInner;

typedef struct BattleCupilModelNameOuter {
    unsigned char pad_00[0x24];
    BattleCupilModelNameInner *inner;
} BattleCupilModelNameOuter;

typedef struct BattleCupilModelNameRecord {
    unsigned char pad_00[0xB6];
    s16 model_number;
} BattleCupilModelNameRecord;

extern BattleCupilModelNameOuter *battle_piece_tasks[];
extern BattleCupilModelNameRecord *battle_members[];
extern char battle_cut_texture_prefixes[];
extern char battle_cupil_name;

extern int fn_8025CB24(char *destination, const char *format, ...);
extern void debug_error_screen_stub(const char *message, const char *detail,
                        const char *source, const char *fallback);

/*
 * Build the pet model file name "MA%03d.MLD" from Fina's weapon number
 * (record +0xB6, minus 22, valid 10..25, else 10) for the first active
 * party object; writes "" when none.
 */
void battle_cupil_model_name(char *name)
{
    char detail[0x100];
    char *strings = battle_cut_texture_prefixes;
    s16 selected = -1;
    int index;

    for (index = 0; index < 12; index++) {
        BattleCupilModelNameOuter *object = battle_piece_tasks[index];

        /* Active party object (type < 4). */
        if (object != 0 && object->inner->state == 2 &&
            object->inner->type < 4) {
            selected = index;
            break;
        }
    }

    if (selected != -1) {
        s16 source_model = battle_members[selected]->model_number;
        s16 model_index = source_model;
        model_index -= 22;

        if (model_index < 10 || model_index > 25) {
            model_index = 10;
            /* "Fina weapon number %d" (Shift-JIS). */
            fn_8025CB24(detail, strings + 0x160, source_model);
            /* "Pet number error:" / "press B on controller 3 to resume"; debug_error_screen_stub is an empty stub in retail. */
            debug_error_screen_stub(strings + 0x174, detail,
                        strings + 0x188, &battle_cupil_name);
        }

        /* "MA%03d.MLD". */
        fn_8025CB24(name, strings + 0x1A4, model_index);
    } else {
        fn_8025CB24(name, &battle_cupil_name);
    }
}
