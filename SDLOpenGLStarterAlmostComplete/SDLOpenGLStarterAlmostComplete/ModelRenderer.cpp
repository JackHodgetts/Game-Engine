#include "ModelRenderer.h"
#include <iostream>
#include <glm/gtc/type_ptr.hpp>

namespace GE {

	ModelRenderer::ModelRenderer()
	{
		pos_x = pos_y = pos_z = 0.0f;
		rot_x = rot_y = rot_z = 0.0f;

		scale_x = scale_y = scale_z = 1.0f;

		programId = 0;

		vertexLocation = 0;

		vertexUVLocation = 0;

		vbo = 0;

		transformUniformId = 0;
		viewUniformId = 0;
		projectionUniformId = 0;
	}

	ModelRenderer::~ModelRenderer()
	{
	}

	void displayShaderCompilerError(GLuint shaderId) {

		GLint MsgLen = 0;

		glGetShaderiv(shaderId, GL_INFO_LOG_LENGTH, &MsgLen);

		if (MsgLen > 1) {

			GLchar* Msg = new GLchar[MsgLen + 1];

			glGetShaderInfoLog(shaderId, MsgLen, NULL, Msg);

			std::cerr << "Error compiling shader" << Msg << std::endl;

			delete[] Msg;
		}
	}

	void ModelRenderer::init()
	{
		std::cout << "Initializing ModelRenderer..." << std::endl;

		GLuint vertexShader = glCreateShader(GL_VERTEX_SHADER);

		const GLchar* V_ShaderCode[] = {
			"#version 410\n"
			"in vec3 vertexPos3D;\n"
			"in vec3 vertexNormal;\n"
			"in vec2 vUV;\n"
			"out vec2 uv;\n"
			"out vec3 posW;\n"
			"out vec3 outNormal;\n"
			"uniform mat4 viewMat;\n"
			"uniform mat4 projMat;\n"
			"uniform mat4 transformMat;\n"
			"void main() {\n"
			"vec4 v = vec4(vertexPos3D.xyz, 1);\n"
			"posW = vec3(viewMat * transformMat * v);\n"
			"outNormal = vec3(viewMat * transformMat * vec4(vertexNormal, 0.0f));\n"
			"v = projMat * viewMat * transformMat * v;\n"
			"gl_Position = v;\n"
			"uv = vUV;\n"
			"}\n"
		};

		glShaderSource(vertexShader, 1, V_ShaderCode, NULL);

		glCompileShader(vertexShader);

		GLint isShaderCompiledOK = GL_FALSE;

		glGetShaderiv(vertexShader, GL_COMPILE_STATUS, &isShaderCompiledOK);

		if (isShaderCompiledOK != GL_TRUE) {

			std::cerr << "Unable to compile vertex shader" << std::endl;

			displayShaderCompilerError(vertexShader);

			return;
		}

		GLuint fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);

		const GLchar* F_ShaderCode[] = {
			"#version 410\n" //1
			"in vec2 uv;\n" //2
			"in vec3 outNormal;\n" //3
			"in vec3 posW;\n" //4
			"const vec3 lightColour = vec3(1.0f, 1.0f, 1.0f);\n" //5
			"const vec3 ambient = vec3(0.2f, 0.2f, 0.2f);\n" //6
			"const vec3 lightPos = vec3(0.0f, 0.0f, 0.0f);\n" //7
			"const float shininess = 32.0f;\n" //8
			"const float specularStrength = 0.2f;\n" //9
			"uniform vec3 viewPos;\n" //10 
			"uniform sampler2D sampler;\n" //11
			"out vec4 fragmentColour;\n" //12
			"void main()\n" //13
			"{\n" //14
			"vec4 texColour = texture(sampler, uv).rgba;\n" //15
			"vec3 normalizedNormal = normalize(outNormal);\n" //16
			"vec3 lightDirection = normalize(lightPos - posW);\n" //17
			"float diffIllum = max(dot(normalizedNormal, lightDirection), 0.0f);\n" //18
			"vec3 diffuse = diffIllum * lightColour;\n" //19
			"vec3 viewDir = normalize(viewPos - posW);\n" //20
			"vec3 reflectDirection = reflect(-lightDirection, normalizedNormal);\n"
			"float spec = pow(max(dot(viewDir, reflectDirection), 0.0f), shininess);\n"
			"vec3 specular = specularStrength * spec * lightColour;\n"
			"vec3 finalColour = ambient + diffuse * texColour.rgb + specular;\n"
			"fragmentColour = vec4(finalColour, texColour.a);\n"
			"}\n"
		};

