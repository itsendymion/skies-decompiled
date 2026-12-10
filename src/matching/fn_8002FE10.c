typedef signed short s16;

typedef struct ObjectState {
    unsigned char pad_00[2];
    s16 value_02;
} ObjectState;

typedef struct Object {
    unsigned char pad_00[0x24];
    ObjectState *state_24;
} Object;

extern char battle_enemy_model_link_format[];
extern Object *battle_piece_tasks[];
extern void *battle_resource_registry;

extern s16 battle_action_id_range_group(s16 value);
extern int fn_8025CB24(char *destination, const char *format, ...);
extern void battle_registry_register_name(void *entries, const char *name, void *owner);

void battle_register_enemy_model_links(void) {
    char name[0x20];
    s16 index;

    for (index = 4; index < 12; index++) {
        if (battle_piece_tasks[index] != 0) {
            fn_8025CB24(name, battle_enemy_model_link_format,
                        battle_action_id_range_group(
                            battle_piece_tasks[index]->state_24->value_02));
            battle_registry_register_name(battle_resource_registry, name, 0);
        }
    }
}
