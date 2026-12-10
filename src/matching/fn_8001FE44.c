typedef signed char s8;
typedef signed short s16;
typedef unsigned char u8;
typedef unsigned int u32;
typedef struct Record { s16 kind, type, slot, reserved; u32 flags; u32 word0C; float first, second; } Record;
typedef struct Header { u8 pad[0x10]; char *name; u8 tail[0x38]; } Header;
typedef struct Node Node;
typedef struct State {
    s8 kind; u8 pad01; s16 id;
    u8 pad04[0xD8]; Record *records;
    u8 padE0[0xC]; int flags;
    u8 padF0[0x38]; float second, first;
    u8 pad130[0xAC]; Node *parent;
} State;
typedef struct Payload { Header header; State *state; u8 tail[8]; } Payload;
struct Node { u8 pad[0x24]; Payload *payload; };
typedef struct Descriptor { u32 first; Header *header; } Descriptor;
typedef struct Input { u32 first; Descriptor *descriptor; u32 word08; Record *records; } Input;
typedef struct ParentState { s16 kind, id; } ParentState;
typedef struct ParentNode { u8 pad[0x24]; ParentState *state; } ParentNode;
extern Node *battle_character_tasks[];
extern Node *battle_state[];
extern void *task_layer4;
extern void *battle_task_kind_callback(s16);
extern Node *task_set_task(void *, void *);
extern void arena_allocate_filled(void *, int, int);
extern int fn_8025F1F4(const char *);

static inline s16 first_record(Record *record)
{
    s16 i;
    i = 0;
    for (;;) {
        if (record->type == 3) break;
        if (record->type == 0) return i;
        record++;
        i++;
    }
    return -1;
}

void battle_character_create_object(Input *input)
{
    Record *records;
    s16 index;
    Node *node;
    Payload *payload;
    State *state;
    s16 slot;
    s8 i;
    char digits[4];
    int id;
    Descriptor *descriptor;

    descriptor = input->descriptor;
    records = input->records;
    index = first_record(records);
    while (index < 0) {}
    slot = records[index].slot;
    node = task_set_task(task_layer4, battle_task_kind_callback(slot));
    arena_allocate_filled(&node->payload, 0x58, 0);
    payload = node->payload;
    payload->header = *descriptor->header;
    arena_allocate_filled(&payload->state, 0x29C, 0);
    state = payload->state;
    state->records = records;
    state->second = records[index].second;
    state->first = records[index].first;
    if (records[index].flags & 0x400000) state->flags |= 0x200000;
    switch (slot) {
    case 0x11:
        battle_character_tasks[13] = node;
        state->kind = 13;
        state->id = 0;
        break;
    default:
        for (i = 0; i < 12; i++) {
            if (battle_character_tasks[i] == 0) {
                battle_character_tasks[i] = node;
                break;
            }
        }
        state->parent = battle_state[2];
        if (state->parent) {
            ParentState *parent;
            parent = ((ParentNode *)state->parent)->state;
            state->kind = parent->kind;
            state->id = parent->id;
        } else {
            char *name;
            name = node->payload->header.name;
            digits[0] = name[14];
            digits[1] = name[15];
            digits[2] = name[16];
            digits[3] = 10;
            id = fn_8025F1F4(digits);
            switch ((s8)node->payload->header.name[13]) {
            case 'g': case 'G': id += 0x80; break;
            }
            state->id = id;
        }
        break;
    }
}
