#pragma once

#pragma once

#include "Scene.h"
#include "Vector3D.h"
#include <vector>

class Scene9 : public Scene {
public:
	explicit Scene9(std::string name) : Scene(std::move(name)) {}

	void init(physx::PxPhysics* physics, physx::PxScene* scene) override;
	void update(double dt) override;
	void keyPress(unsigned char key, const physx::PxTransform& camera) override;
	void cleanup() override;

private:
	
};