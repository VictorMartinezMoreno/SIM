#include <ctype.h>
#include "EscenaSolidosRigidos.h"
#include <iostream>

void EscenaSolidosRigidos::init(physx::PxPhysics* physics, physx::PxScene* scene) {
	_physics = physics;
	_scene = scene;
	_sistema = new SistemaSolidoRigido(physics, scene);
}

void EscenaSolidosRigidos::update(double t) {
	_sistema->update(t);
}

void EscenaSolidosRigidos::cleanup() {
	delete _sistema; _sistema = nullptr;
	delete _suelo; _suelo = nullptr;
	delete _bloqueado; _bloqueado = nullptr;
	delete _bloqueadoInerciaManual; _bloqueadoInerciaManual = nullptr;
}

void EscenaSolidosRigidos::keyPress(unsigned char key, const physx::PxTransform& cameraTransform) {
	switch (toupper(key)) {
	case 'Z':
		std::cout << "[Practica5] Solidos Rigidos : Gravedad " << (_sistema->toggleGravedad() ? "activada" : "desactivada") << std::endl;
		break;
	case 'Q':
		std::cout << "[Practica5] Solidos Rigidos : Viento " << (_sistema->toggleViento() ? "activado" : "desactivado") << std::endl;
		break;
	case 'E':
		std::cout << "[Practica5] Solidos Rigidos : Torbellino " << (_sistema->toggleTorbellino() ? "activado" : "desactivado") << std::endl;
		break;
	case 'X':
		_sistema->agregar(SistemaSolidoRigido::crearCajaDinamica(_physics, _scene, PxTransform(Vector3(0.0f, 20.0f, 0.0f)), Vector3(1.0f, 1.0f, 1.0f), 1.0f, Vector4(0.9f, 0.2f, 0.2f, 1.0f), 8.0f));
		std::cout << "[Practica5] Solidos Rigidos : Caja Dinamica creada" << std::endl;
		break;
	case 'C':
		delete _suelo;
		_suelo = SistemaSolidoRigido::crearCajaEstatica(_physics, _scene, PxTransform(Vector3(0.0f, 0.0f, 0.0f)), Vector3(20.0f, 0.5f, 20.0f), Vector4(0.6f, 0.6f, 0.6f, 1.0f));
		std::cout << "[Practica5] Solidos Rigidos : Caja Estatica creada" << std::endl;
		break;

	case 'V':
		_sistema->activarGeneracion(true);
		break;

	case '*':
		_sistema->setDensidad(_sistema->getDensidad() * 1.5f);
		std::cout << "[Practica5] Solidos Rigidos : Aumento de densidad a " << _sistema->getDensidad() << std::endl;
		break;

	case '/':
		_sistema->setDensidad(_sistema->getDensidad() / 1.5f);
		std::cout << "[Practica5] Solidos Rigidos : Disminucion de densidad a " << _sistema->getDensidad() << std::endl;
		break;

	case 'B':
		delete _bloqueado;
		_bloqueado = SistemaSolidoRigido::crearCajaDinamica(_physics, _scene, PxTransform(Vector3(0.0f, 15.0f, 0.0f)), Vector3(3.0f, 0.3f, 1.0f), 1.0f, Vector4(0.2f, 0.9f, 0.2f, 1.0f));
		// No lo añadimos al sistema (_sistema->agregar), asi que no queda registrado con ningun generador
		// de fuerza: no recibira gravedad ni ninguna otra fuerza continua salvo lo que le apliquemos aqui.
		_bloqueado->bloquearTraslacion();
		break;

	case 'N':
		if (!_bloqueado) break;
		_bloqueado->aplicarParPuro(Vector3(100.0f, 100.0f, 100.0f));
		if (_bloqueadoInerciaManual) _bloqueadoInerciaManual->aplicarParPuro(Vector3(100.0f, 100.0f, 100.0f));
		break;

	case 'M':
		delete _bloqueadoInerciaManual;
		{
			// Si calcularInerciaCaja esta bien, este solido girara igual que aquel.
			Vector3 mitades(3.0f, 0.3f, 1.0f);
			float masa = 7.2f;
			Vector3 inercia = SolidoRigido::calcularInerciaCaja(masa, mitades);
			_bloqueadoInerciaManual = SistemaSolidoRigido::crearCajaDinamicaInerciaManual(_physics, _scene, PxTransform(Vector3(10.0f, 15.0f, 0.0f)), mitades, masa, inercia, Vector4(0.9f, 0.9f, 0.2f, 1.0f));
		}
		// Tampoco se añade al sistema: sin gravedad ni ninguna otra fuerza continua salvo el par de la tecla 8.
		_bloqueadoInerciaManual->bloquearTraslacion();
		break;

	case 'R':
		delete _sistema;
		delete _suelo;
		delete _bloqueado;
		delete _bloqueadoInerciaManual;
		_sistema = new SistemaSolidoRigido(_physics, _scene);
		_suelo = nullptr;
		_bloqueado = nullptr;
		_bloqueadoInerciaManual = nullptr;

		std::cout << "[Practica5] Solidos Rigidos : Escena recargada" << std::endl;
		break;

	default:
		break;
	}
}
