typedef unsigned char u8;
typedef unsigned short u16;

typedef struct ArcEffectNodesRebuildNode ArcEffectNodesRebuildNode;
typedef struct ArcEffectNodesRebuildManager ArcEffectNodesRebuildManager;
typedef struct ArcEffectNodesRebuildSettings ArcEffectNodesRebuildSettings;
typedef struct ArcEffectNodesRebuildSelf ArcEffectNodesRebuildSelf;

struct ArcEffectNodesRebuildNode {
    u8 pad_00[0x10];
    ArcEffectNodesRebuildNode *next_10;
};

struct ArcEffectNodesRebuildSettings {
    u8 pad_00[0xB0];
    int count_B0;
};

struct ArcEffectNodesRebuildManager {
    u8 pad_00[0x10];
    ArcEffectNodesRebuildSettings *settings_10;
};

struct ArcEffectNodesRebuildSelf {
    u8 pad_000[0x1C8];
    ArcEffectNodesRebuildManager *manager_1C8;
    u8 pad_1CC[0x22C - 0x1CC];
    u16 count_22C;
    u8 pad_22E[0x258 - 0x22E];
    float inverse_258;
    ArcEffectNodesRebuildNode *nodes_25C;
};

extern ArcEffectNodesRebuildNode *arena_allocate_counted_list0(int heap, unsigned int size);
extern void arena_free_list0(void *resource);

void arc_effect_nodes_rebuild(ArcEffectNodesRebuildSelf *self) {
    ArcEffectNodesRebuildNode *node;
    int done;
    int index;
    int count;

    done = 0;
    node = self->nodes_25C;
    while (node != 0) {
        ArcEffectNodesRebuildNode *old_node = node;

        node = node->next_10;
        if (old_node != 0) {
            arena_free_list0(old_node);
        }
    }

    self->nodes_25C = 0;
    self->count_22C = 0;
    node = arena_allocate_counted_list0(1, 0x18);
    node->next_10 = 0;
    index = 2;
    self->nodes_25C = node;

    count = self->manager_1C8->settings_10->count_B0 + 1;
    if (count <= 1) {
        count = 2;
    }
    self->count_22C = count;
    self->inverse_258 = 1.0f / (self->count_22C - 1);

    while (!done) {
        if (index > self->count_22C) {
            done = 1;
        } else {
            ArcEffectNodesRebuildNode *new_node = arena_allocate_counted_list0(1, 0x18);

            new_node->next_10 = node;
            node = new_node;
            index++;
            self->nodes_25C = node;
        }
    }
}
