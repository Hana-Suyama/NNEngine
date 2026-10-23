#pragma once
#include "Collider.h"
#include "../Utility/Math/Geometry.h"

// 球形Colliderクラス
class SphereCollider : public Collider
{
public:

	/* --------- public関数 --------- */

	bool IsCollision(const SphereCollider& other) const;

	/* --------- ゲッター --------- */

	/// <summary>
	/// ワールド座標系での球形を取得
	/// </summary>
	/// <returns></returns>
	MyMath::Sphere GetWorldSphere() const;

	/// <summary>
	/// 半径のゲッター
	/// </summary>
	/// <returns></returns>
	float GetRadius() const { return radius_; }

	/// <summary>
	/// コライダーの種類を取得
	/// </summary>
	/// <returns></returns>
	ColliderShape GetShape() const override final { return ColliderShape::Sphere; }

	/* --------- セッター --------- */

	/// <summary>
	/// 半径のセッター
	/// </summary>
	/// <param name="radius"></param>
	void SetRadius(float radius);

private:

	// 半径
	float radius_ = 0.5f;

};

