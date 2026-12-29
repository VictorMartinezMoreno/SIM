#define _USE_MATH_DEFINES

#include "Liquid.h"
#include <cmath>

bool Liquid::inArea(Particle* p) {
	const Vector3D<float> pPos = p->getPos();
	const Vector3D<float> lPos = m_geo->getPosition();
	const float R = p->getSize();

	return
		(pPos.getY() - R) < lPos.getY() &&
		pPos.getX() >= lPos.getX() - _w / 2 && pPos.getX() <= lPos.getX() + _w / 2 &&
		pPos.getZ() >= lPos.getZ() - _h / 2 && pPos.getZ() <= lPos.getZ() + _h / 2;
}

void Liquid::applyForce(Particle* p) {
	float
		R = p->getSize(),
		V = 4.f / 3.f * M_PI * powf(R, 3.f),

		hInmersa = m_geo->getPosition().getY() - (p->getPos().getY() - R),
		vInmersa = hInmersa >= 2 * R ? V : M_PI * powf(hInmersa, 2.f) / 3.f * ((3.f * R) - hInmersa); //No hace falta comprobar si hInmersa es negativo (no está inmerso) porque ese caso no cumpliria inArea(p) y no accedería a applyForce.

	//Flotabilidad
	const Vector3D<float> yForce = m_geo->getDirection() * m_force * vInmersa * 10.f;

	//Arrastre
	const Vector3D<float>
		vel = p->getVel(),
		dragForce = vel * (-(_k1 + _k2 * vel.magnitude())) * (vInmersa / V);

	p->addForce(yForce + dragForce);
}
