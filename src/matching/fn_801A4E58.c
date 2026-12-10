typedef unsigned char u8;
typedef float f32;

typedef struct Fn801A4E58ParentPayload {
    u8 pad_00[0x18];
    f32 field_18;
} Fn801A4E58ParentPayload;

typedef struct Fn801A4E58Parent {
    u8 pad_00[0x24];
    Fn801A4E58ParentPayload *payload_24;
} Fn801A4E58Parent;

typedef struct Fn801A4E58Object {
    u8 pad_00[0x08];
    Fn801A4E58Parent *parent_08;
    u8 pad_0c[0x0c];
    u8 flags_18;
    u8 state_19;
    u8 pad_1a[0x0a];
    f32 *value_24;
} Fn801A4E58Object;

extern const f32 lbl_8034B6B4;
extern const f32 lbl_8034B6DC;

void save_display_fade_task(Fn801A4E58Object *self) {
    Fn801A4E58Parent *parent = self->parent_08;

    if (parent == 0) {
        self->state_19 = 0xff;
    }

    switch (self->state_19) {
    case 0:
    case 0xfe:
        {
        parent->payload_24->field_18 =
            parent->payload_24->field_18 - *self->value_24;
        if (parent->payload_24->field_18 <= lbl_8034B6DC) {
            parent->payload_24->field_18 = lbl_8034B6DC;
            self->state_19 = 0xff;
        }
        break;
        }
    case 1:
        {
        parent->payload_24->field_18 =
            parent->payload_24->field_18 + *self->value_24;
        if (parent->payload_24->field_18 >= lbl_8034B6B4) {
            parent->payload_24->field_18 = lbl_8034B6B4;
            self->state_19 = 0xff;
        }
        break;
        }
    case 0xff:
        self->flags_18 |= 0x40;
        break;
    }
}
