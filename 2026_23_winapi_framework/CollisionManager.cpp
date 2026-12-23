#include "pch.h"
#include "CollisionManager.h"
#include "Collider.h"
#include "BoxCollider.h"
#include "CircleCollider.h"
#include "Object.h"
#include "ICollisionable.h"

// AABB: 가로도 겹치고 세로도 겹치면
static bool AABB(Vec2 centerA, Vec2 halfA, Vec2 centerB, Vec2 halfB)
{
	return std::fabs(centerA.x - centerB.x) < halfA.x + halfB.x
		&& std::fabs(centerA.y - centerB.y) < halfA.y + halfB.y;
}

// 원끼리: 중심 거리 < 반지름 합
static bool CircleCircle(Vec2 centerA, float radiusA, Vec2 centerB, float radiusB)
{
	float r = radiusA + radiusB;
	return (centerA - centerB).LengthSquared() < r * r;
}
// 사각형-원: 원 중심을 사각형 기준 좌표로 (돌린 사각형이면 반대로 돌려서)
//    사각형 안에서 원 중심과 가장 가까운 점-> 그 점까지 거리 < 반지름
static bool BoxCircle(Vec2 centerBox, Vec2 halfBox, float rad, Vec2 circleCenter, float radius)
{
	Vec2 local = (circleCenter - centerBox).Rotated(-rad);
	Vec2 closest{ std::clamp(local.x, -halfBox.x, halfBox.x), std::clamp(local.y, -halfBox.y, halfBox.y) };
	return (local - closest).LengthSquared() < radius * radius;
}

//static bool OBB()
//{
//
//}
void CollisionManager::Update()
{
	// 충돌 모양 보기 켜기/끄기 (디버그 빌드에서만. 릴리즈 빌드는 콜라이더를 절대 그리지 않는다)
#ifdef _DEBUG
	if (GET_KEYDOWN(Key::F1))
		Collider::ToggleShow();
#endif

	// 1. 이번 프레임 검사할 것만 레이어별 통에 (꺼진 것 빼고)
	for (vector<Collider*>& list : m_byLayer)
		list.clear();
	for (Collider* collider : m_colliders)
	{
		Object* owner = collider->GetOwner();
		if (owner->IsActive() && !owner->IsDead())
			m_byLayer[(UINT)owner->GetLayer()].push_back(collider);
	}

	for (auto iter = m_contacts.begin(); iter != m_contacts.end(); ++iter)
		iter->second.isTouch = false;

	// 2. 켜진 레이어 쌍만 검사 (표가 대칭이라 col 은 row 부터)
	// enter와 stay 처리
	for (UINT row = 0; row < (UINT)Layer::END; ++row)
	{
		for (UINT col = row; col < (UINT)Layer::END; ++col)
		{
			if (m_layerMask[row] & (1 << col))
				CollisionLayerUpdate((Layer)row, (Layer)col); // enter, stay
		}
	}

	// exit
	// 3. 안닿은거 -> Exit
	ProcessExit();
}


void CollisionManager::Clear()
{
	// 씬이 통째로 사라지니 Exit 없이 비운다
	m_contacts.clear();
	// 레이어 표는 씬마다 Init 에서 다시
	for (UINT& mask : m_layerMask)
		mask = 0;
}

void CollisionManager::SetLayerCollision(Layer a, Layer b, bool on)
{
	UINT row = (UINT)a, col = (UINT)b;
	if (row > col)
		std::swap(row, col);          // 작은 쪽을 행으로
	if (on)
		m_layerMask[row] |= (1 << col);
	else
		m_layerMask[row] &= ~(1 << col);
}

bool CollisionManager::IsLayerCollision(Layer a, Layer b) const
{
	UINT row = (UINT)a, col = (UINT)b;
	if (row > col)
		std::swap(row, col);          // 읽을 때도 똑같이
	return (m_layerMask[row] & (1 << col)) != 0;
}

void CollisionManager::Register(Collider* collider)
{
	m_colliders.push_back(collider);
}

