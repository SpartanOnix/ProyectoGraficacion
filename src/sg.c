#include <sg.h>
#include <math.h>

u32 fb[640 * 480];
u32 clear_color;
u32 color;

struct viewport {
	u32 x, y, w, h;
} vp;

SGProgram shader_program;

void sg_DrawBuffer(void) {
	OSW_VideoDrawBuffer(fb, 640, 480);
}

void sg_SetClearColor(int c) {
	clear_color = c;
}

void sg_Clear(void) {
    for (u32 i = 0; i < 640 * 480; i++) {
		fb[i] = clear_color;
	}
}

void sg_useProgram(SGProgram* program) {
	shader_program.v_shader = program->v_shader;
	shader_program.f_shader = program->f_shader;
}

void sg_viewport(u32 x, u32 y, u32 w, u32 h) {
	vp.x = x; vp.y = y; vp.w = w; vp.h = h;
}

void sg_PokePixel(u32 x, u32 y, u32 color) {
	if(x <= 640 && y <= 480){
		fb[y * 640 + x] = color;
	}
}

void sg_def_vert_shader(vec4* v_out, const Vert* v_in, f32 buffer[SHADER_BUFFER_SIZE]){
	// Simple passthrough vertex shader
	if(shader_program.v_shader != NULL){
		shader_program.v_shader(v_out, v_in, buffer);
		return;
	} else {
		v_out->x = v_in->position.x;
		v_out->y = v_in->position.y;
		v_out->z = v_in->position.z;
	    v_out->w = 1.0f;
		buffer[0] = v_in->color.x;
		buffer[1] = v_in->color.y;
		buffer[2] = v_in->color.z;
	}
}

u32 def_frag_shader(vec4* color, f32 xs, f32 ys, const f32 buffer[SHADER_BUFFER_SIZE]){
	// Simple fragment shader that outputs a solid color
	if(shader_program.f_shader != NULL){
		return shader_program.f_shader(color, xs, ys, buffer);
	} else {
		color->x = buffer[0]; 
		color->y = buffer[1]; 
		color->z = buffer[2]; 
		color->w = 1.0f; 
		return 1;
	}
}

 void sg_DrawPoints(Vert *vert, u32 n) {
	vec4 color;
	f32 buffer[SHADER_BUFFER_SIZE];
	vec4 v_out;
	for (int i = 0; i < n; i++) {
		Vert v = vert[i];
		sg_def_vert_shader(&v_out, &v, buffer); //aplicamos el vertex shader

		if(v_out.x > -v_out.w && v_out.x < v_out.w && v_out.y > -v_out.w && v_out.y < v_out.w){
			
			//definimos viewport
			f32 xs = ((v_out.x + 1.0f) * (vp.w / 2.0f) + vp.x);
			f32 ys = ((-v_out.y + 1.0f) * (vp.h / 2.0f) + vp.y);

			//printf("Point at (%f, %f)\n", xs, ys);
			def_frag_shader(&color, xs, ys, buffer); //aplicamos el fragment shader
			vec3_clamp((vec3*)&color, 0.0f, 1.0f);
			// mover los bits a u32
			u32 c;
			u32 r = (u32)(color.x * 255.0f);
			u32 g = (u32)(color.y * 255.0f);
			u32 b = (u32)(color.w * 255.0f);
			u32 color = (b << 16) | (g << 8) | r;
			// Pintar el pixel
			sg_PokePixel((u32)xs, (u32)ys, color);
		}
	}
} 

void sg_Bresenham(s32 x0, s32 y0, s32 x1, s32 y1, f32 buffer1[SHADER_BUFFER_SIZE], f32 buffer2[SHADER_BUFFER_SIZE]) {
    f32 buffer3[SHADER_BUFFER_SIZE] = {0};
	vec4 color;
	s32 dx = abs((s32)x1 - (s32)x0);
    s32 sx = x0 < x1 ? 1 : -1;
    s32 dy = -abs((s32)y1 - (s32)y0);
    s32 sy = y0 < y1 ? 1 : -1;
    s32 err = dx + dy;

	f32 incremento = 1.0f / (sqrtf((f32)(dx*dx + dy*dy)));
	f32 t = 0.0f;
    while (1) {
		for(int i = 0; i < SHADER_BUFFER_SIZE; i++){
			buffer3[i] = (1.0f - t) * buffer1[i] + t * buffer2[i];
		}
		def_frag_shader(&color, x0, y0, buffer3); //aplicamos el fragment shader
		vec3_clamp((vec3*)&color, 0.0f, 1.0f);
			// mover los bits a u32
		u32 c;
		u32 r = (u32)(color.x * 255.0f);
		u32 g = (u32)(color.y * 255.0f);
		u32 b = (u32)(color.w * 255.0f);
		u32 color = (b << 16) | (g << 8) | r;
        sg_PokePixel(x0, y0, color);
		t += incremento;
        if (x0 == x1 && y0 == y1) break;
        s32 e2 = 2 * err;
        if (e2 >= dy) {
            err += dy;
            x0 += sx;
        }
        if (e2 <= dx) {
            err += dx;
            y0 += sy;
        }
    }
}

