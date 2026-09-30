#pragma once

#include "../../engine/Utility/Math/Transform.h"

#include <memory>

class ModelManager;
class Object3D;
class Object3DBasic;

class PlayerBullet
{
public:
	PlayerBullet();
	~PlayerBullet();

	void Initialize(Object3DBasic* object3dBasic, ModelManager* modelManager,
		const Vector3& position);
	void Update(float deltaTime);
	void Draw();
	bool IsDead() const { return lifeTime_ <= 0.0f; }

private:
	std::unique_ptr<Object3D> model_;
	EulerTransform transform_{ { 0.1f, 0.1f, 0.1f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } };
	float lifeTime_ = 2.0f;
};
