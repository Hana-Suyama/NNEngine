#pragma once

#include <vector>

class Collider;

class ColliderManager
{
public:
	// ManagerはColliderを所有しない。毎フレーム更新後に登録する

	/// <summary>
	/// 中身を全てクリアする関数
	/// </summary>
	void Clear();

	void Register(Collider& collider);
	// 登録一覧を消費し、接触中は呼び出しごとに双方へ通知する
	// 通知では無効化や死亡フラグの設定だけを行い、破棄はこの関数の終了後に行う
	void CheckCollisions();

private:
	bool ShouldCheck(const Collider& a, const Collider& b) const;
	bool Intersects(const Collider& a, const Collider& b) const;
	std::vector<Collider*> colliders_;
};

