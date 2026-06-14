#include "Model.h"

#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>
#include <vector>
#include <iostream>

namespace GE {

	bool Model::loadFromFile(const char* filename) {
		std::cout << "Attempting to load model from file: " << filename << std::endl;

		std::vector<Vertex> loadedVertices;

		Assimp::Importer imp;

		const aiScene* pScene = imp.ReadFile(filename, aiProcessPreset_TargetRealtime_Quality | aiProcess_FlipUVs);

		if (!pScene) {
			std::cerr << "ERROR: Assimp failed to load model from " << filename << std::endl;
			std::cerr << "Assimp error: " << imp.GetErrorString() << std::endl;
			return false;
		}

		std::cout << "Successfully loaded model: " << filename << std::endl;
		std::cout << "Number of meshes found: " << pScene->mNumMeshes << std::endl;

		for (int MeshIdx = 0; MeshIdx < pScene->mNumMeshes; MeshIdx++) {
			const aiMesh* mesh = pScene->mMeshes[MeshIdx];

			for (int faceIdx = 0; faceIdx < mesh->mNumFaces; faceIdx++) {
				const aiFace& face = mesh->mFaces[faceIdx];

				for (int vertIdx = 0; vertIdx < 3; vertIdx++) {
					const aiVector3D* pos = &mesh->mVertices[face.mIndices[vertIdx]];

					const aiVector3D uv = mesh->mTextureCoords[0][face.mIndices[vertIdx]];

					const aiVector3D* norm = &mesh->mNormals[face.mIndices[vertIdx]];

					loadedVertices.push_back(Vertex(pos->x, pos->y, pos->z, uv.x, uv.y, norm->x, norm->y, norm->z));
				}
			}
		}

		numVertices = loadedVertices.size();

		glGenBuffers(1, &vbo);

		glBindBuffer(GL_ARRAY_BUFFER, vbo);

		glBufferData(GL_ARRAY_BUFFER, numVertices * sizeof(Vertex), loadedVertices.data(), GL_STATIC_DRAW);

		glBindBuffer(GL_ARRAY_BUFFER, 0);

		return true;

	}
}
