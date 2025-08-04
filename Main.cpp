#define STB_IMAGE_IMPLEMENTATION
#pragma once
#include "GL/glew.h"
#include "GLFW/glfw3.h"
#include "Preferences.h"
#include "shader.h"
#include "Model.h"
#include "glm/glm.hpp"
#include "glm/gtc/matrix_transform.hpp"
#include "Noise.h"

void framebuffer_size_callback(GLFWwindow *window, int width, int height);
void mouse_callback(GLFWwindow *window, double xpos, double ypos);
void renderTexture();

int main()
{
	glfwInit();
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

	Preferences playerPrefs = Preferences();
	playerPrefs.readPreferences("default");
	GLFWwindow *window;

	if (playerPrefs.fullscreen){
		int mons;
		GLFWmonitor **monitors = glfwGetMonitors(&mons);

		window = glfwCreateWindow(playerPrefs.resolution.x, playerPrefs.resolution.y, "test", monitors[0], NULL);
	}
	else {
		window = glfwCreateWindow(playerPrefs.resolution.x, playerPrefs.resolution.y, "test", NULL, NULL);
	}
	glfwMakeContextCurrent(window);
	glewInit();
	
	glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
	glfwSetCursorPosCallback(window, mouse_callback);

	glViewport(0, 0, playerPrefs.resolution.x, playerPrefs.resolution.y);
	glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);

	glEnable(GL_DEPTH_TEST);
	glDepthFunc(GL_LESS);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

	//compile shaders
	shader gBufferPass("g_buffer.vert", "g_buffer.frag");
	shader lightingPass("lighting.vert", "lighting.frag");
	shader hdrPass("postprocess.vert", "postprocess.frag");
	shader testerer("testerer.vert", "testerer.frag");

	glm::mat4 projection = glm::perspective(glm::radians(45.0f), playerPrefs.resolution.x / playerPrefs.resolution.y, 0.1f, 100.0f);
	glm::mat4 view = glm::lookAt(glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, -1.0f), glm::vec3(0.0f, 1.0f, 0.0f));
	glm::mat4 model = glm::mat4(1.0f);
	model = glm::translate(model, glm::vec3(0.0f, -1.0f, -3.0f));
	model = glm::scale(model, glm::vec3(0.15f));
	
	//config framebuffer
	unsigned int gBuffer, hdrBuffer;
	
	glGenFramebuffers(1, &gBuffer);
	glGenFramebuffers(1, &hdrBuffer);
	glBindFramebuffer(GL_FRAMEBUFFER, gBuffer);


	//bind gbuffer textures
	unsigned int gPosition, gNormal, gAlbedoSpecular;
	glGenTextures(1, &gPosition);
	glBindTexture(GL_TEXTURE_2D, gPosition);
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB16F, playerPrefs.resolution.x, playerPrefs.resolution.y, 0, GL_RGB, GL_FLOAT, NULL);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
	glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, gPosition, 0);

	glGenTextures(1, &gNormal);
	glBindTexture(GL_TEXTURE_2D, gNormal);
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB16F, playerPrefs.resolution.x, playerPrefs.resolution.y, 0, GL_RGB, GL_FLOAT, NULL);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
	glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT1, GL_TEXTURE_2D, gNormal, 0);

	glGenTextures(1, &gAlbedoSpecular);
	glBindTexture(GL_TEXTURE_2D, gAlbedoSpecular);
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, playerPrefs.resolution.x, playerPrefs.resolution.y, 0, GL_RGBA, GL_FLOAT, NULL);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
	glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT2, GL_TEXTURE_2D, gAlbedoSpecular, 0);

	unsigned int attachments[3] = { GL_COLOR_ATTACHMENT0, GL_COLOR_ATTACHMENT1, GL_COLOR_ATTACHMENT2 };
	glDrawBuffers(3, attachments);
	unsigned int attachment[1] = { GL_COLOR_ATTACHMENT0 };
	//attatch depth buffer
	unsigned int rbDepth;
	glGenRenderbuffers(1, &rbDepth);
	glBindRenderbuffer(GL_RENDERBUFFER, rbDepth);
	glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT, playerPrefs.resolution.x, playerPrefs.resolution.y);
	glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, rbDepth);

	//bind color buffer texture for HDR
	glBindFramebuffer(GL_FRAMEBUFFER, hdrBuffer);
	unsigned int colorBuffer;
	glGenTextures(1, &colorBuffer);
	glBindTexture(GL_TEXTURE_2D, colorBuffer);
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA16F, playerPrefs.resolution.x, playerPrefs.resolution.y, 0, GL_RGBA, GL_FLOAT, NULL);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, colorBuffer, 0);
	glDrawBuffers(1, attachment);
	glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, rbDepth); 

	if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
		std::cout << "framebuffer not generated" << std::endl;
	glBindFramebuffer(GL_FRAMEBUFFER, 0);

	//render loop
	float deltaTime, lastTime = 0, currentTime = 0;
	
	while (!glfwWindowShouldClose(window))
	{
		currentTime = glfwGetTime();
		deltaTime = currentTime - lastTime;
		lastTime = currentTime;

		glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

		//draw background

		//g-buffer pass
		glDisable(GL_BLEND);
		glBindFramebuffer(GL_FRAMEBUFFER, gBuffer);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
		gBufferPass.useShader();

		//draw opaque models
		gBufferPass.setMatrix4f("projView", projection * view);
		gBufferPass.setMatrix4f("model", model);

		//lighting pass
		glBindFramebuffer(GL_DRAW_FRAMEBUFFER, hdrBuffer);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
		lightingPass.useShader();

		glActiveTexture(GL_TEXTURE0);
		glBindTexture(GL_TEXTURE_2D, gPosition);
		glActiveTexture(GL_TEXTURE1);
		glBindTexture(GL_TEXTURE_2D, gNormal);
		glActiveTexture(GL_TEXTURE2);
		glBindTexture(GL_TEXTURE_2D, gAlbedoSpecular);
		lightingPass.setInt("gPosition", 0);
		lightingPass.setInt("gNormal", 1);
		lightingPass.setInt("gAlbedoSpecular", 2);

		lightingPass.setVec3("lights[0].Pos", glm::vec3(0.0f));
		lightingPass.setVec3("lights[0].Color", glm::vec3(1.0f));
		lightingPass.setFloat("lights[0].Linear", 0.7f);
		lightingPass.setFloat("lights[0].Quadratic", 1.8f);
		lightingPass.setFloat("lights[0].Radius",10.0f);
		lightingPass.setVec3("viewPos", glm::vec3(0.0f));

		renderTexture();

		//draw particles and transparent objects (sorted back-to-front)
		glEnable(GL_BLEND);

		glBlendFunc(GL_SRC_ALPHA, GL_ONE);
		//alpha-blended particles


		glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
		//postprocessing/overlay

		//test rendererererererer
		testerer.useShader();

		renderTexture();

		//HDR
		glBindFramebuffer(GL_DRAW_FRAMEBUFFER, 0);
		hdrPass.useShader();
		hdrPass.setInt("hdrBuffer", 0);
		hdrPass.setFloat("exposure", 1.0f);
		glActiveTexture(GL_TEXTURE0);
		glBindTexture(GL_TEXTURE_2D, colorBuffer);
		renderTexture();



		glfwSwapBuffers(window);
	}
}

