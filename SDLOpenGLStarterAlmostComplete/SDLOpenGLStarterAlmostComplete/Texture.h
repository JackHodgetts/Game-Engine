#pragma once
#include <GL/glew.h>
#include <SDL.h>
#include <SDL_image.h>
#include <string>
#include <vector>


namespace GE {
	class Texture
	{
	public:

		Texture(std::string filename) {
			width = 0;
			height = 0;

			textureName = 0;

			loadTexture(filename);
		}

		~Texture() {
			glDeleteTextures(1, &textureName);
		}

		Texture(GLuint name) {
			textureName = name;

			glBindTexture(GL_TEXTURE_2D, textureName);

			glGetTexLevelParameteriv(GL_TEXTURE_2D, 0, GL_TEXTURE_WIDTH, &width);
			glGetTexLevelParameteriv(GL_TEXTURE_2D, 0, GL_TEXTURE_HEIGHT, &height);

			glBindTexture(GL_TEXTURE_2D, 0);

			format = GL_RGBA;
		}

		int getWidth() {
			return width;
		}

		int getHeight() {
			return height;
		}

		Uint32 getFormat() {
			return format;
		}

		GLuint getTextureName() {
			return textureName;
		}

		bool isLoadedSuccessfully() const {
			return isLoaded; 
		}

	private:

		void loadTexture(std::string filename);

		bool isLoaded = false;

	private:

		int width;
		int height;

		Uint32 format;

		GLuint textureName;
	};

}