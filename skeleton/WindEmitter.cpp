#include "WindEmitter.h"


void WindEmitter::applyForce(Particle* p) {
    Vector3D<float> dir = m_geo->getDirection().normalize();
    Vector3D<float> toParticle = p->getPos() - m_geo->getPosition();

    //Producto escalara de la distancia del emisor a la partícula sobre la dirección a la que apunta el emisor.
    float distance = toParticle.dot(dir);

    Vector3D<float> windVelocity;

    if (m_force_reduction < 0) {
        windVelocity = dir * m_force;
    }
    else {
        if (distance < 0 || distance >= m_force_reduction) return;
        else {
            float attenuatedSpeed = m_force * (1.0f - (distance / m_force_reduction));
            windVelocity = dir * attenuatedSpeed;
        }
    }

    Vector3D<float> relativeVelocity = windVelocity - p->getVel();
    Vector3D<float> forceF = (relativeVelocity * m_k1) + (relativeVelocity * m_k2 * relativeVelocity.magnitude());

    p->addForce(forceF);
}
