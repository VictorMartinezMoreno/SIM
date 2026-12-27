#pragma once

#include "ForceEmitter.h"

class TornadoEmitter : public ForceEmitter {
public:
	TornadoEmitter(
		ForceFactory* factory,
		Geometry* geo,
		float force,
		float k1,
		float inwardPull,
		float forceReduction = -1.f,
		bool active = true)
		: ForceEmitter(factory, geo, force, forceReduction, active), m_k1(k1), m_inwardPull(inwardPull) {
	};

	virtual void applyForce(Particle* p) override;
protected:
	float m_k1; //Fuerza de rozamiento
	float m_inwardPull; //Fuerza de atracción hacia el centro del tornado (se usa para generar tornados con mucha fuerza y velocidad de movimiento que no se desintegren inmediatamente)
};