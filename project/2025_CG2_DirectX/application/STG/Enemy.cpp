#include "Enemy.h"
#include "CollisionLayer.h"
#include "../../engine/Collider/ColliderManager.h"

#include "../../engine/Model/ModelManager.h"
#include "../../engine/Object3D/Object3D.h"
#include "../../engine/Object3D/Object3DBasic.h"

Enemy::Enemy() = default;
Enemy::~Enemy() = default;

void Enemy::Initialize(Object3DBasic* object3dBasic, ModelManager* modelManager,
	const Vector3& position)
{
	// Object3Dの初期化
	model_ = std::make_unique<Object3D>();
	model_->Initialize(object3dBasic, modelManager, "resources/enemy.obj");
	transform_.translate = position;
	model_->SetScale(transform_.scale);
	model_->SetRotate(transform_.rotate);
	model_->SetTranslate(transform_.translate);
	model_->Update();

	// コライダーの初期化
	collider_.SetRadius(0.5f);// 半径を設定
	collider_.SetTransform(transform_);// コライダーの位置合わせ
	collider_.SetLayer(CollisionLayer::Enemy);// 自分をEnemyとして設定
	collider_.SetMask(CollisionLayer::PlayerBullet);// 判定対象をPlayerBulletとして設定
	collider_.SetEnabled(true);// コライダーを有効化
	isDead_ = false;// 死亡フラグを折る

	// 衝突時のコールバックを設定
	collider_.SetOnCollision([this](Collider&) {
		// HPを1減らす
		hp_--;
		// 多重でコールバックが呼ばれないようにフラグを折る
		collider_.SetEnabled(false);
	});
}

void Enemy::Update()
{
	// コライダーの位置合わせ
	collider_.SetTransform(transform_);
	// モデルの位置合わせ
	model_->SetTranslate(transform_.translate);
	// モデルの更新
	model_->Update();

	// HPが0以下なら死亡フラグを立てる
	if (hp_ <= 0) { isDead_ = true; }
}

void Enemy::Draw()
{
	// 死んでいなければ描画
	if (!IsDead()) { model_->Draw(); }
}

void Enemy::RegisterCollider(ColliderManager& manager)
{
	// 死んでいなければコライダーをColliderManagerに登録
	if (!IsDead()) { manager.Register(collider_); }
}
