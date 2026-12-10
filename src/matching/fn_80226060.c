typedef unsigned char u8;

typedef struct Fn80226060Object Fn80226060Object;
typedef void (*Fn80226060Callback)(Fn80226060Object *object);

struct Fn80226060Object {
    Fn80226060Callback callback_00;
    u8 pad_04[0x14];
    u8 flags_18;
    u8 field_19;
};

int task_release(Fn80226060Object *object)
{
    int released = 0;
    Fn80226060Callback callback;

    if (object != 0) {
        if ((object->flags_18 & 8) != 0) {
            callback = object->callback_00;
            if (callback != 0) {
                object->field_19 = 0xFF;
                callback(object);
                released = 1;
                goto finish;
            }
        }

        if (object->callback_00 != 0) {
            object->flags_18 |= 0x40;
        }

finish:
        object->flags_18 |= 0x10;
        return released;
    }

    return (int)object;
}
