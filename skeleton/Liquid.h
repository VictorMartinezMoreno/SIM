#pragma once

#include "ForceEmitter.h"
#include "Box.h"

class Liquid : public ForceEmitter {
protected:
	const float graphDepth = 0.1f;
	float _w, _h, _k1, _k2; //+coeficientes de arrastre lineal y cuadrático
	Vector4 _color;
	physx::PxTransform _renderPos;
	RenderItem* _renderItem;
public:

	inline Liquid(ForceFactory* factory,
		Vector3D<float> pos,
		float w, float h,
		float _density,
		float k1 = 2.0f, float k2 = 0.f,
		bool active = true,
		Vector4 color = { 0.702f, 0.792f, 0.894f, 1.f }
	) : ForceEmitter(factory, new Box(pos, { 0, 1, 0 }, w, h, w, h, graphDepth), _density, -1.f, active), _color(color), _renderItem(nullptr), _renderPos(pos), _w(w), _h(h), _k1(k1), _k2(k2) {

		physx::PxShape* shape = CreateShape(physx::PxBoxGeometry(w, graphDepth, h));
		_renderItem = new RenderItem(shape, &_renderPos, color);
	};

	inline virtual ~Liquid() {
		if (_renderItem) {
			_renderItem->release();
			_renderItem = nullptr;
		}
	}

	virtual bool inArea(Particle* p) override;
	virtual void applyForce(Particle* p) override;
};