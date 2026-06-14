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
#include "InstancedRenderer.h"
#include "FrameBuffer.h"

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

		// SDL window object to represent the frame
		SDL_Window* window;

		// SDL Gl context to represent OpenGL in the program
		SDL_GLContext glContext;

		//Camera
		Camera* cam;
		Camera* mirrorCam;

		//Models
		Model* fenceM;
		Model* house1M;
		Model* well;
		Model* bucket;
		Model* lantern;

		Model* riceBase;
		Model* rice;

		//Model Renderers
		ModelRenderer* houseMr;
		ModelRenderer* wellMr;
		ModelRenderer* bucketMr;

		ModelRenderer* fenceMr;
		ModelRenderer* fenceMr2;
		ModelRenderer* fenceMr3;
		ModelRenderer* fenceMr4;
		ModelRenderer* fenceMr5;
		ModelRenderer* fenceMr6;
		ModelRenderer* fenceMr7;
		ModelRenderer* fenceMr8;
		ModelRenderer* fenceMr9;
		ModelRenderer* fenceMr10;

		ModelRenderer* lanternMr;
		ModelRenderer* lanternMr2;
		ModelRenderer* lanternMr3;
		ModelRenderer* lanternMr4;
		ModelRenderer* lanternMr5;
		ModelRenderer* lanternMr6;
		ModelRenderer* lanternMr7;
		ModelRenderer* lanternMr8;

		//Terrain
		Terrain* terrain;
		Texture* terrainTexture;
		ModelRenderer* mrTerrain;

		//Textures
		Texture* fenceTex;
		Texture* houseTex;
		Texture* wellTex;
		Texture* bucketTex;
		Texture* lanternTex;
		Texture* riceBaseTex;
		Texture* riceTex;

		Texture* miniMapPlayerTexture;

		//SkyBox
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

		Texture* bbTex1;
		Billboard* bb1;
		BillboardRenderer* bbr1;

		Texture* bbTex2;
		Billboard* bb2;
		BillboardRenderer* bbr2;

		Texture* bbTex3;
		Billboard* bb3;
		BillboardRenderer* bbr3;

		Texture* bbTex4;
		Billboard* bb4;
		BillboardRenderer* bbr4;

		Texture* bbTex5;
		Billboard* bb5;
		BillboardRenderer* bbr5;

		Texture* bbTex6;
		Billboard* bb6;
		BillboardRenderer* bbr6;

		Texture* bbTex7;
		Billboard* bb7;
		BillboardRenderer* bbr7;

		Texture* bbTex8;
		Billboard* bb8;
		BillboardRenderer* bbr8;

		Texture* bbTex9;
		Billboard* bb9;
		BillboardRenderer* bbr9;

		Texture* bbTex10;
		Billboard* bb10;
		BillboardRenderer* bbr10;

		//Instance Renderer
		InstancedRenderer* ir;
		InstancedRenderer* ir2;
		InstancedRenderer* ir3;

		//FontRenderer
		FontRendererFT* fontFT;

		//FPS
		Uint32 last_time, current_time, frame_count;

		//FrameBuffer
		FrameBuffer* fb;

		Model* quadModel;
		ModelRenderer* quadModelRenderer;

		glm::vec3 mainPos, mainTarget, up, mirrorPos, mirrorTarget, mirrorUp;
	};

	// Helper function
	void display_info_message(const char*);

}