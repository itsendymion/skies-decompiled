typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;

typedef struct FieldScriptRuntimeInitPair {
    s32 field_00;
    s32 field_04;
} FieldScriptRuntimeInitPair;

typedef struct FieldScriptRuntimeInitGlobal {
    u32 field_00;
    void *field_04;
    u8 pad_08[2];
    u16 field_0A;
    u32 field_0C;
    void *field_10;
    void *field_14;
    FieldScriptRuntimeInitPair slots[0x100];
    u32 field_818;
    u8 pad_81C[0x1058];
    u32 field_1874;
    u16 field_1878;
    u16 field_187A;
    u8 pad_187C_tail[0x98];
    void *field_1914;
} FieldScriptRuntimeInitGlobal;

extern FieldScriptRuntimeInitGlobal field_script_state;
extern char field_script_runtime_init_message[];
extern void debug_print_compiled_out(const char *format, ...);
extern void *arena_allocate_counted_list0(s32 heap, u32 size);
extern void *memset(void *destination, s32 value, u32 size);

s32 field_script_runtime_init(void)
{
    s32 index;
    FieldScriptRuntimeInitGlobal *state;
    char *strings = field_script_runtime_init_message;

    field_script_state.field_818 = 0xC;
    field_script_state.field_00 = 0;
    field_script_state.field_04 = &field_script_state.field_818;
    field_script_state.field_1874 = 0;
    field_script_state.field_187A = 0;
    field_script_state.field_1878 = 0x20;
    field_script_state.field_1914 = 0;
    field_script_state.field_0A = 0;

    if (field_script_state.field_10 != 0) {
        debug_print_compiled_out(strings + 0xA4);
    }

    field_script_state.field_0C = 0x180;
    field_script_state.field_10 = arena_allocate_counted_list0(1, 0x4E00);
    if (field_script_state.field_10 == 0) {
        debug_print_compiled_out(strings + 0xC8);
    }

    field_script_state.field_14 = arena_allocate_counted_list0(1, 0xC00);
    if (field_script_state.field_14 == 0) {
        debug_print_compiled_out(strings + 0xE8);
    }

    memset(field_script_state.field_10, 0, 0x4E00);
    memset(field_script_state.field_14, 0, 0xC00);

    state = &field_script_state;
    for (index = 0; index < 0x100; index++) {
        state->slots[index].field_04 = 0;
        state->slots[index].field_00 = 0;
    }

    return 1;
}
