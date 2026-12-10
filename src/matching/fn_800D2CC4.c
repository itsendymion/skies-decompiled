typedef signed char s8;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;

typedef struct Fn800D2CC4List {
    s32 count_00;
    s32 first_04;
} Fn800D2CC4List;

typedef struct Fn800D2CC4Table {
    char pad_00[0x04];
    s32 id_04;
    char pad_08[0x04];
    s32 *targets_0C;
    Fn800D2CC4List *entries_10;
    char pad_14[0x20];
    s32 generation_34;
} Fn800D2CC4Table;

typedef struct Fn800D2CC4State {
    char pad_00[0x28];
    u16 id_28;
    u16 secondary_id_2A;
    Fn800D2CC4Table *primary_2C;
    Fn800D2CC4Table *current_30;
    void *primary_container_34;
    void *container_38;
    s32 generation_3C;
} Fn800D2CC4State;

extern u8 fade_layer_request[];
extern Fn800D2CC4State fade_layer_current;

extern Fn800D2CC4Table *field_record_find_from_file_twin(u16 id, void **container);
extern Fn800D2CC4Table *field_record_find_from_file(u16 id, void **container);
extern void light_area_mark_targets(s32 generation, void *container, s32 *targets);

void light_area_switch_record(void)
{
    void *container;
    void *secondary_container;
    Fn800D2CC4Table *table;
    Fn800D2CC4Table *secondary;
    s32 id;
    void **container_slot = &fade_layer_current.container_38;
    u8 *input = fade_layer_request;

    container = *container_slot;
    table = field_record_find_from_file_twin(*(u16 *)(input + 0x28), &container);
    if (table != 0) {
        fade_layer_current.id_28 = *(u16 *)(input + 0x28);
        fade_layer_current.generation_3C++;
        if (table->entries_10->count_00 > 0) {
            id = table->entries_10->first_04;
        } else {
            id = -1;
        }
        if ((u16)id != 0xFFFF) {
            secondary_container = container;
            secondary = field_record_find_from_file((u16)id, &secondary_container);
        } else {
            secondary = 0;
        }
        if (secondary != 0) {
            fade_layer_current.secondary_id_2A = secondary->id_04;
            fade_layer_current.current_30 = secondary;
            *container_slot = secondary_container;
            secondary->generation_34 = fade_layer_current.generation_3C;
            fade_layer_current.primary_2C = table;
            fade_layer_current.primary_container_34 = container;
            if ((s8)fade_layer_request[3] != 0) {
                light_area_mark_targets(fade_layer_current.generation_3C, container, table->targets_0C);
            }
        } else {
            fade_layer_current.secondary_id_2A = *(u16 *)(input + 0x28);
            fade_layer_current.primary_2C = 0;
            fade_layer_current.current_30 = table;
            fade_layer_current.primary_container_34 = 0;
            *container_slot = container;
        }
        table->generation_34 = fade_layer_current.generation_3C;
        light_area_mark_targets(fade_layer_current.generation_3C, *container_slot, fade_layer_current.current_30->targets_0C);
    } else {
        fade_layer_current.id_28 = 0xFFFF;
        fade_layer_current.secondary_id_2A = 0xFFFF;
        fade_layer_current.current_30 = 0;
        fade_layer_current.primary_2C = 0;
        *container_slot = 0;
        fade_layer_current.primary_container_34 = 0;
    }
}
