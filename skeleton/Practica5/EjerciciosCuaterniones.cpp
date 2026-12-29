#include <ctype.h>
#include <cmath>
#include <iostream>
#include "EjerciciosCuaterniones.h"

EjerciciosCuaterniones::EjerciciosCuaterniones()
{
	_activa = false;
	_physics = nullptr;
	_scene = nullptr;
}

EjerciciosCuaterniones::~EjerciciosCuaterniones()
{
}

void EjerciciosCuaterniones::init(PxPhysics* physics, PxScene* scene)
{
	_physics = physics;
	_scene = scene;
}

void EjerciciosCuaterniones::cleanup()
{
	limpiar();
}

void EjerciciosCuaterniones::limpiar()
{
	for (auto m : _marcadores) delete m;
	_marcadores.clear();
}

// Coloca una flecha en la orientacion "respuesta". Verde si coincide con "esperado", rojo si no (recordad
// que un cuaternion y su opuesto representan la misma rotacion). Si esta mal, añade una flecha
// semitransparente en la orientacion correcta para poder comparar. A partir del ejercicio 2, todos parten
// del mismo punto y tambien se dibuja su orientacion inicial (identidad) en gris, para comparar antes/despues.
void EjerciciosCuaterniones::comprobarRotacion(int numero, int subindice, PxQuat respuesta, PxQuat esperado)
{
	PxQuat r = respuesta.getNormalized();
	PxQuat e = esperado.getNormalized();
	bool correcto = fabsf(r.dot(e)) > 0.999f;

	// El ejercicio 1 muestra sus tres sub-casos (1a/1b/1c) a la vez, cada uno en su propio hueco por
	// subindice. Del 2 en adelante, todos usan el mismo punto: la escena se resetea entre teclas, asi que
	// no hace falta separarlos, y usar siempre el mismo sitio hace mas facil comparar.
	Vector3 base = (numero == 1) ? Vector3(5.0f, 5.0f + subindice * 3.0f, 0.0f) : Vector3(0.0f, 10.0f, 0.0f);
	Vector4 color = correcto ? Vector4(0.0f, 1.0f, 0.0f, 1.0f) : Vector4(1.0f, 0.0f, 0.0f, 1.0f);

	if (numero != 1) {
		crearFlecha(base, PxQuat(PxIdentity), Vector4(0.6f, 0.6f, 0.6f, 1.0f));
	}

	crearFlecha(base, r, color);

	if (!correcto) {
		crearFlecha(base, e, Vector4(0.0f, 0.0f, 1.0f, 0.35f));
	}
}

void EjerciciosCuaterniones::crearFlecha(Vector3 pos, PxQuat orientacion, Vector4 color)
{
	PxTransform poseVara(pos, orientacion.getNormalized());

	PxRigidStatic* vara = _physics->createRigidStatic(poseVara);
	PxShape* formaVara = CreateShape(PxBoxGeometry(0.15f, 0.15f, 1.5f));
	vara->attachShape(*formaVara);
	_scene->addActor(*vara);
	_marcadores.push_back(new SolidoRigido(vara, new RenderItem(formaVara, vara, color), "flecha"));

	PxTransform poseAleta = poseVara.transform(PxTransform(Vector3(0.35f, 0.0f, 1.1f)));
	PxRigidStatic* aleta = _physics->createRigidStatic(poseAleta);
	PxShape* formaAleta = CreateShape(PxBoxGeometry(0.5f, 0.12f, 0.3f));
	aleta->attachShape(*formaAleta);
	_scene->addActor(*aleta);
	_marcadores.push_back(new SolidoRigido(aleta, new RenderItem(formaAleta, aleta, color), "flecha_aleta"));
}

