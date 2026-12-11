typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef float f32;

typedef struct ShipNumberedEffectSpawnEntry {
    u8 pad_00[5];
    s8 slot_05;
    s8 mode_06;
    s8 first_07;
    s8 second_08;
    s8 tracked_09;
    s8 kind_0A;
    s8 context_0B;
    s16 fourth_0C;
    s8 flag_0E;
    s8 value_0F;
    s8 timer_10;
} ShipNumberedEffectSpawnEntry;

extern ShipNumberedEffectSpawnEntry *ship_numbered_effects[];
extern s8 ship_effect_flags_previous[];
extern s8 ship_effect_flags_current[];

extern void *ship_sound_event_post(s32 kind, s32 arg1, s32 arg2, s32 arg3);
extern void *ship_multi_se_start(s32 arg0, s32 arg1);
extern void *ship_pcm_stream_take_and_start(s32 arg0);
extern void positional_emitter_start(void *owner, void *context, s8 kind, void *context2,
                        f32 first, f32 second, f32 third, f32 fourth);
extern void ship_combination_queue_add(s32 value, s32 timer);

static inline s32 mark_activity(s32 index)
{
    s32 current;
    s32 previous;

    current = ship_effect_flags_current[index];
    previous = ship_effect_flags_previous[index];
    ship_effect_flags_current[index] = 1;
    return current != 0 || previous != 0;
}

void *ship_numbered_effect_spawn(s32 number, void *context, s16 quiet)
{
    void *result = 0;
    ShipNumberedEffectSpawnEntry *entry;
    s32 index;

    index = (number - 10000) / 100;
    if (number == 0) {
        return 0;
    }

    entry = ship_numbered_effects[index];
    if (entry->tracked_09 != 0) {
        if (mark_activity(index)) {
            return 0;
        }
    }

    if (entry == 0) {
        return 0;
    }

    if (entry->kind_0A != -1) {
        result = ship_sound_event_post(7, entry->kind_0A, entry->first_07, entry->second_08);
    } else {
        if (entry->mode_06 >= 0) {
            result = ship_multi_se_start(3, 0);
        }
        if (entry->slot_05 >= 0) {
            result = ship_pcm_stream_take_and_start(entry->slot_05);
        }
    }

    if (result != 0) {
        positional_emitter_start(result, (void *)(entry->context_0B + 0x80), entry->flag_0E, context,
                    0.0f, 0.0f, 0.0f, (f32)entry->fourth_0C);
        if (entry->value_0F > 0 && quiet == 0) {
            ship_combination_queue_add(entry->value_0F, entry->timer_10);
        }
    }

    return result;
}
