#pragma once

#include "ForceEmitter.h"

class WindEmitter : public ForceEmitter {
public:
	WindEmitter(
		ForceFactory* factory,
		Geometry* geo,
		float force,
		float k1,
		float k2,
		float forceReduction = -1.f,
		bool active = true)
		: ForceEmitter(factory, geo, force, forceReduction, active), m_k1(k1), m_k2(k2) {
	};

	virtual void applyForce(Particle* p) override;
protected:
	float m_k1; //Fuerza de rozamiento
	float m_k2; //Coeficiente de rozamiento
};