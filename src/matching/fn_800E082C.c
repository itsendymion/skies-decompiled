typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

extern f32 lbl_80349698;
extern const f32 lbl_803496BC;

typedef struct {
    char pad[0x28];
    u32 field_28;
} Inner800E082C;

typedef struct {
    char pad[0x10];
    Inner800E082C *field_10;
} Parent800E082C;

typedef struct {
    char pad[0x114];
    s32 field_114;
    char pad_118[0x4c];
    f32 field_164;
    char pad_168[0x60];
    Parent800E082C *field_1c8;
    char pad_1cc[0x88];
    f32 field_254;
} Record800E082C;

extern s32 route_parameter_count_at_least(Record800E082C *arg0, s32 arg1);

void door_turn_begin_return(Record800E082C *arg0) {
    if (arg0 != 0) {
        if (route_parameter_count_at_least(arg0, 0xB) != 0) {
            if ((&arg0->field_164 != 0) && (&arg0->field_254 != 0)) {
                arg0->field_254 = lbl_80349698;
                arg0->field_164 = (f32)arg0->field_1c8->field_10->field_28 / lbl_803496BC;

                if ((short)arg0->field_114 > 0) {
                    arg0->field_164 = -arg0->field_164;
                }
            }
        }
    }
}
