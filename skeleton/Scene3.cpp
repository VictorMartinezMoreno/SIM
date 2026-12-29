#include "BoxEmitter.h"
#include "CircleEmitter.h"
#include "CubeEmitter.h"
#include "EllipsoidEmitter.h"
#include "ParticleFactory.h"
#include "RectangleEmitter.h"
#include "Scene3.h"
#include "SphereEmitter.h"
#include "SquareEmitter.h"

void Scene3::init(physx::PxPhysics* physics, physx::PxScene* scene) {
	glClearColor(0.f, 0.f, 0.f, 1.0f);

	m_factory = new ParticleFactory(3000);

	//EMISOR EN AREA CON PARTÍCULAS QUE IMITAN LUCIERNAGAS
	EllipsoidEmitter* f0 = new	EllipsoidEmitter(m_factory, {0.f, 0.f, 0.f}, {1.f, 1.f, 1.f}, 25.f, 25.f, 20.f, 0.4f, 25.f, ParticleType::SPARK, 1.f, 20000, {1.f,1.f,0.f,1.f}, 1.f, 0.1f);

	//EMISOR EN AREA CON PARTÍCULAS QUE IMITAN DESTELLOS (ESTRELLAS)
	SphereEmitter* f1 = new SphereEmitter(m_factory, { 200, 0, 0 }, 500.f, 20.f, 25.f, ParticleType::SPARK, 1.f, 5000, { 1.f,1.f,1.f,1.f }, 0.5f, 1.f);

	//EMISOR CON PARTÍCULAS QUE IMITAN HUMO DISIPANDOSE
	CircleEmitter* f4 = new CircleEmitter(m_factory, { -200, 0, 0 }, { 0, 1, 0 }, 10.f, 0.5, 1, 1000, 1200, ParticleType::ASH, 1.f, 1000, {0.4, 0.4, 0.4, 1.f}, 3, 0.5);

	m_emitters.push_back(f0);
	m_emitters.push_back(f1);
	m_emitters.push_back(f4);
}

void Scene3::update(double dt) {
	if (m_factory) m_factory->update(dt);
	
	for (auto& emitter : m_emitters) {
		emitter->createParticle(dt);
	}
}

void Scene3::keyPress(unsigned char key, const physx::PxTransform& camera) {

}

void Scene3::cleanup() {
	if (m_factory) {
		delete m_factory;
		m_factory = nullptr;
	}
	for (auto& emitter : m_emitters) {
		delete emitter;
		emitter = nullptr;
	}
	m_emitters.clear();
}
