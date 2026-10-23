#pragma once
#include <cstdint>

// 衝突判定のレイヤーを定義するnamespace
// ビットで判定する
namespace CollisionLayer {
	constexpr uint32_t Enemy = 1u << 0;
	constexpr uint32_t PlayerBullet = 1u << 1;
}
