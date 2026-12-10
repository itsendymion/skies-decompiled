typedef unsigned short u16;

typedef struct LookupRequest {
    char pad_00[0x08];
    void *owner_08;
} LookupRequest;

extern LookupRequest *field_data_register(int mode, u16 value, void *field, void *path);
extern void *file_request_queue_read_with_callback(void *path, void (*callback)(void), u16 value);
extern void field_data_publish_read(void);

void *field_data_request(void *path, int value) {
    LookupRequest *request;

    request = field_data_register(0, (u16)value, 0, path);
    request->owner_08 = file_request_queue_read_with_callback(path, field_data_publish_read, (u16)value);
    return request->owner_08;
}
