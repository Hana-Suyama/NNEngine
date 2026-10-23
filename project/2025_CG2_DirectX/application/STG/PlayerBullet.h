#pragma once

#include "../../engine/Utility/Math/Transform.h"
#include "../../engine/Collider/SphereCollider.h"

#include <memory>

class ModelManager;
class Object3D;
class Object3DBasic;
class ColliderManager;

class PlayerBullet
{
public:
	PlayerBullet();
	~PlayerBullet();

	void Initialize(Object3DBasic* object3dBasic, ModelManager* modelManager,
		const Vector3& position);
	void Update(float deltaTime);
	void Draw();
	bool IsDead() const { return isDead_ || lifeTime_ <= 0.0f; }
	void RegisterCollider(ColliderManager& manager);

private:
	std::unique_ptr<Object3D> model_;
	EulerTransform transform_{ { 0.1f, 0.1f, 0.1f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } };
	float lifeTime_ = 2.0f;
	SphereCollider collider_;
	bool isDead_ = false;
};
