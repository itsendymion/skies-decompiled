typedef unsigned int u32;

typedef struct BridgeStateRecord {
    u32 words[16];
} BridgeStateRecord;

extern BridgeStateRecord model_load_tasks;

void model_load_reset_task_table(void) {
    model_load_tasks.words[0] = 0;
    model_load_tasks.words[1] = 0;
    model_load_tasks.words[2] = 0;
    model_load_tasks.words[3] = 0;
    model_load_tasks.words[4] = 0;
    model_load_tasks.words[5] = 0;
    model_load_tasks.words[6] = 0;
    model_load_tasks.words[7] = 0;
    model_load_tasks.words[8] = 0;
    model_load_tasks.words[9] = 0;
    model_load_tasks.words[10] = 0;
    model_load_tasks.words[11] = 0;
    model_load_tasks.words[12] = 0;
    model_load_tasks.words[13] = 0;
    model_load_tasks.words[14] = 0;
    model_load_tasks.words[15] = 0;
}
