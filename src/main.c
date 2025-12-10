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

// Añadir array de vértices para un cubo centrado en el origen (lado = 0.5)
static Vert cubeVertices[36] = {
	// Frente (z = +s) - color rojo
	{{-0.25f, -0.25f,  0.25f}, {0,0,1}, {1,0,0,1}, {0,0}},
	{{ 0.25f, -0.25f,  0.25f}, {0,0,1}, {1,0,0,1}, {1,0}},
	{{ 0.25f,  0.25f,  0.25f}, {0,0,1}, {1,0,0,1}, {1,1}},
	{{-0.25f, -0.25f,  0.25f}, {0,0,1}, {1,0,0,1}, {0,0}},
	{{ 0.25f,  0.25f,  0.25f}, {0,0,1}, {1,0,0,1}, {1,1}},
	{{-0.25f,  0.25f,  0.25f}, {0,0,1}, {1,0,0,1}, {0,1}},
	// Atrás (z = -s) - color verde
	{{ 0.25f, -0.25f, -0.25f}, {0,0,-1}, {0,1,0,1}, {0,0}},
	{{-0.25f, -0.25f, -0.25f}, {0,0,-1}, {0,1,0,1}, {1,0}},
	{{-0.25f,  0.25f, -0.25f}, {0,0,-1}, {0,1,0,1}, {1,1}},
	{{ 0.25f, -0.25f, -0.25f}, {0,0,-1}, {0,1,0,1}, {0,0}},
	{{-0.25f,  0.25f, -0.25f}, {0,0,-1}, {0,1,0,1}, {1,1}},
	{{ 0.25f,  0.25f, -0.25f}, {0,0,-1}, {0,1,0,1}, {0,1}},
	// Izquierda (x = -s) - color azul
	{{-0.25f, -0.25f, -0.25f}, {-1,0,0}, {0,0,1,1}, {0,0}},
	{{-0.25f, -0.25f,  0.25f}, {-1,0,0}, {0,0,1,1}, {1,0}},
	{{-0.25f,  0.25f,  0.25f}, {-1,0,0}, {0,0,1,1}, {1,1}},
	{{-0.25f, -0.25f, -0.25f}, {-1,0,0}, {0,0,1,1}, {0,0}},
	{{-0.25f,  0.25f,  0.25f}, {-1,0,0}, {0,0,1,1}, {1,1}},
	{{-0.25f,  0.25f, -0.25f}, {-1,0,0}, {0,0,1,1}, {0,1}},
	// Derecha (x = +s) - color amarillo
	{{ 0.25f, -0.25f,  0.25f}, {1,0,0}, {1,1,0,1}, {0,0}},
	{{ 0.25f, -0.25f, -0.25f}, {1,0,0}, {1,1,0,1}, {1,0}},
	{{ 0.25f,  0.25f, -0.25f}, {1,0,0}, {1,1,0,1}, {1,1}},
	{{ 0.25f, -0.25f,  0.25f}, {1,0,0}, {1,1,0,1}, {0,0}},
	{{ 0.25f,  0.25f, -0.25f}, {1,0,0}, {1,1,0,1}, {1,1}},
	{{ 0.25f,  0.25f,  0.25f}, {1,0,0}, {1,1,0,1}, {0,1}},
	// Superior (y = +s) - color magenta
	{{-0.25f,  0.25f,  0.25f}, {0,1,0}, {1,0,1,1}, {0,0}},
	{{ 0.25f,  0.25f,  0.25f}, {0,1,0}, {1,0,1,1}, {1,0}},
	{{ 0.25f,  0.25f, -0.25f}, {0,1,0}, {1,0,1,1}, {1,1}},
	{{-0.25f,  0.25f,  0.25f}, {0,1,0}, {1,0,1,1}, {0,0}},
	{{ 0.25f,  0.25f, -0.25f}, {0,1,0}, {1,0,1,1}, {1,1}},
	{{-0.25f,  0.25f, -0.25f}, {0,1,0}, {1,0,1,1}, {0,1}},
	// Inferior (y = -s) - color cian
	{{-0.25f, -0.25f, -0.25f}, {0,-1,0}, {0,1,1,1}, {0,0}},
	{{ 0.25f, -0.25f, -0.25f}, {0,-1,0}, {0,1,1,1}, {1,0}},
	{{ 0.25f, -0.25f,  0.25f}, {0,-1,0}, {0,1,1,1}, {1,1}},
	{{-0.25f, -0.25f, -0.25f}, {0,-1,0}, {0,1,1,1}, {0,0}},
	{{ 0.25f, -0.25f,  0.25f}, {0,-1,0}, {0,1,1,1}, {1,1}},
	{{-0.25f, -0.25f,  0.25f}, {0,-1,0}, {0,1,1,1}, {0,1}}
};

void vert_shader(vec4* v_out, const Vert* v_in, f32 buffer[SHADER_BUFFER_SIZE]){
	vec4 pos = { v_in->position.x, v_in->position.y, v_in->position.z, 1.0f };
	buffer[0] = v_in->color.x;
	buffer[1] = v_in->color.y;
	buffer[2] = v_in->color.z;
	vec4_mat4Mul(v_out, &model, &pos);
	//printf("Matrix Model Pos: \n%f %f %f %f\n%f %f %f %f\n%f %f %f %f\n%f %f %f %f\n", model.m[0][0], model.m[0][1], model.m[0][2], model.m[0][3], 
	//                                              model.m[1][0], model.m[1][1], model.m[1][2], model.m[1][3],
	//                                              model.m[2][0], model.m[2][1], model.m[2][2], model.m[2][3],
	//                                              model.m[3][0], model.m[3][1], model.m[3][2], model.m[3][3]);
	//printf("Model Pos: x=%f, y=%f, z=%f, w=%f\n", v_out->x, v_out->y, v_out->z, v_out->w);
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
	sg_SetClearColor(color, 1000.0f); // Color de fondo y profundidad máxima
	sg_useProgram(&my_shader_program);
	mat4_identity(&projec);
	mat4_identity(&model);
	mat4_perspective(&projec, 60.0f, (float)WIN_WIDTH / (float)WIN_HEIGHT, 1.0f, 20.0f);
	f32 angle = 0.0f;
	OSWMouse mouse = {0};
	while (1) {
		OSW_Poll();
		sg_Clear();

		// Reset model y aplicar transform: primero centrar / escalar si es necesario, luego rotar
		mat4_identity(&model);
		// opcional: trasladar hacia la cámara si tuvieses proyección (aquí mantenemos en NDC)
		// mat4_translate(&model, &(vec3){0.0f, 0.0f, -1.5f});

		// rotaciones compuestas
		mat4_rotate(&model, &(vec3){1,1,1}, angle * 0.5f); // rotar alrededor Y

		// Dibujar el cubo (36 vértices)
		sg_DrawArrays(SG_TYPE_TRIANGLES, cubeVertices, 36);

		angle += 0.1f;

	    sg_DrawBuffer();
	    OSW_VideoSwapBuffers();
	}

	return 0;
}