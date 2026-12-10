typedef unsigned char u8;
typedef unsigned short u16;

typedef struct Fn800B77E4Node Fn800B77E4Node;
typedef struct Fn800B77E4Manager Fn800B77E4Manager;
typedef struct Fn800B77E4Settings Fn800B77E4Settings;
typedef struct Fn800B77E4Self Fn800B77E4Self;

struct Fn800B77E4Node {
    u8 pad_00[0x10];
    Fn800B77E4Node *next_10;
};

struct Fn800B77E4Settings {
    u8 pad_00[0xB0];
    int count_B0;
};

struct Fn800B77E4Manager {
    u8 pad_00[0x10];
    Fn800B77E4Settings *settings_10;
};

struct Fn800B77E4Self {
    u8 pad_000[0x1C8];
    Fn800B77E4Manager *manager_1C8;
    u8 pad_1CC[0x22C - 0x1CC];
    u16 count_22C;
    u8 pad_22E[0x258 - 0x22E];
    float inverse_258;
    Fn800B77E4Node *nodes_25C;
};

extern Fn800B77E4Node *arena_allocate_counted_list0(int heap, unsigned int size);
extern void arena_free_list0(void *resource);

void arc_effect_nodes_rebuild(Fn800B77E4Self *self) {
    Fn800B77E4Node *node;
    int done;
    int index;
    int count;

    done = 0;
    node = self->nodes_25C;
    while (node != 0) {
        Fn800B77E4Node *old_node = node;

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
            Fn800B77E4Node *new_node = arena_allocate_counted_list0(1, 0x18);

            new_node->next_10 = node;
            node = new_node;
            index++;
            self->nodes_25C = node;
        }
    }
}
