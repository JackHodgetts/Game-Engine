#include "GameEngine.h"
#include <iostream>
#include <sstream>

namespace GE {

	GameEngine::GameEngine() {

		w = 640.0f;
		h = 480.0f;
	}

	GameEngine::GameEngine(int _w, int _h) {

		w = _w;
		h = _h;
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
		window = SDL_CreateWindow("SDL OpenGL", 50, 50, w, h, SDL_WINDOW_OPENGL | SDL_WINDOW_SHOWN);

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
			45.0f, w / h, 0.1f, 1000.0f);

		//mirrorCam = new Camera(glm::vec3(0.0f, 0.0f, 5.0f),
		//	glm::vec3(0.0f, 0.0f, 0.0f),
		//	glm::vec3(0.0f, 1.0f, 0.0f),
		//	45.0f, w / h, 0.1f, 1000.0f);

		terrain = new Terrain();

		std::cout << "Attempting to load model from path: .//assets/TextureMap.png" << std::endl;
		terrainTexture = new Texture(".//assets/TextureMap.png");

		mrTerrain = new ModelRenderer();
		mrTerrain->init();
		mrTerrain->setTexture(terrainTexture);

		std::cout << "Terrain ModelRenderer initialized." << std::endl;

		shipM = new Model();

		std::cout << "Attempting to load model from path: .//assets/space_frigate_6.obj" << std::endl;
		bool result2 = shipM->loadFromFile(".//assets/space_frigate_6.obj");

		shipTex = new Texture(".//assets/space_frigate_6_color.jpg");
		std::cout << "Attempting to load model from path: .//assets/space_frigate_6_color.jpg" << std::endl;

		shipMr = new ModelRenderer();

		shipMr->init();

		shipMr->setPos(0.0f, 0.0f, -20.0f);
		shipMr->setScale(0.2f, 0.2f, 0.2f);
		shipMr->setTexture(shipTex);

		house1M = new Model();

		std::cout << "Attempting to load model from path: .//assets/House_1.obj" << std::endl;
		bool HouseTest = house1M->loadFromFile(".//assets/House_1.obj");

		houseTex = new Texture(".//assets/house_mat_Base_Color.png");
		std::cout << "Attempting to load Texture from path: .//assets/house_mat_Base_Color.obj" << std::endl;

		houseMr = new ModelRenderer();

		houseMr->init();
		houseMr->setPos(0.0f, 0.0f, 50.0f);
		houseMr->setScale(0.8f, 0.8f, 0.8f);
		houseMr->setTexture(houseTex);

		fenceM = new Model();

		std::cout << "Attempting to laod model from path: .//assets/fence.obj" << std::endl;
		bool result3 = fenceM->loadFromFile(".//assets/fence.obj");

		fenceTex = new Texture(".//assets/WoodPlanks.png");

		fenceMr = new ModelRenderer();

		fenceMr->init();

		fenceMr->setPos(0.0f, 5.0f, -20.0f);
		fenceMr->setScale(1.0f, 1.0f, 1.0f);
		fenceMr->setTexture(fenceTex);

		well = new Model();
		std::cout << "Attempting to laod model from path: .//assets/WellModel.obj" << std::endl;
		bool result4 = well->loadFromFile(".//assets/WellModel.obj");

		wellTex = new Texture(".//assets/StoneTexture.png");
		wellMr = new ModelRenderer();

		wellMr->init();
		wellMr->setPos(30.0f, 3.1f, 70.0f);
		wellMr->setTexture(wellTex);

		bucket = new Model();
		std::cout << "Attempting to laod model from path: .//assets/Bucket.obj" << std::endl;
		bool result5 = bucket->loadFromFile(".//assets/Bucket.obj");

		bucketTex = new Texture(".//assets/Wood.png");
		bucketMr = new ModelRenderer();

		bucketMr->init();
		bucketMr->setPos(32.5f, 2.5f, 70.0f);
		bucketMr->setScale(0.5f, 0.5f, 0.5f);
		bucketMr->setTexture(bucketTex);

