#include "AnchoredSpringForceGenerator.h"
#include <iostream>

AnchoredSpringForceGenerator::AnchoredSpringForceGenerator(Vector3D<float> pos, double k, double resting_length, Particle* particle, ForceFactory* factory, bool active) :
	SpringForceGenerator(k, resting_length, nullptr, nullptr, factory, active), m_anchoredParticles() {
	_top = new Particle(pos, Vector3D<float>(0.f, 0.f, 0.f), 1.f, 0.f, Vector3D<float>(0.f, 10.f, 0.f), 1.f, Vector4(1.f, 0.f, 0.f, 1.f));
	_top->setInmortal(true); _top->setStatic(true);
	registryParticle(particle);
}

void AnchoredSpringForceGenerator::registryParticle(Particle* p) {
	std::string pID = std::to_string(reinterpret_cast<uintptr_t>(p));
	if (!m_anchoredParticles.count(pID)) {
		m_anchoredParticles[pID] = p;
	}
}

void AnchoredSpringForceGenerator::unregistryParticle(Particle* p) {
	std::string pID = std::to_string(reinterpret_cast<uintptr_t>(p));
	if (m_anchoredParticles.count(pID)) {
		m_anchoredParticles.erase(pID);
	}
}

bool AnchoredSpringForceGenerator::inArea(Particle* p) {
	auto it = m_anchoredParticles.begin();
	bool enc = false;

	while (it != m_anchoredParticles.end() && !enc) {
		enc = (p == it->second);
		it++;
	}
	
	return enc;
}

void AnchoredSpringForceGenerator::applyForce(Particle* p) {
	// - Diferencia de posición entre partícula y ancla.
	// - factor con el que se aplica la fuerza para respetar la longitud del muelle en reposo.
	// - fuerza en la dirección a la particula contraria aplicando el factor calculado anteriormente.
	const Vector3D<float>
		topPos = _top->getPos(),
		pPos = p->getPos(),
		particleToPivot = topPos - pPos;
	const float delta = particleToPivot.magnitude() - _resting_length;
	const Vector3D<float> force = particleToPivot.normalize() * delta * _k;

	p->addForce(force);
}
