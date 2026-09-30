#pragma once

#include "../../engine/Utility/Math/Transform.h"

#include <memory>

class ModelManager;
class Object3D;
class Object3DBasic;

class Enemy
{
public:
	Enemy();
	~Enemy();

	void Initialize(Object3DBasic* object3dBasic, ModelManager* modelManager,
		const Vector3& position);
	void Update();
	void Draw();

private:
	std::unique_ptr<Object3D> model_;
	EulerTransform transform_{ { 1.0f, 1.0f, 1.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } };
};
