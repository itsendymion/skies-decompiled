typedef unsigned char u8;
typedef unsigned short u16;

typedef struct Fn8010DE84Child {
    u8 pad_000[0x100];
    void *resource;
    u8 pad_104[0x6C];
    u16 field_170;
    u16 field_172;
} Fn8010DE84Child;

typedef struct Fn8010DE84Object {
    u8 pad_00[0x19];
    u8 state;
    u8 pad_1A[0xA];
    Fn8010DE84Child *child;
} Fn8010DE84Object;

extern void player_stand_in_child_task(Fn8010DE84Object *object);
extern void texture_cache_register_list(void *resource);

void player_stand_in_child_start_task(Fn8010DE84Object *object)
{
    if (object->state == 0) {
        Fn8010DE84Child *child = object->child;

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
