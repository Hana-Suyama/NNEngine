#include "PlayerBullet.h"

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
}

void PlayerBullet::Update(float deltaTime)
{
	constexpr float kBulletSpeed = 20.0f;
	transform_.translate.z += kBulletSpeed * deltaTime;
	lifeTime_ -= deltaTime;

	model_->SetTranslate(transform_.translate);
	model_->Update();
}

void PlayerBullet::Draw()
{
	model_->Draw();
}
