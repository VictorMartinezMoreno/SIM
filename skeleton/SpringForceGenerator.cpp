#include "SpringForceGenerator.h"
#include "Box.h"

SpringForceGenerator::SpringForceGenerator(double k, double resting_length, Particle* other, Particle* another, ForceFactory* factory, bool active)
	: ForceEmitter(factory, new Box({ 0, 0, 0 }, { 0, 1, 0 }, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f), 1.0f, -1.f, active), _k(k), _resting_length(resting_length), _top(other), _down(another) {
}

bool SpringForceGenerator::inArea(Particle* p) {
	return p == _top || p == _down;
}

//Para un muelle sin ancla, ambas particulas se verán atraidas entre ellas, por lo tanto,
// la fuerza que se genera en cada una de ellas será en dirección a la otra respetando la tensión del muelle
void SpringForceGenerator::applyForce(Particle* p) {
	// - Diferencia de posición entre top y down.
	// - factor con el que se aplica la fuerza para respetar la longitud del muelle en reposo.
	// - fuerza en la dirección a la particula contraria aplicando el factor calculado anteriormente.
	const Vector3D<float>
		topPos = _top->getPos(),
		downPos = _down->getPos(),
		topToDown = downPos - topPos;

	const float delta = topToDown.magnitude() - _resting_length;
	const Vector3D<float> force = topToDown.normalize() * delta * _k;

	//La fuerza que se aplica en ambas particulas es la misma en dirección contraria, por lo cual se puede
	//hacer el calculo de la fuerza como una sola magnitud y aplicar force y -force
	if (_top == p)_top->addForce(force);
	if (_down == p) _down->addForce(-force);
}
