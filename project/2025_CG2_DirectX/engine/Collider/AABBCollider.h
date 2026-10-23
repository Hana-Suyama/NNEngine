#pragma once
#include "Collider.h"
#include "../Utility/Math/Geometry.h"

// AABBColliderクラス
// AABBは常にTransformを中心とする
class AABBCollider : public Collider
{
public:

	/* --------- public関数 --------- */



	/* --------- ゲッター --------- */

	/// <summary>
	/// ワールド座標系でのAABBを取得
	/// </summary>
	/// <returns></returns>
	MyMath::AABB GetWorldAABB() const;

	/// <summary>
	/// 半分の幅のゲッター
	/// </summary>
	/// <returns></returns>
	float GetHalfWidth() const { return halfWidth_; }

	/// <summary>
	/// 半分の高さのゲッター
	/// </summary>
	/// <returns></returns>
	float GetHalfHeight() const { return halfHeight_; }

	/// <summary>
	/// 半分の奥行きのゲッター
	/// </summary>
	/// <returns></returns>
	float GetHalfDepth() const { return halfDepth_; }

	/// <summary>
	/// コライダーの種類を取得
	/// </summary>
	/// <returns></returns>
	ColliderShape GetShape() const override final { return ColliderShape::AABB; }

	/* --------- セッター --------- */

	/// <summary>
	/// 半分の幅のセッター
	/// </summary>
	/// <param name="halfWidth"></param>
	void SetHalfWidth(float halfWidth);

	/// <summary>
	/// 半分の高さのセッター
	/// </summary>
	/// <param name="halfHeight"></param>
	void SetHalfHeight(float halfHeight);

	/// <summary>
	/// 半分の奥行きのセッター
	/// </summary>
	/// <param name="halfDepth"></param>
	void SetHalfDepth(float halfDepth);

private:

	// 半分の幅
	float halfWidth_ = 1.0f;
	// 半分の高さ
	float halfHeight_ = 1.0f;
	// 半分の奥行き
	float halfDepth_ = 1.0f;

};

