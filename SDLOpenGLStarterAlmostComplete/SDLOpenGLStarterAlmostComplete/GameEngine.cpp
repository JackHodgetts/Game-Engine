#include "GameEngine.h"
#include <iostream>

namespace GE {

	GameEngine::GameEngine() {

	}

	GameEngine::~GameEngine()
	{
	}

	bool GameEngine::init() {
		// ADD CODE FOR STEP 15 here
		// Initialise SDL video subsystem
		if (SDL_Init(SDL_INIT_VIDEO) < 0) {
			std::cerr << "Unable to intialise SDL! SDL error: " << SDL_GetError() << std::endl;

			return false;
		}

		// ADD CODE FOR STEP 16 HERE
		// Set the OpenGL version for the program
		SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 4);
		SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 1);


		// Set the type of profile which is core meaning modern OpenGL
		// means no legacy features for backwards compatibility

		SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_COMPATIBILITY);


		// Create the window and frame features
		// In this case window has a fixed size and prepares window for OpenGL to render into
		window = SDL_CreateWindow("SDL OpenGL", 50, 50, 640, 480, SDL_WINDOW_OPENGL | SDL_WINDOW_SHOWN);

		// Check window was created
		if (window == nullptr) {
			// Display an error if window wasn't created
			// Could log the errors to a file or create more robust error handling
			// e.g. give specific errors a number
			std::cerr << "Unable to create window! SDL error: " << SDL_GetError() << std::endl;

			// Return failure so caller can work out what to do
			return false;
		}

		// ADD CODE FOR STEP 18 HERE
		// Creates the OpenGL context and links it to the window object
		// Context represents OpenGL for program such as objects and drawing
		glContext = SDL_GL_CreateContext(window);


		// Check context object was created
		if (glContext == nullptr) {
			//Display error and return failure
			std::cerr << "SDL could not create GL context! SDL error: " << SDL_GetError() << std::endl;

			return false;
		}


		// ADD CODE FOR STEP 19 HERE
		// Initialise GLEW.  GLEW solves a problem with OpenGL on windows
		// as default API supported by Windows is 1.1 (from 1997)
		// GLEW binds latest extensions that can be used

		GLenum status = glewInit();


		// Check GLEW initialised ok
		if (status != GLEW_OK) {
			std::cerr << "Error initialising GLEW! Error: " << glewGetErrorString(status) << std::endl;

			return false;
		}


		// ADD CODE FOR STEP 20 HERE
		// Try to turn on VSync.  Maybe this could be a parameter to the init method
		// rather than hard coded
		if (SDL_GL_SetSwapInterval(1) != 0) {
			std::cerr << "Warning: unable to set VSync! Error: " << SDL_GetError() << std::endl;

			return false;
		}

		cam = new Camera(glm::vec3(0.0f, 0.0f, 5.0f),
			glm::vec3(0.0f, 0.0f, 0.0f),
			glm::vec3(0.0f, 1.0f, 0.0f),
			45.0f, 640.0f / 480.0f, 0.1f, 1000.0f);

		terrain = new Terrain();

		std::cout << "Attempting to load model from path: .//assets/terrain-texture.png" << std::endl;
		terrainTexture = new Texture(".//assets/terrain-texture.png");

		if (!terrainTexture) {
			std::cerr << "Failed to load terrain texture!" << std::endl;
		}
		else {
			std::cout << "Terrain texture loaded successfully." << std::endl;
		}


		mrTerrain = new ModelRenderer();
		mrTerrain->init();
		mrTerrain->setTexture(terrainTexture);

		std::cout << "Terrain ModelRenderer initialized." << std::endl;

		//skydome = new Skydome();

		//skydomeTexture = new Texture(".//assets/skydome.jpg");

		//mrSkydome = new ModelRenderer();
		//mrSkydome->init();
		//mrSkydome->setTexture(skydomeTexture);

		//m1 = new Model();

		//std::cout << "Attempting to load model from path: .\\assets\cherrytree.obj" << std::endl;
		//bool result = m1->loadFromFile(".\\assets\cherrytree.obj");
		//
		//mr = new ModelRenderer();

		//mr->init();

		//mr->setPos(0.0f, -5.0f, -20.0f);

		//m2 = new Model();

		//std::cout << "Attempting to load model from path: .\\assets\monkey.obj" << std::endl;
		//bool result1 = m2->loadFromFile(".\\assets\monkey.obj");

		//mr1 = new ModelRenderer();

		//mr1->init();

		//mr1->setPos(-5.0f, -5.0f, -20.0f);

		m3 = new Model();

		std::cout << "Attempting to load model from path: .//assets/space_frigate_6.obj" << std::endl;
		bool result2 = m3->loadFromFile(".//assets/space_frigate_6.obj");

		tex = new Texture(".//assets/space_frigate_6_color.jpg");

		mr2 = new ModelRenderer();

		mr2->init();

		mr2->setPos(0.0f, 0.0f, -20.0f);
		mr2->setScale(0.2f, 0.2f, 0.2f);
		mr2->setTexture(tex);

		skybox = new SkyboxRenderer(".//assets/front.jpg", ".//assets/back.jpg", ".//assets/right.jpg", ".//assets/left.jpg", ".//assets/top.jpg", ".//assets/bottom.jpg");

		bbTex = new Texture(".//assets/tree.png");

		bb = new Billboard(bbTex);

		bb->setScaleX(10.f);
		bb->setScaleY(10.f);

		bb->setZ(-10.0f);

		bbr = new BillboardRenderer();

		bbr->init();

		//m4 = new Model();

		//std::cout << "Attempting to load model from path: .\\assets\fence.obj" << std::endl;
		//bool result3 = m4->loadFromFile(".\\assets\fence.obj");

		//mr3 = new ModelRenderer();

		//mr3->init();

		//mr3->setPos(2.0f, 0.0f, -20.0f);

		//mr3->setScale(2.0f, 2.0f, 2.0f);


		// Got this far then must have been successful setting up SDL and OpenGL
		return true;
	}

	// A game would call this function to check if the user closed the window
	// resulting in a SQL_QUIT message
	bool GameEngine::keep_running() {
		// Need to do this keep the event queue up to date
		SDL_PumpEvents();

		SDL_Event evt;

		// Check for quit event
		if (SDL_PeepEvents(&evt, 1, SDL_GETEVENT, SDL_QUIT, SDL_QUIT)) {
			// If user quit program, then return false meaning
			// don't keep running
			return false;
		}

		// Got this far means no quit event so keep running
		return true;
	}

	void GameEngine::processInput() {

		const float camSpeed = 0.2f;
		const float mouseSens = 0.1f;

		int mouse_x, mouse_y;
		SDL_GetMouseState(&mouse_x, &mouse_y);

		int diffx = mouse_x - (w / 2);
		int diffy = (h / 2) - mouse_y;

		cam->setYaw(cam->getYaw() + diffx * mouseSens);
		cam->setPitch(cam->getPitch() + diffy * mouseSens);

		SDL_WarpMouseInWindow(window, w / 2, h / 2);

		glm::vec3 direction;
		direction.x = cos(glm::radians(cam->getYaw())) * cos(glm::radians(cam->getPitch()));
		direction.y = sin(glm::radians(cam->getPitch()));
		direction.z = sin(glm::radians(cam->getYaw())) * cos(glm::radians(cam->getPitch()));
		cam->setTarget(glm::normalize(direction));

		bool keyStates[4] = { 0, 0, 0, 0 };

		int UP = 0, DOWN = 1, LEFT = 2, RIGHT = 3;

		SDL_Event e;
		while (SDL_PollEvent(&e)) {
			if (e.type == SDL_KEYDOWN) {
				switch (e.key.keysym.scancode) {
				case SDL_SCANCODE_UP:
					keyStates[UP] = true;
					break;
				case SDL_SCANCODE_DOWN:
					keyStates[DOWN] = true;
					break;
				case SDL_SCANCODE_LEFT:
					keyStates[LEFT] = true;
					break;
				case SDL_SCANCODE_RIGHT:
					keyStates[RIGHT] = true;
					break;
				}
			}

			if (e.type == SDL_KEYUP) {
				switch (e.key.keysym.scancode) {
				case SDL_SCANCODE_UP:
					keyStates[UP] = false;
					break;
				case SDL_SCANCODE_DOWN:
					keyStates[DOWN] = false;
					break;
				case SDL_SCANCODE_LEFT:
					keyStates[LEFT] = false;
					break;
				case SDL_SCANCODE_RIGHT:
					keyStates[RIGHT] = false;
					break;
				}
			}
		}

		if (keyStates[UP]) {
			cam->setPos(cam->getPos() + cam->getTarget() * camSpeed);
		}

		if (keyStates[DOWN]) {
			cam->setPos(cam->getPos() - cam->getTarget() * camSpeed);
		}

		if (keyStates[LEFT]) {
			cam->setPos(cam->getPos() - glm::normalize(glm::cross(cam->getTarget(), cam->getUpDir())) * camSpeed);
		}

		if (keyStates[RIGHT]) {
			cam->setPos(cam->getPos() + glm::normalize(glm::cross(cam->getTarget(), cam->getUpDir())) * camSpeed);
		}

		cam->updateCamMatrices();
	}

	// Update method which updates the game logic
	// Does nothing for this example
	void GameEngine::update() {
		
		mr2->setRotation(0.0f, mr2->getRotY() + 2.5f, 0.0f);

	}

	// Draw method.  Will modify this to render more complex scenes
	// For now clears the background
	void GameEngine::draw() {

		glClearColor(0.392f, 0.584, 0.929, 1.0f);
		glEnable(GL_DEPTH_TEST);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

		skybox->draw(cam);

		/*mrSkydome->draw(cam, skydome);*/

		mrTerrain->draw(cam, terrain);

		if (!terrain) {
			std::cerr << "Error: Terrain object is null!" << std::endl;
		}

		//mr->draw(cam, m1);
		//mr1->draw(cam, m2);
		mr2->draw(cam, m3);
		//mr3->draw(cam, m4);

		bbr->draw(bb, cam);

		SDL_GL_SwapWindow(window);


	}

	// Shutdown method closes OpenGL and SDL down
	// Will need to modify when we create additional objects
	void GameEngine::shutdown() {


		mr2->destroy();

		skybox->destroy();

		mrTerrain->destroy();

		delete skybox;
		delete m1;
		delete m2;
		delete m3;
		delete m4;
		delete mr;
		delete mr1;
		delete mr2;
		delete mr3;

		delete bbr;
		delete bb;
		delete bbTex;

		SDL_DestroyWindow(window);

		window = nullptr;

		SDL_Quit();
	}

	// Simple helper method to set the text in window title bar
	void GameEngine::setwindowtitle(const char* new_title) {
		SDL_SetWindowTitle(window, new_title);
	}

	// Simple helper function to display program information
	// Note it is separate from the GameEngine class as it doesn't depend on it
	void display_info_message(const char* msg) {
		SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_INFORMATION, "Basic Game Engine", msg, nullptr);
	}

}