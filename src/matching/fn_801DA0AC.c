typedef unsigned char u8;
typedef signed int s32;
typedef float f32;

typedef struct FieldBridgeRecord {
    s32 field_00;
    u8 field_04[0x18];
    f32 field_1c;
    f32 field_20;
    f32 field_24;
} FieldBridgeRecord;

typedef struct FieldBridgeTable {
    FieldBridgeRecord records[12];
} FieldBridgeTable;

extern FieldBridgeTable scene_lights;
extern s32 actor_draw_state_applied;
extern s32 actor_draw_state;
extern s32 actor_draw_state_latched;
static const f32 lbl_8034BE68 = 0.0f;
static const f32 lbl_8034BE84 = 256.0f;
static const f32 lbl_8034BE88 = 128.0f;
static const f32 lbl_8034BE8C = 3.0f;
static const f32 lbl_8034BE90 = 255.0f;

extern void scene_light_give_record(FieldBridgeRecord* state, s32 index, s32 mode);
extern void flags_hook_return_one(void (*callback)(void), s32 arg);
extern void actor_draw_empty_callback(void);

static inline f32 sum_components(f32 x, f32 y, f32 z) {
    return z + (x + y);
}

void scene_light_give_all(void) {
    s32 index;
    s32 previous;
    f32 value;
    f32 total;

    index = 0;
    while (index < 12) {
        scene_light_give_record(scene_lights.records, index, 1);
        scene_lights.records[index].field_00 = 0;
        index++;
    }

    previous = actor_draw_state_applied;
    if (previous != actor_draw_state) {
        actor_draw_state_latched = actor_draw_state;
    }

    if (actor_draw_state != -1) {
        total = sum_components(scene_lights.records[3].field_1c,
            scene_lights.records[3].field_20,
            scene_lights.records[3].field_24);
        value = lbl_8034BE84 - lbl_8034BE88 *
            (total /
             lbl_8034BE8C);
        if (value < lbl_8034BE68) {
            value = lbl_8034BE68;
        } else if (value > lbl_8034BE90) {
            value = lbl_8034BE90;
        }
        actor_draw_state = (s32)value;
    }

    if (previous != actor_draw_state) {
        actor_draw_state_applied = actor_draw_state;
        flags_hook_return_one(actor_draw_empty_callback, 0);
    }
}
