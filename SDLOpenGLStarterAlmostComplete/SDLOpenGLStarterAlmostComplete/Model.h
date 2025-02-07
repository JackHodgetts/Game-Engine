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
		float r, g, b, a;


		Vertex(float _x, float _y, float _z, float _r, float _g, float _b, float _a) {
			x = _x;
			y = _y;
			z = _z;

			r = _r;
			g = _g;
			b = _b;
			a = _a;
		}

		Vertex() {
			x = y = z = 0.0f;
			r = g = b = a = 0.0f;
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


