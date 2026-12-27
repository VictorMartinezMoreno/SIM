#pragma once

#include "SpringForceGenerator.h"
#include <unordered_map>

class AnchoredSpringForceGenerator : public SpringForceGenerator {
protected:

	std::unordered_map<std::string, Particle*> m_anchoredParticles;

public:
	AnchoredSpringForceGenerator(
		Vector3D<float> pos,
		double k,
		double resting_length,
		Particle* other,
		ForceFactory* factory,
		bool active = true);

	inline virtual ~AnchoredSpringForceGenerator() {
		if (_top) {
			delete _top;
			_top = nullptr;
		}
	}

	virtual void registryParticle(Particle* p);
	virtual void unregistryParticle(Particle* p);

	virtual bool inArea(Particle* p) override;
	virtual void applyForce(Particle* p) override;
};