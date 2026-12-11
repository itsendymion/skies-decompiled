typedef signed char s8;
typedef short s16;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct ShipPartySlotObjectPlaceArg {
    void *list;
    f32 field04;
    f32 field08;
    u32 flags;
    u32 mode;
    f32 field14;
    f32 field18;
} ShipPartySlotObjectPlaceArg;

typedef struct ShipPartySlotObjectPlaceObject {
    u8 pad00[0x14];
    f32 field14;
    f32 field18;
} ShipPartySlotObjectPlaceObject;

typedef struct ShipPartySlotObjectPlaceRecord {
    ShipPartySlotObjectPlaceObject *field00;
} ShipPartySlotObjectPlaceRecord;

typedef struct ShipPartySlotObjectPlaceState {
    u8 pad00[0x28];
    ShipPartySlotObjectPlaceRecord *field28;
} ShipPartySlotObjectPlaceState;

extern ShipPartySlotObjectPlaceState *ship_party_panel;
extern const f32 lbl_8034A538;
extern const f32 lbl_8034A548;

extern void ship_draw_sprite_group_context_f4(ShipPartySlotObjectPlaceArg *arg0);

void ship_party_slot_object_place(s8 arg0) {
    s16 x;
    s16 y;
    ShipPartySlotObjectPlaceRecord *record;
    ShipPartySlotObjectPlaceArg arg;

    if (arg0 >= 0 && arg0 < 4) {
        x = 3;
        y = 0x1A5 - (arg0 << 5);
    } else {
        x = 0x1AC;
        y = 0x1A5 - ((arg0 - 4) << 5);
    }

    record = ship_party_panel->field28;
    arg.list = record->field00;
    ((ShipPartySlotObjectPlaceObject *)arg.list)->field14 = (f32)x;
    ((ShipPartySlotObjectPlaceObject *)arg.list)->field18 = (f32)y;
    arg.field04 = lbl_8034A548;
    arg.field08 = lbl_8034A538;
    arg.flags = 0;
    arg.mode = 0;
    arg.field14 = lbl_8034A538;
    arg.field18 = lbl_8034A538;
    ship_draw_sprite_group_context_f4(&arg);
}
