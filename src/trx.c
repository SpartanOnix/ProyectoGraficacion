#include <trx.h>
#include <math.h>

vec3* vec3_add(vec3* dest, const vec3* v, const vec3* u) {
    dest->x = v->x + u->x;
    dest->y = v->y + u->y;
    dest->z = v->z + u->z;
    return dest;
}

vec3* vec3_sub(vec3* dest, const vec3* v, const vec3* u) {
    dest->x = v->x - u->x;
    dest->y = v->y - u->y;
    dest->z = v->z - u->z;
    return dest;
}

vec3* vec3_mul(vec3* dest, const vec3* v, const vec3* u) {
    dest->x = v->x * u->x;
    dest->y = v->y * u->y;
    dest->z = v->z * u->z;
    return dest;
}

vec3* vec3_smul(vec3* dest, float k, const vec3* v) {
    dest->x = k * v->x;
    dest->y = k * v->y;
    dest->z = k * v->z;
    return dest;
}

int vec3_eq(const vec3* u, const vec3* v) {
    return (u->x == v->x) && (u->y == v->y) && (u->z == v->z);
}

vec3* vec3_clamp(vec3* v, float a, float b) { // hacer uno con vec4
    if (v->x < a) v->x = a;
    if (v->x > b) v->x = b;
    if (v->y < a) v->y = a;
    if (v->y > b) v->y = b;
    if (v->z < a) v->z = a;
    if (v->z > b) v->z = b;
    return v;
}

vec3* vec3_lerp(vec3* dest, const vec3* v, const vec3* u, f32 a) {
    dest->x = v->x + a * (u->x - v->x);
    dest->y = v->y + a * (u->y - v->y);
    dest->z = v->z + a * (u->z - v->z);
    return dest;
}

float vec3_dot(const vec3* v, const vec3* u) {
    return v->x * u->x + v->y * u->y + v->z * u->z;
}

vec3* vec3_cross(vec3* dest, const vec3* v, const vec3* u) {
    dest->x = v->y * u->z - v->z * u->y;
    dest->y = v->z * u->x - v->x * u->z;
    dest->z = v->x * u->y - v->y * u->x;
    return dest;
}

vec3* vec3_reflect(vec3* dest, const vec3* m, const vec3* p) {
    float dot = vec3_dot(m, p);
    dest->x = p->x - 2 * dot * m->x;
    dest->y = p->y - 2 * dot * m->y;
    dest->z = p->z - 2 * dot * m->z;
    return dest;
}

void vec3_normalize(vec3* v) {
    float len = v->x * v->x + v->y * v->y + v->z * v->z;
    if (len > 0) {
        len = 1.0f / sqrtf(len);
        v->x *= len;
        v->y *= len;
        v->z *= len;
    }
}

vec3* vec3_matMul(vec3* dest, const mat3* m, const vec3* p) {
    dest->x = m->m[0][0] * p->x + m->m[0][1] * p->y + m->m[0][2] * p->z;
    dest->y = m->m[1][0] * p->x + m->m[1][1] * p->y + m->m[1][2] * p->z;
    dest->z = m->m[2][0] * p->x + m->m[2][1] * p->y + m->m[2][2] * p->z;
    return dest;
}

vec3* vec3_mat3Mul(vec3* dest, const mat4* m, const vec3* p) {
    dest->x = m->m[0][0] * p->x + m->m[0][1] * p->y + m->m[0][2] * p->z + m->m[0][3] * 1.0f;
    dest->y = m->m[1][0] * p->x + m->m[1][1] * p->y + m->m[1][2] * p->z + m->m[1][3] * 1.0f;
    dest->z = m->m[2][0] * p->x + m->m[2][1] * p->y + m->m[2][2] * p->z + m->m[2][3] * 1.0f;
    return dest;
}

float vec3_mat4Mul(vec3* dest, const mat4* m, const vec3* p) {
    float w = m->m[3][0] * p->x + m->m[3][1] * p->y + m->m[3][2] * p->z + m->m[3][3] * 1.0f;
    dest->x = m->m[0][0] * p->x + m->m[0][1] * p->y + m->m[0][2] * p->z + m->m[0][3] * 1.0f;
    dest->y = m->m[1][0] * p->x + m->m[1][1] * p->y + m->m[1][2] * p->z + m->m[1][3] * 1.0f;
    dest->z = m->m[2][0] * p->x + m->m[2][1] * p->y + m->m[2][2] * p->z + m->m[2][3] * 1.0f;
    return w;
}

vec3* vec3_homogenize(vec3* v, float w) {
    if (w != 0.0f) {
        v->x /= w;
        v->y /= w;
        v->z /= w;
    }
    return v;
}

