typedef unsigned short u16;
typedef unsigned int u32;

typedef struct Fn8024A03CHandle {
    int index_00;
    u32 record_index_04;
    int position_08;
    int count_0c;
    u16 block_10;
} Fn8024A03CHandle;

typedef struct Fn8024A03CContext {
    char pad_00[0x0c];
    int block_size_0c;
    u16 block_count_10;
    char pad_12[0xae];
    Fn8024A03CHandle *active_handle_c0;
} Fn8024A03CContext;

typedef struct Fn8024A03CRecord {
    char pad_00[0x36];
    u16 first_block_36;
    u16 block_count_38;
    char pad_3a[0x40 - 0x3a];
} Fn8024A03CRecord;

int fn_80245844(int index, void **out_context);
int fn_802458FC(Fn8024A03CContext *context, int status);
Fn8024A03CRecord *fn_802474C4(Fn8024A03CContext *context);
u16 *fn_802470C0(Fn8024A03CContext *context);

int fn_8024A03C(Fn8024A03CHandle *handle, int count, int offset, Fn8024A03CContext **out_context) {
    Fn8024A03CContext *context;
    Fn8024A03CRecord *records;
    Fn8024A03CRecord *record;
    u16 block;
    u16 *links;

    int status = fn_80245844(handle->index_00, (void **)&context);
    if (status < 0) {
        return status;
    }

    block = handle->block_10;
    if (block < 5 || block >= context->block_count_10 ||
        context->block_count_10 * context->block_size_0c <= handle->position_08) {
        return fn_802458FC(context, -0x80);
    }

    records = fn_802474C4(context);
    record = records + handle->record_index_04;

    if (record->block_count_38 * context->block_size_0c <= offset ||
        record->block_count_38 * context->block_size_0c < offset + count) {
        return fn_802458FC(context, -0xb);
    }

    context->active_handle_c0 = handle;
    handle->count_0c = count;

    if (offset < handle->position_08) {
        handle->position_08 = 0;
        handle->block_10 = record->first_block_36;

        block = handle->block_10;
        if (block < 5 || block >= context->block_count_10) {
            return fn_802458FC(context, -6);
        }
    }

    links = fn_802470C0(context);
    while ((u32)handle->position_08 < (u32)(offset & ~(context->block_size_0c - 1))) {
        handle->position_08 += context->block_size_0c;
        handle->block_10 = links[handle->block_10];

        block = handle->block_10;
        if (block < 5 || block >= context->block_count_10) {
            return fn_802458FC(context, -6);
        }
    }

    handle->position_08 = offset;
    *out_context = context;
    return 0;
}
