#include "Proyectile.h"
#include <iostream>

Proyectile::Proyectile(Vector3D<float> Pos, Vector3D<float> VelR, float masaR, float lifeTime, float size, Vector4 color, float d)
	: Particle(Pos, VelR, lifeTime, 0.001f, {0.f,-10.f,0.f}, size, color, d), masaR(masaR), velR(VelR), aR ({0.f,-10.f,0.f}) {
	vel = velR / velSFactor;

	changeMassToSimulate();
	changeAccelerationToSimulate();
}

void Proyectile::setMass(float mass) {
	masaR = mass;
	changeMassToSimulate();
}

void Proyectile::setVel(Vector3D<float> ve) {
	velR = ve;
	this->vel = velR / velSFactor;

	changeMassToSimulate();
	changeAccelerationToSimulate();
}

void Proyectile::setAcceleration(Vector3D<float> acceleration) {
	aR = acceleration;
	changeAccelerationToSimulate();
}

void Proyectile::changeMassToSimulate() {
	masaS = masaR * velSFactor * velSFactor;
}

void Proyectile::changeAccelerationToSimulate() {
	float
		scale = velSFactor != 0 ? 1.f / velSFactor : 0.f,
		scaleSq = scale * scale;

	a = aR * scaleSq;
}
