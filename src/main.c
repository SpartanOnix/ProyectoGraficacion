#include <libosw/osw.h>
#include <sg.h>

#define WIN_WIDTH 640
#define WIN_HEIGHT 480

mat4 projec;
mat4 model;

u32 color = 0xFF800080; // Morado oscuro

Vert vertices[3] = {
	{ {0.0f, 0.0f, 0.0f}, {0,0,1}, {1,0,0,1}, {0,0} },
	{ {0.25f, 0.5f, 0.0f}, {0,0,1}, {0,1,0,1}, {0.5f,1} },
	{ {0.5f, 0.0f, 0.0f}, {0,0,1}, {0,0,1,1}, {1,0} }
};

void vert_shader(vec4* v_out, const Vert* v_in, f32 buffer[SHADER_BUFFER_SIZE]){
	vec4 pos = { v_in->position.x, v_in->position.y, v_in->position.z, 1.0f };
	buffer[0] = v_in->color.x;
	buffer[1] = v_in->color.y;
	buffer[2] = v_in->color.z;
	vec4_mat4Mul(v_out, &model, &pos);
}

u32 frag_shader(vec4* color, f32 xs, f32 ys, const f32 buffer[SHADER_BUFFER_SIZE]){
	color->x = buffer[0];
	color->y = buffer[1];	
	color->z = buffer[2];
	return 1;
}	

SGProgram my_shader_program = {
	vert_shader,
	frag_shader
};

u32 main() {
	OSW_Init("My window", 640, 480, 0);
	sg_viewport(0, 0, WIN_WIDTH, WIN_HEIGHT);
	sg_SetClearColor(color);
	sg_useProgram(&my_shader_program);
	mat4_identity(&projec);
	mat4_identity(&model);
	mat4_perspective(&projec, 60.0f, (float)WIN_WIDTH / (float)WIN_HEIGHT, 1.0f, 20.0f);
	f32 angle = 0.0f;
	while (1) {
		OSW_Poll();
	    // OSW_MouseGetState(&mouse);
		// u32 x = mouse.x;
		// u32 y = mouse.y;
		// u8 btn = mouse.btn;
		// u32 verde = 0xFF00FF00; // Verde

		// //printf("pos: x=%u, y=%u\n", x, y);
		// if(mouse.btn & OSW_MOUSE_BTN0){
		// 	//printf("click\n");
		// 	sg_PokePixel(x, y, verde);
		// }
		//sg_DrawPoints((vec3[]){ {0,0,0}, {0.5,0.5,0} }, 2);
		//sg_DrawLines((vec3[]){ {0.10,0.10,0}, {0.5,0.5,0} }, 2);
		//sg_DrawTriangles(vertices, 3);

		mat4_identity(&model);
		sg_DrawArrays(SG_TYPE_TRIANGLES, vertices, 3);
		
		//mat4_translate(&model, &(vec3){-0.2f, -0.2f, 0.0f});
		mat4_rotate(&model, &(vec3){0,0,1}, angle);
		angle += 0.00001f;
		printf("Angle: %f\n", angle);

		// puntos para una piramide
		sg_DrawArrays(SG_TYPE_TRIANGLES, vertices, 3);


	    sg_DrawBuffer();
	    OSW_VideoSwapBuffers();
	}

	return 0;
}