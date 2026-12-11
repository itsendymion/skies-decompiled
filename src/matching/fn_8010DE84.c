typedef unsigned char u8;
typedef unsigned short u16;

typedef struct PlayerStandInChildStartTaskChild {
    u8 pad_000[0x100];
    void *resource;
    u8 pad_104[0x6C];
    u16 field_170;
    u16 field_172;
} PlayerStandInChildStartTaskChild;

typedef struct PlayerStandInChildStartTaskObject {
    u8 pad_00[0x19];
    u8 state;
    u8 pad_1A[0xA];
    PlayerStandInChildStartTaskChild *child;
} PlayerStandInChildStartTaskObject;

extern void player_stand_in_child_task(PlayerStandInChildStartTaskObject *object);
extern void texture_cache_register_list(void *resource);

void player_stand_in_child_start_task(PlayerStandInChildStartTaskObject *object)
{
    if (object->state == 0) {
        PlayerStandInChildStartTaskChild *child = object->child;

        child->field_170 = 0;
        child->field_172 = 0;
        if (child->resource != 0) {
            texture_cache_register_list(child->resource);
        }
        object->state = 2;
    } else {
        player_stand_in_child_task(object);
    }
}