void sg_DrawLines(Vert *vert, u32 n) {
	vec4 color;
	f32 buffer1[SHADER_BUFFER_SIZE];
	f32 buffer2[SHADER_BUFFER_SIZE];
	vec4 v_out;
	for (int i = 0; i < n; i+=2) {
		Vert v0 = vert[i];
		Vert v1 = vert[i+1];
		sg_def_vert_shader(&v_out, &v0, buffer1); //aplicamos el vertex shader
		vec4 v_out1;
		sg_def_vert_shader(&v_out1, &v1, buffer2); //aplicamos el vertex shader

		//if(v_out.x > -v_out.w && v_out.x < v_out.w && v_out.y > -v_out.w && v_out.y < v_out.w &&
		  // v_out1.x > -v_out1.w && v_out1.x < v_out1.w && v_out1.y > -v_out1.w && v_out1.y < v_out1.w){
			
			//definimos viewport
			f32 xs0 = ((v_out.x + 1.0f) * (vp.w / 2.0f) + vp.x);
			f32 ys0 = ((-v_out.y + 1.0f) * (vp.h / 2.0f) + vp.y);
			f32 xs1 = ((v_out1.x + 1.0f) * (vp.w / 2.0f) + vp.x);
			f32 ys1 = ((-v_out1.y + 1.0f) * (vp.h / 2.0f) + vp.y);
			
			// Pintar el pixel
			//printf("Line from (%f, %f) to (%f, %f)\n", xs0, ys0, xs1, ys1);
			sg_Bresenham((s32)xs0, (s32)ys0, (s32)xs1, (s32)ys1, buffer1, buffer2);
		//}
	}
}

f32 sg_areaTriangle(f32 Ax, f32 Ay, f32 Bx, f32 By, f32 Cx, f32 Cy) {
	f32 AB_x = Bx - Ax;
    f32 AB_y = By - Ay;
	f32 AC_x = Cx - Ax;
    f32 AC_y = Cy - Ay;
	return (AB_x * AC_y - AB_y * AC_x);
}

void sg_bresenham_triangle(s32 x0, s32 y0, s32 x1, s32 y1, s32 x2, s32 y2, f32 buffer1[SHADER_BUFFER_SIZE], f32 buffer2[SHADER_BUFFER_SIZE], f32 buffer3[SHADER_BUFFER_SIZE]) {
	f32 buffer4[SHADER_BUFFER_SIZE] = {0};
	vec4 color;
	f32 areaTriangulo = sg_areaTriangle((f32)x0, (f32)y0, (f32)x1, (f32)y1, (f32)x2, (f32)y2);
	f32 area1 = 0.0f;
	f32 area2 = 0.0f;
	f32 area3 = areaTriangulo;
	s32 posx = x0;
	s32 posy = y0;
	s32 dx = abs((s32)x1 - (s32)x0);
    s32 sx = x0 < x1 ? 1 : -1;
    s32 dy = -abs((s32)y1 - (s32)y0);
    s32 sy = y0 < y1 ? 1 : -1;
    s32 err = dx + dy;
    while (1) {
		s32 temp_posx = posx;
        if (posx == x1 && posy == y1) break;
        s32 e2 = 2 * err;
        if (e2 >= dy) {
            err += dy;
            posx += sx;
        }
        if (e2 <= dx) {
			area1 = sg_areaTriangle((f32)temp_posx, (f32)posy, (f32)x1, (f32)y1, (f32)x2, (f32)y2);
			area2 = sg_areaTriangle((f32)x0, (f32)y0, (f32)temp_posx, (f32)posy, (f32)x2, (f32)y2);
			area3 = sg_areaTriangle((f32)x0, (f32)y0, (f32)x1, (f32)y1, (f32)temp_posx, (f32)posy);
			do{
				f32 t1 = (area1 / areaTriangulo);
				f32 t2 = (area2 / areaTriangulo);
				f32 t3 = 1.0f - t1 - t2;
				for(int i = 0; i < SHADER_BUFFER_SIZE; i++){
					buffer4[i] = t1 * buffer1[i] + t2 * buffer2[i] + t3 * buffer3[i];
				}
				def_frag_shader(&color, temp_posx, posy, buffer4); //aplicamos el fragment shader
				vec3_clamp((vec3*)&color, 0.0f, 1.0f);
				// mover los bits a u32
				u32 c;
				u32 r = (u32)(color.x * 255.0f);
				u32 g = (u32)(color.y * 255.0f);
				u32 b = (u32)(color.z * 255.0f);
				u32 color = (b << 16) | (g << 8) | r;
        		sg_PokePixel(temp_posx, posy, color);
				temp_posx++;
				area1 = sg_areaTriangle((f32)temp_posx, (f32)posy, (f32)x1, (f32)y1, (f32)x2, (f32)y2);
				area2 = sg_areaTriangle((f32)x0, (f32)y0, (f32)temp_posx, (f32)posy, (f32)x2, (f32)y2);
				area3 = sg_areaTriangle((f32)x0, (f32)y0, (f32)x1, (f32)y1, (f32)temp_posx, (f32)posy);
				//printf("Areas: total=%f, a1=%f, a2=%f, a3=%f\n", area, area1, area2, area3);
			}while(area1 >= 0 && area2 >= 0 && area3 >= 0);
            err += dx;
            posy += sy;
        }
    }
}

