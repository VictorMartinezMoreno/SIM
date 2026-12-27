#include "WindEmitter.h"
#include <iostream>

void WindEmitter::applyForce(Particle* p) {

    const Vector3D<float>
        dir = m_geo->getDirection().normalize(),
        toParticle = p->getPos() - m_geo->getPosition();

    //Producto escalara de la distancia del emisor a la partícula sobre la dirección a la que apunta el emisor.
    const float distance = toParticle.magnitude();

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

    const Vector3D<float>
        //Proyectamos la velocidad de la particula en la dirección del viento y una vez obtenemos el valor mutiplicamos por la dirección,
        //así hacemos que el viento solo tome en cuenta la velocidad de la particula en la dirección en la que se aplica la fuerza.
        relativeVelocity = windVelocity - (dir * p->getVel().dot(dir)),

        f1 = relativeVelocity * m_k1,
        f2 = relativeVelocity * (m_k2 * relativeVelocity.magnitude());

    p->addForce(f1+f2);
}
