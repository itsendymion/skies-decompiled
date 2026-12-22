typedef signed char s8;
typedef signed short s16;
typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;

typedef struct BattleModelLoadByPathEntry {
    s32 key;
    void *payload;
    char name[0x14];
} BattleModelLoadByPathEntry;

typedef struct BattleModelLoadByPathState {
    u32 fields[2];
    void *model;
} BattleModelLoadByPathState;

typedef struct BattleModelLoadByPathShared {
    u8 pad_00[0xF8];
    void *pending_F8;
} BattleModelLoadByPathShared;

extern BattleModelLoadByPathEntry *battle_resource_registry;
extern BattleModelLoadByPathShared battle_state;
__declspec(section ".sdata2") extern char battle_model_path_start[];
__declspec(section ".sdata2") extern char battle_character_loader_format[];
__declspec(section ".sdata2") extern char battle_model_load_by_path_format[];
extern char battle_model_load_error[];

extern char *fn_8025F120(char *destination, const char *source);
extern char *fn_8025F0B0(char *destination, const char *source);
extern s32 fn_8025CB24(char *destination, const char *format, ...);
extern s32 fn_8025EF88(const char *left, const char *right);
extern void *model_load_register_textures(void *payload);
extern void *model_load_with_textures(char *path);
extern void debug_print_compiled_out(const char *format, ...);
extern void battle_parse_save_command_name(const char *name, void **key);
extern void battle_model_skip_chunk_headers(BattleModelLoadByPathState *state);

static inline void *lookup_model_name(char *name) {
    s32 offset;
    s16 index;
    s32 key;

    index = 0;
    offset = 0;
    while ((key = ((BattleModelLoadByPathEntry *)((char *)battle_resource_registry + offset))->key) > 0) {
        BattleModelLoadByPathEntry *entry = (BattleModelLoadByPathEntry *)((char *)battle_resource_registry + offset);

        if (key == 9999999 && fn_8025EF88(name, entry->name) == 0) {
            return battle_resource_registry[index].payload;
        }
        offset += sizeof(BattleModelLoadByPathEntry);
        index++;
    }
    return 0;
}

static inline s32 is_crew_model_name(const char *name) {
    if ((s8)name[0] == 'c' || (s8)name[0] == 'C') {
        if ((s8)name[1] == 'r' || (s8)name[1] == 'R') {
            return 1;
        }
    }
    return 0;
}

void battle_model_load_by_path(const char *path, const char *name, BattleModelLoadByPathState *state) {
    char full_path[0x40];
    char model_name[0x40];
    void *key;
    s16 index;

    if ((s8)path[0] != '/') {
        fn_8025F120(full_path, battle_model_path_start);
        fn_8025F0B0(full_path, path);
        fn_8025F0B0(full_path, name);
    } else {
        fn_8025CB24(full_path, battle_character_loader_format, path, name);
    }

    index = 0;
    if (is_crew_model_name(name)) {
        void *payload;

        fn_8025CB24(model_name, battle_model_load_by_path_format, name);
        payload = lookup_model_name(model_name);
        if (payload != 0) {
            state->model = model_load_register_textures(payload);
        } else {
            debug_print_compiled_out(battle_model_load_error);
        }
    } else {
        battle_parse_save_command_name(name, &key);
        if (battle_state.pending_F8 != 0) {
            state->model = model_load_register_textures(battle_state.pending_F8);
            battle_state.pending_F8 = 0;
        } else {
            s32 offset = 0;

            while (((BattleModelLoadByPathEntry *)((char *)battle_resource_registry + offset))->key > 0) {
                if ((s32)key == ((BattleModelLoadByPathEntry *)((char *)battle_resource_registry + offset))->key) {
                    void *payload = battle_resource_registry[index].payload;

                    if (payload != 0) {
                        state->model = model_load_register_textures(payload);
                    }
                    break;
                }
                offset += sizeof(BattleModelLoadByPathEntry);
                index++;
            }
        }
    }

    if (state->model == 0) {
        state->model = model_load_with_textures(full_path);
    }
    battle_model_skip_chunk_headers(state);
}
