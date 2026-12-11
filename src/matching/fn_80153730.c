typedef unsigned char u8;

typedef struct ShipModelLoaderFinishWhenReadyState {
    u8 pad_00[4];
    int active;
    int ready;
    u8 pad_0C[0x40];
    void *resource;
} ShipModelLoaderFinishWhenReadyState;

extern ShipModelLoaderFinishWhenReadyState ship_file_loader;
extern void *field_data_take_result(void *resource);

void ship_model_loader_finish_when_ready(void)
{
    if (ship_file_loader.active != 0 &&
        field_data_take_result(ship_file_loader.resource) != 0) {
        ship_file_loader.active = 0;
        ship_file_loader.ready = 1;
    }
}
