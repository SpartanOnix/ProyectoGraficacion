#ifndef _SG_H_
#define _SG_H_
#include <trx.h>
#define SHADER_BUFFER_SIZE 32
#define SG_TYPE_POINTS 0
#define SG_TYPE_LINES 1
#define SG_TYPE_TRIANGLES 2

typedef struct Vert_t {
    vec3 position;
    vec3 normal;
    vec4 color;
    vec2 texcoord;
} Vert;

typedef void (*VertShader) (vec4* out, const Vert* in, f32 buffer[SHADER_BUFFER_SIZE]);
typedef u32 (*FragShader) (vec4* out, f32 xs, f32 ys, const f32 buffer[SHADER_BUFFER_SIZE]);

typedef struct {
    VertShader v_shader;
    FragShader f_shader;
} SGProgram;

void sg_DrawBuffer(void);
void sg_SetClearColor(u32 clear_color, f32 z_clear); 
void sg_Clear(void);
void sg_PokePixel(u32 x, u32 y, u32 color);
void sg_useProgram(SGProgram* program);
void sg_viewport(u32 x, u32 y, u32 w, u32 h);
void sg_DrawArrays(u32 type, Vert *vert, u32 n);

#endif // !_SG_H_