vec4* vec4_normalize(vec4* v) {
    float len = v->x * v->x + v->y * v->y + v->z * v->z + v->w * v->w;
    if (len > 0) {
        len = 1.0f / sqrtf(len);
        v->x *= len;
        v->y *= len;
        v->z *= len;
        v->w *= len;
    }
    return v;
}

vec4* vec4_mat4Mul(vec4* dest, const mat4* m, const vec4* p) {
    dest->x = m->m[0][0] * p->x + m->m[0][1] * p->y + m->m[0][2] * p->z + m->m[0][3] * p->w;
    dest->y = m->m[1][0] * p->x + m->m[1][1] * p->y + m->m[1][2] * p->z + m->m[1][3] * p->w;
    dest->z = m->m[2][0] * p->x + m->m[2][1] * p->y + m->m[2][2] * p->z + m->m[2][3] * p->w;
    dest->w = m->m[3][0] * p->x + m->m[3][1] * p->y + m->m[3][2] * p->z + m->m[3][3] * p->w;
    return dest;
}

vec4* vec4_homogenize(vec4* v) {
    if (v->w != 0.0f) {
        v->x /= v->w;
        v->y /= v->w;
        v->z /= v->w;
        v->w = 1.0f;
    }
    return v;
}

void mat4_identity(mat4* m) {
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            m->m[i][j] = (i == j) ? 1.0f : 0.0f;
        }
    }
}

void mat4_mul(mat4* dest, const mat4* m1, const mat4* m2) {
    mat4 result;
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            result.m[i][j] = m1->m[i][0] * m2->m[0][j] +
                              m1->m[i][1] * m2->m[1][j] +
                              m1->m[i][2] * m2->m[2][j] +
                              m1->m[i][3] * m2->m[3][j];
        }
    }
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            dest->m[i][j] = result.m[i][j];
        }
    }
}

void mat4_normalMat(mat3* dest, const mat4* m) {
    dest->m[0][0] = m->m[0][0]; dest->m[0][1] = m->m[0][1]; dest->m[0][2] = m->m[0][2];
    dest->m[1][0] = m->m[1][0]; dest->m[1][1] = m->m[1][1]; dest->m[1][2] = m->m[1][2];
    dest->m[2][0] = m->m[2][0]; dest->m[2][1] = m->m[2][1]; dest->m[2][2] = m->m[2][2];
}

void mat4_translate(mat4* m, vec3* v) {
    mat4 t;
    mat4_identity(&t);
    t.m[0][3] = v->x;
    t.m[1][3] = v->y;
    t.m[2][3] = v->z;
    mat4_mul(m, m, &t);
}

void mat4_rotate(mat4* m, vec3* v, float angle) {
    vec3_normalize(v);
    mat4 r;
    float c = cosf(angle);
    float s = sinf(angle);
    float t = 1.0f - c;

    r.m[0][0] = (t * v->x * v->x) + c;
    r.m[0][1] = t * v->x * v->y - s * v->z;
    r.m[0][2] = t * v->x * v->z + s * v->y;
    r.m[0][3] = 0.0f;

    r.m[1][0] = t * v->y * v->x + s * v->z;
    r.m[1][1] = t * v->y * v->y + c;
    r.m[1][2] = t * v->y * v->z - s * v->x;
    r.m[1][3] = 0.0f;

    r.m[2][0] = t * v->z * v->x - s * v->y;
    r.m[2][1] = t * v->z * v->y + s * v->x;
    r.m[2][2] = t * v->z * v->z + c;
    r.m[2][3] = 0.0f;

    r.m[3][0] = 0.0f;
    r.m[3][1] = 0.0f;
    r.m[3][2] = 0.0f;
    r.m[3][3] = 1.0f;

    mat4_mul(m, m, &r);
}

void mat4_scale(mat4* m, vec3* v) {
    mat4 s;
    mat4_identity(&s);
    s.m[0][0] = v->x;
    s.m[1][1] = v->y;
    s.m[2][2] = v->z;
    mat4_mul(m, m, &s);
}

void mat4_ortho(mat4* m, float left, float right, float bottom, float top, float near, float far) {
    mat4_identity(m);
    m->m[0][0] = 2.0f / (right - left);
    m->m[1][1] = 2.0f / (top - bottom);
    m->m[2][2] = -2.0f / (far - near);
    m->m[0][3] = -(right + left) / (right - left);
    m->m[1][3] = -(top + bottom) / (top - bottom);
    m->m[2][3] = -(far + near) / (far - near);
}

void mat4_perspective(mat4* m, float fov, float aspect, float near, float far) {
    float f = 1.0f / tanf(fov / 2.0f);
    mat4_identity(m);
    m->m[0][0] = f / aspect;
    m->m[1][1] = f;
    m->m[2][2] = (far + near) / (near - far);
    m->m[2][3] = (2.0f * far * near) / (near - far);
    m->m[3][2] = -1.0f;
    m->m[3][3] = 0.0f;
}