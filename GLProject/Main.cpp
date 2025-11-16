// GLProject.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <learnopengl/shader_m.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <vector>
#include "Polygon.cpp"

using namespace glm;

int width = 800;
int height = 600;

vec3 cameraPos = vec3(0.0f, 0.0f, 4.0f);
vec3 cameraFront = vec3(0.0f, 0.0f, -1.0f);
vec3 cameraUp = vec3(0.0f, 1.0f, 0.0f);

void processInput(GLFWwindow *window)
{
	if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
		glfwSetWindowShouldClose(window, true);
    const float cameraSpeed = 0.02f; 
	if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
        cameraPos += cameraSpeed * cameraFront;
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
        cameraPos -= cameraSpeed * cameraFront;
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
        cameraPos -= normalize(cross(cameraFront, cameraUp)) * cameraSpeed;
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
        cameraPos += normalize(cross(cameraFront, cameraUp)) * cameraSpeed;
	if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS)
		cameraPos += cross(cameraFront,normalize(cross(cameraFront, cameraUp))) * cameraSpeed;
	if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS)
		cameraPos -= cross(cameraFront, normalize(cross(cameraFront, cameraUp))) * cameraSpeed;
	if (glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS) {
		mat4 rotationMatrix = glm::rotate(mat4(1.0f), 0.008f, vec3(0.0f, 1.0f, 0.0f));
		vec4 rotatedVectorHomogeneous = rotationMatrix * vec4(cameraFront, 1.0f);
		cameraFront = vec3(rotatedVectorHomogeneous);
	}
	if (glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS) {
		mat4 rotationMatrix = glm::rotate(mat4(1.0f), 0.008f, vec3(0.0f, -1.0f, 0.0f));
		vec4 rotatedVectorHomogeneous = rotationMatrix * vec4(cameraFront, 1.0f);
		cameraFront = vec3(rotatedVectorHomogeneous);
	}
}

std::vector<vec3> createCircle(float radius, int segments, float z) {
	std::vector<vec3> verts;
	for (int i = 0; i < segments; i++) {
		float angle = 2.0f * 3.1415926f * i / segments;
		float x = radius * cos(angle);
		float y = radius * sin(angle) - 0.8;
		verts.push_back(vec3(x, y, z));
	}
	return verts;
}
std::vector<vec3> createCylinderSide(std::vector<vec3>& topCircle, std::vector<vec3>& bottomCircle) {
	std::vector<vec3> side;
	int segments = topCircle.size();

	for (int i = 0; i <= segments; i++) {
		int idx = i % segments;

		side.push_back(topCircle[idx]);
		side.push_back(bottomCircle[idx]);
	}

	return side;
}


