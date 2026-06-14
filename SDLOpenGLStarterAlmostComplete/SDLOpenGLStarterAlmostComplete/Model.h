#pragma once

#include <GL/glew.h>
#include <SDL.h>
#include <SDL_opengl.h>
#include <glm/glm.hpp>

namespace GE
{
	struct Vertex
	{
		float x, y, z;
		float u, v;
		float nx, ny, nz;


		Vertex(float _x, float _y, float _z, float _u, float _v, float _nx, float _ny, float _nz) {
			x = _x;
			y = _y;
			z = _z;
			
			u = _u;
			v = _v;

			nx = _nx;
			ny = _ny;
			nz = _nz;
		}

		Vertex() {
			x = y = z = 0.0f;
			u = v = 0.0f;
			nx = ny = nz = 0.0f;
		}
	};

	class Model
	{
	public:

		Model() {

			vbo = 0;
			numVertices = 0;
		}

		~Model() {

			glDeleteBuffers(1, &vbo);
		}

		bool loadFromFile(const char* filename);

		GLuint getVertices() {

			return vbo;
		}

		int getNumVertices() {

			return numVertices;
		}


	private:

		GLuint vbo;
		int numVertices;
	};

}


