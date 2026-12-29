#pragma once
#include "GeneradorFuerzaSR.h"

// Campo de velocidades que gira en torno al eje Y que pasa por _centro, mas un empuje hacia arriba.
class TorbellinoSR : public GeneradorFuerzaSR {
public:
	TorbellinoSR(Vector3 centro = Vector3(0.0f, 0.0f, 0.0f), float intensidad = 50.0f, float inwardPull = 0.05f, float k1 = 1.f);

	void updateForce(SolidoRigido* solido) override;

	inline void setCentro(Vector3 c) { _centro = c; }
	inline void setIntensidad(float i) { _intensidad = i; }
	inline void setInwardPull(float i) { _inwardPull = i; }
	inline void setK1(float k1) { _k1 = k1; }

protected:
	Vector3 _centro;
	float _intensidad;
	float _inwardPull;
	float _k1;
};
