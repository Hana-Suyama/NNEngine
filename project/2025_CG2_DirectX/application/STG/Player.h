#pragma once

#include "../../engine/Utility/Math/Transform.h"

#include <memory>
#include <vector>

class ModelManager;
class Object3D;
class Object3DBasic;
class PlayerBullet;
class TextureManager;
class ColliderManager;

class Player
{
public:

	/// <summary>
	/// コンストラクタ
	/// </summary>
	Player();

	/// <summary>
	/// デクストラクタ
	/// </summary>
	~Player();

	/// <summary>
	/// 初期化
	/// </summary>
	/// <param name="object3dBasic"></param>
	/// <param name="modelManager"></param>
	/// <param name="textureManager"></param>
	void Initialize(Object3DBasic* object3dBasic, ModelManager* modelManager, TextureManager* textureManager);

	void Update();
	void Draw();
	void ImGuiDraw();

	/// <summary>
	/// 移動
	/// </summary>
	void Move();

	/// <summary>
	/// 弾発射
	/// </summary>
	void Fire();

	/// <summary>
	/// 自機の弾の持つコライダーをColliderManagerに登録する
	/// </summary>
	/// <param name="manager"></param>
	void RegisterBulletColliders(ColliderManager& manager);

	/// <summary>
	/// 死んだ弾を削除
	/// </summary>
	void RemoveDeadBullets();

private:
	std::unique_ptr<Object3D> model_;
	std::vector<std::unique_ptr<PlayerBullet>> bullets_;
	Object3DBasic* object3dBasic_ = nullptr;
	ModelManager* modelManager_ = nullptr;
	EulerTransform transform_{ { 1.0f, 1.0f, 1.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } };
	float fireInterval_ = 0.0f;
};
