#include "Scene5.h"
#include "WindEmitter.h"
#include "GravityEmitter.h"
#include "ParticleFactory.h"
#include "ForceFactory.h"
#include "Proyectile.h"
#include "AnchoredSpringForceGenerator.h"
#include "Box.h"
#include "Ellipsoid.h"
#include "Liquid.h"

void Scene5::init(physx::PxPhysics* physics, physx::PxScene* scene) {
	//Partícula muelle estático
	Proyectile* p = new Proyectile({ 2.f, 3.f, 1.f }, { 0.f, 0.f, 0.f }, 1.f, 1.f, 2.f); p->setInmortal(true);

	//Partículas muelle unidas
	Proyectile* p1 = new Proyectile({ 10, 0, 10 }, { 0.f, 0.f, 0.f }, 70.f, 1.f, 2.f, {0,0,1,1});  p1->setInmortal(true);
	Proyectile* p2 = new Proyectile({ -10, 0, -10 }, { 0.f, 0.f, 0.f }, 16755.f, 1.f, 2.f, {0,1,0,1}); p2->setInmortal(true);

	//Sistemas de partículas y fuerzas.
	m_pFactory = new ParticleFactory(1000);
	m_pFactory->addParticles(ParticleType::PROYECTILE, { p, p1, p2 });
	m_fFactory = new ForceFactory({ m_pFactory });

	//Muelles
	spring = new AnchoredSpringForceGenerator({ 0.f,0.f,0.f }, 0.3f, 10.f, p, m_fFactory);
	spring2 = new SpringForceGenerator(3500.f, 50.f, p1, p2, m_fFactory);

	//Emisores de fuerza viento
	wind1 = new WindEmitter(m_fFactory, new Box({ -100, 0, 0 }, { 1, 0, 0 }, 500.f, 500.f, 500.f, 500.f, 500.f), 500.f, 0.1f, 0.1f, 500.f, false);
	wind2 = new WindEmitter(m_fFactory, new Box({ 0, 100, 0 }, { 0, -1, 0 }, 500.f, 500.f, 500.f, 500.f, 500.f), 500.f, 0.1f, 0.1f, 500.f, false);

	//Emisor de fuerza gravitatoria
	gravity1 = new GravityEmitter(m_fFactory, new Ellipsoid({ 0, 90, 90 }, { 0, 1, 0 }, 200.f, 200.f, 200.f), 800.f);

	//Fluido
	liquid = new Liquid(m_fFactory, { 0, -100, 0 }, 500, 500, 1000.f);
}

void Scene5::update(double dt) {
	if (m_fFactory) m_fFactory->update(dt);
	if (m_pFactory) m_pFactory->update(dt);
}

void Scene5::keyPress(unsigned char key, const physx::PxTransform& camera) {
	if (key == 'r' || key == 'R') {
		cleanup();
		init(nullptr, nullptr);
	}

	else if (key == 'z' || key == 'Z') { wind1->activate(!wind1->isActive()); }
	else if (key == 'x' || key == 'X') { wind2->activate(!wind2->isActive()); }
	else if (key == 'c' || key == 'C') { gravity1->activate(!gravity1->isActive()); }
	else if (key == '+') { spring->setK(spring->getK() + 0.01); }
	else if (key == '-') { spring->setK(spring->getK() - 0.01); }
}

void Scene5::cleanup() {
	if (m_pFactory) {
		delete m_pFactory;
		m_pFactory = nullptr;
	}
	if (m_fFactory) {
		delete m_fFactory;
		m_fFactory = nullptr;
	}
}
