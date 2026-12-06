#include "Particle.h"
#include <iostream>

Particle::Particle(Vector3D<float> Pos, Vector3D<float> Vel, float lifeTime, float m, Vector3D<float> ac, float size, Vector4 color, float d)
	: pos(Pos), vel(Vel), a(ac), ac({ 0,0,0 }), color(color), d(d), size(size), maxSize(size), masaS(m), currLifeTime(lifeTime), maxLifeTime(lifeTime), renderItem(nullptr), m_static(false), firstMove(true), m_inmortal(false) {
	setActive(lifeTime > 0);
}

Particle::~Particle() {
	if (renderItem) {
		renderItem->release();
		renderItem = nullptr;
	}
}

void Particle::addForce(const Vector3D<float>& force) {
	ac += force;
}

void Particle::integrateEuler(double t) {
	firstMove = false;

	if (!m_static) {
		const physx::PxTransform aux = pos;

		pos.p += vel * t;
		const Vector3D<float> Acc = masaS != 0 ? ac / masaS : Vector3D<float>(0, 0, 0);
		vel += (a + Acc) * t;
		vel *= pow(d, t);

		antPos = aux;
	}

	update(t);
	ac = { 0,0,0 };
}

void Particle::integrateEulerSemi(double t) {
	firstMove = false;

	if (!m_static) {
		const physx::PxTransform aux = pos;

		const Vector3D<float> Acc = masaS != 0 ? ac / masaS : Vector3D<float>(0, 0, 0);
		vel += (a + Acc) * t;
		vel *= pow(d, t);
		pos.p += vel * t;

		antPos = aux;
	}

	update(t);
	ac = { 0,0,0 };
}

void Particle::integrateVerlet(double t) {

	if (firstMove) {
		integrateEuler(t);
		return;
	}

	if (!m_static) {
		const physx::PxTransform aux = pos;

		const Vector3D<float> Acc = masaS != 0 ? ac / masaS : Vector3D<float>(0, 0, 0);
		pos.p = (pos.p * 2.0f) - antPos.p + ((a + Acc) * t * t);
		antPos = aux;

		if (t > 0.0) {
			vel = (pos.p - antPos.p) / (float)t;
			vel *= pow(d, t);
		}
	}
	
	update(t);
	ac = { 0,0,0 };
}

inline void Particle::setActive(bool visible) {
	if (visible && !renderItem) {
		physx::PxShape* shape = CreateShape(physx::PxSphereGeometry(size));
		renderItem = new RenderItem(shape, &pos, color);

		firstMove = true;
	}
	else if (!visible && renderItem) {
		renderItem->release();
		renderItem = nullptr;
	}
}
