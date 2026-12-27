#include "TornadoEmitter.h"

void TornadoEmitter::applyForce(Particle* p) {

	Vector3D<float> relativePos = (p->getPos() - m_geo->getPosition());
	Vector3D<float> copyRe = { relativePos.getX(), 0.f, relativePos.getZ() };
	float distance = copyRe.magnitude();

	Vector3D<float> windVelocity = {
		m_force * (-relativePos.getZ() - m_inwardPull * relativePos.getX()),
		m_force,
		m_force * (relativePos.getX() - m_inwardPull * relativePos.getZ())
	};

	if (m_force_reduction > 0) {
		if (distance >= m_force_reduction) return;
		else windVelocity *= 1.0f - (distance / m_force_reduction);
	}

	Vector3D<float> relativeVelocity = windVelocity - p->getVel();
	Vector3D<float> forceF = relativeVelocity * m_k1;

	p->addForce(forceF);
}
