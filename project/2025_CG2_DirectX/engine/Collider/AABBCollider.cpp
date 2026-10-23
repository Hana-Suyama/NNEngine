#include "AABBCollider.h"

#include <algorithm>
#include <cmath>

MyMath::AABB AABBCollider::GetWorldAABB() const
{
	const EulerTransform& transform = GetTransform();
	const Vector3 center = transform.translate;
	const Vector3 halfSize = {
		halfWidth_ * std::abs(transform.scale.x),
		halfHeight_ * std::abs(transform.scale.y),
		halfDepth_ * std::abs(transform.scale.z),
	};

	return { center - halfSize, center + halfSize };
}

void AABBCollider::SetHalfWidth(float halfWidth) {
	// 負の値にならないようにする
	halfWidth_ = std::max(halfWidth, 0.0f);
}

void AABBCollider::SetHalfHeight(float halfHeight) {
	// 負の値にならないようにする
	halfHeight_ = std::max(halfHeight, 0.0f);
}

void AABBCollider::SetHalfDepth(float halfDepth) {
	// 負の値にならないようにする
	halfDepth_ = std::max(halfDepth, 0.0f);
}
