typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;

typedef struct BattleRegisterCharacterModelsState {
    s16 value_00;
    s16 value_02;
    s32 resources[0x80];
} BattleRegisterCharacterModelsState;

typedef struct BattleRegisterCharacterModelsObject {
    unsigned char pad_00[0x24];
    BattleRegisterCharacterModelsState *state_24;
} BattleRegisterCharacterModelsObject;

/* Matching-only emission-order aid (as in battle_queue_character_models): the translation-unit
 * pool `battle_row_flag_masks` opens with battle_state_flags_all_set_for_row's 0x78-byte mask table, so this
 * copy places the format strings below at their retail pool offsets. The
 * function selector drops the unit's .rodata; it owns no literal bytes. */
static const u32 pool_head[30] = { 0x00000002, 0x00000002, 0x00000001, 0x00000001, 0x00000008, 0x00000004, 0x00000008, 0x00000004, 0x00000002, 0x00000001, 0x00000008, 0x00000001, 0x00000008, 0x00000002, 0x00000004, 0x00000004, 0x00000008, 0x00000004, 0x00000001, 0x00000002, 0x00000008, 0x00000008, 0x00000004, 0x00000004, 0x00000002, 0x00000001, 0x00000002, 0x00000001, 0x00000004, 0x00000008 };
/* Named in retail pool order; inline literals would emit the default model
 * name first and shift the other formats. */
static const char model_a[] = "MA%03d.MLD";
static const char bad_model[] = "incorrect load chara No[%d]";
static const char model_b[] = "MB%03d.MLD";
static const char model_g[] = "MG%03d.MLD";
static const char default_model[] = "E1800000.MLD";

extern void *battle_resource_registry;
extern BattleRegisterCharacterModelsObject *battle_piece_tasks[];

__declspec(section ".sdata2") extern const char battle_queue_character_models_format[];
__declspec(section ".sdata2") extern const char battle_register_character_models_format[];

extern void battle_resource_entries_clear(void);
extern void battle_parse_save_command_name(const char *name, s32 *result);
extern int battle_resource_register_id(void *entries, s32 key, s32 payload);
extern void debug_print_compiled_out(const char *format, ...);
extern s16 battle_action_id_range_group(s16 value);
extern char *fn_8025F120(char *destination, const char *source);
extern void battle_string_strip_extension(char *string);
extern void battle_registry_register_name(void *entries, char *name, s32 owner);
extern s8 battle_e99_resources_register(void *entries, char *name, s16 value_02,
                      s16 value_00, s32 resource);
extern s16 battle_cupil_models_register(BattleRegisterCharacterModelsObject *object, s32 count);
extern int battle_start_character_file_loader(void);
extern void fn_8025CB24(char *destination, const char *format, ...);

static inline int format_name(char *out, s16 value, s16 mode)
{
    if (mode < 4) {
        fn_8025CB24(out, model_a, value);
    } else {
        if (value < 0) {
            debug_print_compiled_out(bad_model, value);
        }
        if (value < 0x80) {
            fn_8025CB24(out, model_b, value);
        } else {
            s16 mapped = battle_action_id_range_group(value);

            fn_8025CB24(out, model_g, mapped - 0x80);
        }
    }
    return 1;
}

static inline s32 needs_load(s32 *list, s32 resource)
{
    s16 i;
    s32 *p;

    for (i = 0, p = list; i < 0x80; p++, i++) {
        if (resource == *p) {
            return 0;
        }
        if (*p == 0) {
            return 1;
        }
    }
    return 1;
}

static inline s32 register_default_model(void)
{
    void *entries;
    s32 resolved;

    entries = battle_resource_registry;
    battle_parse_save_command_name(default_model, &resolved);
    return battle_resource_register_id(entries, resolved, -1) != 0;
}

int battle_register_character_models(s8 group, int register_default, BattleRegisterCharacterModelsObject *object)
{
    s32 resource;
    char name[0x20];
    char base_name[0x20];
    char trimmed_name[0x20];
    s8 first;
    s8 last;
    s16 count;
    s32 processed;
    s16 index;
    s16 resources_added;
    BattleRegisterCharacterModelsState *state;

    processed = 0;
    resources_added = 0;
    battle_resource_entries_clear();

    if (register_default != 0 && register_default_model()) {
        resources_added = 1;
    }

    switch (group) {
    case 0:
    case 3:
    case 5:
        first = 0;
        last = 4;
        break;
    case 1:
    case 4:
        first = 4;
        last = 12;
        break;
    default:
        first = 0;
        last = 12;
        break;
    }

    for (index = first; index < last; index++) {
        BattleRegisterCharacterModelsObject *current = battle_piece_tasks[index];

        if (current == 0) {
            continue;
        }

        state = current->state_24;
        format_name(name, state->value_02, state->value_00);

        fn_8025F120(base_name, name);
        fn_8025F120(trimmed_name, name);
        battle_string_strip_extension(base_name);
        battle_parse_save_command_name(name, &resource);

        if (needs_load(object->state_24->resources, resource)) {
            if (group < 5) {
                battle_resource_register_id(battle_resource_registry, resource, resource);
                object->state_24->resources[resources_added] = resource;
                fn_8025CB24(name, battle_register_character_models_format, base_name);
                battle_registry_register_name(battle_resource_registry, name, resource);
                object->state_24->resources[(s16)(resources_added + 1)] = resource;
                resources_added += 2;

                if (group < 3) {
                    fn_8025CB24(name, battle_queue_character_models_format, base_name);
                    battle_registry_register_name(battle_resource_registry, name, resource);
                    object->state_24->resources[resources_added] = resource;
                    resources_added++;
                }
            }

            count = battle_e99_resources_register(battle_resource_registry, trimmed_name, state->value_02,
                                state->value_00, resource);
            for (; count != 0; count--) {
                object->state_24->resources[resources_added] = resource;
                resources_added++;
            }
            processed++;
        }

        if (state->value_02 == 2 && state->value_00 < 4) {
            resources_added = battle_cupil_models_register(object, resources_added);
        }
    }

    battle_start_character_file_loader();
    return processed;
}
