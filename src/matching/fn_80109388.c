extern void light_area_mark_file(void *value);
extern void *field_data_register(int mode, int id, void *value, const char *name);

int light_area_file_register(int id, void *value)
{
    int result;

    if (id == -1 || value == 0) {
        return 0;
    }
    light_area_mark_file(value);
    result = 1;
    if (field_data_register(0, id, value, 0) == 0) {
        result = 0;
    }
    return result;
}
