#pragma once

#include "Scene.h"
#include "Vector3D.h"
#include <vector>

class Proyectile;

class Scene2 : public Scene {
public:
	explicit Scene2(std::string name) : Scene(std::move(name)), m_proyectiles(), masaTanque(10.f), masaPistola(0.005f), masaCanon(50.f) {}

	void init(physx::PxPhysics* physics, physx::PxScene* scene) override;
	void update(double dt) override;
	void keyPress(unsigned char key, const physx::PxTransform& camera) override;
	void cleanup() override;

private:
	std::vector<Proyectile*> m_proyectiles;
	float masaTanque;
	float masaPistola;
	float masaCanon;
};