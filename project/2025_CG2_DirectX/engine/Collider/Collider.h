#pragma once

#include "../Utility/Math/Transform.h"
#include <cstdint>
#include <functional>
#include <utility>

// コライダーの形状
enum class ColliderShape {
	Sphere,
	AABB,
};

// コライダー基底クラス
class Collider
{
public:

	/// <summary>
	/// デクストラクタ
	/// </summary>
	virtual ~Collider() = default;

	/// <summary>
	/// 形状を取得する仮想関数
	/// </summary>
	/// <returns></returns>
	virtual ColliderShape GetShape() const = 0;

	void SetEnabled(bool enabled) { enabled_ = enabled; }
	bool IsEnabled() const { return enabled_; }
	void SetLayer(uint32_t layer) { layer_ = layer; }
	uint32_t GetLayer() const { return layer_; }
	void SetMask(uint32_t mask) { mask_ = mask; }
	uint32_t GetMask() const { return mask_; }

	using CollisionCallback = std::function<void(Collider&)>;
	void SetOnCollision(CollisionCallback callback) { onCollision_ = std::move(callback); }
	void NotifyCollision(Collider& other) {
		// 通知中にコールバックを変更しても、実行中の関数を保持する。
		const auto callback = onCollision_;
		if (callback) { callback(other); }
	}

	/// <summary>
	/// トランスフォームのセッター
	/// </summary>
	/// <param name="transform"></param>
	void SetTransform(const EulerTransform& transform) { transform_ = transform; }

	/// <summary>
	/// トランスフォームのゲッター
	/// </summary>
	/// <returns></returns>
	const EulerTransform& GetTransform() const { return transform_; }

private:
	bool enabled_ = true;
	// LayerとMaskはアプリ側で設定する。0の間は判定対象にならない。
	uint32_t layer_ = 0;
	uint32_t mask_ = 0;
	CollisionCallback onCollision_;

	// コライダーのトランスフォーム(オイラー)
	EulerTransform transform_ = {
		{ 1.0f, 1.0f, 1.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
	};

};

