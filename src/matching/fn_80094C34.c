typedef signed short s16;
typedef unsigned short u16;

typedef struct CameraProbeHeightValidObject {
    float field_00;
    float field_04;
    float field_08;
    float field_0C;
    float field_10;
    s16 field_14;
    s16 field_16;
    u16 field_18;
    u16 flags_1A;
} CameraProbeHeightValidObject;

extern const float lbl_80348B98;

int camera_probe_height_valid(CameraProbeHeightValidObject *object) {
    int result = 0;
    float delta;
    float field_04;

    if (object->field_16 != 0 && object->field_14 == 0) {
        if ((object->flags_1A & 0x1800) != 0x1800) {
            result = 1;
        }
        goto done;
    }

    if (object->field_16 != 0 && object->field_14 != 0) {
        if ((object->flags_1A & 0x0400) != 0) {
            result = 1;
            goto done;
        }
        if ((object->flags_1A & 0x1800) == 0x1800) {
            goto done;
        }

        delta = object->field_0C;
        field_04 = object->field_04;
        delta -= field_04;
        if (lbl_80348B98 < delta) {
            result = 1;
            goto done;
        }
        if ((object->field_18 & 0x0400) != 0) {
            result = 1;
            goto done;
        }

        delta = field_04;
        delta -= object->field_10;
        if (lbl_80348B98 < delta) {
            result = 1;
            goto done;
        }
    }

done:
    return result;
}
