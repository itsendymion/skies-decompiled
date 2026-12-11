typedef signed int s32;
typedef unsigned char u8;

typedef struct ShipModelLoaderStartLoader {
    s32 id_00;
    s32 active_04;
    s32 handle_08;
    char name_0C[0x40];
    void *result_4C;
} ShipModelLoaderStartLoader;

extern ShipModelLoaderStartLoader ship_file_loader;
extern char ship_model_path_prefix[];

extern void *field_index_spawned_object(s32 id);
extern void field_data_release_path(char *name);
extern void fn_8025F120(char *dst, const char *src);
extern void *field_data_request(char *name, s32 limit);

void ship_model_loader_start(s32 id)
{
    char *name = ship_file_loader.name_0C;

    if (field_index_spawned_object(id) != 0) {
        return;
    }
    if (ship_file_loader.handle_08 != 0) {
        field_data_release_path(name);
    }
    ship_file_loader.handle_08 = 0;
    ship_file_loader.id_00 = 0;
    fn_8025F120(name, ship_model_path_prefix);
    name[0x0A] = '0' + id / 10000;
    name[0x0B] = '0' + (id % 10000) / 1000;
    name[0x0C] = '0' + (id % 1000) / 100;
    name[0x0D] = '0' + (id % 100) / 10;
    name[0x0E] = '0' + id % 10;
    name[0x0F] = '.';
    name[0x10] = 'm';
    name[0x11] = 'l';
    name[0x12] = 'd';
    name[0x13] = 0;
    ship_file_loader.result_4C = field_data_request(name, 0x7FFF);
    ship_file_loader.active_04 = 1;
    ship_file_loader.handle_08 = 0;
    ship_file_loader.id_00 = id;
}
