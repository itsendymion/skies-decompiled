typedef signed char s8;
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct BattleStvLoadTaskCreateForCrewPayload {
    u32 flags_00;
    u8 pad_04[0x68];
    char name_6c[0x10];
    char secondary_name_7c[0x30];
} BattleStvLoadTaskCreateForCrewPayload;

typedef struct BattleStvLoadTaskCreateForCrewNode {
    u8 pad_00[0x24];
    BattleStvLoadTaskCreateForCrewPayload *payload_24;
} BattleStvLoadTaskCreateForCrewNode;

extern void *task_layer4;
extern char battle_stv_strings[];

extern void battle_stv_load_task(void);
extern BattleStvLoadTaskCreateForCrewNode *task_set_task(void *owner, void (*callback)(void));
extern void arena_allocate_filled(void *out, int size, int value);
extern void fn_8025F120(char *dst, const char *src);
extern void battle_crew_active_selectors_ordered(s8 *output);

void battle_stv_load_task_create_for_crew(void) {
    void (*callback)(void) = battle_stv_load_task;
    void *base = battle_stv_strings;
    u8 has_low = 0;
    BattleStvLoadTaskCreateForCrewNode *node;
    s8 active[0x20];
    s8 index;
    char *source;
    char *destination;

    node = task_set_task(task_layer4, callback);
    arena_allocate_filled(&node->payload_24, 0xAC, 0);
    fn_8025F120(node->payload_24->name_6c, (char *)base + 0x68);
    node->payload_24->flags_00 |= 0x80000000U;
    node->payload_24->flags_00 |= 0x40000000U;
    battle_crew_active_selectors_ordered(active);

    for (index = 0; index < 0x16; index++) {
        if (active[index] < 0) {
            break;
        }
        if (active[index] < 0x0B) {
            has_low |= 1;
        }
    }

    destination = node->payload_24->secondary_name_7c;
    source = (char *)base + 0x80;
    if ((has_low & 1) == 0) {
        source = (char *)base + 0x74;
    }
    fn_8025F120(destination, source);
}
