typedef unsigned int u32;

typedef struct ShipAttachmentAttachResourceState {
    char pad0[0x4];
    void *handle;
    int timer;
    void *entry;
} ShipAttachmentAttachResourceState;

extern void *field_index_spawned_object(u32 id);
extern void ship_resource_hook_missing_empty(u32 id);
extern void script_request_queue(void *handle);
extern void script_request_queue_tag1(void *handle);
extern void *memset(void *dest, int value, unsigned long count);
extern void ship_record20_clear(void *self);

/* Attaches the resource for `id` to an attachment sub-state for 120 frames,
 * releasing any previous one. Returns 0 only when the id does not resolve. */
int ship_attachment_attach_resource(ShipAttachmentAttachResourceState *self, u32 id) {
    void *entry;

    if (id != 0) {
        if (self->entry != 0) {
            script_request_queue(self->handle);
            self->entry = 0;
        }

        entry = field_index_spawned_object(id);
        if (entry != 0) {
            self->entry = entry;
            self->handle = (void *)id;
            script_request_queue_tag1(self->handle);
            /* 120 frames */
            self->timer = 0x78;
        } else {
            /* empty stub in retail (stripped diagnostic) */
            ship_resource_hook_missing_empty(id);
            return 0;
        }
    }

    return 1;
}

/* Ends the current attachment, if any. */
void ship_attachment_release(ShipAttachmentAttachResourceState *self) {
    if (self->entry != 0) {
        script_request_queue(self->handle);
        self->entry = 0;
    }
}

/* Constructs a 0x24-byte attachment sub-state (zeroed, +0x10 record cleared). */
void ship_attachment_init(void *self) {
    memset(self, 0, 0x24);
    ship_record20_clear((char *)self + 0x10);
}
