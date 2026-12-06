#pragma once

class Collider;
class Object;

// 충돌 검사 담당. 콜라이더 명단과 레이어 표를 든다
struct Contact
{
    Collider* a;
    Collider* b;
    bool isTouch;    // 이번 프레임에도 닿았나
};
class CollisionManager
{
    DECLARE_SINGLE(CollisionManager);
public:
    void Update(); // 이거
    void Clear();  // 이거
    // 어느 레이어끼리 검사할지 (씬 Init 에서)
    void SetLayerCollision(Layer a, Layer b, bool on); // 이거
    bool IsLayerCollision(Layer a, Layer b) const;
    void Register(Collider* collider);
    void Unregister(Collider* collider);
private:
    static ULONGLONG MakeKey(const Collider* a, const Collider* b);
    bool IsOverlap(const Collider* a, const Collider* b) const;
    void CollisionLayerUpdate(Layer left, Layer right);      // 레이어 쌍 하나
    void CollisionColliderUpdate(Collider* a, Collider* b);  // 콜라이더 쌍 하나 ,Enter / Stay
    void ProcessExit();                                    // 이번에 안 닿은 쌍, Exit
public:
    void OnCollisionEnter(Object* owner, Collider* other);
    void OnCollisionStay(Object* owner, Collider* other);
    void OnCollisionExit(Object* owner, Collider* other);
private:
    // 레이어별 통
    vector<Collider*> m_byLayer[(UINT)Layer::END];
    // 지금 닿아 있는 쌍
    std::unordered_map<ULONGLONG, Contact> m_contacts;
    // 레이어 a 와 부딪히는 레이어들 (비트 하나 = 레이어 하나)
    UINT m_layerMask[(UINT)Layer::END] = {};
    // 명단 (빌린 포인터)
    vector<Collider*> m_colliders;
};