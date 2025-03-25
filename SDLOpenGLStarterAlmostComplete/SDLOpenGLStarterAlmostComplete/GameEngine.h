#pragma once

#include <GL/glew.h>
#include <SDL.h>
#include <SDL_opengl.h>
#include "Camera.h"
#include "Model.h"
#include "ModelRenderer.h"
#include "SkyboxRenderer.h"
#include "Terrain.h"
#include "Skydome.h"
#include "Billboard.h"
#include "BillboardRenderer.h"
#include "FontRendererFT.h"
#include "GUIRenderer.h"

namespace GE {

	// Basic Game Engine class
	class GameEngine {
	public:
		GameEngine();			// Constructor
		GameEngine(int _w, int _h);

		virtual ~GameEngine();	// Destructor

		bool init();			// Object initialisation
		bool keep_running();	// Indicates if user has closed window and, hence, game
		void processInput();	// Process Inputs
		void update();			// This is where we update game logic
		void draw();			// This is where a frame is rendered
		void shutdown();		// This is called when the game is ending
								// to release objects created during the game

		// Extra methods
		void setwindowtitle(const char*);
		bool fullscreen = false;
		int w, h;
		int windowflags;

	private:
		// Private data
		
		//int w, h;

		// SDL window object to represent the frame
		SDL_Window* window;

		// SDL Gl context to represent OpenGL in the program
		SDL_GLContext glContext;

		Camera* cam;

		//Models
		Model* shipM;
		Model* fenceM;

		//Model Renderers
		ModelRenderer* shipMr;
		ModelRenderer* fenceMr;

		//Terrain
		Terrain* terrain;
		Texture* terrainTexture;
		ModelRenderer* mrTerrain;

		//Skydome
		Skydome* skydome;
		Texture* skydomeTexture;
		ModelRenderer* mrSkydome;

		//Textures
		Texture* shipTex;
		Texture* fenceTex;

		SkyboxRenderer* skybox;

		//GUI
		GUIRenderer* gr;

		//FPSMsg text object
		GUIText* FPSMsg;

		//Minimap
		GUIImage* miniMapImg;
		GUIImage* miniMapPlayerImg;

		//Billboard Objects
		Texture* bbTex;
		Billboard* bb;
		BillboardRenderer* bbr;

		FontRendererFT* fontFT;

		Uint32 last_time, current_time, frame_count;
	};

	// Helper function
	void display_info_message(const char*);

}