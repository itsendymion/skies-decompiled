typedef float Matrix44[4][4];

void fn_80239270(
    Matrix44 matrix,
    float top,
    float bottom,
    float left,
    float right,
    float near,
    float far)
{
    float scale = 1.0f / (right - left);

    matrix[0][0] = (2.0f * near) * scale;
    matrix[0][1] = 0.0f;
    matrix[0][2] = (right + left) * scale;
    matrix[0][3] = 0.0f;

    scale = 1.0f / (top - bottom);
    matrix[1][0] = 0.0f;
    matrix[1][1] = (2.0f * near) * scale;
    matrix[1][2] = (top + bottom) * scale;
    matrix[1][3] = 0.0f;

    matrix[2][0] = 0.0f;
    matrix[2][1] = 0.0f;
    scale = 1.0f / (far - near);
    matrix[2][2] = -near * scale;
    matrix[2][3] = -(far * near) * scale;

    matrix[3][0] = 0.0f;
    matrix[3][1] = 0.0f;
    matrix[3][2] = -1.0f;
    matrix[3][3] = 0.0f;
}
