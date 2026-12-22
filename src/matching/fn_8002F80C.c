__declspec(section ".sdata2") extern const char battle_queue_character_models_format[];

typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct BattleQueueCharacterModelsState {
    s16 mode_00;
    s16 value_02;
} BattleQueueCharacterModelsState;

typedef struct BattleQueueCharacterModelsEntry {
    u8 pad_00[0x24];
    BattleQueueCharacterModelsState *state_24;
} BattleQueueCharacterModelsEntry;

typedef struct BattleQueueCharacterModelsOwner {
    u8 pad_00[0x24];
    s32 *list_24;
} BattleQueueCharacterModelsOwner;

extern BattleQueueCharacterModelsEntry *battle_piece_tasks[12];
extern void *battle_resource_registry;

extern void battle_resource_entries_clear(void);
extern void battle_start_resource_table_loader(void);
extern int fn_8025CB24(char *out, const char *format, ...);
extern void debug_print_compiled_out(const char *format, ...);
extern s16 battle_action_id_range_group(s16 value);
extern char *fn_8025F120(char *destination, const char *source);
extern void battle_string_strip_extension(char *name);
extern void battle_parse_save_command_name(char *name, s32 *result);
extern void battle_registry_register_name(void *entries, const char *name, s32 owner);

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

static inline s32 needs_load(s32 *list, s32 resolved)
{
    s16 j;
    s32 *p;

    for (j = 0, p = list + 1; j < 0x80; p++, j++) {
        if (resolved == *p) {
            return 0;
        }
        if (*p == 0) {
            return 1;
        }
    }
    return 1;
}

s32 battle_queue_character_models(s8 kind, BattleQueueCharacterModelsOwner *owner)
{
    s32 count;
    s32 resolved;
    char temp[0x20];
    char path[0x20];
    char name[0x24];
    BattleQueueCharacterModelsEntry *entry;
    s8 start;
    s8 end;
    s16 i;
    BattleQueueCharacterModelsState *state;

    count = 0;
    battle_resource_entries_clear();
    switch (kind) {
    case 0:
        start = 0;
        end = 4;
        break;
    case 1:
        start = 4;
        end = 12;
        break;
    case 2:
    default:
        start = 0;
        end = 12;
        break;
    }
    for (i = start; i < end; i++) {
        entry = battle_piece_tasks[i];
        if (entry != 0) {
            state = entry->state_24;
            format_name(name, state->value_02, state->mode_00);
            fn_8025F120(temp, name);
            fn_8025F120(path, name);
            battle_string_strip_extension(temp);
            battle_parse_save_command_name(name, &resolved);
            if (needs_load(owner->list_24, resolved)) {
                fn_8025CB24(name, battle_queue_character_models_format, temp);
                battle_registry_register_name(battle_resource_registry, name, resolved);
                count++;
            }
        }
    }
    battle_start_resource_table_loader();
    return count;
}
