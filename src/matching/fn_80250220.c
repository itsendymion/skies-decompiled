typedef struct {
    unsigned char pad[0x14];
    int value;
} Fn80250220Obj;

int fn_80250220(Fn80250220Obj *obj) {
    return obj->value;
}
