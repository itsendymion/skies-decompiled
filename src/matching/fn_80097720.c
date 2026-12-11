typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;

typedef struct EncounterSoundLoaderFileInfo {
    u8 pad_00[0x34];
    u32 length_34;
    u8 pad_38[4];
} EncounterSoundLoaderFileInfo;

typedef struct EncounterSoundLoaderRecord {
    u8 pad_00[0x40];
} EncounterSoundLoaderRecord;

extern u32 encounter_sound_load_phase;
extern s32 boss_bank_is_m0462;
extern u32 encounter_stv_size;
extern void *encounter_samp_size;
extern void *encounter_stv_block;
extern void *encounter_samp_block;
extern s32 boss_music_m0462_layout;
extern s32 battle_bank_is_boss;

extern void encounter_sound_load_start(void);
extern s32 fn_8023CD10(EncounterSoundLoaderFileInfo *file_info);
extern s32 fn_8023A8E0(EncounterSoundLoaderFileInfo *file_info);
extern void sound_track_load_and_wait(EncounterSoundLoaderRecord *record, void *buffer, u32 size);
extern s32 fn_8023A818(EncounterSoundLoaderRecord *record, EncounterSoundLoaderFileInfo *file_info);
extern void *arena_allocate_tracked(u32 size);
extern s32 fn_8023AB88(EncounterSoundLoaderFileInfo *file_info, void *buffer, u32 length, s32 offset,
                       void *callback, s32 priority);
extern s32 sound_bank_mode_get(void);
extern s32 party_is_healthy(void);
extern void music_queue_request_list(s32 first, s32 count, ...);
extern void sound_request_stop_by_id(s32 enabled);
extern void music_queue_request(s32 a, s32 b, s32 c);

/* The intro loader's private state: two DVD file infos and two resource
 * records, translation-unit-local in retail (one section base). */
static EncounterSoundLoaderFileInfo encounter_stv_file_info;
static EncounterSoundLoaderFileInfo lbl_80303284;
static EncounterSoundLoaderRecord lbl_803032C0;
static EncounterSoundLoaderRecord lbl_80303300;

/* Matching-only emission-order aid: the objects are laid out in address
 * order although this function touches the second file first; the selector
 * drops this helper's text. */
void *fn_80097720_state(s32 which)
{
    switch (which) {
    case 0:
        return &encounter_stv_file_info;
    case 1:
        return &lbl_80303284;
    case 2:
        return &lbl_803032C0;
    default:
        return &lbl_80303300;
    }
}

static inline void advance(void)
{
    encounter_sound_load_phase++;
    if (encounter_sound_load_phase > 6) {
        encounter_sound_load_phase = 6;
    }
}

s32 encounter_sound_loader(void)
{
    s32 done = 0;

    switch (encounter_sound_load_phase) {
    case 0:
        encounter_sound_load_start();
        advance();
        break;
    case 1:
        if (fn_8023CD10(&lbl_80303284) == 0) {
            fn_8023A8E0(&lbl_80303284);
            sound_track_load_and_wait(&lbl_80303300, encounter_samp_block, (u32)encounter_samp_size);
            advance();
        }
        break;
    case 2:
        fn_8023A818(&lbl_803032C0, &encounter_stv_file_info);
        encounter_stv_size = (encounter_stv_file_info.length_34 + 0x1F) & ~0x1F;
        encounter_stv_block = arena_allocate_tracked(encounter_stv_size);
        fn_8023AB88(&encounter_stv_file_info, encounter_stv_block, encounter_stv_size, 0, 0, 2);
        advance();
        break;
    case 3:
        if (fn_8023CD10(&encounter_stv_file_info) == 0) {
            fn_8023A8E0(&encounter_stv_file_info);
            advance();
            sound_track_load_and_wait(&lbl_803032C0, encounter_stv_block, encounter_stv_size);
            boss_music_m0462_layout = 0;
            if (sound_bank_mode_get() == 2 && battle_bank_is_boss == 1) {
                s32 kind = party_is_healthy();

                if (boss_bank_is_m0462 == 1) {
                    music_queue_request_list(0, 9, 4, 0xC, 4, 0, 4, 1, 4, 2, 4, 3, 4, 4, 4, 5, 4, 6, 4, 7);
                    boss_music_m0462_layout = 1;
                } else if (kind == 1) {
                    music_queue_request_list(0, 5, 4, 9, 4, 0, 4, 1, 4, 2, 4, 3);
                } else if (kind == 0) {
                    music_queue_request_list(0, 3, 4, 8, 4, 4, 4, 5);
                }
            } else {
                sound_request_stop_by_id(1);
                music_queue_request(0, 4, 0);
            }
        }
        break;
    case 4:
        advance();
        break;
    case 5:
        advance();
        break;
    case 6:
        done = 1;
        break;
    }
    return done;
}
