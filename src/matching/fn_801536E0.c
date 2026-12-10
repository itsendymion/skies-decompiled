typedef struct Fn801536E0State {
    int current;
    int active;
    int needsCleanup;
    char path[0x44];
} Fn801536E0State;

extern Fn801536E0State ship_file_loader;
extern void field_data_release_path(char *path);

void ship_model_loader_release_path_twin(void) {
    if (ship_file_loader.needsCleanup != 0) {
        field_data_release_path(ship_file_loader.path);
    }

    ship_file_loader.needsCleanup = 0;
    ship_file_loader.current = 0;
}