// Igual que comprobarRotacion pero comparando una posicion (Actividad 4, ejercicio 9).
void EjerciciosCuaterniones::comprobarPosicion(int numero, int subindice, Vector3 respuesta, Vector3 esperado)
{
	bool correcto = (respuesta - esperado).magnitude() < 0.1f;
	Vector4 color = correcto ? Vector4(0.0f, 1.0f, 0.0f, 1.0f) : Vector4(1.0f, 0.0f, 0.0f, 1.0f);
	Vector3 offset(numero * 5.0f, 0.0f, subindice * 8.0f);

	PxRigidStatic* actor = _physics->createRigidStatic(PxTransform(respuesta + offset));
	PxShape* forma = CreateShape(PxSphereGeometry(0.5f));
	actor->attachShape(*forma);
	_scene->addActor(*actor);
	_marcadores.push_back(new SolidoRigido(actor, new RenderItem(forma, actor, color), "ejercicio"));

	if (!correcto) {
		PxRigidStatic* fantasma = _physics->createRigidStatic(PxTransform(esperado + offset));
		PxShape* formaFantasma = CreateShape(PxSphereGeometry(0.5f));
		fantasma->attachShape(*formaFantasma);
		_scene->addActor(*fantasma);
		_marcadores.push_back(new SolidoRigido(fantasma, new RenderItem(formaFantasma, fantasma, Vector4(0.0f, 0.0f, 1.0f, 0.35f)), "esperado"));
	}
}

bool EjerciciosCuaterniones::keyPress(unsigned char key)
{
	const PxQuat ROT_30_X(PxPi / 6.0f, Vector3(1.0f, 0.0f, 0.0f));
	bool keypressed = true;

	switch (toupper(key)) {
	case '7':
		_activa = !_activa;
		std::cout << (_activa ? "[Practica5] Escena cargada : EjerciciosCuaterniones" : "[Practica5] Escena descargada : EjerciciosCuaterniones") << std::endl;
		break;

	case 'Q':
		if (!_activa) break;
		limpiar();
		comprobarRotacion(1, 0, ejercicio1a(), PxQuat(PxPi / 6.0f, Vector3(1.0f, 0.0f, 0.0f)));
		comprobarRotacion(1, 1, ejercicio1b(), PxQuat(PxPi / 3.0f, Vector3(0.0f, 1.0f, 0.0f)));
		comprobarRotacion(1, 2, ejercicio1c(), PxQuat(PxPi, Vector3(0.0f, 0.0f, 1.0f)));
		std::cout << "[Practica5] Ejercicio Cuaterniones : Probando ejercicio 1" << std::endl;
		break;

	case 'E':
		if (!_activa) break;
		limpiar();
		comprobarRotacion(2, 0, ejercicio2(), ROT_30_X);
		std::cout << "[Practica5] Ejercicio Cuaterniones : Probando ejercicio 2" << std::endl;
		break;

	case 'R':
		if (!_activa) break;
		limpiar();
		comprobarRotacion(3, 0, ejercicio3(), ROT_30_X);
		std::cout << "[Practica5] Ejercicio Cuaterniones : Probando ejercicio 3" << std::endl;
		break;

	case 'T':
		if (!_activa) break;
		limpiar();
		comprobarRotacion(4, 0, ejercicio4(), ROT_30_X);
		std::cout << "[Practica5] Ejercicio Cuaterniones : Probando ejercicio 4" << std::endl;
		break;

	case 'Y':
		if (!_activa) break;
		limpiar();
		comprobarRotacion(5, 0, ejercicio5(), ROT_30_X);
		std::cout << "[Practica5] Ejercicio Cuaterniones : Probando ejercicio 5" << std::endl;
		break;

	case 'U':
		if (!_activa) break;
		limpiar();
		comprobarRotacion(6, 0, ejercicio6(), PxQuat(PxPi / 4.0f, Vector3(0.0f, 0.0f, 1.0f)));
		std::cout << "[Practica5] Ejercicio Cuaterniones : Probando ejercicio 6" << std::endl;
		break;

	case 'I':
	{
		if (!_activa) break;
		limpiar();
		PxQuat esperado7 = PxQuat(50.0f * PxPi / 180.0f, Vector3(1.0f, 0.0f, 0.0f)) * PxQuat(25.0f * PxPi / 180.0f, Vector3(0.0f, 1.0f, 0.0f));
		comprobarRotacion(7, 0, ejercicio7(), esperado7);
		std::cout << "[Practica5] Ejercicio Cuaterniones : Probando ejercicio 7" << std::endl;
		break;
	}

	case 'O':
	{
		if (!_activa) break;
		limpiar();
		PxQuat esperado8 = PxQuat(50.0f * PxPi / 180.0f, Vector3(1.0f, 0.0f, 0.0f)) * PxQuat(25.0f * PxPi / 180.0f, Vector3(0.0f, 1.0f, 0.0f));
		comprobarRotacion(8, 0, ejercicio8(), esperado8);
		std::cout << "[Practica5] Ejercicio Cuaterniones : Probando ejercicio 8" << std::endl;
		break;
	}

	case 'P':
	{
		if (!_activa) break;
		limpiar();
		PxQuat q(0.0f, 0.22f, 0.0f, 0.98f); // x,y,z,w segun el constructor de PxQuat
		Vector3 esperado9_1 = q.getNormalized().rotate(Vector3(10.0f, 20.0f, 30.0f));
		comprobarPosicion(9, 0, ejercicio9_1(), esperado9_1);
		comprobarPosicion(9, 1, ejercicio9_2(), Vector3(0.0f, 0.0f, 0.0f));
		std::cout << "[Practica5] Ejercicio Cuaterniones : Probando ejercicio 9" << std::endl;
		break;
	}

	default:
		keypressed = false;
		break;
	}

	return keypressed && _activa;
}

