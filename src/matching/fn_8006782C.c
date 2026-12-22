typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct Fn6782CRecord Fn6782CRecord;
typedef struct Fn6782CContainer Fn6782CContainer;
typedef struct Fn6782COuter Fn6782COuter;

typedef struct Fn6782CGlobal {
    u32 field_00;
    u32 field_04;
    char pad_08[0x64];
    f32 field_6C;
    char pad_70[0x0c];
    u32 flags_7C;
    s16 field_80;
    s16 field_82;
    s16 field_84;
    s16 field_86;
    s16 field_88;
    char pad_8A[4];
    s16 field_8E;
    s16 index_90;
    s16 field_92;
    s16 count_94;
} Fn6782CGlobal;

typedef struct Fn6782CArg {
    char pad_00[0x18];
    u8 field_18;
    u8 state;
    char pad_1A[0x0a];
    Fn6782COuter *outer;
} Fn6782CArg;

typedef struct Fn6782CManager {
    char pad_00[0x2c];
    void *resource;
} Fn6782CManager;

struct Fn6782COuter {
    char pad_00[0x10];
    Fn6782CManager *manager;
    char pad_14[0x08];
    f32 vector_1c[3];
    char pad_28[0x1c];
    u8 mode;
    char pad_45[7];
    Fn6782CRecord *inner;
};

struct Fn6782CContainer {
    char pad_00[0x4c];
    Fn6782COuter *outer;
};

struct Fn6782CRecord {
    u8 kind;
    char pad_01[5];
    s16 type;
    char pad_08[0x0a];
    s16 field_12;
    char pad_14[8];
    s16 field_1c;
    char pad_1e[0xc2];
    void *callback_e0;
    s16 value_e4;
    s16 value_e6;
    s16 value_e8;
    char pad_ea[2];
    u32 flags_ec;
    u32 flags_f0;
    char pad_f4[0x40];
    u32 callback_data_134;
    char pad_138[0x1c];
    void *field_154;
    void *field_158;
    f32 field_15c;
    char pad_160[0x10];
    u32 flags_170;
    u32 flags_174;
    u32 flags_178;
    char pad_17c[0x78];
    void *model_1f4;
};

typedef struct Fn6782CSource {
    char pad_00[0x24];
    Fn6782COuter *outer;
} Fn6782CSource;

typedef struct Fn6782CEntry {
    char pad_00[0x100];
    s8 kind;
} Fn6782CEntry;

extern Fn6782CGlobal *battle_cut_record;
extern void *battle_debug_root;
extern Fn6782CEntry *battle_members[];
typedef struct NameTable { const char *names[16]; } NameTable;
extern NameTable battle_cut_character_names;
extern const f32 lbl_803488EC;
extern const f32 lbl_80348910;
extern const f32 lbl_8034892C;
extern const f32 lbl_80348994;

extern void ninja_records_allocate_from_object(void *arg0, void **arg1);
extern f32 battle_character_height_above_position(u8 arg0, f32 *arg1);
extern s16 battle_character_install_action_callback(Fn6782COuter *arg0, s16 arg1, s16 arg2, s32 arg3);
extern void simple_light2_set_gains(f32 arg0, f32 arg1);
extern int arena_allocate_filled(void **arg0, s32 arg1, u8 arg2);
extern s32 fn_8025EF88(const char *arg0, const char *arg1);
extern void battle_cut_copy_texture_entry(s16 arg0);
extern void battle_target_classify_record_flags(void);
extern void battle_cut_pick_next_action(Fn6782CArg *arg0);
extern Fn6782CSource *battle_character_find_by_id_or_first(s8 arg0);
extern void battle_character_local_position_to_world(void *arg0, s8 arg1);
extern void battle_character_copy_rotation(void *arg0, s8 arg1);
extern void battle_vector_copy(void *arg0, void *arg1);
extern void battle_character_remove_from_registry(void *arg0);
extern void arena_free_list0_clone(void *arg0);
extern s16 battle_slot_characters[];
extern void *battle_character_tasks[];

