typedef struct Fn801C6384Owner Fn801C6384Owner;

extern void loader_release(Fn801C6384Owner *arg0);

void stepped_loader_release_forward(Fn801C6384Owner *arg0) {
    loader_release(arg0);
}
