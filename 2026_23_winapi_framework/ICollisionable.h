#pragma once
class Collider;

__interface ICollisionable
{
	void OnCollisionEnter(Collider* other);
	void OnCollisionStay(Collider* other);
	void OnCollisionExit(Collider* other);
};




