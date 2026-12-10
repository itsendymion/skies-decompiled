typedef unsigned int u32;
typedef unsigned char u8;
typedef float f32;

typedef struct Fn800BD904Source Fn800BD904Source;
typedef struct Fn800BD904Owner Fn800BD904Owner;
typedef struct Fn800BD904Manager Fn800BD904Manager;
typedef struct Fn800BD904Settings Fn800BD904Settings;
typedef struct Fn800BD904State Fn800BD904State;

#define U32_AT(base, offset) (*(u32 *)((u8 *)(base) + (offset)))
#define F32_AT(base, offset) (*(f32 *)((u8 *)(base) + (offset)))
#define PTR_AT(type, base, offset) (*(type **)((u8 *)(base) + (offset)))

extern u32 effect_param_pairs_count(Fn800BD904Owner *, u32);
extern void *effect_parameter_address(Fn800BD904Owner *, u32);
extern u8 *pair_table_second_word(void **, u32, u32);
extern void snapshot_fill_draw_input(Fn800BD904Owner *, Fn800BD904State *);

void snapshot_child_prime(Fn800BD904Source *source, Fn800BD904State *state) {
    Fn800BD904Owner *owner = PTR_AT(Fn800BD904Owner, source, 0x24);
    Fn800BD904Manager *manager = PTR_AT(Fn800BD904Manager, owner, 0x1c8);
    Fn800BD904Settings *settings = PTR_AT(Fn800BD904Settings, manager, 0x10);

    if (owner == 0) {
        return;
    }
    if (state == 0) {
        return;
    }

    if (PTR_AT(void, settings, 0x6c) != 0) {
        U32_AT(state, 0x00) = U32_AT(state, 0x00) | 2;
    } else {
        U32_AT(state, 0x00) = U32_AT(state, 0x00) & 0xFFFFFFFDu;
    }

    U32_AT(state, 0x04) = effect_param_pairs_count(owner, 59);
    PTR_AT(void, state, 0x08) = effect_parameter_address(owner, 59);
    U32_AT(state, 0x14) = 0;
    U32_AT(state, 0x0c) = 0;
    PTR_AT(u8, state, 0x10) = pair_table_second_word(
        PTR_AT(void, state, 0x08), U32_AT(state, 0x14), U32_AT(state, 0x04)) + 1;
    F32_AT(state, 0x1c) = F32_AT(owner, 0x50);
    F32_AT(state, 0x20) = F32_AT(owner, 0x54);
    U32_AT(state, 0x00) = U32_AT(state, 0x00) & 0xFFFFFF7Fu;
    snapshot_fill_draw_input(owner, state);
}
