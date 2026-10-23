#include "STGScene.h"
#include "Enemy.h"
#include "Player.h"

#include "../../engine/Camera/Camera.h"
#include "../../engine/Camera/CameraForGPU.h"
#include "../../engine/DirectXBasic.h"
#include "../../engine/Light/DirectionalLight.h"
#include "../../engine/Light/LightData.h"
#include "../../engine/Model/ModelManager.h"
#include "../../engine/Object3D/Object3DBasic.h"

#include <utility>
#include <algorithm>

// コンストラクタとデストラクタの定義s
STGScene::STGScene() = default;
STGScene::~STGScene() = default;

void STGScene::Initialize(DirectXBasic* directXBasic, Object3DBasic* object3dBasic,
	SkinnedObject3DBasic*, ModelManager* modelManager, Logger*, SRVManager*,
	TextureManager* textureManager, SpriteBasic*, XAudio2Basic*, std::mt19937*)
{
	directXBasic_ = directXBasic;

	Camera* camera = object3dBasic->GetDefaultCamera();
	camera->Update();

	cameraForGPUResource_ = directXBasic->CreateBufferResource(sizeof(CameraForGPU));
	cameraForGPUResource_->Map(0, nullptr, reinterpret_cast<void**>(&cameraForGPUData_));
	cameraForGPUData_->worldPosition = camera->GetTranslate();

	directionalLight_ = std::make_unique<DirectionalLight>();
	directionalLight_->Initialize();

	const size_t alignedLightBufferSize = (sizeof(LightBuffer) + 255) & ~size_t(255);
	lightsBufferResource_ = directXBasic->CreateBufferResource(alignedLightBufferSize);
	lightsBufferResource_->Map(0, nullptr, reinterpret_cast<void**>(&lightsBufferData_));

	// Object3Dはモデルデータへのポインタを保持するため、生成前に使用するモデルをすべて登録する。
	modelManager->LoadModelAssimp("resources", "plane.obj");
	modelManager->LoadModelAssimp("resources", "player.obj");
	modelManager->LoadModelAssimp("resources", "enemy.obj");
	modelManager->CreateSphere();

	player_ = std::make_unique<Player>();
	player_->Initialize(object3dBasic, modelManager, textureManager);

	for (const Vector3& position : { Vector3{ -3.0f, 2.0f, 5.0f },
		Vector3{ 0.0f, 2.0f, 5.0f }, Vector3{ 3.0f, 2.0f, 5.0f } }) {
		auto enemy = std::make_unique<Enemy>();
		enemy->Initialize(object3dBasic, modelManager, position);
		enemies_.push_back(std::move(enemy));
	}
}

void STGScene::Update()
{
	// プレイヤーの更新
	player_->Update();

	// 敵の更新
	for (auto& enemy : enemies_) {
		enemy->Update();
	}

	// 衝突判定
	// 毎フレーム、ColliderManagerに登録する。
	// 最初にColliderManagerをクリア
	colliderManager_.Clear();
	/// プレイヤーの弾と敵のColliderを登録
	player_->RegisterBulletColliders(colliderManager_);
	for (auto& enemy : enemies_) { enemy->RegisterCollider(colliderManager_); }
	// 当たり判定のチェック、処理
	colliderManager_.CheckCollisions();
	// Managerをクリア(判定中には消さない)
	colliderManager_.Clear();

	// 死んだ弾と敵を削除
	player_->RemoveDeadBullets();
	enemies_.erase(std::remove_if(enemies_.begin(), enemies_.end(),
		[](const std::unique_ptr<Enemy>& enemy) { return enemy->IsDead(); }), enemies_.end());
}

void STGScene::SpriteDraw() {}

void STGScene::ModelDraw()
{
	LightData lightData{};
	directionalLight_->WriteToLightData(lightData);
	lightsBufferData_->lightCount = 1;
	lightsBufferData_->lights[0] = lightData;

	ID3D12GraphicsCommandList* commandList = directXBasic_->GetCommandList();
	commandList->SetGraphicsRootConstantBufferView(
		3, lightsBufferResource_->GetGPUVirtualAddress());
	commandList->SetGraphicsRootConstantBufferView(
		4, cameraForGPUResource_->GetGPUVirtualAddress());
	player_->Draw();
	for (const auto& enemy : enemies_) {
		enemy->Draw();
	}
}

void STGScene::SkinnedModelDraw() {}

void STGScene::ImGuiDraw()
{
#ifdef USE_IMGUI
	player_->ImGuiDraw();
#endif
}

void STGScene::Finalize() {}
