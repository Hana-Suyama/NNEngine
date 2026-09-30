#include "Enemy.h"

#include "../../engine/Model/ModelManager.h"
#include "../../engine/Object3D/Object3D.h"
#include "../../engine/Object3D/Object3DBasic.h"

Enemy::Enemy() = default;
Enemy::~Enemy() = default;

void Enemy::Initialize(Object3DBasic* object3dBasic, ModelManager* modelManager,
	const Vector3& position)
{
	model_ = std::make_unique<Object3D>();
	model_->Initialize(object3dBasic, modelManager, "resources/enemy.obj");
	transform_.translate = position;
	model_->SetScale(transform_.scale);
	model_->SetRotate(transform_.rotate);
	model_->SetTranslate(transform_.translate);
	model_->Update();
}

void Enemy::Update()
{
	model_->Update();
}

void Enemy::Draw()
{
	model_->Draw();
}
