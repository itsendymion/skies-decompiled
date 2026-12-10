extern void field_data_release_path(char* path);
extern void file_path_join_or_split(char* path, char* parent, char* basename);

/* Releases the lookup entry named by the base name of path (file_path_join_or_split
   splits it, field_data_release_path releases it). */
void field_data_unload_base_name(char* path) {
    char basename[0x28];

    file_path_join_or_split(path, 0, basename);
    field_data_release_path(basename);
}
