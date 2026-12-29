#include "TorbellinoSR.h"

TorbellinoSR::TorbellinoSR(Vector3 centro, float intensidad, float inwardPull, float k1)
	: GeneradorFuerzaSR(), _centro(centro), _intensidad(intensidad), _inwardPull(inwardPull), _k1(k1) {
}

void TorbellinoSR::updateForce(SolidoRigido* solido) {
	PxRigidDynamic* d = solido->comprobarDinamico();
	if (!d) return;

	const Vector3
		relativePos = (d->getGlobalPose().p - _centro),
		windVelocity =
	{
			_intensidad * (-relativePos.z - _inwardPull * relativePos.x),
			_intensidad,
			_intensidad * (relativePos.x - _inwardPull * relativePos.z)
	},
		relativeVelocity = windVelocity - d->getLinearVelocity(),
		forceF = relativeVelocity * _k1;

	// F = m * a
	d->addForce(forceF * d->getMass());
}
