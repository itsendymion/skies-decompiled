typedef unsigned char u8;
typedef unsigned short u16;

typedef struct PlayerStandInChildTaskChild PlayerStandInChildTaskChild;
typedef struct PlayerStandInChildTaskObject PlayerStandInChildTaskObject;

struct PlayerStandInChildTaskChild {
    u8 pad_000[0x100];
    void *resource;
    u8 pad_104[0x6C];
    u16 field_170;
    u16 field_172;
};

struct PlayerStandInChildTaskObject {
    u8 pad_00[0x19];
    u8 state;
    u8 pad_1A[0xA];
    PlayerStandInChildTaskChild *child;
};

extern void route_object_draw_with_textures(PlayerStandInChildTaskChild *child);
extern void player_act_update(PlayerStandInChildTaskObject *object);
extern void texture_cache_release_list(void *resource, int mode);
extern void texture_cache_register_list(void *resource);
extern void task_flag_finished_set(PlayerStandInChildTaskObject *object);

void player_stand_in_child_task(PlayerStandInChildTaskObject *object)
{
    PlayerStandInChildTaskChild *child = object->child;

    switch (object->state) {
    case 0:
        child->field_170 = 0;
        child->field_172 = 0;
        if (child->resource != 0) {
            texture_cache_register_list(child->resource);
        }
        object->state = 1;
        break;
    case 1:
        route_object_draw_with_textures(child);
        break;
    case 2:
        route_object_draw_with_textures(child);
        break;
    case 3:
        player_act_update(object);
        break;
    case 0xFE:
        break;
    case 0xFF:
        if (child->resource != 0) {
            texture_cache_release_list(child->resource, 0);
        }
        task_flag_finished_set(object);
        break;
    default:
        break;
    }
}
