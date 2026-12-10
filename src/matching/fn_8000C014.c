typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct Fn8000C014Input {
    s16 index;
    s16 pad_02;
    u32 value_04;
    f32 axes[3];
} Fn8000C014Input;

typedef struct Fn8000C014Entry {
    char pad0[8];
    u32 *value_8;
    u8 limit;
    char padD[3];
    u32 value_10;
} Fn8000C014Entry;

typedef struct Fn8000C014State {
    char pad0[0x20];
    int selected;
    char pad24[4];
    Fn8000C014Entry *entries;
} Fn8000C014State;

typedef struct Fn8000C014Payload {
    s32 rates[3];
    u32 value_0C;
    f32 axes[3];
    u32 value_1C;
} Fn8000C014Payload;

typedef struct Fn8000C014Inner {
    char pad0[0x4C];
    Fn8000C014Payload *payload;
} Fn8000C014Inner;

typedef struct Fn8000C014Object {
    char pad0[0x24];
    Fn8000C014Inner *inner;
} Fn8000C014Object;

typedef struct Fn8000C014Outer {
    char pad0[0xC];
    Fn8000C014Input *input;
} Fn8000C014Outer;

extern Fn8000C014State battle_stage_state;
extern void *task_layer4;
extern const f32 lbl_80348114;
extern const f32 lbl_80348128;
extern const f32 lbl_8034812C;
extern const f32 lbl_80348130;
extern void *battle_stage_task_kind_callback(int arg0);
extern Fn8000C014Object *task_set_task(void *arg0, void *arg1);
extern void arena_allocate_filled(void *out, u32 size, int arg2);

void battle_stage_rotation_create(Fn8000C014Outer *arg0) {
    Fn8000C014Input *input = arg0->input;
    Fn8000C014State *state = &battle_stage_state;

    if (input->index < state->entries[state->selected].limit) {
        Fn8000C014Object *object = task_set_task(task_layer4, battle_stage_task_kind_callback(6));
        Fn8000C014Inner *inner;
        Fn8000C014Payload *payload;
        s32 i;
        arena_allocate_filled(&object->inner, 0x58, 0);
        inner = object->inner;
        arena_allocate_filled(&inner->payload, 0x20, 0);
        payload = inner->payload;
        payload->value_0C = input->value_04;
        for (i = 0; i < 3; i++) {
            payload->axes[i] = input->axes[i];
            if (lbl_80348114 == input->axes[i]) {
                payload->rates[i] = 0;
            } else {
                payload->rates[i] = (s32)(lbl_80348128 * (lbl_8034812C / (lbl_80348130 * input->axes[i])));
            }
        }
        payload->value_1C = state->entries[state->selected].value_8[input->index];
    }
}
