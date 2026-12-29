#include <ctype.h>
#include "EscenaSolidosRigidos.h"
#include <iostream>

EscenaSolidosRigidos::EscenaSolidosRigidos()
{
	_activa = false;
	_physics = nullptr;
	_scene = nullptr;
	_sistema = nullptr;
	_suelo = nullptr;
	_bloqueado = nullptr;
	_bloqueadoInerciaManual = nullptr;
}

EscenaSolidosRigidos::~EscenaSolidosRigidos()
{
}

void EscenaSolidosRigidos::init(PxPhysics* physics, PxScene* scene)
{
	_physics = physics;
	_scene = scene;
	_sistema = new SistemaSolidoRigido(physics, scene);
}

void EscenaSolidosRigidos::update(float t)
{
	if (!_activa) return;

	_sistema->update(t);
}

void EscenaSolidosRigidos::cleanup()
{
	delete _sistema; _sistema = nullptr;
	delete _suelo; _suelo = nullptr;
	delete _bloqueado; _bloqueado = nullptr;
	delete _bloqueadoInerciaManual; _bloqueadoInerciaManual = nullptr;
}

bool EscenaSolidosRigidos::keyPress(unsigned char key)
{
	bool keypressed = true;

	switch (toupper(key)) {
	case '6':
		_activa = !_activa;
		std::cout << (_activa ? "[Practica5] Escena cargada : SolidosRigidos" : "[Practica5] Escena descargada : SolidosRigidos") << std::endl;
		break;

	case 'Z':
		if (!_activa) break;
		std::cout << "[Practica5] Solidos Rigidos : Gravedad " << (_sistema->toggleGravedad() ? "activada" : "desactivada") << std::endl;
		break;
	case 'Q':
		if (!_activa) break;
		std::cout << "[Practica5] Solidos Rigidos : Viento " << (_sistema->toggleViento() ? "activado" : "desactivado") << std::endl;
		break;
	case 'E':
		if (!_activa) break;
		std::cout << "[Practica5] Solidos Rigidos : Torbellino " << (_sistema->toggleTorbellino() ? "activado" : "desactivado") << std::endl;
		break;
	case 'X':
		if (!_activa) break;
		_sistema->agregar(SistemaSolidoRigido::crearCajaDinamica(_physics, _scene, PxTransform(Vector3(0.0f, 20.0f, 0.0f)), Vector3(1.0f, 1.0f, 1.0f), 1.0f, Vector4(0.9f, 0.2f, 0.2f, 1.0f), 8.0f));
		std::cout << "[Practica5] Solidos Rigidos : Caja Dinamica creada" << std::endl;
		break;
	case 'C':
		if (!_activa) break;
		delete _suelo;
		_suelo = SistemaSolidoRigido::crearCajaEstatica(_physics, _scene, PxTransform(Vector3(0.0f, 0.0f, 0.0f)), Vector3(20.0f, 0.5f, 20.0f), Vector4(0.6f, 0.6f, 0.6f, 1.0f));
		std::cout << "[Practica5] Solidos Rigidos : Caja Estatica creada" << std::endl;
		break;

	case 'V':
		if (!_activa) break;
		_sistema->activarGeneracion(true);
		break;

	case '*':
		if (!_activa) break;
		_sistema->setDensidad(_sistema->getDensidad() * 1.5f);
		std::cout << "[Practica5] Solidos Rigidos : Aumento de densidad a " << _sistema->getDensidad() << std::endl;
		break;

	case '/':
		if (!_activa) break;
		_sistema->setDensidad(_sistema->getDensidad() / 1.5f);
		std::cout << "[Practica5] Solidos Rigidos : Disminucion de densidad a " << _sistema->getDensidad() << std::endl;
		break;

	case 'B':
		if (!_activa) break;
		delete _bloqueado;
		_bloqueado = SistemaSolidoRigido::crearCajaDinamica(_physics, _scene, PxTransform(Vector3(0.0f, 15.0f, 0.0f)), Vector3(3.0f, 0.3f, 1.0f), 1.0f, Vector4(0.2f, 0.9f, 0.2f, 1.0f));
		// No lo añadimos al sistema (_sistema->agregar), asi que no queda registrado con ningun generador
		// de fuerza: no recibira gravedad ni ninguna otra fuerza continua salvo lo que le apliquemos aqui.
		_bloqueado->bloquearTraslacion();
		break;

	case 'N':
		if (!_activa || !_bloqueado) break;
		_bloqueado->aplicarParPuro(Vector3(100.0f, 100.0f, 100.0f));
		if (_bloqueadoInerciaManual) _bloqueadoInerciaManual->aplicarParPuro(Vector3(100.0f, 100.0f, 100.0f));
		break;

	case 'M':
		if (!_activa) break;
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
		if (!_activa) break;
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
		keypressed = false;
		break;
	}

	return keypressed && _activa;
}
