#pragma once
#include "SolidoRigido.h"
#include "SistemaSolidoRigido.h"
#include "../Scene.h"

class EscenaSolidosRigidos : public Scene {
public:
	explicit EscenaSolidosRigidos(std::string name) :
		Scene(std::move(name)),
		_physics(nullptr),
		_scene(nullptr),
		_sistema(nullptr),
		_suelo(nullptr),
		_bloqueado(nullptr),
		_bloqueadoInerciaManual(nullptr) {};

	virtual void init(physx::PxPhysics* physics, physx::PxScene* scene) override;
	virtual void update(double dt) override;
	virtual void cleanup() override;
	virtual void keyPress(unsigned char key, const physx::PxTransform& cameraTransform) override;

protected:
	physx::PxPhysics* _physics;
	physx::PxScene* _scene;

	SistemaSolidoRigido* _sistema;
	SolidoRigido* _suelo;
	SolidoRigido* _bloqueado; // Actividad 3: solido con la traslacion bloqueada, inercia automatica de PhysX
	SolidoRigido* _bloqueadoInerciaManual; // Actividad 3: igual que _bloqueado pero con inercia calculada a mano
};
