#include "Scene5.h"
#include "WindEmitter.h"
#include "ParticleFactory.h"
#include "ForceFactory.h"
#include "Proyectile.h"
#include "AnchoredSpringForceGenerator.h"
#include "Box.h"

void Scene5::init() {
	Proyectile* p = new Proyectile({ 2.f, 3.f, 1.f }, { 0.f, 0.f, 0.f }, 1.f, 1.f, 2.f);
	p->setInmortal(true);

	m_pFactory = new ParticleFactory(1000);
	m_pFactory->addParticles(ParticleType::PROYECTILE, { p });

	m_fFactory = new ForceFactory({ m_pFactory });

	spring = new AnchoredSpringForceGenerator({ 0.f,0.f,0.f }, 0.01f, 50.f, p, m_fFactory, true);


	wind1 = new WindEmitter(m_fFactory, new Box({ -100, 0, 0 }, { 1, 0, 0 }, 500.f, 500.f, 500.f, 500.f, 500.f), 500.f, 0.1f, 0.1f, 500.f, false);
	wind2 = new WindEmitter(m_fFactory, new Box({ 0, 100, 0 }, { 0, -1, 0 }, 500.f, 500.f, 500.f, 500.f, 500.f), 500.f, 0.1f, 0.1f, 500.f, false);
}

void Scene5::update(double dt) {
	if (m_fFactory) m_fFactory->update(dt);
	if (m_pFactory) m_pFactory->update(dt);
}

void Scene5::keyPress(unsigned char key, const physx::PxTransform& camera) {
	if (key == 'r' || key == 'R') {
		cleanup();
		init();
	}
	else if (key == 'z' || key == 'Z') {
		wind1->activate(!wind1->isActive());
	}
	else if (key == 'x' || key == 'X') {
		wind2->activate(!wind2->isActive());
	}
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
