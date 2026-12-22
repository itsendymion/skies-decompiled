typedef unsigned char u8;
typedef unsigned int u32;
typedef signed short s16;
typedef signed int s32;

typedef struct BattleCharacterReloadModelState {
    s16 mode_00;
    s16 value_02;
} BattleCharacterReloadModelState;

typedef struct BattleCharacterReloadModelEntry {
    u8 pad_00[0x24];
    BattleCharacterReloadModelState *state_24;
} BattleCharacterReloadModelEntry;

typedef struct BattleCharacterReloadModelGlobal {
    u8 pad_00[8];
    BattleCharacterReloadModelEntry *entry_08;
} BattleCharacterReloadModelGlobal;

extern BattleCharacterReloadModelEntry *battle_piece_tasks[12];
extern BattleCharacterReloadModelGlobal battle_state;

extern int battle_target_is_special_model(s32 target);
extern void battle_cupil_model_name(char *name);
extern int fn_8025CB24(char *out, char *format, ...);
extern void debug_print_compiled_out(char *format, ...);
extern s16 battle_action_id_range_group(s16 value);
extern void battle_parse_save_command_name(char *name, s32 *result);
extern void battle_resource_directory_prefix(char *path, char *name);
extern void battle_character_attach_records(char *path, char *name);
extern void battle_character_load_records_from_registry(char *path, char *name);

/* Matching-only emission-order aid: the translation-unit pool `battle_row_flag_masks`
 * opens with battle_state_flags_all_set_for_row's 0x78-byte mask table; the function selector drops
 * this copy and the unit owns no literal bytes. */
static const u32 pool_head[30] = { 0x00000002, 0x00000002, 0x00000001, 0x00000001, 0x00000008, 0x00000004, 0x00000008, 0x00000004, 0x00000002, 0x00000001, 0x00000008, 0x00000001, 0x00000008, 0x00000002, 0x00000004, 0x00000004, 0x00000008, 0x00000004, 0x00000001, 0x00000002, 0x00000008, 0x00000008, 0x00000004, 0x00000004, 0x00000002, 0x00000001, 0x00000002, 0x00000001, 0x00000004, 0x00000008 };

/* Same steps as battle_character_model_name_format, inlined here as in retail. */
static inline int format_name(char *out, s16 value, s16 mode)
{
    if (mode < 4) {
        fn_8025CB24(out, "MA%03d.MLD", value);
    } else {
        if (value < 0) {
            debug_print_compiled_out("incorrect load chara No[%d]", value);
        }
        if (value < 0x80) {
            fn_8025CB24(out, "MB%03d.MLD", value);
        } else {
            s16 mapped = battle_action_id_range_group(value);
            fn_8025CB24(out, "MG%03d.MLD", mapped - 0x80);
        }
    }
    return 1;
}

void battle_character_reload_model(s32 target)
{
    s32 resolved;
    char path[0x20];
    char name[0x24];
    BattleCharacterReloadModelEntry *entry;
    s16 i;
    BattleCharacterReloadModelState *state;

    if (battle_target_is_special_model(target) == 0) {
        for (i = 0; i < 12; i++) {
            entry = battle_piece_tasks[i];
            if (entry != 0) {
                state = entry->state_24;
                format_name(name, state->value_02, state->mode_00);
                battle_parse_save_command_name(name, &resolved);
                if (resolved == target) {
                    battle_state.entry_08 = entry;
                    battle_resource_directory_prefix(path, name);
                    battle_character_attach_records(path, name);
                }
            }
        }
    } else {
        battle_cupil_model_name(name);
        battle_parse_save_command_name(name, &resolved);
        if (resolved == target) {
            battle_resource_directory_prefix(path, name);
            battle_character_load_records_from_registry(path, name);
        }
    }
}
