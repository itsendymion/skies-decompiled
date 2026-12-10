typedef struct SharedDescriptor SharedDescriptor;
typedef struct SharedObject SharedObject;

extern SharedObject *ship_route_warp_loader;
extern void *ship_route_warp_result;
extern void *ship_route_warp_arg;
extern SharedDescriptor ship_route_warp_file;

extern int stepped_loader_state(SharedObject *object);
extern void stepped_loader_release_forward(SharedObject *object);
extern void sound_track_load_and_wait(SharedDescriptor *descriptor, void *first, void *second);

int ship_shared_object_finalise_when_ready(void) {
    if (stepped_loader_state(ship_route_warp_loader) != 2) {
        return 0;
    }

    stepped_loader_release_forward(ship_route_warp_loader);
    sound_track_load_and_wait(&ship_route_warp_file, ship_route_warp_result, ship_route_warp_arg);
    return 1;
}
