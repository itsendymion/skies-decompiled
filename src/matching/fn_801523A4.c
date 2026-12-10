typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef float f32;

typedef struct EffectRow {
    s16 offset_00;
    s16 scale_02;
    s16 kind_04;
    s16 first_06;
    s16 second_08;
} EffectRow;

typedef struct EffectSlot {
    char pad_00[0x04];
    s32 mode_04;
    void *owner_08;
    s32 kind_0C;
    s32 position_10;
    s32 depth_14;
    s32 pending_18;
    s32 ready_1C;
    s32 active_20;
    s32 handle_24;
} EffectSlot;

extern EffectRow ship_actor_effect_rows[];

extern void ship_effect_slot_stop_sound(s32 handle);
extern s32 ship_sound_event_post(s32 group, s32 kind, s32 limit, s32 flags);
extern void positional_emitter_start(s32 handle, s32 position, f32 a, f32 b, f32 c, f32 depth, s8 kind, void *owner);
extern void ship_combination_queue_add(s16 first, s16 second);

static inline s32 start_effect(s32 kind, s32 position, s32 depth, void *owner, s32 limit)
{
    s32 handle;

    handle = ship_sound_event_post(7, kind, limit, 0);
    positional_emitter_start(handle, (ship_actor_effect_rows[kind].offset_00 + 0x1C) + position, 0.0f, 0.0f, 0.0f,
                (f32)depth * (f32)ship_actor_effect_rows[kind].scale_02 / 1000.0f, ship_actor_effect_rows[kind].kind_04, owner);
    ship_combination_queue_add(ship_actor_effect_rows[kind].first_06, ship_actor_effect_rows[kind].second_08);
    return handle;
}

s32 ship_effect_slot_enable(EffectSlot *slot, s32 enable, s32 kind, s32 position, s32 depth)
{
    s32 handle;

    handle = 0;
    if (slot->mode_04 == 0) {
        if (enable) {
            if (slot->active_20 == 0) {
                handle = start_effect(kind, position, depth, slot->owner_08, 0);
                slot->active_20 = 1;
                slot->handle_24 = handle;
            }
        } else {
            slot->active_20 = 0;
            ship_effect_slot_stop_sound(slot->handle_24);
        }
    }
    if (slot->mode_04 == 1) {
        if (enable) {
            if (slot->active_20 == 0) {
                slot->kind_0C = kind;
                slot->position_10 = position;
                slot->depth_14 = depth;
                slot->ready_1C = 1;
                slot->active_20 = 0;
            }
        } else {
            slot->kind_0C = 0;
            slot->position_10 = 0;
            slot->depth_14 = 0;
            slot->ready_1C = 0;
            slot->active_20 = 0;
            ship_effect_slot_stop_sound(slot->handle_24);
        }
        slot->pending_18 = 0;
    }
    return handle;
}