void sg_DrawTriangles(Vert *vert, u32 n) {
	vec4 color;
	f32 buffer1[SHADER_BUFFER_SIZE];
	f32 buffer2[SHADER_BUFFER_SIZE];
	f32 buffer3[SHADER_BUFFER_SIZE];
	vec4 v_out;
	for (int i = 0; i < n; i+=3) {
		Vert v0 = vert[i];
		Vert v1 = vert[i+1];
		Vert v2 = vert[i+2];
		sg_def_vert_shader(&v_out, &v0, buffer1); //aplicamos el vertex shader
		vec4 v_out1;
		sg_def_vert_shader(&v_out1, &v1, buffer2); //aplicamos el vertex shader
		vec4 v_out2;
		sg_def_vert_shader(&v_out2, &v2, buffer3); //aplicamos el vertex shader

		//definimos viewport
		f32 xs0 = ((v_out.x + 1.0f) * (vp.w / 2.0f) + vp.x);
		f32 ys0 = ((-v_out.y + 1.0f) * (vp.h / 2.0f) + vp.y);
		f32 xs1 = ((v_out1.x + 1.0f) * (vp.w / 2.0f) + vp.x);
		f32 ys1 = ((-v_out1.y + 1.0f) * (vp.h / 2.0f) + vp.y);
		f32 xs2 = ((v_out2.x + 1.0f) * (vp.w / 2.0f) + vp.x);
		f32 ys2 = ((-v_out2.y + 1.0f) * (vp.h / 2.0f) + vp.y);

		f32 area = sg_areaTriangle(xs0, ys0, xs1, ys1, xs2, ys2);
		// Si el triángulo no es degenerado, aseguramos que la función de rasterizado reciba un orden
		// de vértices con área positiva (si está negativa, intercambiamos dos vértices y sus buffers).
		if (area != 0.0f) {
			if (area > 0.0f) {
				sg_bresenham_triangle((s32)xs0, (s32)ys0, (s32)xs1, (s32)ys1, (s32)xs2, (s32)ys2, buffer1, buffer2, buffer3);
			} else {
				// invertir v1 <-> v2 y sus buffers para obtener área positiva
				sg_bresenham_triangle((s32)xs0, (s32)ys0, (s32)xs2, (s32)ys2, (s32)xs1, (s32)ys1, buffer1, buffer3, buffer2);
			}
		}
	}
}

void sg_DrawArrays(u32 type, Vert *vert, u32 vert_num) {
	switch (type) {
		case 0: // Points
			sg_DrawPoints(vert, vert_num);
			break;
		case 1: // Lines
			sg_DrawLines(vert, vert_num);
			break;
		case 2: // Triangles
			sg_DrawTriangles(vert, vert_num);
			break;
		default:
			// Unknown type
			break;
	}

}
