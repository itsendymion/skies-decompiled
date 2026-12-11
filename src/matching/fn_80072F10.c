typedef signed char s8;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct BattleReloadSampleBanksObject {
    u8 pad_00[0x07];
    s8 flag_07;
    u8 pad_08[0x20];
    int resource_28;
    int resource_2c;
} BattleReloadSampleBanksObject;

typedef struct BattleReloadSampleBanksGlobals {
    u8 pad_00[0x74];
    u32 sizes_74[2];
    void *resources_7c[2];
    char names_84[16][0x20];
} BattleReloadSampleBanksGlobals;

extern BattleReloadSampleBanksGlobals battle_state;
extern void sound_request_stop_by_id(int resource);
extern void sound_track_load_and_wait(void *name, void *resource, int size);
extern int sound_effect_play(int first, int enabled, int second);

void battle_reload_sample_banks(BattleReloadSampleBanksObject *object) {
    if (battle_state.resources_7c[0] != 0) {
        if (object->resource_28 != 0) {
            sound_request_stop_by_id(object->resource_28);
        }

        sound_track_load_and_wait(battle_state.names_84[0],
                    battle_state.resources_7c[0],
                    (battle_state.sizes_74[0] + 0x1F) & ~0x1F);
        object->resource_28 = sound_effect_play(3, 3, 0);
        battle_state.resources_7c[0] = 0;
        battle_state.sizes_74[0] = 0;
    }

    if (battle_state.resources_7c[1] != 0) {
        if (object->resource_2c != 0) {
            sound_request_stop_by_id(object->resource_2c);
        }

        if (object->flag_07 != 0) {
            sound_track_load_and_wait(battle_state.names_84[1],
                        battle_state.resources_7c[1],
                        (battle_state.sizes_74[1] + 0x1F) & ~0x1F);
        }

        object->resource_2c = sound_effect_play(3, 7, 0);
        battle_state.resources_7c[1] = 0;
        battle_state.sizes_74[1] = 0;
    }
}