void battle_cut_character_task(Fn6782CArg *task) {
    int i;
    const char **name;
    Fn6782COuter *outer = task->outer;
    Fn6782CRecord *record = outer->inner;
    switch (task->state) {
    case 0: {
        f32 temp[3];
        NameTable names;
        Fn6782CRecord *transition;
        s16 result;
        task->state = 1;
        ninja_records_allocate_from_object(outer->manager->resource, &record->field_154);
        ninja_records_allocate_from_object(outer->manager->resource, &record->field_158);
        record->field_15c = battle_character_height_above_position(record->kind, temp);
        record->type = 1;
        transition = outer->inner;
        result = battle_character_install_action_callback(outer, transition->type, 0, 0);
        if (result >= 0) {
            transition->field_1c = transition->type;
            transition->field_12 = 0;
            transition->value_e8 = transition->value_e4;
            transition->value_e4 = result;
            transition->callback_data_134 = 0;
        }
        record->callback_data_134 = 0;
        outer->mode = 2;
        record->flags_178 &= ~0x700u;
        record->flags_174 |= 0x4000;
        simple_light2_set_gains(lbl_80348910, lbl_80348994);
        arena_allocate_filled((void **)&battle_cut_record, 0x98, 0);
        /* The cleared field and the name search index share one zero. */
        battle_cut_record->field_04 = i = 0;
        battle_cut_record->field_82 = -1;
        battle_cut_record->field_00 = (u32)task;
        battle_cut_record->field_6C = lbl_803488EC;
        record->flags_f0 |= 0x80000000u;
        battle_cut_record->flags_7C |= 0x10000000u;
        battle_cut_record->field_92 = (s8)record->kind;
        battle_cut_record->field_8E = -1;
        names = battle_cut_character_names;
        for (name = names.names; i < 16; i++, name++) {
            if (fn_8025EF88((char *)outer->manager + 0x0c, *name) == 0) {
                battle_cut_record->count_94 = i;
                break;
            }
        }
        break;
    }
    case 1: {
        int index = 0;
        s16 kind;
        if (battle_debug_root == 0) {
            for (;;) {
                if (battle_slot_characters[index] == 2) {
                    kind = battle_members[index]->kind;
                    battle_cut_record->index_90 = index;
                    break;
                }
                index++;
            }
        } else {
            for (;;) {
                if (battle_character_tasks[index] == 0) {
                    battle_cut_record->index_90 = index - 1;
                    break;
                }
                index++;
            }
            battle_character_local_position_to_world(outer->vector_1c, (s8)battle_cut_record->index_90);
            battle_character_copy_rotation((char *)outer + 0x28, (s8)battle_cut_record->index_90);
            kind = 1;
        }
        battle_cut_copy_texture_entry(kind);
        task->state = 2;
    }
    /* Initialization of the selected actor falls through to its first update. */
    case 2: {
        Fn6782CRecord *current_record;
        Fn6782COuter *current;
        Fn6782CSource *source;
        Fn6782COuter *source_outer;
        Fn6782CRecord *source_record;
        void (*callback)(Fn6782CArg *);
        if (battle_debug_root == 0) {
            battle_target_classify_record_flags();
            battle_cut_copy_texture_entry(battle_members[battle_cut_record->index_90]->kind);
        }
        battle_cut_pick_next_action(task);
        if (record->type == 7) {
            source = battle_character_find_by_id_or_first((s8)battle_cut_record->index_90);
            source_record = source->outer->inner;
            if ((battle_cut_record->field_8E & 3) && source_record->model_1f4) {
                battle_cut_record->flags_7C |= 0x40000000u;
                battle_cut_record->field_88 = 4;
            } else {
                battle_cut_record->flags_7C &= ~0x40000000u;
                battle_cut_record->field_88 = 0;
            }
        }
        current = task->outer;
        callback = (void (*)(Fn6782CArg *))record->callback_e0;
        current_record = current->inner;
        source = battle_character_find_by_id_or_first((s8)battle_cut_record->index_90);
        source_outer = source->outer;
        source_record = source_outer->inner;
        if (current_record->flags_f0 & 0x80) {
            if (!(source_record->flags_f0 & 0x80)) {
                battle_vector_copy(source_outer->vector_1c, current->vector_1c);
                current_record->flags_f0 &= ~0x80u;
            }
        } else if (source_record->flags_f0 & 0x80) {
            battle_vector_copy(source_outer->vector_1c, current->vector_1c);
            current_record->flags_f0 |= 0x80;
        }
        callback(task);
        if (record->flags_ec & 0x400000) task->state = 3;
        break;
    }
    case 3:
        battle_character_remove_from_registry(task);
        arena_free_list0_clone(record);
        simple_light2_set_gains(lbl_8034892C, lbl_80348910);
        task->field_18 |= 0x40;
        break;
    }
}
