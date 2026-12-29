#pragma once

#include "Scene.h"
#include "Vector3D.h"
#include <vector>

class ParticleFactory;
class ForceFactory;
class ForceEmitter;
class AnchoredSpringForceGenerator;
class SpringForceGenerator;

class Scene5 : public Scene {
public:
	explicit Scene5(std::string name) : Scene(std::move(name)) {}

	void init(physx::PxPhysics* physics, physx::PxScene* scene) override;
	void update(double dt) override;
	void keyPress(unsigned char key, const physx::PxTransform& camera) override;
	void cleanup() override;

private:
	ParticleFactory* m_pFactory;
	ForceFactory* m_fFactory;
	ForceEmitter* wind1;
	ForceEmitter* wind2;
	ForceEmitter* gravity1;
	ForceEmitter* liquid;

	AnchoredSpringForceGenerator* spring;
	SpringForceGenerator* spring2;
};