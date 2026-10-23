#include "PlayerBullet.h"
#include "CollisionLayer.h"
#include "../../engine/Collider/ColliderManager.h"

#include "../../engine/Model/ModelManager.h"
#include "../../engine/Object3D/Object3D.h"
#include "../../engine/Object3D/Object3DBasic.h"

PlayerBullet::PlayerBullet() = default;
PlayerBullet::~PlayerBullet() = default;

void PlayerBullet::Initialize(Object3DBasic* object3dBasic, ModelManager* modelManager,
	const Vector3& position)
{
	model_ = std::make_unique<Object3D>();
	model_->Initialize(object3dBasic, modelManager, "resources/plane.obj");
	transform_.translate = position;
	model_->SetScale(transform_.scale);
	model_->SetRotate(transform_.rotate);
	model_->SetTranslate(transform_.translate);
	model_->Update();
	// モデルと同じ0.1倍のスケールを適用し、ワールド半径を0.1にする。
	collider_.SetRadius(1.0f);
	collider_.SetTransform(transform_);
	collider_.SetLayer(CollisionLayer::PlayerBullet);
	collider_.SetMask(CollisionLayer::Enemy);
	collider_.SetEnabled(true);
	isDead_ = false;
	lifeTime_ = 2.0f;
	collider_.SetOnCollision([this](Collider&) {
		isDead_ = true;
		collider_.SetEnabled(false);
	});
}

void PlayerBullet::Update(float deltaTime)
{
	constexpr float kBulletSpeed = 20.0f;
	transform_.translate.z += kBulletSpeed * deltaTime;
	lifeTime_ -= deltaTime;
	collider_.SetTransform(transform_);
	if (IsDead()) { collider_.SetEnabled(false); }

	model_->SetTranslate(transform_.translate);
	model_->Update();
}

void PlayerBullet::Draw()
{
	if (!IsDead()) { model_->Draw(); }
}

void PlayerBullet::RegisterCollider(ColliderManager& manager)
{
	if (!IsDead()) { manager.Register(collider_); }
}