		glShaderSource(fragmentShader, 1, F_ShaderCode, NULL);

		glCompileShader(fragmentShader);

		isShaderCompiledOK = GL_FALSE;
		glGetShaderiv(fragmentShader, GL_COMPILE_STATUS, &isShaderCompiledOK);

		if (isShaderCompiledOK != GL_TRUE) {
			std::cerr << "Unable to compile fragment shader" << std::endl;

			displayShaderCompilerError(fragmentShader);

			return;
		}

		programId = glCreateProgram();

		glAttachShader(programId, vertexShader);
		glAttachShader(programId, fragmentShader);

		glLinkProgram(programId);

		GLint isProgramLinked = GL_FALSE;
		glGetProgramiv(programId, GL_LINK_STATUS, &isProgramLinked);
		if (isProgramLinked != GL_TRUE) {

			std::cerr << "Failed to link program" << std::endl;
		}

		vertexLocation = glGetAttribLocation(programId, "vertexPos3D");

		if (vertexLocation == -1) {

			std::cerr << "Problem getting vertex3DPos" << std::endl;
		}

		vertexUVLocation = glGetAttribLocation(programId, "vUV");

		if (vertexUVLocation == -1) {
			std::cerr << "Problem getting vUV" << std::endl;
		}

		vertexNormal = glGetAttribLocation(programId, "vertexNormal");

		if (vertexNormal == -1) {
			std::cerr << "Problem getting vertexNormal" << std::endl;
		}

		viewUniformId = glGetUniformLocation(programId, "viewMat");
		projectionUniformId = glGetUniformLocation(programId, "projMat");
		transformUniformId = glGetUniformLocation(programId, "transformMat");
		samplerId = glGetUniformLocation(programId, "sampler");
		viewPosID = glGetUniformLocation(programId, "viewPos");