void CollisionManager::Unregister(Collider* collider)
{

	// 이 값과 같은 것을 vector 에서 지운다 (C++20)
	std::erase(m_colliders, collider);
	// 닿아 있던 상대에게 Exit.
	for (auto it = m_contacts.begin(); it != m_contacts.end(); )
	{
		Contact ct = it->second;
		if (ct.a != collider && ct.b != collider)
		{
			++it;
			continue;
		}
		// 기록도 지운다
		it = m_contacts.erase(it);
		Collider* other = (ct.a == collider) ? ct.b : ct.a;
		// todo: 같이 죽는 중이면 알리지않음
		other->AddTouch(-1);
		if (!other->GetOwner()->IsDead())
			OnCollisionExit(other->GetOwner(), collider);
	}
}
// type먼지 확인했음. const 붙인건 const로 들어와서
static Vec2 GetBoxHalfSize(const Collider* c) { return static_cast<const BoxCollider*>(c)->GetSize() / 2.f; }
static float GetRadius(const Collider* c) { return static_cast<const CircleCollider*>(c)->GetRadius(); }
bool CollisionManager::IsOverlap(const Collider* a, const Collider* b) const
{
	// 사각형-원 한 가지 순서로 맞춘다
	if (a->GetType() == ColliderType::Circle && b->GetType() == ColliderType::Box)
		std::swap(a, b);

	Vec2 ca = a->GetCenter(), cb = b->GetCenter();
	bool aBox = a->GetType() == ColliderType::Box;
	bool bBox = b->GetType() == ColliderType::Box;

	// 사각형-사각형
	if (aBox && bBox)
	{
		float ra = DegToRad(a->GetAngle()), rb = DegToRad(b->GetAngle());
		if (ra == 0.f && rb == 0.f)
			return AABB(ca, GetBoxHalfSize(a), cb, GetBoxHalfSize(b));
		return false; // OBB
	}
	if (!aBox && !bBox)                        // 원-원
		return CircleCircle(ca, GetRadius(a), cb, GetRadius(b));

	return BoxCircle(ca, GetBoxHalfSize(a), DegToRad(a->GetAngle()), cb, GetRadius(b));   // 남은 건 a=사각형, b=원
}
void CollisionManager::CollisionLayerUpdate(Layer left, Layer right)
{
	const vector<Collider*>& lefts = m_byLayer[(UINT)left];
	const vector<Collider*>& rights = m_byLayer[(UINT)right];
	for (size_t i = 0; i < lefts.size(); ++i)
	{
		// 같은 레이어끼리면 (i, j) 와 (j, i) 를 두 번 보지 않게 i + 1 부터
		for (size_t j = (left == right ? i + 1 : 0); j < rights.size(); ++j)
			CollisionColliderUpdate(lefts[i], rights[j]);
	}
}
void CollisionManager::CollisionColliderUpdate(Collider* a, Collider* b)
{
	// 한 오브젝트의 콜라이더끼리는 안 본다
	if (a->GetOwner() == b->GetOwner())
		return;
	// 안 닿으면 얼리 리턴 Exit 는 exit에서
	if (!IsOverlap(a, b))
		return;

	ULONGLONG key = MakeKey(a, b);
	auto iter = m_contacts.find(key);
	// 이제 닿았으니 ENTER
	if (iter == m_contacts.end())
	{
		m_contacts[key] = Contact{ a, b, true };
		a->AddTouch(1);
		b->AddTouch(1);
		OnCollisionEnter(a->GetOwner(), b);
		OnCollisionEnter(b->GetOwner(), a);
	}
	// 전에 닿았으면 STAY
	else
	{
		iter->second.isTouch = true;
		OnCollisionStay(a->GetOwner(), b);
		OnCollisionStay(b->GetOwner(), a);
	}
}

void CollisionManager::ProcessExit()
{
	for (auto iter = m_contacts.begin(); iter != m_contacts.end(); )
	{
		if (iter->second.isTouch)
		{
			++iter;
			continue;
		}
		Contact ct = iter->second;
		// contacts에서 쌓이지 않게 지움.
		iter = m_contacts.erase(iter);
		ct.a->AddTouch(-1);
		ct.b->AddTouch(-1);
		OnCollisionExit(ct.a->GetOwner(), ct.b);
		OnCollisionExit(ct.b->GetOwner(), ct.a);
	}

}
ULONGLONG CollisionManager::MakeKey(const Collider* a, const Collider* b)
{
	//// 비트연산으로 키 만들기
	ULONGLONG lo = a->GetId(), hi = b->GetId();
	if (lo > hi)
		std::swap(lo, hi);
	return (lo << 32) | hi;
}

void CollisionManager::OnCollisionEnter(Object* owner, Collider* other)
{
	ICollisionable* collisionable = dynamic_cast<ICollisionable*>(owner);
	if (collisionable == nullptr) return;
	collisionable->OnCollisionEnter(other);
}

void CollisionManager::OnCollisionStay(Object* owner, Collider* other)
{
	ICollisionable* collisionable = dynamic_cast<ICollisionable*>(owner);
	if (collisionable == nullptr) return;
	collisionable->OnCollisionStay(other);
}

void CollisionManager::OnCollisionExit(Object* owner, Collider* other)
{
	ICollisionable* collisionable = dynamic_cast<ICollisionable*>(owner);
	if (collisionable == nullptr) return;
	collisionable->OnCollisionExit(other);
}