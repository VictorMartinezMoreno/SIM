#pragma once

#include "ForceEmitter.h"

class ExplosionEmitter : public ForceEmitter {
public:
	ExplosionEmitter(
		ForceFactory* factory,
		Geometry* geo,
		float k,
		float t,
		bool active = true)
		: ForceEmitter(factory, geo, 0.f, -1.f, active), m_K(k), m_t(t), m_currT(0.f) {
	};

	virtual void applyForce(Particle* p) override;
	virtual void update(double dt) override;
protected:
	float
		m_K,		//intensidad de explosión
		m_t,		//tiempo de explosión
		m_currT;	//tiempo actual de explosión
};