typedef unsigned char u8;
typedef unsigned int u32;
typedef signed char s8;
typedef signed int s32;

typedef struct EncounterSoundLoadStartFileInfo {
    u8 pad_00[0x34];
    u32 length_34;
    u8 pad_38[4];
} EncounterSoundLoadStartFileInfo;

typedef struct EncounterSoundLoadStartRecord {
    u8 pad_00[0x40];
} EncounterSoundLoadStartRecord;

extern s32 boss_bank_is_m0462;
extern u32 encounter_samp_size;
extern void *encounter_stv_block;
extern void *encounter_samp_block;
extern u32 encounter_sound_bank;
extern s32 battle_bank_is_boss;

extern u8 field_pick_battle_bank(void);
extern void fn_8025CB24(char *buffer, const char *format, ...);
extern s32 fn_8023A818(char *path, EncounterSoundLoadStartFileInfo *file_info);
extern void battle_stv_random_family_name(EncounterSoundLoadStartRecord *record);
extern void *arena_allocate_tracked(u32 size);
extern s32 fn_8023AB88(EncounterSoundLoadStartFileInfo *file_info, void *buffer, u32 length, s32 offset,
                       void *callback, s32 priority);

/* The intro loader's private state (owned by the encounter_sound_loader unit);
 * addressing it from one section base needs the objects to be
 * translation-unit-local here as in retail. */
static EncounterSoundLoadStartFileInfo encounter_stv_file_info;
static EncounterSoundLoadStartFileInfo lbl_80303284;
static EncounterSoundLoadStartRecord lbl_803032C0;
static char lbl_80303300[0x40];

/* Matching-only emission-order aid: the objects are laid out in address
 * order although this function touches the path buffer first; the selector
 * drops this helper's text. */
void *fn_80097A1C_state(s32 which)
{
    switch (which) {
    case 0:
        return &encounter_stv_file_info;
    case 1:
        return &lbl_80303284;
    case 2:
        return &lbl_803032C0;
    default:
        return lbl_80303300;
    }
}

static inline void fn_80097a1c_body(void)
{
    u32 kind;

    kind = (s8)field_pick_battle_bank();
    encounter_sound_bank = kind;
    if (kind == 0x3C || kind == 0x3E) {
        battle_bank_is_boss = 1;
        if (kind == 0x3E) {
            boss_bank_is_m0462 = 1;
        } else {
            boss_bank_is_m0462 = 0;
        }
    } else {
        battle_bank_is_boss = 0;
    }
    fn_8025CB24(lbl_80303300, "/sound/m04%02d.samp", kind);
    fn_8023A818(lbl_80303300, &lbl_80303284);
    battle_stv_random_family_name(&lbl_803032C0);
    encounter_stv_block = 0;
    encounter_samp_block = 0;
    encounter_samp_size = (lbl_80303284.length_34 + 0x1F) & ~0x1F;
    encounter_samp_block = arena_allocate_tracked(encounter_samp_size);
    fn_8023AB88(&lbl_80303284, encounter_samp_block, encounter_samp_size, 0, 0, 2);
}

void encounter_sound_load_start(void)
{
    fn_80097a1c_body();
}
