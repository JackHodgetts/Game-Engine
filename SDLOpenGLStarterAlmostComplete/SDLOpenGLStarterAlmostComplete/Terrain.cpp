#include "Terrain.h"
#include "Model.h"
#include <SDL_image.h>
#include <vector>
#include <iostream>

namespace GE {
	Terrain::Terrain() {
		// 1. Load the heightmap image from a file.  It would be better to
		// pass the name of the heightmap image file to the constructor rather
		// than hard code the name into the constructor

		SDL_Surface* heightMap = IMG_Load("./assets/terrain-heightmap.png");


		// 2. Get the resolution of the heightmap image as it defines the
		// vertices in the terrain.  Each pixel in image corresponds to a
		// vertex

		int height = heightMap->h;
		int width = heightMap->w;

		if (!heightMap) {
			std::cerr << "Error: Failed to load heightmap!" << std::endl;
			return;
		}
		else {
			std::cout << "Heightmap loaded successfully: " << width << "x" << height << std::endl;
		}


		// 3. Create a pointer variable as a means of accessing the pixels
		// in the image.  Pixel colour defines the Y of a vertex

		unsigned char* imageData = (unsigned char*)heightMap->pixels;


		// 4. Get the number of channels as need this to work out
		// where red colour is in a specific pixel.

		int channels = heightMap->format->BytesPerPixel;

		if (!imageData) {
			std::cerr << "Error: Image data is null!" << std::endl;
		}
		else {
			std::cout << "Image data loaded with " << channels << " channels." << std::endl;
		}


		// 5. Define height and size scales of the terrain.  Again, it would
		// be better to pass these values as parameters to constructor instead
		// of hard code them in the constructor

		float heightScaling = 10.f;
		float scaling = 100.0f;


		// 6. Vectors for storing the vertices and indices (of vertices)

		std::vector<Vertex> vertices;
		std::vector<GLuint> indices;

		// 7. These loops create the vertices for the terrain
		// Size of terrain is based on heightmap resolution width and height

		for (int i = 0; i < 10; i++) { // Print first 10 pixel values
			std::cout << "Pixel " << i << ": " << (int)imageData[i * channels] << std::endl;
		}

		float x, y, z, u, v;
		for (int row = 0; row < height; row++) {

			for (int column = 0; column < width; column++) {

				unsigned char redPixel = imageData[((row * width) + column) * channels];

				x = (float)column / (float)(width - 1) * scaling;
				z = (float)row / (float)(height - 1) * scaling;
				y = redPixel / 255.0f * heightScaling;

				u = (float)column / (float)(width - 1);
				v = (float)(height - row) / (float)(height - 1);

				vertices.push_back(Vertex(x, y, z, u, v));

			}
		}
	

		// 8. These loops create the indices for the index buffer
		// See slides 16 and 17 in the lecture notes

		unsigned int c, n;
		for (int row = 0; row < height - 1; row++) {
			for (int column = 0; column < width - 1; column++) {

				c = row * width + column;
				n = (row + 1) * width + column;

				indices.push_back(c);
				indices.push_back(n);
				indices.push_back(c + 1);
				indices.push_back(c + 1);
				indices.push_back(n);
				indices.push_back(n + 1);

			}
		}


		// 9 .Create the vertex buffer.  Same as creating vertex buffer for model

		glGenBuffers(1, &vbo);
		glBindBuffer(GL_ARRAY_BUFFER, vbo);
		glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(Vertex), vertices.data(), GL_STATIC_DRAW);
		glBindBuffer(GL_ARRAY_BUFFER, 0);


		// 10. Create the index buffer.  Same way as creating a vertex buffer except
		// type is GL_ELEMENT_ARRAY_BUFFER and use the indices vector
		
		glGenBuffers(1, &ibo);
		glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ibo);
		glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(unsigned int), indices.data(), GL_STATIC_DRAW);
		glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);

		if (vbo == 0) {
			std::cerr << "Error: Failed to generate VBO!" << std::endl;
		}
		if (ibo == 0) {
			std::cerr << "Error: Failed to generate IBO!" << std::endl;
		}

		std::cout << "VBO: " << vbo << ", IBO: " << ibo << ", Index Count: " << indexCount << std::endl;

		// 11. Store the number of indices as need this for rendering
		// the terrain

		indexCount = indices.size();


		// 12. Tidy up

		SDL_FreeSurface(heightMap);

	}

}