int main()
{
	glfwInit();
	GLFWwindow* window = glfwCreateWindow(width, height, "Lecture 3", NULL, NULL);
	glfwMakeContextCurrent(window);
	gladLoadGLLoader((GLADloadproc)glfwGetProcAddress);

	glEnable(GL_DEPTH_TEST);

	Shader ourShader("./shaders/vs/L3.vs", "./shaders/fs/L3.fs");

	//الوجه الأمامي
	std::vector<vec3> vertices1 = {};
	vertices1.push_back(vec3(-0.5f, 1.0f, 0.0f));
	vertices1.push_back(vec3(0.5f, 1.0f, 0.0f));
	vertices1.push_back(vec3(0.5f, 0.0f, 0.0f));
	vertices1.push_back(vec3(-0.5f, 0.0f, 0.0f));
	
	Polygon Polygon1 = Polygon(vertices1, vec3(0.0f, 0.0f, 0.6f));

	//الوجه الخلفي
	std::vector<vec3> vertices2 = {};
	vertices2.push_back(vec3(-0.5f, 1.0f, 0.2f));
	vertices2.push_back(vec3(0.5f, 1.0f, 0.2f));
	vertices2.push_back(vec3(0.5f, 0.0f, 0.2f));
	vertices2.push_back(vec3(-0.5f, 0.0f, 0.2f));

	Polygon Polygon2 = Polygon(vertices2, vec3(0.0f, 0.0f, 0.42f));

	//الوجه اليساري
	std::vector<vec3> vertices3 = {};
	vertices3.push_back(vec3(-0.5f, 1.0f, 0.2f));
	vertices3.push_back(vec3(-0.5f, 1.0f, 0.0f));
	vertices3.push_back(vec3(-0.5f, 0.0f, 0.0f));
	vertices3.push_back(vec3(-0.5f, 0.0f, 0.2f));
	
	Polygon Polygon3 = Polygon(vertices3, vec3(0.0f, 0.0f, 0.502f));

	//الوجه اليميني
	std::vector<vec3> vertices4 = {};
	vertices4.push_back(vec3(0.5f, 1.0f, 0.0f));
	vertices4.push_back(vec3(0.5f, 1.0f, 0.2f));
	vertices4.push_back(vec3(0.5f, 0.0f, 0.2f));
	vertices4.push_back(vec3(0.5f, 0.0f, 0.0f));

	Polygon Polygon4 = Polygon(vertices4, vec3(0.0f, 0.0f, 0.502f));

	//الوجه العلوي
	std::vector<vec3> vertices5 = {};
	vertices5.push_back(vec3(-0.5f, 1.0f, 0.2f));
	vertices5.push_back(vec3(0.5f, 1.0f, 0.2f));
	vertices5.push_back(vec3(0.5f, 1.0f, 0.0f));
	vertices5.push_back(vec3(-0.5f, 1.0f, 0.0f));

	Polygon Polygon5 = Polygon(vertices5, vec3(0.0f, 0.0f, 0.502f));

	//الوجه السفلي
	std::vector<vec3> vertices6 = {};
	vertices6.push_back(vec3(-0.5f, 0.0f, 0.0f));
	vertices6.push_back(vec3(0.5f, 0.0f, 0.0f));
	vertices6.push_back(vec3(0.5f, 0.0f, 0.2f));
	vertices6.push_back(vec3(-0.5f, 0.0f, 0.2f));

	Polygon Polygon6 = Polygon(vertices6, vec3(0.0f, 0.0f, 0.502f));


	//الوجه الأمامي الصغير
	std::vector<vec3> vertices7 = {};
	vertices7.push_back(vec3(-0.4f, 0.9f, -0.001f));
	vertices7.push_back(vec3(0.4f, 0.9f, -0.001f));
	vertices7.push_back(vec3(0.4f, 0.1f, -0.001f));
	vertices7.push_back(vec3(-0.4f, 0.1f, -0.001f));

	Polygon Polygon7 = Polygon(vertices7, vec3(0.2f, 0.2f, 0.7f));

	//الوجه الأمامي الأصغر
	std::vector<vec3> vertices8 = {};
	vertices8.push_back(vec3(-0.2f, 0.7f, -0.002f));
	vertices8.push_back(vec3(0.2f, 0.7f, -0.002f));
	vertices8.push_back(vec3(0.2f, 0.3f, -0.002f));
	vertices8.push_back(vec3(-0.2f, 0.3f, -0.002f));

	Polygon Polygon8 = Polygon(vertices8, vec3(0.4f, 0.4f, 0.8f));

	//الاطار اليساري
	std::vector<vec3> vertices9 = {};
	vertices9.push_back(vec3(-0.4f, 0.9f, -0.002f));
	vertices9.push_back(vec3(-0.39f, 0.9f, -0.002f));
	vertices9.push_back(vec3(-0.39f, 0.1f, -0.002f));
	vertices9.push_back(vec3(-0.4f, 0.1f, -0.002f));
	Polygon axis1 = Polygon(vertices9, vec3(1.0f, 1.0f, 1.0f));

	//الاطار اليميني
	std::vector<vec3> vertices10 = {};
	vertices10.push_back(vec3(0.4f, 0.9f, -0.002f));
	vertices10.push_back(vec3(0.39f, 0.9f, -0.002f));
	vertices10.push_back(vec3(0.39f, 0.1f, -0.002f));
	vertices10.push_back(vec3(0.4f, 0.1f, -0.002f));
	Polygon axis2 = Polygon(vertices10, vec3(1.0f, 1.0f, 1.0f));

	//الاطار العلوي
	std::vector<vec3> vertices11 = {};
	vertices11.push_back(vec3(-0.4f, 0.9f, -0.002f));
	vertices11.push_back(vec3(0.4f, 0.9f, -0.002f));
	vertices11.push_back(vec3(0.4f, 0.89f, -0.002f));
	vertices11.push_back(vec3(-0.4f, 0.89f, -0.002f));
	Polygon axis3 = Polygon(vertices11, vec3(1.0f, 1.0f, 1.0f));

	//الاطار السفلي
	std::vector<vec3> vertices12 = {};
	vertices12.push_back(vec3(-0.4f, 0.11f, -0.002f));
	vertices12.push_back(vec3(0.4f, 0.11f, -0.002f));
	vertices12.push_back(vec3(0.4f, 0.1f, -0.002f));
	vertices12.push_back(vec3(-0.4f, 0.1f, -0.002f));
	Polygon axis4 = Polygon(vertices12, vec3(1.0f, 1.0f, 1.0f));


	//الاطار اليساري
	std::vector<vec3> vertices13 = {};
	vertices13.push_back(vec3(-0.2f, 0.7f, -0.003f));
	vertices13.push_back(vec3(-0.19f, 0.7f, -0.003f));
	vertices13.push_back(vec3(-0.19f, 0.3f, -0.003f));
	vertices13.push_back(vec3(-0.2f, 0.3f, -0.003f));
	Polygon axis5 = Polygon(vertices13, vec3(1.0f, 1.0f, 1.0f));

	//الاطار اليميني
	std::vector<vec3> vertices14 = {};
	vertices14.push_back(vec3(0.2f, 0.7f, -0.003f));
	vertices14.push_back(vec3(0.19f, 0.7f, -0.003f));
	vertices14.push_back(vec3(0.19f, 0.3f, -0.003f));
	vertices14.push_back(vec3(0.2f, 0.3f, -0.003f));
	Polygon axis6 = Polygon(vertices14, vec3(1.0f, 1.0f, 1.0f));

	//الاطار العلوي
	std::vector<vec3> vertices15 = {};
	vertices15.push_back(vec3(-0.2f, 0.7f, -0.003f));
	vertices15.push_back(vec3(0.2f, 0.7f, -0.003f));
	vertices15.push_back(vec3(0.2f, 0.69f, -0.003f));
	vertices15.push_back(vec3(-0.2f, 0.69f, -0.003f));
	Polygon axis7 = Polygon(vertices15, vec3(1.0f, 1.0f, 1.0f));

	//الاطار السفلي
	std::vector<vec3> vertices16 = {};
	vertices16.push_back(vec3(-0.2f, 0.31f, -0.003f));
	vertices16.push_back(vec3(0.2f, 0.31f, -0.003f));
	vertices16.push_back(vec3(0.2f, 0.3f, -0.003f));
	vertices16.push_back(vec3(-0.2f, 0.3f, -0.003f));
	Polygon axis8 = Polygon(vertices16, vec3(1.0f, 1.0f, 1.0f));

	//المركز الوجه الامامي
	std::vector<vec3> vertices17 = {};
	vertices17.push_back(vec3(-0.005f, 0.505f, -0.03f));
	vertices17.push_back(vec3(0.005f, 0.505f, -0.03f));
	vertices17.push_back(vec3(0.005f, 0.495f, -0.03f));
	vertices17.push_back(vec3(-0.005f, 0.495f, -0.03f));
	Polygon center0 = Polygon(vertices17, vec3(1.0f, 1.0f, 1.0f));
	//المركز الوجه العلوي
	std::vector<vec3> vertices18 = {};
	vertices18.push_back(vec3(-0.005f, 0.505f, -0.003f));
	vertices18.push_back(vec3(0.005f, 0.505f, -0.003f));
	vertices18.push_back(vec3(0.005f, 0.505f, -0.03f));
	vertices18.push_back(vec3(-0.005f, 0.505f, -0.03f));
	Polygon center1 = Polygon(vertices18, vec3(0.8f, 0.8f, 0.8f));
	//المركز الوجه السفلي
	std::vector<vec3> vertices19 = {};
	vertices19.push_back(vec3(-0.005f, 0.495f, -0.003f));
	vertices19.push_back(vec3(0.005f, 0.495f, -0.003f));
	vertices19.push_back(vec3(0.005f, 0.495f, -0.03f));
	vertices19.push_back(vec3(-0.005f, 0.495f, -0.03f));
	Polygon center2 = Polygon(vertices19, vec3(0.9f, 0.9f, 0.9f));
	//المركز الوجه اليميني
	std::vector<vec3> vertices20 = {};
	vertices20.push_back(vec3(0.005f, 0.505f, -0.03f));
	vertices20.push_back(vec3(0.005f, 0.505f, -0.003f));
	vertices20.push_back(vec3(0.005f, 0.495f, -0.003f));
	vertices20.push_back(vec3(0.005f, 0.495f, -0.03f));
	Polygon center3 = Polygon(vertices20, vec3(0.9f, 0.9f, 0.9f));
	//المركز الوجه اليساري
	std::vector<vec3> vertices21 = {};
	vertices21.push_back(vec3(-0.005f, 0.505f, -0.03f));
	vertices21.push_back(vec3(-0.005f, 0.505f, -0.003f));
	vertices21.push_back(vec3(-0.005f, 0.495f, -0.003f));
	vertices21.push_back(vec3(-0.005f, 0.495f, -0.03f));
	Polygon center4 = Polygon(vertices21, vec3(0.9f, 0.9f, 0.9f));

	//12
	std::vector<vec3> vertices22 = {};
	vertices22.push_back(vec3(-0.005f, 0.9f, -0.002f));
	vertices22.push_back(vec3(0.005f, 0.9f, -0.002f));
	vertices22.push_back(vec3(0.005f, 0.8f, -0.002f));
	vertices22.push_back(vec3(-0.005f, 0.8f, -0.002f));
	Polygon axis9 = Polygon(vertices22, vec3(1.0f, 1.0f, 1.0f));
	//3
	std::vector<vec3> vertices23 = {};
	vertices23.push_back(vec3(0.3f, 0.505f, -0.002f));
	vertices23.push_back(vec3(0.4f, 0.505f, -0.002f));
	vertices23.push_back(vec3(0.4f, 0.495f, -0.002f));
	vertices23.push_back(vec3(0.3f, 0.495f, -0.002f));
	Polygon axis10 = Polygon(vertices23, vec3(1.0f, 1.0f, 1.0f));
	//6
	std::vector<vec3> vertices24 = {};
	vertices24.push_back(vec3(-0.005f, 0.2f, -0.002f));
	vertices24.push_back(vec3(0.005f, 0.2f, -0.002f));
	vertices24.push_back(vec3(0.005f, 0.1f, -0.002f));
	vertices24.push_back(vec3(-0.005f, 0.1f, -0.002f));
	Polygon axis11 = Polygon(vertices24, vec3(1.0f, 1.0f, 1.0f));
	//9
	std::vector<vec3> vertices25 = {};
	vertices25.push_back(vec3(-0.4f, 0.505f, -0.002f));
	vertices25.push_back(vec3(-0.3f, 0.505f, -0.002f));
	vertices25.push_back(vec3(-0.3f, 0.495f, -0.002f));
	vertices25.push_back(vec3(-0.4f, 0.495f, -0.002f));
	Polygon axis12 = Polygon(vertices25, vec3(1.0f, 1.0f, 1.0f));
	
	//عقرب الساعات
	std::vector<vec3> vertices26 = {};
	vertices26.push_back(vec3(0.0f, 0.67f, -0.02f));
	vertices26.push_back(vec3(0.01f, 0.45f, -0.02f));
	vertices26.push_back(vec3(-0.01f, 0.45f, -0.02f));
	Polygon axis13 = Polygon(vertices26, vec3(0.8608, 0.8098, 0.6804));
	std::vector<vec3> vertices27 = {};
	vertices27.push_back(vec3(0.0f, 0.67f, -0.015f));
	vertices27.push_back(vec3(0.01f, 0.45f, -0.015f));
	vertices27.push_back(vec3(-0.01f, 0.45f, -0.015f));
	Polygon axis14 = Polygon(vertices27, vec3(0.7608, 0.7098, 0.5804));

	std::vector<vec3> vertices28 = {};
	vertices28.push_back(vec3(0.0f, 0.67f, -0.015f));
	vertices28.push_back(vec3(0.0f, 0.67f, -0.02f));
	vertices28.push_back(vec3(-0.01f, 0.45f, -0.02f));
	vertices28.push_back(vec3(-0.01f, 0.45f, -0.015f));
	Polygon axis15 = Polygon(vertices28, vec3(0.7608, 0.7098, 0.5804));
	std::vector<vec3> vertices29 = {};
	vertices29.push_back(vec3(0.0f, 0.67f, -0.02f));
	vertices29.push_back(vec3(0.0f, 0.67f, -0.015f));
	vertices29.push_back(vec3(0.01f, 0.45f, -0.015f));
	vertices29.push_back(vec3(0.01f, 0.45f, -0.02f));
	Polygon axis16 = Polygon(vertices29, vec3(0.7608, 0.7098, 0.5804));
	std::vector<vec3> vertices34 = {};
	vertices34.push_back(vec3(-0.01f, 0.45f, -0.02f));
	vertices34.push_back(vec3(0.01f, 0.45f, -0.02f));
	vertices34.push_back(vec3(0.01f, 0.45f, -0.015f));
	vertices34.push_back(vec3(-0.01f, 0.45f, -0.015f));
	Polygon axis21 = Polygon(vertices34, vec3(0.608, 0.6098, 0.4804));

	//عقرب الدقائق
	std::vector<vec3> vertices30 = {};
	vertices30.push_back(vec3(0.0f, 0.87f, -0.014f));
	vertices30.push_back(vec3(0.01f, 0.45f, -0.014f));
	vertices30.push_back(vec3(-0.01f, 0.45f, -0.014f));
	Polygon axis17 = Polygon(vertices30, vec3(0.8608, 0.8098, 0.6804));
	std::vector<vec3> vertices31 = {};
	vertices31.push_back(vec3(0.0f, 0.87f, -0.009f));
	vertices31.push_back(vec3(0.01f, 0.45f, -0.009f));
	vertices31.push_back(vec3(-0.01f, 0.45f, -0.009f));
	Polygon axis18 = Polygon(vertices31, vec3(0.7608, 0.7098, 0.5804));

	std::vector<vec3> vertices32 = {};
	vertices32.push_back(vec3(0.0f, 0.87f, -0.009f));
	vertices32.push_back(vec3(0.0f, 0.87f, -0.014f));
	vertices32.push_back(vec3(-0.01f, 0.45f, -0.014f));
	vertices32.push_back(vec3(-0.01f, 0.45f, -0.009f));
	Polygon axis19 = Polygon(vertices32, vec3(0.7608, 0.7098, 0.5804));
	std::vector<vec3> vertices33 = {};
	vertices33.push_back(vec3(0.0f, 0.87f, -0.014f));
	vertices33.push_back(vec3(0.0f, 0.87f, -0.009f));
	vertices33.push_back(vec3(0.01f, 0.45f, -0.009f));
	vertices33.push_back(vec3(0.01f, 0.45f, -0.014f));
	Polygon axis20 = Polygon(vertices33, vec3(0.7608, 0.7098, 0.5804));
	std::vector<vec3> vertices35 = {};
	vertices35.push_back(vec3(-0.01f, 0.45f, -0.014f));
	vertices35.push_back(vec3(0.01f, 0.45f, -0.014f));
	vertices35.push_back(vec3(0.01f, 0.45f, -0.009f));
	vertices35.push_back(vec3(-0.01f, 0.45f, -0.009f));
	Polygon axis22 = Polygon(vertices35, vec3(0.608, 0.6098, 0.4804));

	//عقرب الثواني
	std::vector<vec3> vertices36 = {};
	vertices36.push_back(vec3(0.0f, 0.87f, -0.025f));
	vertices36.push_back(vec3(0.01f, 0.45f, -0.025f));
	vertices36.push_back(vec3(-0.01f, 0.45f, -0.025f));
	Polygon axis23 = Polygon(vertices36, vec3(0.7843, 0.2941, 0.1922));
	std::vector<vec3> vertices37 = {};
	vertices37.push_back(vec3(0.0f, 0.87f, -0.021f));
	vertices37.push_back(vec3(0.01f, 0.45f, -0.021f));
	vertices37.push_back(vec3(-0.01f, 0.45f, -0.021f));
	Polygon axis24 = Polygon(vertices37, vec3(0.6843, 0.1941, 0.0922));

	std::vector<vec3> vertices38 = {};
	vertices38.push_back(vec3(0.0f, 0.87f, -0.021f));
	vertices38.push_back(vec3(0.0f, 0.87f, -0.025f));
	vertices38.push_back(vec3(-0.01f, 0.45f, -0.025f));
	vertices38.push_back(vec3(-0.01f, 0.45f, -0.021f));
	Polygon axis25 = Polygon(vertices38, vec3(0.6843, 0.1941, 0.0922));
	std::vector<vec3> vertices39 = {};
	vertices39.push_back(vec3(0.0f, 0.87f, -0.025f));
	vertices39.push_back(vec3(0.0f, 0.87f, -0.021f));
	vertices39.push_back(vec3(0.01f, 0.45f, -0.021f));
	vertices39.push_back(vec3(0.01f, 0.45f, -0.025f));
	Polygon axis26 = Polygon(vertices39, vec3(0.6843, 0.1941, 0.0922));
	std::vector<vec3> vertices40 = {};
	vertices40.push_back(vec3(-0.01f, 0.45f, -0.025f));
	vertices40.push_back(vec3(0.01f, 0.45f, -0.025f));
	vertices40.push_back(vec3(0.01f, 0.45f, -0.021f));
	vertices40.push_back(vec3(-0.01f, 0.45f, -0.021f));
	Polygon axis27 = Polygon(vertices40, vec3(0.5843, 0.0941, 0.0));

	//عصا النواس
	std::vector<vec3> vertices41 = {};
	vertices41.push_back(vec3(0.01f, 0.0f, 0.09f));
	vertices41.push_back(vec3(0.01f, 0.0f, 0.11f));
	vertices41.push_back(vec3(0.01f, -1.0f, 0.11f));
	vertices41.push_back(vec3(0.01f, -1.0f, 0.09f));
	Polygon axis28 = Polygon(vertices41, vec3(0.7f, 0.7f, 0.7f));
	std::vector<vec3> vertices42 = {};
	vertices42.push_back(vec3(-0.01f, 0.0f, 0.11f));
	vertices42.push_back(vec3(-0.01f, 0.0f, 0.09f));
	vertices42.push_back(vec3(-0.01f, -1.0f, 0.09f));
	vertices42.push_back(vec3(-0.01f, -1.0f, 0.11f));
	Polygon axis29 = Polygon(vertices42, vec3(0.7f, 0.7f, 0.7f));
	std::vector<vec3> vertices43 = {};
	vertices43.push_back(vec3(-0.01f, 0.0f, 0.09f));
	vertices43.push_back(vec3(0.01f, 0.0f, 0.09f));
	vertices43.push_back(vec3(0.01f, -1.0f, 0.09f));
	vertices43.push_back(vec3(-0.01f, -1.0f, 0.09f));
	Polygon axis30 = Polygon(vertices43, vec3(1.0, 1.0, 1.0));
	std::vector<vec3> vertices44 = {};
	vertices44.push_back(vec3(-0.01f, 0.0f, 0.11f));
	vertices44.push_back(vec3(0.01f, 0.0f, 0.11f));
	vertices44.push_back(vec3(0.01f, -1.0f, 0.11f));
	vertices44.push_back(vec3(-0.01f, -1.0f, 0.11f));
	Polygon axis31 = Polygon(vertices44, vec3(0.5, 0.5, 0.5));
	std::vector<vec3> vertices45 = {};
	vertices45.push_back(vec3(-0.01f, -1.0f, 0.09));
	vertices45.push_back(vec3(0.01f, -1.0f, 0.09));
	vertices45.push_back(vec3(0.01f, -1.0f, 0.11));
	vertices45.push_back(vec3(-0.01f, -1.0f, 0.11));
	Polygon axis32 = Polygon(vertices45, vec3(0.7, 0.7, 0.7));
	//دائرة النواس 
	std::vector<vec3> vertices46 = createCircle(0.1, 40, 0.09f);
	Polygon axis33 = Polygon(vertices46, vec3(1.0, 1.0, 1.0));
	std::vector<vec3> vertices47 = createCircle(0.1, 40, 0.11f);
	Polygon axis34 = Polygon(vertices47, vec3(0.5, 0.5, 0.5));
	std::reverse(vertices47.begin(), vertices47.end());
	std::vector<vec3> sideVerts = createCylinderSide(vertices47, vertices46);
	Polygon axis35(sideVerts, vec3(0.7, 0.7, 0.7));


	ourShader.use();
	
	mat4 projection = mat4(1.0f);
	projection = perspective(radians(45.0f), (float)width / (float)height, 0.1f, 100.0f);
	//projection = ortho(-(float)width, (float)width, -(float)height, (float)height, 0.01f, 100.0f);;
	ourShader.setMat4("projection", projection);

	while (!glfwWindowShouldClose(window))
	{
		processInput(window);

		glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

		mat4 view = mat4(1.0f);
		view = translate(view, vec3(0.0f, 0.0f, -4.0f));
		view = lookAt(cameraPos, cameraPos + cameraFront, cameraUp);
		ourShader.setMat4("view", view);
		
		mat4 transformation = mat4(1.0f);
		transformation = translate(transformation, vec3(0.0f, 0.5f, -0.23f));
		transformation = rotate(transformation, (float)fmod((glfwGetTime() / 3600.0f) * 360.0f, 360.0f), vec3(0.0f, 0.0f, 1.0f));
		transformation = translate(transformation, vec3(0.0f, -0.5f, 0.23f));

		mat4 transformation1 = mat4(1.0f);
		transformation1 = translate(transformation1, vec3(0.0f, 0.5f, -0.23f));
		transformation1 = rotate(transformation1, (float)fmod((glfwGetTime() / (3600.0f*60.0f)) * 360.0f, 360.0f), vec3(0.0f, 0.0f, 1.0f));
		transformation1 = translate(transformation1, vec3(0.0f, -0.5f, 0.23f));

		mat4 transformation2 = mat4(1.0f);
		transformation2 = translate(transformation2, vec3(0.0f, 0.5f, -0.23f));
		transformation2 = rotate(transformation2, (float)fmod((glfwGetTime() / (3600.0f * 3600.0f )) * 360.0f, 360.0f), vec3(0.0f, 0.0f, 1.0f));
		transformation2 = translate(transformation2, vec3(0.0f, -0.5f, 0.23f));

		float t = glfwGetTime();
		float maxAngle = radians(20.0f);
		float angle = sin(2.0f * 3.1415926f * t) * maxAngle;
		mat4 pendulum = mat4(1.0f);
		pendulum = translate(pendulum, vec3(0.0f, 0.05f, 0.1f));
		pendulum = rotate(pendulum, angle, vec3(0.0f, 0.0f, 1.0f));
		pendulum = translate(pendulum, vec3(0.0f, -0.05f, -0.1f));


		//الهيكل
		//Polygon1.transformation(transformation);
		Polygon1.draw(ourShader);
		//Polygon2.transformation(transformation);
		Polygon2.draw(ourShader);
		//Polygon3.transformation(transformation);
		Polygon3.draw(ourShader);
		//Polygon4.transformation(transformation);
		Polygon4.draw(ourShader);
		//Polygon5.transformation(transformation);
		Polygon5.draw(ourShader);
		//Polygon6.transformation(transformation);
		Polygon6.draw(ourShader);
		//Polygon7.transformation(transformation);
		Polygon7.draw(ourShader);
		//Polygon8.transformation(transformation);
		Polygon8.draw(ourShader);
		//الاطار الكبير
		//axis1.transformation(transformation);
		axis1.draw(ourShader);
		//axis2.transformation(transformation);
		axis2.draw(ourShader);
		//axis3.transformation(transformation);
		axis3.draw(ourShader);
		//axis4.transformation(transformation);
		axis4.draw(ourShader);
		//الاطار الصغير
		//axis5.transformation(transformation);
		axis5.draw(ourShader);
		////axis6.transformation(transformation);
		axis6.draw(ourShader);
		////axis7.transformation(transformation);
		axis7.draw(ourShader);
		////axis8.transformation(transformation);
		axis8.draw(ourShader);
		//المركز
		//center0.transformation(transformation);
		center0.draw(ourShader);
		//center1.transformation(transformation);
		center1.draw(ourShader);
		//center2.transformation(transformation);
		center2.draw(ourShader);
		//center3.transformation(transformation);
		center3.draw(ourShader);
		//center4.transformation(transformation);
		center4.draw(ourShader);
		//الارقام
		//axis9.transformation(transformation);
		axis9.draw(ourShader);
		//axis10.transformation(transformation);
		axis10.draw(ourShader);
		//axis11.transformation(transformation);
		axis11.draw(ourShader);
		//axis12.transformation(transformation);
		axis12.draw(ourShader);
		//عقرب الساعات
		axis13.transformation(transformation2);
		axis13.draw(ourShader);
		axis14.transformation(transformation2);
		axis14.draw(ourShader);
		axis15.transformation(transformation2);
		axis15.draw(ourShader);
		axis16.transformation(transformation2);
		axis16.draw(ourShader);
		axis21.transformation(transformation2);
		axis21.draw(ourShader);
		//عقرب الدقائق
		axis18.transformation(transformation1);
		axis18.draw(ourShader);
		axis19.transformation(transformation1);
		axis19.draw(ourShader);
		axis20.transformation(transformation1);
		axis20.draw(ourShader);
		axis22.transformation(transformation1);
		axis22.draw(ourShader);
		//عقرب الثواني
		axis23.transformation(transformation);
		axis23.draw(ourShader);
		axis24.transformation(transformation);
		axis24.draw(ourShader);
		axis25.transformation(transformation);
		axis25.draw(ourShader);
		axis26.transformation(transformation);
		axis26.draw(ourShader);
		axis27.transformation(transformation);
		axis27.draw(ourShader);
		//عصا النواس
		axis28.transformation(pendulum);
		axis28.draw(ourShader);
		axis29.transformation(pendulum);
		axis29.draw(ourShader);
		axis30.transformation(pendulum);
		axis30.draw(ourShader);
		axis31.transformation(pendulum);
		axis31.draw(ourShader);
		axis32.transformation(pendulum);
		axis32.draw(ourShader);
		axis33.transformation(pendulum);
		axis33.draw(ourShader);
		axis34.transformation(pendulum);
		axis34.draw(ourShader);
		axis35.transformation(pendulum);
		axis35.drawStrip(ourShader);

		glfwSwapBuffers(window);
		glfwPollEvents();
	}

	glfwTerminate();
	return 0;
}