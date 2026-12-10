typedef struct Fn802474C4Context {
    char pad_00[0x84];
    void* record_table_84;
} Fn802474C4Context;

void* fn_802474C4(Fn802474C4Context* context) {
    return context->record_table_84;
}
