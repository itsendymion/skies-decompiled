typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef float f32;

typedef struct CameraSubmitRequestVector {
    f32 x;
    f32 y;
    f32 z;
} CameraSubmitRequestVector;

typedef struct CameraSubmitRequestInput {
    s16 id;
    s16 type;
    u8 pad_04[0x24];
    s32 field_28;
    u8 pad_2C[0x14];
} CameraSubmitRequestInput;

typedef struct CameraSubmitRequestCurrent {
    s32 id;
    s32 type;
    CameraSubmitRequestVector* position;
    void* context;
    f32 value;
} CameraSubmitRequestCurrent;

typedef struct CameraSubmitRequestState {
    u8 pad_00[8];
    CameraSubmitRequestVector* position;
    void* context;
} CameraSubmitRequestState;

extern CameraSubmitRequestInput camera_active_request;
extern CameraSubmitRequestCurrent camera_current_request;
extern CameraSubmitRequestState live_camera;
extern CameraSubmitRequestVector camera_request_position;
extern s32 camera_update_result;
extern f32 lbl_8034C6E0;

extern void* memcpy(void* destination, const void* source, unsigned int size);

s32 camera_submit_request(CameraSubmitRequestVector* position, void* context,
                 const CameraSubmitRequestInput* input) {
    s32 result;
    s32 id;
    s32 type;

    result = 1;
    id = input->id;
    type = input->type;
    if (camera_current_request.id > id) {
        camera_current_request.id = id;
        camera_current_request.type = type;
        camera_current_request.position = position;
        camera_current_request.context = context;
        camera_current_request.value = lbl_8034C6E0;

        if (type >= 2) {
            if (live_camera.position == position &&
                live_camera.context == context) {
                result = camera_update_result;
            } else {
                result = 0;
            }

            memcpy(&camera_active_request, input, sizeof(camera_active_request));
            camera_active_request.field_28 = -camera_active_request.field_28;
            camera_request_position.x = position->x;
            camera_request_position.y = position->y;
            camera_request_position.z = position->z;
        }
    }
    return result;
}
