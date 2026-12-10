typedef void (*Fn8023AC48Callback)(void);

typedef struct Fn8023AC48Context {
    char pad_00[0x38];
    Fn8023AC48Callback callback;
} Fn8023AC48Context;

void fn_8023AC48(void* arg0, Fn8023AC48Context* context) {
    if (context->callback != 0) {
        context->callback();
    }
}
