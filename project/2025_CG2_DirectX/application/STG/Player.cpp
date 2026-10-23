#include "Player.h"
#include "PlayerBullet.h"

#include "../../engine/Model/ModelManager.h"
#include "../../engine/Input/Input.h"
#include "../../engine/Object3D/Object3D.h"
#include "../../engine/Object3D/Object3DBasic.h"
#include "../../engine/Time/TimeManager.h"
#include "../../engine/TextureManager.h"

#include <algorithm>

// コンストラクタとデクストラクタはdefault
Player::Player() = default;
Player::~Player() = default;

void Player::Initialize(Object3DBasic* object3dBasic, ModelManager* modelManager, TextureManager* textureManager)
{
	object3dBasic_ = object3dBasic;
	modelManager_ = modelManager;
	// テクスチャの読み込み
	textureManager->LoadTexture("resources/rostock_laage_airport_4k.dds");

	// Object3Dの初期化
	model_ = std::make_unique<Object3D>();
	model_->Initialize(object3dBasic, modelManager, "resources/player.obj");
	model_->SetScale(transform_.scale);
	model_->SetRotate(transform_.rotate);
	model_->SetTranslate(transform_.translate);
	model_->Update();
}

void Player::Update()
{
	const float deltaTime = TimeManager::GetInstance()->GetDeltaTime();
	Move();

	fireInterval_ -= deltaTime;
	if (Input::GetInstance()->IsPushKey(DIK_SPACE) && fireInterval_ <= 0.0f) {
		Fire();
		fireInterval_ = 0.2f;
	}

	// Object3Dの更新
	model_->SetTranslate(transform_.translate);
	model_->Update();

	for (auto& bullet : bullets_) {
		bullet->Update(deltaTime);
	}
	// 弾の削除はシーンの衝突判定が終了した後に行う。
}

void Player::RegisterBulletColliders(ColliderManager& manager)
{
	// 自機の弾のコライダーをColliderManagerに登録する
	for (auto& bullet : bullets_) { bullet->RegisterCollider(manager); }
}

void Player::RemoveDeadBullets()
{
	// 死んだ弾を削除する
	bullets_.erase(
		std::remove_if(bullets_.begin(), bullets_.end(),
			[](const std::unique_ptr<PlayerBullet>& bullet) { return bullet->IsDead(); }),
		bullets_.end());
}

void Player::Draw()
{
	model_->Draw();
	for (const auto& bullet : bullets_) {
		bullet->Draw();
	}
}

void Player::ImGuiDraw()
{
#ifdef USE_IMGUI
	model_->DebugDraw("Player");
#endif
}

void Player::Move() {

	// キー入力の取得
	Input* input = Input::GetInstance();

	// 移動方向の初期化
	Vector3 direction{};
	if (input->IsPushKey(DIK_W)) {
		direction.y += 1.0f;
	}
	if (input->IsPushKey(DIK_S)) {
		direction.y -= 1.0f;
	}
	if (input->IsPushKey(DIK_A)) {
		direction.x -= 1.0f;
	}
	if (input->IsPushKey(DIK_D)) {
		direction.x += 1.0f;
	}

	const float directionLength = direction.Norm();
	if (directionLength > 0.0f) {
		constexpr float kMoveSpeed = 5.0f;
		const float deltaTime = TimeManager::GetInstance()->GetDeltaTime();
		transform_.translate += direction / directionLength * (kMoveSpeed * deltaTime);
	}
}

void Player::Fire()
{
	std::unique_ptr<PlayerBullet> bullet = std::make_unique<PlayerBullet>();
	bullet->Initialize(object3dBasic_, modelManager_, transform_.translate);
	bullets_.push_back(std::move(bullet));
}