		lantern = new Model();
		std::cout << "Attempting to laod model from path: .//assets/Lantern.obj" << std::endl;
		bool result6 = lantern->loadFromFile(".//assets/Lantern.obj");

		lanternTex = new Texture(".//assets/StoneTexture.png");
		lanternMr = new ModelRenderer();
		lanternMr2 = new ModelRenderer();
		lanternMr3 = new ModelRenderer();
		lanternMr4 = new ModelRenderer();
		lanternMr5 = new ModelRenderer();
		lanternMr6 = new ModelRenderer();
		lanternMr7 = new ModelRenderer();
		lanternMr8 = new ModelRenderer();

		lanternMr->init();
		lanternMr->setPos(48.0f, 2.0f, 67.0f);
		lanternMr->setScale(0.8f, 0.8f, 0.8f);
		lanternMr->setTexture(lanternTex);

		lanternMr2->init();
		lanternMr2->setPos(48.0f, 1.8f, 62.5f);
		lanternMr2->setScale(0.8f, 0.8f, 0.8f);
		lanternMr2->setTexture(lanternTex);

		lanternMr3->init();
		lanternMr3->setPos(48.0f, 1.8f, 57.0f);
		lanternMr3->setScale(0.8f, 0.8f, 0.8f);
		lanternMr3->setTexture(lanternTex);

		lanternMr4->init();
		lanternMr4->setPos(48.0f, 1.8f, 52.5f);
		lanternMr4->setScale(0.8f, 0.8f, 0.8f);
		lanternMr4->setTexture(lanternTex);

		lanternMr5->init();
		lanternMr5->setPos(42.0f, 1.8f, 55.5f);
		lanternMr5->setScale(0.8f, 0.8f, 0.8f);
		lanternMr5->setTexture(lanternTex);

		lanternMr6->init();
		lanternMr6->setPos(42.0f, 1.8f, 52.5f);
		lanternMr6->setScale(0.8f, 0.8f, 0.8f);
		lanternMr6->setTexture(lanternTex);

		lanternMr7->init();
		lanternMr7->setPos(42.0f, 1.8f, 63.5f);
		lanternMr7->setScale(0.8f, 0.8f, 0.8f);
		lanternMr7->setTexture(lanternTex);

		lanternMr8->init();
		lanternMr8->setPos(42.0f, 1.8f, 60.5f);
		lanternMr8->setScale(0.8f, 0.8f, 0.8f);
		lanternMr8->setTexture(lanternTex);

		skybox = new SkyboxRenderer(".//assets/yonder_ft.jpg", ".//assets/yonder_bk.jpg", ".//assets/yonder_lf.jpg", ".//assets/yonder_rt.jpg", ".//assets/yonder_up.jpg", ".//assets/yonder_dn.jpg");

		bbTex = new Texture(".//assets/Tree1.png");

		bb = new Billboard(bbTex);

		bb->setScaleX(10.f);
		bb->setScaleY(10.f);

		bb->setZ(-50.0f);

		bbr = new BillboardRenderer();

		bbr->init();

		bbTex1 = new Texture(".//assets/Tree2.png");

		bb1 = new Billboard(bbTex1);

		bb1->setScaleX(10.f);
		bb1->setScaleY(10.f);

		bb1->setZ(-55.0f);

		bbr1 = new BillboardRenderer();

		bbr1->init();

		gr = new GUIRenderer();

		gr->init(w, h);

		FPSMsg = new GUIText(130, 0, "FPS goes here", "./Japanese3017-Eljn.ttf");

		Texture* miniMapTex = new Texture(".//assets/terrain-texture-mini-map.png");

		miniMapImg = new GUIImage(0, 0, miniMapTex, 10);

		Texture* miniMapPlayerTex = new Texture(".//assets/Arrow-New.png");

		miniMapPlayerImg = new GUIImage(0, 0, miniMapPlayerTex, 5);

