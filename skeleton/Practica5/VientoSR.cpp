#include "VientoSR.h"

VientoSR::VientoSR(Vector3 vel, float k1, float k2)
    : GeneradorFuerzaSR(), _vel(vel), _k1(k1), _k2(k2) {}

void VientoSR::updateForce(SolidoRigido* solido) {
	PxRigidDynamic* d = solido->comprobarDinamico();
	if (!d) return;

    const Vector3
        dir = _vel.getNormalized(),
        relativeVelocity = _vel - (dir * d->getLinearVelocity().dot(dir)),

        f1 = relativeVelocity * _k1,
        f2 = relativeVelocity * (_k2 * relativeVelocity.magnitude());

    // F = m * a
    d->addForce((f1 + f2) * d->getMass());
}
