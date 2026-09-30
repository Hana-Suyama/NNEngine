#pragma once

#include "../../engine/Utility/Math/Transform.h"

#include <memory>
#include <vector>

class ModelManager;
class Object3D;
class Object3DBasic;
class PlayerBullet;
class TextureManager;

class Player
{
public:
	Player();
	~Player();

	void Initialize(Object3DBasic* object3dBasic, ModelManager* modelManager, TextureManager* textureManager);
	void Update();
	void Draw();
	void ImGuiDraw();

	void Move();
	void Fire();

private:
	std::unique_ptr<Object3D> model_;
	std::vector<std::unique_ptr<PlayerBullet>> bullets_;
	Object3DBasic* object3dBasic_ = nullptr;
	ModelManager* modelManager_ = nullptr;
	EulerTransform transform_{ { 1.0f, 1.0f, 1.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } };
	float fireInterval_ = 0.0f;
};
