typedef unsigned char u8;
typedef unsigned int u32;

typedef struct SceneNode SceneNode;
typedef struct SceneState SceneState;

extern void battle_vector_copy(const void *source, void *destination);

int battle_scene_node_transfer_to_target(SceneNode *current, SceneNode *target)
{
    SceneState *target_state;
    SceneState *current_state;
    void *target_inner;
    void *current_inner;

    target_inner = *(void **)((u8 *)target + 0x24);
    current_inner = *(void **)((u8 *)current + 0x24);
    target_state = *(SceneState **)((u8 *)target_inner + 0x4C);
    current_state = *(SceneState **)((u8 *)current_inner + 0x4C);

    battle_vector_copy((u8 *)current_state + 0x110,
                (u8 *)target_state + 0x110);
    battle_vector_copy((u8 *)current_state + 0x104,
                (u8 *)target_state + 0x104);
    battle_vector_copy((u8 *)current_state + 0x11C,
                (u8 *)target_state + 0x11C);

    if ((*(u32 *)((u8 *)current_state + 0xF0) & 0x200) != 0) {
        *(u32 *)((u8 *)target_inner + 0x2C) =
            *(u32 *)((u8 *)*(void **)((u8 *)current + 0x24) + 0x2C);
    }

    if ((*(u32 *)((u8 *)current_state + 0xF0) & 0x400) == 0) {
        return 0;
    }
    return 1;
}
