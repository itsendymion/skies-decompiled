typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;

typedef struct Fn8020DBC4Sub {
    char pad_00[0x1C];
    void *field_1C;
    void *field_20;
} Fn8020DBC4Sub;

typedef struct Fn8020DBC4Object {
    u32 state;
    char pad_04[0x14];
    s16 field_18;
    char pad_1A[0x2];
    Fn8020DBC4Sub *sub;
} Fn8020DBC4Object;

typedef struct Fn8020DBC4Record {
    s32 active;
    u32 field_04;
    void *handle;
    Fn8020DBC4Object *object_0C;
    s16 field_10;
    s16 field_12;
    u32 field_14;
    u32 field_18;
    u32 field_1C;
    u32 type;
    u32 identifier;
    u32 tagged_id;
    Fn8020DBC4Object *object_2C;
    Fn8020DBC4Object *object_30;
} Fn8020DBC4Record;

typedef struct Fn8020DBC4Global {
    char pad_00[0x8];
    s16 next_id;
} Fn8020DBC4Global;

extern char lbl_802D65D8[];
extern char lbl_802D65F0[];
extern s32 lbl_8034A034;
extern Fn8020DBC4Global field_script_state;

extern void *arena_allocate_counted_list0(s32 heap, u32 size);
extern void debug_print_compiled_out(char *file, char *function, s32 line, ...);
extern void script_command_post_object(Fn8020DBC4Record *record, u32 type,
                        u32 identifier, u32 tag, u32 instance,
                        Fn8020DBC4Object *object);
extern void script_task_record_insert(Fn8020DBC4Record *record);

void discovery_card_start_particles(u32 identifier)
{
    Fn8020DBC4Sub *sub;
    Fn8020DBC4Object *object;
    Fn8020DBC4Record record;
    void *alloc;

    object = arena_allocate_counted_list0(1, 0x44);
    if (object == 0) {
        debug_print_compiled_out(lbl_802D65D8, lbl_802D65F0, 0x404);
    }
    record.object_30 = object;

    sub = arena_allocate_counted_list0(1, 0x88);
    if (sub == 0) {
        debug_print_compiled_out(lbl_802D65D8, lbl_802D65F0, 0x40C);
    }

    alloc = arena_allocate_counted_list0(1, lbl_8034A034 * 0x58);
    sub->field_20 = alloc;
    if (alloc == 0) {
        debug_print_compiled_out(lbl_802D65D8, lbl_802D65F0, 0x40F);
    }

    alloc = arena_allocate_counted_list0(1, lbl_8034A034 << 6);
    sub->field_1C = alloc;
    if (alloc == 0) {
        debug_print_compiled_out(lbl_802D65D8, lbl_802D65F0, 0x412);
    }

    object->sub = sub;
    script_command_post_object(&record, 6, identifier, 0x28,
                field_script_state.next_id, object);
    record.field_18 = 175;
    record.active = 1;
    record.field_1C = 0;
    record.field_10 = 0;
    script_task_record_insert(&record);
}
