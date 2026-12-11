typedef unsigned short u16;
typedef unsigned int u32;

typedef struct BattleSharedBuffersLoadState {
    char pad_00[0x404];
    void *resource_404;
    void *resource_408;
} BattleSharedBuffersLoadState;

typedef struct BattleSharedBuffersLoadLoader {
    char pad_00[0x54];
    u32 size_54;
} BattleSharedBuffersLoadLoader;

typedef struct BattleSharedBuffersLoadSequence {
    u16 sequence_00;
    unsigned char state_02[0x22];
    void *payload_end_24;
} BattleSharedBuffersLoadSequence;

extern BattleSharedBuffersLoadState battle_stage_files;
extern BattleSharedBuffersLoadSequence battle_stage_state;
extern const char battle_stage_buffer0_format[];
extern const char battle_stage_buffer1_format[];

extern int fn_8025CB24(char *destination, const char *format, ...);
extern BattleSharedBuffersLoadLoader *file_open_forward(const char *path);
extern void *arena_allocate_tracked(u32 size);
extern int file_load_into_buffer_waiting(BattleSharedBuffersLoadLoader *loader, void *buffer, u32 size);
extern void stepped_loader_release_forward(BattleSharedBuffersLoadLoader *loader);
extern void arena_move_to_list(int mode, void *resource);

void battle_shared_buffers_load(void **output_0, void **output_1) {
    char path[0x20];
    BattleSharedBuffersLoadLoader *loader_0;
    u32 size_0;

    if (battle_stage_files.resource_404 == 0) {
        fn_8025CB24(path, battle_stage_buffer0_format, battle_stage_state.sequence_00);
        loader_0 = file_open_forward(path);
        size_0 = loader_0->size_54;
        *output_0 = arena_allocate_tracked(size_0);
        file_load_into_buffer_waiting(loader_0, *output_0, size_0);
        stepped_loader_release_forward(loader_0);
    } else {
        arena_move_to_list(0, battle_stage_files.resource_404);
        *output_0 = battle_stage_files.resource_404;
        battle_stage_files.resource_404 = 0;
    }

    if (battle_stage_files.resource_408 == 0) {
        BattleSharedBuffersLoadLoader *loader_1;
        u32 size_1;

        fn_8025CB24(path, battle_stage_buffer1_format, battle_stage_state.sequence_00);
        loader_1 = file_open_forward(path);
        size_1 = loader_1->size_54;
        *output_1 = arena_allocate_tracked(size_1);
        file_load_into_buffer_waiting(loader_1, *output_1, size_1);
        stepped_loader_release_forward(loader_1);
    } else {
        arena_move_to_list(0, battle_stage_files.resource_408);
        *output_1 = battle_stage_files.resource_408;
        battle_stage_files.resource_408 = 0;
    }
}
