typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct Fn800C69CCBlock {
    f32 value_38;
    f32 value_3C;
    u8 pad_40[0x10];
    f32 value_50;
    f32 value_54;
    f32 value_58;
} Fn800C69CCBlock;

typedef struct Fn800C69CCRoute {
    u8 pad_00[0x38];
    Fn800C69CCBlock block_38;
    u8 pad_5C[0xA4];
    void *resource_100;
    u8 pad_104[0x64];
    u16 index_168;
    u8 pad_16A[4];
    u16 state_16E;
    u8 pad_170[0x10];
    s32 count_180;
    u8 pad_184[0x44];
    void *group_1C8;
} Fn800C69CCRoute;

typedef struct Fn800C69CCObject {
    u8 pad_00[0x19];
    u8 status_19;
    u8 pad_1A[0xA];
    Fn800C69CCRoute *route_24;
} Fn800C69CCObject;

typedef struct Fn800C69CCController {
    u32 value_00;
    u32 value_04;
    u32 flags_08;
} Fn800C69CCController;

typedef struct Fn800C69CCGlobal {
    u8 pad_00[0x38];
    Fn800C69CCBlock block_38;
} Fn800C69CCGlobal;

extern Fn800C69CCController *pad_record_table[];
extern Fn800C69CCGlobal *player_actor;
extern const f32 lbl_80349160;
extern const f32 lbl_8034915C;

extern void texture_cache_register_list(void *resource);
extern void texture_cache_release_list(void *resource, s32 mode);
extern Fn800C69CCObject *route_actor_task_spawn(void *allocator, void (*kind)(void));
extern void words_copy_block(void *destination, const void *source, s32 length);
extern void route_task_release(Fn800C69CCObject *object);
extern void field_object_flash_sequence(void);

void field_object_spawn_flashes(Fn800C69CCObject *object)
{
    Fn800C69CCObject *task;
    Fn800C69CCRoute *route;

    switch (object->status_19) {
    case 0:
        texture_cache_register_list(object->route_24->resource_100);
        object->status_19 = 1;
        break;
    case 1:
        if ((pad_record_table[0]->flags_08 & 0x400) != 0) {
            task = route_actor_task_spawn(object, field_object_flash_sequence);
            route = task->route_24;
            route->state_16E = 3;
            words_copy_block(&route->block_38, &player_actor->block_38, 0x24);
            {
                const f32 *second = &lbl_8034915C;
                const f32 *first = &lbl_80349160;

                route->block_38.value_3C = *first;
                route->block_38.value_54 = *second;
                route->block_38.value_58 = *second;
                route->block_38.value_50 = *second;
            }
            route->resource_100 = object->route_24->resource_100;
            route->group_1C8 = object->route_24->group_1C8;
            route->index_168 = object->route_24->count_180++;
            if (object->route_24->count_180 > 2) {
                object->route_24->count_180 = 0;
            }
        }
        break;
    case 0xFE:
        break;
    case 0xFF:
        texture_cache_release_list(object->route_24->resource_100, 0);
        route_task_release(object);
        break;
    }
}
