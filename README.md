# Ancient Japan Village - Custom Game Engine Project

A 3D game level developed using a custom C++ and OpenGL game engine. The project focused on creating a fully explorable Ancient Japan-inspired farming village while implementing core graphics and engine systems from first principles.

## Overview

This project was developed as part of a university Game Engine Architecture module and focused on building a complete 3D game environment using OpenGL and C++.

Unlike traditional game development using commercial engines such as Unity or Unreal Engine, this project required developing rendering and engine systems directly using the OpenGL 4.0 Core Profile API. The objective was to gain practical experience with graphics programming, engine architecture, asset loading, rendering pipelines, and scene management.

The final level was themed around an Ancient Japan farming village, featuring multiple structures, terrain systems, environmental assets, and real-time rendering features.

## Screenshots

### Terrain and Environment

<img width="1025" height="1025" alt="Terrain-TextureMap" src="https://github.com/user-attachments/assets/891548ec-eb5d-4eb3-9e58-19079e576da6" />

### Reflection System

<img width="884" height="283" alt="image" src="https://github.com/user-attachments/assets/2bc33cbc-0e8b-4780-b96c-889781f21b12" />

## Technologies Used

* C++
* OpenGL 4.0 Core Profile
* Visual Studio
* Assimp
* FreeType
* GLEW
* GLM

## Key Features

### Engine Systems

* First-person camera system.
* Keyboard and mouse movement controls.
* Model loading from external files.
* Texture loading and management.
* Skybox rendering.
* Font and text rendering.
* Scene management.

### Graphics Features

* OpenGL rendering pipeline.
* UV texture mapping.
* Heightmap-based terrain generation.
* Terrain detail mapping.
* Billboard rendering.
* Reflection rendering.
* Instanced rendering.
* Minimap implementation.

### Level Features

* Ancient Japan farming village environment.
* Multiple static models and environmental assets.
* Interactive first-person exploration.
* Terrain and environmental decoration.
* Real-time scene rendering.

## My Contribution

This project was developed individually as part of a university module.

My responsibilities included:

* Developing the rendering systems using OpenGL.
* Implementing the first-person camera.
* Creating player movement and input systems.
* Loading and rendering 3D models.
* Applying textures and materials.
* Implementing the skybox system.
* Developing the text rendering system.
* Creating billboard objects.
* Implementing terrain generation from heightmaps.
* Creating a functioning minimap.
* Implementing instanced rendering.
* Developing reflection rendering functionality.
* Constructing and populating the Ancient Japan-themed village environment.

## Challenges and Solutions

### Building a 3D Environment Without a Commercial Engine

A significant challenge was developing and integrating graphics systems directly using OpenGL rather than relying on existing engine functionality.

This required implementing rendering, asset management, camera systems, terrain generation, and scene organisation from the ground up while ensuring all systems worked together correctly.

### Terrain Generation

Creating a large outdoor environment required generating terrain from a heightmap while maintaining visual quality and performance.

This was achieved through heightmap-based terrain generation combined with detail mapping to improve surface appearance.

### Rendering Performance

As the number of objects within the village increased, maintaining rendering performance became increasingly important.

Instanced rendering was implemented to reduce rendering overhead and improve performance when drawing repeated objects throughout the scene.

### Managing Multiple Graphics Systems

The project combined numerous rendering features including reflections, skyboxes, text rendering, billboards, terrain generation, and minimaps.

Careful planning and incremental development were used to ensure each system integrated correctly into the overall engine architecture.

## What I Learned

* OpenGL graphics programming.
* Rendering pipeline architecture.
* Asset and model loading.
* Terrain generation techniques.
* Reflection rendering.
* Instanced rendering.
* Camera and input systems.
* Text rendering with FreeType.
* Graphics optimisation techniques.
* Engine architecture principles.
* Large-scale system integration.
* Debugging graphics applications.

## Repository Information

Project Type: University Project

Status: Complete

Year: 2024

Author: Jack Hodgetts
