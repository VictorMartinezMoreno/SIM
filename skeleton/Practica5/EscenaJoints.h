#pragma once
#include "SolidoRigido.h"
#include "../Scene.h"

// Ejemplo basico de Joints en PhysX: un "techo" fijo y un "brazo" dinamico colgando de el, unidos por
// una bisagra (PxRevoluteJoint) que le deja girar libremente sobre un eje. La gravedad hace que el
// brazo oscile como un pendulo/puerta.
// Se activa/desactiva con la tecla U.

class EscenaJoints : public Scene {
public:
	explicit EscenaJoints(std::string name) :
		Scene(std::move(name)),
		_physics(nullptr),
		_scene(nullptr),
		_techo(nullptr),
		_brazo(nullptr),
		_bisagra(nullptr) {
	};

	virtual void init(physx::PxPhysics* physics, physx::PxScene* scene) override;
	virtual void update(double t) override;
	virtual void cleanup() override;
	virtual void keyPress(unsigned char key, const physx::PxTransform& cameraTransform) override;

protected:
	void crear();
	void destruir();

	physx::PxPhysics* _physics;
	physx::PxScene* _scene;

	SolidoRigido* _techo;
	SolidoRigido* _brazo;
	physx::PxRevoluteJoint* _bisagra;
};
