#include "SphereCollider.h"
#include "../Utility/Math/MyMath.h"

#include <algorithm>
#include <cmath>

void SphereCollider::SetRadius(float radius) {
	// 半径は負の値にならないようにする
	radius_ = std::max(radius, 0.0f);
}

MyMath::Sphere SphereCollider::GetWorldSphere() const {
	// まずはトランスフォームを取得
	const EulerTransform& transform = GetTransform();
	// スケールの最大値を取得
	const float maxScale = std::max({
		std::abs(transform.scale.x),
		std::abs(transform.scale.y),
		std::abs(transform.scale.z)
	});
	// ワールド座標系での球形を返す
	return { transform.translate, radius_ * maxScale };
}

bool SphereCollider::IsCollision(const SphereCollider& other) const {
	return MyMath::IsCollision(GetWorldSphere(), other.GetWorldSphere());
}
