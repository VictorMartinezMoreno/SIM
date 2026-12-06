#pragma once

#include "ForceEmitter.h"

class SpringForceGenerator : public ForceEmitter {
protected:
	double _k, _resting_length;
	Particle* _top;
	Particle* _down;
public:
	SpringForceGenerator(
		Vector3D<float> pos,
		double k,
		double resting_length,
		Particle* other, Particle* another,
		ForceFactory* factory,
		bool active = true);

	virtual ~SpringForceGenerator() = default;

	inline void setK(double k) noexcept { _k = k; }

	virtual bool inArea(Particle* p) override;
	virtual void applyForce(Particle* p) override;
};