typedef struct ShipModelLoaderReleasePathState {
    int current;
    int active;
    int needsCleanup;
    char path[0x44];
} ShipModelLoaderReleasePathState;

extern ShipModelLoaderReleasePathState ship_file_loader;
extern void field_data_release_path(char *path);

/* Releases the model loader's current path lookup when cleanup is pending,
 * then clears the cleanup flag and the current id (clone of ship_model_loader_release_path_twin). */
void ship_model_loader_release_path(void) {
    if (ship_file_loader.needsCleanup != 0) {
        field_data_release_path(ship_file_loader.path);
    }

    ship_file_loader.needsCleanup = 0;
    ship_file_loader.current = 0;
}
