#include "Proyectile.h"
#include <iostream>

Proyectile::Proyectile(Vector3D<float> Pos, Vector3D<float> VelR, float masaR, float lifeTime, float size, Vector4 color, float d)
	: Particle(Pos, VelR, lifeTime, 0.001f, {0.f,-10.f,0.f}, size, color, d), masaR(masaR), velR(VelR) {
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

	const float rx = (velR.getX() != 0.f) ? (vel.getX() / velR.getX()) : 0.f;
	const float ry = (velR.getY() != 0.f) ? (vel.getY() / velR.getY()) : 0.f;
	const float rz = (velR.getZ() != 0.f) ? (vel.getZ() / velR.getZ()) : 0.f;

	Vector3D<float> ace = { a.getX() * rx * rx, a.getY() * ry * ry, a.getZ() * rz * rz };

	changeMassToSimulate();
	setAcceleration(ace);
}

void Proyectile::setAcceleration(Vector3D<float> acceleration) {
	a = acceleration;
	changeAccelerationToSimulate();
}

void Proyectile::changeMassToSimulate() {
	float velRM = velR.magnitude();
	float velSM = vel.magnitude();

	masaS = velSM!=0?masaR * (velRM/velSM) * (velRM/velSM):0;
}

void Proyectile::changeAccelerationToSimulate() {
	const float rx = (velR.getX() != 0.f) ? (vel.getX() / velR.getX()) : 0.f;
	const float ry = (velR.getY() != 0.f) ? (vel.getY() / velR.getY()) : 0.f;
	const float rz = (velR.getZ() != 0.f) ? (vel.getZ() / velR.getZ()) : 0.f;

	a = { a.getX() * rx * rx, a.getY() * ry * ry, a.getZ() * rz * rz };
}