		last_time = current_time = SDL_GetTicks();

		frame_count = 0;

		fontFT = new FontRendererFT();

		fontFT->init();

		fb = new FrameBuffer(w, h);

		fb->init();

		quadModel = new Model();

		bool result = quadModel->loadFromFile(".//assets/scene_quad.obj");

		if (!result) {
			std::cerr << "Failed to load scene_quad.obj" << std::endl;
		}

		quadModelRenderer = new ModelRenderer();

		quadModelRenderer->init();

		quadModelRenderer->setPos(10.0f, 0.0f, -10.f);
		quadModelRenderer->setScale(10.0f, 10.0f, 10.0f);

		quadModelRenderer->setTexture(fb->getTexture());

		ir = new InstancedRenderer();
		ir2 = new InstancedRenderer();
		ir3 = new InstancedRenderer();

		riceBase = new Model();
		std::cout << "Attempting to load model from path: .//assets/RiceBase.obj" << std::endl;
		bool ricebaseTest = riceBase->loadFromFile(".//assets/RiceBase.obj");
		riceBaseTex = new Texture(".//assets/Grass.png");

		ir->init();
		ir->setTexture(houseTex);

		ir2->init();
		ir2->setTexture(riceBaseTex);

		std::vector<InstancePosRotScale> instances;

		const int num_houses = 3;
		for (int count = 0; count < num_houses; count++) {
			instances.push_back(InstancePosRotScale{ 50.0f, 1.0f, count * 10.0f + 50.0f, 0.0f, 0.0f, 0.0f, 0.5f, 0.5f, 0.5f });
		}

		const int num_houses2 = 2;
		for (int count = 0; count < num_houses; count++) {
			instances.push_back(InstancePosRotScale{ 40.0f, 1.5f, count * 8.0f + 50.0f, 0.0f, 180.0f, 0.0f, 0.5f, 0.5f, 0.5f });
		}

		std::vector<InstancePosRotScale> riceinstances;

		const int num_ricebase = 2;
		for (int count = 0; count < num_ricebase; count++) {
			instances.push_back(InstancePosRotScale{ 40.0f, 1.5f, count * 5.0f + 20.0f, 0.0f, 0.0f, 0.0f, 0.5f, 0.5f, 0.5f });
		}

		ir->setInstanceData(instances);
		ir2->setInstanceData(riceinstances);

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
		bool QPressed = false;

		int UP = 0, DOWN = 1, LEFT = 2, RIGHT = 3;

		SDL_Event e;
		while (SDL_PollEvent(&e)) {
			if (e.type == SDL_KEYDOWN) {
				switch (e.key.keysym.scancode) {
				case SDL_SCANCODE_UP:
					keyStates[UP] = true;
					break;
				case SDL_SCANCODE_W:
					keyStates[UP] = true;
					break;
				case SDL_SCANCODE_DOWN:
					keyStates[DOWN] = true;
					break;
				case SDL_SCANCODE_S:
					keyStates[DOWN] = true;
					break;
				case SDL_SCANCODE_LEFT:
					keyStates[LEFT] = true;
					break;
				case SDL_SCANCODE_A:
					keyStates[LEFT] = true;
					break;
				case SDL_SCANCODE_RIGHT:
					keyStates[RIGHT] = true;
					break;
				case SDL_SCANCODE_D:
					keyStates[RIGHT] = true;
					break;
				case SDL_SCANCODE_Q:
					QPressed = true; 
					break;
				}
			}

			if (e.type == SDL_KEYUP) {
				switch (e.key.keysym.scancode) {
				case SDL_SCANCODE_UP:
					keyStates[UP] = false;
					break;
				case SDL_SCANCODE_W:
					keyStates[UP] = false;
					break;
				case SDL_SCANCODE_DOWN:
					keyStates[DOWN] = false;
					break;
				case SDL_SCANCODE_S:
					keyStates[DOWN] = false;
					break;
				case SDL_SCANCODE_LEFT:
					keyStates[LEFT] = false;
					break;
				case SDL_SCANCODE_A:
					keyStates[LEFT] = false;
					break;
				case SDL_SCANCODE_RIGHT:
					keyStates[RIGHT] = false;
					break;
				case SDL_SCANCODE_D:
					keyStates[RIGHT] = false;
					break;
				case SDL_SCANCODE_Q:
					QPressed = false;
					break;
				}
			}
		}

