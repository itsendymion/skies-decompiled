__declspec(section ".sdata2") extern const char battle_character_load_records_from_registry_format[];
__declspec(section ".sdata2") extern const char battle_cupil_models_register_format[];

typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;

typedef struct BattleCupilModelsRegisterOwner {
    u8 pad_00[0x24];
    s32 *list_24;
} BattleCupilModelsRegisterOwner;

extern void *battle_resource_registry;

extern void battle_cupil_model_name(char *name);
extern char *fn_8025F120(char *destination, const char *source);
extern void battle_string_strip_extension(char *name);
extern void battle_parse_save_command_name(const char *name, s32 *result);
extern s32 battle_resource_register_id(void *entries, s32 key, s32 payload);
extern int fn_8025CB24(char *out, const char *format, ...);
extern void battle_registry_register_name(void *entries, const char *name, s32 owner);

s16 battle_cupil_models_register(BattleCupilModelsRegisterOwner *owner, s32 index)
{
    char name[0x28];
    char base[0x20];
    char copy[0x20];
    s32 resolved;

    battle_cupil_model_name(name);
    fn_8025F120(base, name);
    fn_8025F120(copy, name);
    battle_string_strip_extension(base);
    battle_parse_save_command_name(name, &resolved);
    battle_resource_register_id(battle_resource_registry, resolved, resolved);
    owner->list_24[index + 1] = resolved;
    index++;
    fn_8025CB24(name, battle_character_load_records_from_registry_format, base);
    battle_registry_register_name(battle_resource_registry, name, resolved);
    owner->list_24[index + 1] = resolved;
    index++;
    fn_8025CB24(name, battle_cupil_models_register_format, base);
    battle_registry_register_name(battle_resource_registry, name, resolved);
    owner->list_24[index + 1] = resolved;
    index++;
    return index;
}
