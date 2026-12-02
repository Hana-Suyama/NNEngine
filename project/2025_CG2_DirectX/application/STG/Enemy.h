#pragma once

#include "../../engine/Utility/Math/Transform.h"
#include "../../engine/Collider/SphereCollider.h"

#include <memory>

class ModelManager;
class Object3D;
class Object3DBasic;
class ColliderManager;

class Enemy
{
public:
	Enemy();
	~Enemy();

	void Initialize(Object3DBasic* object3dBasic, ModelManager* modelManager,
		const Vector3& position);
	void Update();
	void Draw();

	/// <summary>
	/// 敵本体のコライダーをColliderManagerに登録する
	/// </summary>
	/// <param name="manager"></param>
	void RegisterCollider(ColliderManager& manager);

	bool IsDead() const { return hp_ <= 0; }

private:
	static constexpr int32_t kInitialHp = 3;

	std::unique_ptr<Object3D> model_;
	SphereCollider collider_;
	EulerTransform transform_{ { 1.0f, 1.0f, 1.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } };

	// HP
	int32_t hp_ = kInitialHp;
};
