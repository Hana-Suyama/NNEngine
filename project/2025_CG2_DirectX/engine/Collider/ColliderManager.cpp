#include "ColliderManager.h"

#include "Collider.h"
#include "SphereCollider.h"
#include "AABBCollider.h"
#include "../Utility/Math/MyMath.h"

#include <algorithm>
#include <cassert>

void ColliderManager::Clear()
{
	// コライダー登録vectorをクリア
	colliders_.clear();
}

void ColliderManager::Register(Collider& collider)
{
	// すでに登録されている場合は重複登録しない
	if (std::find(colliders_.begin(), colliders_.end(), &collider) == colliders_.end()) {
		colliders_.push_back(&collider);
	}
}

void ColliderManager::CheckCollisions()
{
	std::vector<Collider*> targets;
	targets.swap(colliders_);
	for (size_t i = 0; i < targets.size(); ++i) {
		for (size_t j = i + 1; j < targets.size(); ++j) {
			Collider& a = *targets[i];
			Collider& b = *targets[j];
			// 有効か、レイヤーとマスクの組み合わせが有効か、衝突しているかを確認する
			if (!ShouldCheck(a, b) || !Intersects(a, b)) { continue; }

			// このペアには双方へ通知する。無効化されたColliderは次のペアから除外する。
			a.NotifyCollision(b);
			b.NotifyCollision(a);
		}
	}
}

bool ColliderManager::ShouldCheck(const Collider& a, const Collider& b) const
{
	return a.IsEnabled() && b.IsEnabled()
		&& (a.GetMask() & b.GetLayer()) != 0
		&& (b.GetMask() & a.GetLayer()) != 0;
}

bool ColliderManager::Intersects(const Collider& a, const Collider& b) const
{
	// dynamic_castで形状宣言と実際の派生クラスの一致も確認する。
	if (a.GetShape() == ColliderShape::Sphere && b.GetShape() == ColliderShape::Sphere) {
		const auto* sphereA = dynamic_cast<const SphereCollider*>(&a);
		const auto* sphereB = dynamic_cast<const SphereCollider*>(&b);
		assert(sphereA && sphereB);
		return sphereA && sphereB && MyMath::IsCollision(sphereA->GetWorldSphere(), sphereB->GetWorldSphere());
	}
	if (a.GetShape() == ColliderShape::AABB && b.GetShape() == ColliderShape::AABB) {
		const auto* boxA = dynamic_cast<const AABBCollider*>(&a);
		const auto* boxB = dynamic_cast<const AABBCollider*>(&b);
		assert(boxA && boxB);
		return boxA && boxB && MyMath::IsCollision(boxA->GetWorldAABB(), boxB->GetWorldAABB());
	}
	if (a.GetShape() == ColliderShape::Sphere && b.GetShape() == ColliderShape::AABB) {
		return Intersects(b, a);
	}
	if (a.GetShape() == ColliderShape::AABB && b.GetShape() == ColliderShape::Sphere) {
		const auto* box = dynamic_cast<const AABBCollider*>(&a);
		const auto* sphere = dynamic_cast<const SphereCollider*>(&b);
		assert(box && sphere);
		return box && sphere && MyMath::IsCollision(box->GetWorldAABB(), sphere->GetWorldSphere());
	}
	assert(false && "Unsupported collider shape combination");
	return false;
}
