typedef float Matrix44[4][4];

void fn_8023930C(
    Matrix44 matrix,
    float top,
    float bottom,
    float left,
    float right,
    float near,
    float far)
{
    float scale = 1.0f / (right - left);

    matrix[0][0] = 2.0f * scale;
    matrix[0][1] = 0.0f;
    matrix[0][2] = 0.0f;
    matrix[0][3] = -(right + left) * scale;

    scale = 1.0f / (top - bottom);
    matrix[1][0] = 0.0f;
    matrix[1][1] = 2.0f * scale;
    matrix[1][2] = 0.0f;
    matrix[1][3] = -(top + bottom) * scale;

    matrix[2][0] = 0.0f;
    matrix[2][1] = 0.0f;
    scale = 1.0f / (far - near);
    matrix[2][2] = -1.0f * scale;
    matrix[2][3] = -far * scale;

    matrix[3][0] = 0.0f;
    matrix[3][1] = 0.0f;
    matrix[3][2] = 0.0f;
    matrix[3][3] = 1.0f;
}