		std::cout << "ModelRenderer initialized." << std::endl;
	}

	void ModelRenderer::update()
	{
	}

	void ModelRenderer::draw(Camera* cam, Terrain* terrain)
	{
		glEnable(GL_CULL_FACE);

		glm::mat4 transformationMat = glm::mat4(1.0f);

		transformationMat = glm::translate(transformationMat, glm::vec3(pos_x, pos_y, pos_z));
		transformationMat = glm::rotate(transformationMat, glm::radians(rot_x), glm::vec3(1.0f, 0.0f, 0.0f));
		transformationMat = glm::rotate(transformationMat, glm::radians(rot_y), glm::vec3(0.0f, 1.0f, 0.0f));
		transformationMat = glm::rotate(transformationMat, glm::radians(rot_z), glm::vec3(0.0f, 0.0f, 1.0f));
		transformationMat = glm::scale(transformationMat, glm::vec3(scale_x, scale_y, scale_z));

		glm::mat4 viewMat = cam->getViewMatrix();
		glm::mat4 projectionMat = cam->getProjectionMatrix();

		glUseProgram(programId);

		glUniformMatrix4fv(transformUniformId, 1, GL_FALSE, glm::value_ptr(transformationMat));
		glUniformMatrix4fv(viewUniformId, 1, GL_FALSE, glm::value_ptr(viewMat));
		glUniformMatrix4fv(projectionUniformId, 1, GL_FALSE, glm::value_ptr(projectionMat));

		glUniform3f(viewPosID, cam->getPosX(), cam->getPosY(), cam->getPosZ());

		glBindBuffer(GL_ARRAY_BUFFER, terrain->getVertices());

		glEnableVertexAttribArray(vertexLocation);

		glVertexAttribPointer(vertexLocation, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, x));

		glEnableVertexAttribArray(vertexUVLocation);

		glVertexAttribPointer(vertexUVLocation, 4, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, u));

		glEnableVertexAttribArray(vertexNormal);

		glVertexAttribPointer(vertexNormal, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, nx));

		glActiveTexture(GL_TEXTURE0);
		glUniform1i(samplerId, 0);
		glBindTexture(GL_TEXTURE_2D, tex->getTextureName());

		glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, terrain->getIndices());

		glDrawElements(GL_TRIANGLES, terrain->getIndexCount(), GL_UNSIGNED_INT, nullptr);

		glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);

		// Deselect the attribute from context
		glDisableVertexAttribArray(vertexLocation);

		glDisableVertexAttribArray(vertexUVLocation);

		glDisableVertexAttribArray(vertexNormal);

		glBindBuffer(GL_ARRAY_BUFFER, 0);

		// Deselect program from context
		glUseProgram(0);

		glDisable(GL_CULL_FACE);
	}

	void ModelRenderer::draw(Camera* cam, Model* model)
	{
		//std::cout << "Drawing model with " << model->getNumVertices() << " vertices." << std::endl;

		glEnable(GL_CULL_FACE);

		glm::mat4 transformationMat = glm::mat4(1.0f);

		transformationMat = glm::translate(transformationMat, glm::vec3(pos_x, pos_y, pos_z));
		transformationMat = glm::rotate(transformationMat, glm::radians(rot_x), glm::vec3(1.0f, 0.0f, 0.0f));
		transformationMat = glm::rotate(transformationMat, glm::radians(rot_y), glm::vec3(0.0f, 1.0f, 0.0f));
		transformationMat = glm::rotate(transformationMat, glm::radians(rot_z), glm::vec3(0.0f, 0.0f, 1.0f));
		transformationMat = glm::scale(transformationMat, glm::vec3(scale_x, scale_y, scale_z));

		glm::mat4 viewMat = cam->getViewMatrix();
		glm::mat4 projectionMat = cam->getProjectionMatrix();

		glUseProgram(programId);

		glUniformMatrix4fv(transformUniformId, 1, GL_FALSE, glm::value_ptr(transformationMat));
		glUniformMatrix4fv(viewUniformId, 1, GL_FALSE, glm::value_ptr(viewMat));
		glUniformMatrix4fv(projectionUniformId, 1, GL_FALSE, glm::value_ptr(projectionMat));

		glUniform3f(viewPosID, cam->getPosX(), cam->getPosY(), cam->getPosZ());

		glBindBuffer(GL_ARRAY_BUFFER, model->getVertices());

		glEnableVertexAttribArray(vertexLocation);

		glVertexAttribPointer(vertexLocation, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, x));

		glEnableVertexAttribArray(vertexUVLocation);

		glVertexAttribPointer(vertexUVLocation, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, u));

		glEnableVertexAttribArray(vertexNormal);

		glVertexAttribPointer(vertexNormal, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, nx));

		glActiveTexture(GL_TEXTURE);
		glUniform1i(samplerId, 0);
		glBindTexture(GL_TEXTURE_2D, tex->getTextureName());

		glDrawArrays(GL_TRIANGLES, 0, model->getNumVertices());

		glDisableVertexAttribArray(vertexLocation);

		glDisableVertexAttribArray(vertexUVLocation);

		glDisableVertexAttribArray(vertexNormal);

		glBindBuffer(GL_ARRAY_BUFFER, 0);

		glUseProgram(0);

		glDisable(GL_CULL_FACE);

		//std::cout << "Model drawn successfully." << std::endl;

		//std::cout << "Model Position: (" << pos_x << ", " << pos_y << ", " << pos_z << ")\n";
		//std::cout << "Model Rotation: (" << rot_x << ", " << rot_y << ", " << rot_z << ")\n";
		//std::cout << "Model Scale: (" << scale_x << ", " << scale_y << ", " << scale_z << ")\n";
	}

	void ModelRenderer::destroy()
	{
		std::cout << "Destroying ModelRenderer..." << std::endl;

		if (vbo != 0) {
			glDeleteBuffers(1, &vbo);
			vbo = 0;  // Reset after deletion
			std::cout << "VBO deleted successfully." << std::endl;
		}

		glDeleteProgram(programId);
		std::cout << "Shader program deleted." << std::endl;
	}

}