		if (QPressed) {
			miniMapImg->setScaleFactor(miniMapImg->getScaleFactor() + 0.1f);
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
		
		miniMapPlayerImg->setX(cam->getPos().x);
		miniMapPlayerImg->setY(cam->getPos().z);

		current_time = SDL_GetTicks();

		if (current_time - last_time > 1000) {

			std::ostringstream msg;

			msg << "FPS = " << frame_count;

			FPSMsg->setText(msg.str());

			frame_count = 0;

			last_time = current_time;
		}

		frame_count++;

		shipMr->setRotation(0.0f, shipMr->getRotY() + 2.5f, 0.0f);

	}

	// Draw method.  Will modify this to render more complex scenes
	// For now clears the background
	void GameEngine::draw() {
		fb->beginRender();

		glViewport(0, 0, w, h);
		glClearColor(0.392f, 0.584f, 0.929f, 1.0f);
		glEnable(GL_DEPTH_TEST);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

		skybox->draw(cam);
		mrTerrain->draw(cam, terrain);
		shipMr->draw(cam, shipM);
		fenceMr->draw(cam, fenceM);
		houseMr->draw(cam, house1M);
		bbr->draw(bb, cam);
		ir->drawInstanced(cam, house1M);

		fb->endRender();

		glBindFramebuffer(GL_FRAMEBUFFER, 0);
		glViewport(0, 0, w, h);
		glClearColor(0.392f, 0.584f, 0.929f, 1.0f);
		glEnable(GL_DEPTH_TEST);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

		skybox->draw(cam);
		mrTerrain->draw(cam, terrain);
		shipMr->draw(cam, shipM);
		fenceMr->draw(cam, fenceM);
		houseMr->draw(cam, house1M);
		wellMr->draw(cam, well);
		bucketMr->draw(cam, bucket);
		lanternMr->draw(cam, lantern);
		lanternMr2->draw(cam, lantern);
		lanternMr3->draw(cam, lantern);
		lanternMr4->draw(cam, lantern);
		lanternMr5->draw(cam, lantern);
		lanternMr6->draw(cam, lantern);
		lanternMr7->draw(cam, lantern);
		lanternMr8->draw(cam, lantern);
		bbr->draw(bb, cam);
		bbr1->draw(bb1, cam);
		ir->drawInstanced(cam, house1M);
		ir2->drawInstanced(cam, riceBase);

		quadModelRenderer->draw(cam, quadModel);

		fontFT->RenderText("Hello World", 0, 0, 1.0f, glm::vec3(1.0f, 1.0f, 1.0f));

		gr->drawImage(miniMapImg);
		gr->drawText(FPSMsg);
		gr->drawImage(miniMapPlayerImg);

		SDL_GL_SwapWindow(window);

	}

	// Shutdown method closes OpenGL and SDL down
	// Will need to modify when we create additional objects
	void GameEngine::shutdown() {


		shipMr->destroy();
		fenceMr->destroy();

		skybox->destroy();

		mrTerrain->destroy();

		delete FPSMsg;

		delete miniMapImg;
		delete miniMapPlayerImg;

		delete shipM;
		delete shipMr;

		delete fenceM;
		delete fenceMr;
		delete well;
		delete wellMr;
		delete bucket;
		delete bucketMr;
		delete lantern;
		delete lanternMr;

		delete house1M;
		delete houseMr;

		delete skybox;

		delete bbr;
		delete bb;
		delete bbTex;

		delete gr;

		delete ir;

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