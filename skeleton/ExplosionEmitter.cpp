#include "ExplosionEmitter.h"

void ExplosionEmitter::applyForce(Particle* p) {
    const Vector3D<float> dist = p->getPos() - m_geo->getPosition();
    const float r = dist.magnitude();

    // Evitamos dividir por cero si la partícula está exactamente en el epicentro
    float forceF = 0.f;
    if (r != 0.f && m_t != 0.f) {
        const float
            rSq = r * r,
            timeDecay = std::exp(-m_currT / m_t / 4.f);
            forceF = (m_K / rSq) * timeDecay;
    }

    const Vector3D<float> force = dist * forceF;
    p->addForce(force);
}

void ExplosionEmitter::update(double dt) {
    if (!m_active) return;

    if (m_currT >= m_t) {
        activate(false);
        m_currT = 0.f;
    }
    else m_currT += dt * 1000.f;
}
