typedef unsigned char u8;

typedef struct PlayerTask {
    u8 pad_00[0xC];
    void* player_0C;
} PlayerTask;

extern void battle_stage_lights_start_list(void* player);

void battle_stage_lights_start_from_record(PlayerTask* task) {
    battle_stage_lights_start_list(task->player_0C);
}