//buffers for quad to render framebuffer
unsigned int quadVAO = 0;
unsigned int quadVBO;
//renders 1x1 quad
void renderTexture()
{
	if (quadVAO == 0)
	{
		float quadVertices[] = {
			// positions        // texture Coords
			-1.0f,  1.0f, 0.0f, 0.0f, 1.0f,
			-1.0f, -1.0f, 0.0f, 0.0f, 0.0f,
			1.0f,  1.0f, 0.0f, 1.0f, 1.0f,
			1.0f, -1.0f, 0.0f, 1.0f, 0.0f,
		};
		// setup plane VAO
		glGenVertexArrays(1, &quadVAO);
		glGenBuffers(1, &quadVBO);
		glBindVertexArray(quadVAO);
		glBindBuffer(GL_ARRAY_BUFFER, quadVBO);
		glBufferData(GL_ARRAY_BUFFER, sizeof(quadVertices), &quadVertices, GL_STATIC_DRAW);
		glEnableVertexAttribArray(0);
		glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
		glEnableVertexAttribArray(1);
		glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float)));
	}
	glBindVertexArray(quadVAO);
	glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
	glBindVertexArray(0);
}

void framebuffer_size_callback(GLFWwindow * window, int width, int height)
{
	glViewport(0, 0, width, height);
}

void mouse_callback(GLFWwindow * window, double xpos, double ypos)
{
}