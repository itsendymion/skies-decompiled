typedef struct Float4 {
    float x;
    float y;
    float z;
    float w;
} Float4;

extern Float4 scene_diffuse_offset;

void chunk_cpu_set_four_values(Float4* value) {
    scene_diffuse_offset.x = value->x;
    scene_diffuse_offset.y = value->y;
    scene_diffuse_offset.z = value->z;
    scene_diffuse_offset.w = value->w;
}