PxQuat EjerciciosCuaterniones::ejercicio1a() {
	// Rotacion de 30 grados respecto al eje "x"
	const float
		a = PxPi / 6.0f,
		cos = PxCos(a), sen = PxSin(a);

	const PxMat33 m(
		Vector3(1.0f, 0.0f, 0.0f),
		Vector3(0.0f, cos, sen),
		Vector3(0.0f, -sen, cos)
	);
	return PxQuat(m);
}

PxQuat EjerciciosCuaterniones::ejercicio1b() {
	// Rotacion de 60 grados respecto al eje "y"
	const float
		a = PxPi / 3.0f,
		cos = PxCos(a), sen = PxSin(a);

	const PxMat33 m(
		Vector3(cos, 0.0f, -sen),
		Vector3(0.0f, 1.0f, 0.0f),
		Vector3(sen, 0.0f, cos)
	);
	return PxQuat(m);
}

PxQuat EjerciciosCuaterniones::ejercicio1c()
{
	//matriz de rotacion de 180 grados respecto al eje "z".
	const float
		a = PxPi,
		cos = PxCos(a), sen = PxSin(a);

	const PxMat33 m(
		Vector3(cos, sen, 0.0f),
		Vector3(-sen, cos, 0.0f),
		Vector3(0.0f, 0.0f, 1.0f)
	);
	return PxQuat(m);
}

PxQuat EjerciciosCuaterniones::ejercicio2() {
	// angulos de Euler intrinsecos z-x-z equivalentes al ejercicio 1a.
	const float z1 = 0.0f, x = PxPi / 6.0f, z2 = 0.0f;

	const PxQuat
		qz1(z1, Vector3(0.0f, 0.0f, 1.0f)),
		qx(x, Vector3(1.0f, 0.0f, 0.0f)),
		qz2(z2, Vector3(0.0f, 0.0f, 1.0f));

	return qz1 * qx * qz2;
}

PxQuat EjerciciosCuaterniones::ejercicio3() {
	//Eje y angulo de rotacion equivalentes al ejercicio 1a.
	const float a = PxPi / 6.0f;
	const Vector3 eje(1.0f, 0.0f, 0.0f);

	return PxQuat(a, eje);
}

PxQuat EjerciciosCuaterniones::ejercicio4() {
	// cuaternion (calculado a mano con la formula del angulo mitad) equivalente al ejercicio 1a.
	// En este ejercicio construiremos el cuaternión usando directamente la definición de cuaternión.
	// PxQuat(q.x, q.y, q.z, cos(theta/2.0f))
	const float
		a = (PxPi / 6.0f) / 2.f,
		sen = PxSin(a), cos = PxCos(a);

	//theta = 30 grados
	//eje = (1, 0, 0)
	//q = (xsin(theta/2), ysin(theta/2), zsin(theta/2), cos(theta/2))
	return PxQuat(sen, 0.0f, 0.0f, cos);
}

PxQuat EjerciciosCuaterniones::ejercicio5() {
	//angulos de Euler intrinsecos z-y-z equivalentes al ejercicio 1a (Ver ejercicio 2)
	const float //Desbloqueamos giro en X usando el eje en el que se hacen dos rotaciones para hacer una y luego deshacerla
		z1 = -PxPi / 2.0f,
		y = PxPi / 6.0f,
		z2 = PxPi / 2.0f;

	const PxQuat
		qz1(z1, Vector3(0.0f, 0.0f, 1.0f)),
		qy(y, Vector3(0.0f, 1.0f, 0.0f)),
		qz2(z2, Vector3(0.0f, 0.0f, 1.0f));

	return qz1 * qy * qz2;
}

PxQuat EjerciciosCuaterniones::ejercicio6() {
	// cuaternion equivalente a la matriz de rotacion R del enunciado.
	// Una forma de hacerlo sería construir directamente un cuaternión con dicha matriz de rotación como en el ejercicio 1.
	// Sin embargo en este ejercicio el objetivo es calcular el cuaternión a mano y luego comprobarlo aquí.
	// PxQuat(q.x, q.y, q.z, cos(theta/2.0f))

	const float //theta = 45 grados
		a = (PxPi / 4.0f) / 2.f,
		sen = PxSin(a), cos = PxCos(a);

	return PxQuat(0.0f, 0.0f, sen, cos);
}

PxQuat EjerciciosCuaterniones::ejercicio7()
{
	// matriz de rotacion extrinseca: 25 grados respecto al eje "y" seguido de 50 grados respecto al eje "x".
	// Viendo los apuntes una matriz de rotación extrínsica es equivalente a R' = R2*R1
	// Definir las matrices de rotación como el Ejercicio 1 y luego:
	// PxMat33 mTotal = m2 * m1; //Usar mTotal para construir el cuaternión final.
	const float
		a1 = PxPi / 7.2f, // 25 grados
		sen1 = PxSin(a1), cos1 = PxCos(a1),
		a2 = PxPi / 3.6f, // 50 grados
		sen2 = PxSin(a2), cos2 = PxCos(a2);

	const PxMat33
		m1 //Rotación en Y
		(
			Vector3(cos1, 0.0f, -sen1),
			Vector3(0.0f, 1.0f, 0.0f),
			Vector3(sen1, 0.0f, cos1)
		),
		m2 //Rotación en X
		(
			Vector3(1.0f, 0.0f, 0.0f),
			Vector3(0.0f, cos2, sen2),
			Vector3(0.0f, -sen2, cos2)
		);

	return PxQuat(m2 * m1);
}

PxQuat EjerciciosCuaterniones::ejercicio8()
{
	// cuaternion que representa la misma rotacion que el ejercicio 7.
	const float
		a1 = PxPi / 14.4f, // 25/2 grados
		sen1 = PxSin(a1), cos1 = PxCos(a1),
		a2 = PxPi / 7.2f, // 50/2 grados
		sen2 = PxSin(a2), cos2 = PxCos(a2);

	const PxQuat
		q1(0.0f, sen1, 0.f, cos1),
		q2(sen2, 0.f, 0.f, cos2);

	return q2 * q1;
}

Vector3 EjerciciosCuaterniones::ejercicio9_1()
{
	// donde queda P=(10,20,30) tras rotarlo con el cuaternion Q=(0.98,0,0.22,0) del enunciado (w,x,y,z).
	PxQuat q(0.0f, 0.22f, 0.0f, 0.98f);
	q.normalize(); // Asegura que sea un cuaternión de rotación unitario para minimizar resultados posibles

	Vector3 P(10.0f, 20.0f, 30.0f);
	return q.rotate(P);
}

Vector3 EjerciciosCuaterniones::ejercicio9_2()
{
	//donde queda P=(0,0,0) tras la misma rotacion? Piensa por que pasa esto.
	//Sí le afecta a su orientación local (el objeto rota sobre sí mismo),
	//pero como una rotación pura siempre ocurre respecto al origen de coordenadas
	//y el punto está justo encima del eje de giro, su posición no cambia.
	//
	//Para trasladarlo sobre C hay simplemente que trasladar el sistema, rotar y volverlo a trasladar al inicio. (Restando a C nuestra posición para obtener la posición relativa).
	PxQuat q(0.0f, 0.22f, 0.0f, 0.98f);
	q.normalize();

	Vector3 P(0.0f, 0.0f, 0.0f);
	return q.rotate(P);
}
