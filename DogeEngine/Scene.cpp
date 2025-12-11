#include "Scene.h"
#include "TimerFunctionManager.h"
#include "EventHandler.h"
#include "DebugManager.h"
#include "Camera.h"
#include "Core.h"
#include "Rigidbody2D.h"
#include "PhysicsConstant.h"
#include "CollisionCheck.h"
#include "Physics.h"
#include "Math.h"
#include "SpriteRenderer.h"
#include "TextRenderer.h"
#include "MeshRenderer.h"
#include "Model.h"
#include "Mesh.h"
#include "Material.h"
#include "RenderingManager.h"
#include "Light.h"
#include "PhysicsManager.h"
#include "TimeManager.h"
#include "PhysicsScene.h"
#include "PhysicsActor.h"


DOGE_NAMESPACE_BEGIN


Scene::Scene()
{
	object_manager = new ObjectManager(this);

	timerFunctionManager = new TimerFunctionManager();
	eventHandler = new EventHandler();

	physics_scene = new PhysicsScene;
	physics_scene->BindScene(this);
}
Transform* Scene::GetRootTransform()
{
	return &root_transform;
}
Scene::~Scene()
{
	if (object_manager != nullptr)
	{
		delete object_manager;
	}

	if (eventHandler != nullptr)
	{
		delete eventHandler;
	}

	if (timerFunctionManager != nullptr)
	{
		delete timerFunctionManager;
	}

	if (physics_scene != nullptr)
	{
		delete physics_scene;
	}
}



void Scene::Destroy(Object* object)
{
	object->destroy = true;
	object->enable = false;
	death_note.push(object);

	for (auto* child : *object->transform->GetChildsRaw())
	{
		Destroy(child->GetOwner());
	}
}

bool Scene::GetInitState()
{
	return initialized;
}

void Scene::InitializeScene()
{
	if (initialized == true) return;

	Initialize();
	object_manager->AddWaitingObjectsToScene();

	// Initialize 이후 메인카메라가 설정되지 않은 경우
	if (mainCamera == nullptr)
	{
		Debug::LogError("Failed to find camera object.");
		for (auto& p : object_manager->objects)
		{
			Camera* cam = p.second->GetComponent<Camera>();
			if (cam != nullptr)
			{
				mainCamera = cam;
				break;
			}
		}

		if (mainCamera == nullptr)
		{
			AddAndSetMainCameraObject();
		}
	}

	initialized = true;


	// 여기서 생성된 오브젝트의 Start가 호출이 안 되면 Draw() -> Update() 순이라 또 문제 생긴다
	for (auto& p : object_manager->objects)
	{
		if (p.second->GetStarted() == false) p.second->StartObject();
	}
}

EventHandler* Scene::GetEventHandler()
{
	return eventHandler;
}

TimerFunctionManager* Scene::GetTimerFunctionManager()
{
	return timerFunctionManager;
}

Object* Scene::AddAndSetMainCameraObject()
{
	Object* obj = AddObject<Object>("MainCamera", Vector3{ 0, 0, 0 });
	mainCamera = obj->AddComponent<Camera>();

	return obj;
}
void Scene::Update()
{
	for (auto& p : object_manager->objects)
	{
		Object* obj = p.second;

		if (obj->GetParentEnable() == false) continue;
		if (obj->GetStarted() == false) obj->StartObject();

		obj->UpdateObject();
	}

	timerFunctionManager->Update();
	eventHandler->Update();
	object_manager->AddWaitingObjectsToScene();
}



// Physics Update는 Core에서 호출한다.
void Scene::FixedUpdate()
{
	/* Direct2D / DogePhysics의 유산
	std::vector<Rigidbody2D*> bodies;
	std::unordered_set<Collider2D*> rbColliders; // Rigidbody가 부착된 오브젝트의 콜라이더
	std::unordered_set<Collider2D*> allColliders; // 모든 콜라이더

	// Update 과정에서 SetDrawingPriority()에 의해 set 컨테이너 내 재정렬이 일어날 경우 set/map iterator incompatible 오류 발생 / 복사본으로 돌린다.
	auto& objectsCopy = object_manager->GetObjects();
	for (auto iter = objectsCopy.cbegin(); iter != objectsCopy.cend();)
	{
		Object* curObj = (*iter);
		++iter; // 업데이트 과정에서 문제가 생길 경우를 예방하여 반복자만 미리 갱신

		if (curObj->GetParentEnable() == false || curObj->started == false) continue;
		curObj->FixedUpdateObject(); // 초기화는 Update에서만

		// ObjectLayer::Object 오브젝트들은 잠재적 물리 시뮬레이션 적용 대상
		if (curObj->GetObjectLayer() == ObjectLayer::Object)
		{
			// 무효 콜라이더는 알아서 걸러져서 온다.
			std::vector<Collider2D*> _colliders = curObj->GetComponents<Collider2D>();
			if (!_colliders.empty())
			{
				// std::inserter는 자료구조의 insert() 함수를 호출한다.
				std::copy(_colliders.begin(), _colliders.end(), std::inserter(allColliders, allColliders.end()));
			}

			Rigidbody2D* rigidbody = curObj->GetComponent<Rigidbody2D>();
			if (rigidbody != nullptr)
			{
				bodies.push_back(rigidbody);
				if (!_colliders.empty())
				{
					std::copy(_colliders.begin(), _colliders.end(), std::inserter(rbColliders, rbColliders.end()));
				}
			}
		}
	}

	SimplePhysics(bodies, rbColliders, allColliders);
	*/

	for (auto& p : object_manager->objects) // Update 류 함수에서 언제 Enable 설정을 바꿀 지 알 수 없어서 매번 원본 배열을 순회하며 업데이트해야 한다.
	{
		Object* obj = p.second;

		if (obj->GetParentEnable() == false || obj->GetStarted() == false) continue;

		obj->FixedUpdateObject();
	}
	object_manager->AddWaitingObjectsToScene();
}

void Scene::PhysicsUpdate(float fixed_delta_time)
{
	for (auto& p : object_manager->objects)
	{
		Object* obj = p.second;

		if (obj->GetParentEnable() == false || obj->GetStarted() == false) continue;

		if (PhysicsActor* actor = obj->GetPhysicsActor(); actor != nullptr)
		{
			actor->UpdateTransformToPxScene(obj->transform);
		}
	}

	physics_scene->Update(fixed_delta_time);

	for (auto& p : object_manager->objects)
	{
		Object* obj = p.second;

		if (obj->GetParentEnable() == false || obj->GetStarted() == false) continue;

		if (PhysicsActor* actor = obj->GetPhysicsActor(); actor != nullptr)
		{
			actor->UpdateTransformToScene(obj->transform);
		}
	}
}

//void Scene::SimplePhysics(const std::vector<Rigidbody2D*>& bodies, const std::unordered_set<Collider2D*>& rbColliders, const std::unordered_set<Collider2D*>& allColliders)
//{
//	// 1. Update에서 transform을 통한 이동 -> FixedUpdate에서 rigidbody를 통한 이동으로 현재 physics frame에서의 오브젝트 위치 확정
//	// 2. rbCollider들을 기준으로 다른 콜라이더와의 충돌 체크
//	//   2.1. 최초 충돌인 경우 양쪽에 Enter(), 재충돌인 경우 양쪽에 Stay() 호출
//	//   2.2. 콜라이더에 갱신된 bestSeparateAxis와 minOverlap값을 이용해 밀어내기 -> 오브젝트 위치 조정
//	// 3. 마지막으로 Exit 체크
//
//	PhysicsPhase1_SettleObjectPosition(bodies);
//	PhysicsPhase2_CheckCollision(bodies, rbColliders, allColliders);
//}
//
//void Scene::PhysicsPhase1_SettleObjectPosition(const std::vector<Rigidbody2D*>& bodies)
//{
//	for (auto body : bodies)
//	{
//		if (body->bodyType == BodyType::Dynamic)
//		{
//			body->velocity += Vector3{ 0, -PhysicsConstant::gravityForce * body->mass * body->gravityScale * Time::GetFixedDeltaTime(), 0 };
//			body->MoveObject();
//
//			// dragging
//			body->velocity = body->velocity * (1 - (body->linear_drag * Time::GetFixedDeltaTime()));
//		}
//	}
//}
//
//// 매 충돌 검사 수행마다 현재 충돌 중인 컴포넌트 배열을 갱신해야 함
//// 이전 프레임까지 충돌 컴포넌트 배열에 없다가 이번 프레임에 추가됨 -> OnCollisionEnter
//// 이전 프레임까지 충돌 컴포넌트 배열에 있다가 이번 프레임에 없어짐 -> OnCollisionExit
//// 이전 프레임에도 충돌 컴포넌트 배열에 있었고 이번에도 있음 -> OnCollisionStay
//// 같은 오브젝트에 부착되어 있으면 콜라이더가 여러 개라도 하나로 취급할까 했는데, 유니티에서도 따로 처리한다. 유니티가 그렇게 한 건 뭔가 이유가 있을 것이니 이대로 놔둠.
//void Scene::PhysicsPhase2_CheckCollision(const std::vector<Rigidbody2D*>& bodies, const std::unordered_set<Collider2D*>& rbColliders, const std::unordered_set<Collider2D*>& allColliders)
//{
//	// Enter, Stay, Exit 체크
//	// 유니티처럼 Rigidbody 컴포넌트가 부착된 오브젝트만 물리시뮬레이션의 대상이 됨
//	for (Collider2D* rbCollider : rbColliders)
//	{
//		// 이전까지 충돌, 지금은 allColliders 목록에 없음 -> 오브젝트가 제거됨 -> Exit, CollisionInfo는 null
//		// <07-14> 간단한 문제인데 고생했다... 반복자를 통해 요소를 지우면 그 반복자는 당연히 못 쓰게 된다(Iterator Invalidation).
//		for (auto iter = rbCollider->collided.begin(); iter != rbCollider->collided.end();)
//		{
//			if (allColliders.find(*iter) == allColliders.end())
//			{
//				iter = rbCollider->collided.erase(iter);
//				Collision infoForRbObj(nullptr, nullptr);
//				if (rbCollider->isTrigger == true)
//				{
//					rbCollider->GetOwner()->OnTriggerExitObject(infoForRbObj);
//					// OnTrigger나 OnCollision에서 오브젝트가 제거될 수 있지만, 오브젝트의 제거는 의도적으로 다음 프레임에서 제거하게 하여 모든 스크립트 등을 1회는 순회하도록 하도록 설계되어 있으므로 검사를 하지 않는다.
//				}
//				else
//				{
//					rbCollider->GetOwner()->OnCollisionExitObject(infoForRbObj);
//				}
//			}
//			else
//			{
//				++iter;
//			}
//		}
//
//		//현재 rbCollider와 모든 콜라이더 체크
//		for (auto other : allColliders)
//		{
//			if (other == rbCollider) continue;
//			if (other->GetOwner() == rbCollider->GetOwner()) continue;
//			// 태그로 거르기
//			if (!rbCollider->ignore_collision_tags.empty() && !other->GetOwner()->tags.empty())
//			{
//				bool flag_skip = false;
//				std::unordered_set<std::string>& tags = other->GetOwner()->GetTags();
//				for (auto& tag : tags)
//				{
//					if (rbCollider->ignore_collision_tags.find(tag) != rbCollider->ignore_collision_tags.end())
//					{
//						flag_skip = true;
//						break;
//					}
//				}
//				if (flag_skip == true)
//				{
//					continue;
//				}
//			}
//
//
//
//			// 현재 충돌중
//			if (rbCollider->IsCollideWith(other))
//			{
//				// 이전에도 충돌중 -> Stay
//				if (rbCollider->collided.find(other) != rbCollider->collided.end())
//				{
//					Collision infoForRbObj(other, other->GetOwner());
//					Collision infoForOther(rbCollider, rbCollider->GetOwner());
//
//					if (rbCollider->isTrigger == true || other->isTrigger == true)
//					{
//						rbCollider->GetOwner()->OnTriggerStayObject(infoForRbObj);
//						// 위에서는 의도적으로 다음 루프에서 제거되도록 했으니까 매번 enable 체크를 하지 않는다고 했지만, A 오브젝트에서 B 오브젝트를 지운다는 건 B 오브젝트의 작동을 즉시 멈춘다는 의미로 이해할 필요가 있다. 따라서 다른 오브젝트의 함수를 호출할 때는 enable 체크를 진행함
//						if (other->GetOwner()->GetParentEnable() == true)
//							other->GetOwner()->OnTriggerStayObject(infoForOther);
//					}
//					else
//					{
//						rbCollider->GetOwner()->OnCollisionStayObject(infoForRbObj);
//						if (other->GetOwner()->GetParentEnable() == true)
//							other->GetOwner()->OnCollisionStayObject(infoForOther);
//
//						// 밀어낼 때도 닿자마자 other를 제거했다면 튕겨나가지 말아야 하므로 other의 enable 체크를 진행해야 한다.
//						if (rbColliders.find(other) != rbColliders.end() && other->GetOwner()->GetParentEnable() == true)
//						{
//							Physics_RearrangePosition(rbCollider, other, true);
//						}
//						else if (other->GetOwner()->GetParentEnable() == true)
//						{
//							Physics_RearrangePosition(rbCollider, other, false);
//						}
//					}
//				}
//				// 처음 충돌 -> Enter
//				else
//				{
//					rbCollider->collided.insert(other);
//					Collision infoForRbObj(other, other->GetOwner());
//					Collision infoForOther(rbCollider, rbCollider->GetOwner());
//
//					if (rbCollider->isTrigger == true || other->isTrigger == true)
//					{
//						rbCollider->GetOwner()->OnTriggerEnterObject(infoForRbObj);
//						if (other->GetOwner()->GetParentEnable() == true)
//							other->GetOwner()->OnTriggerEnterObject(infoForOther);
//					}
//					else
//					{
//						rbCollider->GetOwner()->OnCollisionEnterObject(infoForRbObj);
//						if (other->GetOwner()->GetParentEnable() == true)
//							other->GetOwner()->OnCollisionEnterObject(infoForOther);
//
//						if (rbColliders.find(other) != rbColliders.end() && other->GetOwner()->GetParentEnable() == true)
//						{
//							Physics_RearrangePosition(rbCollider, other, true);
//						}
//						else if (other->GetOwner()->GetParentEnable() == true)
//						{
//							Physics_RearrangePosition(rbCollider, other, false);
//						}
//					}
//				}
//			}
//			// 현재 충돌중이 아닐 때 -> Exit
//			else
//			{
//				// 3-1. 이전까지는 충돌중이었을 때만
//				if (rbCollider->collided.find(other) != rbCollider->collided.end())
//				{
//					rbCollider->collided.erase(other);
//					Collision infoForRbObj(other, other->GetOwner());
//					Collision infoForOther(rbCollider, rbCollider->GetOwner());
//					if (rbCollider->isTrigger == true)
//					{
//						rbCollider->GetOwner()->OnTriggerExitObject(infoForRbObj);
//						if (other->GetOwner()->GetParentEnable() == true)
//							other->GetOwner()->OnTriggerExitObject(infoForOther);
//					}
//					else
//					{
//						rbCollider->GetOwner()->OnCollisionExitObject(infoForRbObj);
//						if (other->GetOwner()->GetParentEnable() == true)
//							other->GetOwner()->OnCollisionExitObject(infoForOther);
//					}
//				}
//			}
//		}
//	}
//}
//
//void Scene::Physics_RearrangePosition(Collider2D* rbCollider, Collider2D* other, bool rearrange_other_too)
//{
//	// <07-13> 
//	// 충돌한 면의 각도를 반영하지 못 하므로 Reflect되지 않고 방향벡터의 반대로 밀려난다. incident face라고 하던데 대충 내적을 사용해 구하나보다. 나중에 추가하자.
//	// https://kareus.tistory.com/15
//	// <07-14> 임시로 그냥 -bestSeparateAxis를 충돌평면의 법선벡터로 삼아서 Reflect 해봤는데 잘 작동하네...
//
//	// PhysicsPhase2에서 호출되는 IsCollideWith() 안에서 bestSeparateAxis와 minOverlap이 갱신되는 것이 보장됨 / bestSeparateAxis의 방향도 밀어낼 방향으로 정렬되어 담긴다.
//	// 충돌 상태를 유지해야 하므로, epsilon 만큼 남겨놓고 민다.
//	const float epsilon = DG::CollisionCheck::OVERLAP_EPSILON;
//	Rigidbody2D* rb = rbCollider->GetOwner()->GetComponent<Rigidbody2D>();
//	Rigidbody2D* otherRb = nullptr;
//	if (rearrange_other_too == true)
//	{
//		otherRb = other->GetOwner()->GetComponent<Rigidbody2D>();
//		if (otherRb == nullptr)
//		{
//			Assert(false, "failed to find otherRb");
//			return;
//		}
//	}
//
//	// <07-14>
//	// 충돌한 상대도 Rigidbody 오브젝트면 충돌 후 조치를 취해야 함 (물리 체크에서 오브젝트를 순서대로 순회하며 밀어내기 때문)
//	// 근데 이래도 3개 이상이 동시에 충돌하는 상황은 처리를 못 한다
//	// SAT 충돌체크 할 때 otherCollider에는 separate axis를 반대 방향으로 알아서 저장하므로 로직은 똑같이 쓰면 됨.
//
//	// overlapAmount가 epsilon보다 작으면 현상 유지
//	if (rbCollider->minOverlap <= epsilon) return;
//
//	// 방향은 bestSeparateAxis를 충돌 표면의 법선벡터로 삼았을 때의 Reflect된 벡터
//	// 속력은 탄성 충돌 공식 * resititution_coefficient
//	if (rearrange_other_too == true)
//	{
//		Vector3 rbDirectionBackup = rb->velocity;
//		rb->velocity = Physics::GetVelocityAfterCollision(rb->velocity, rb->mass, rb->restitution_coefficient, otherRb->velocity, otherRb->mass, rbCollider->bestSeparateAxis);
//		otherRb->velocity = Physics::GetVelocityAfterCollision(otherRb->velocity, otherRb->mass, otherRb->restitution_coefficient, rbDirectionBackup, rb->mass, other->bestSeparateAxis);
//	}
//	else if (rearrange_other_too == false)
//	{
//		rb->velocity = Physics::GetVelocityAfterCollision(rb->velocity, rb->mass, rb->restitution_coefficient, rbCollider->bestSeparateAxis);
//	}
//
//	if (Math::Approximate(rb->restitution_coefficient, 0.0f))
//	{
//		// 그대로 멈출 때 / 충돌 상태를 유지해야 하므로 epsilon만큼 덜 민다.
//		rb->GetOwner()->transform->Translate(rbCollider->bestSeparateAxis * (rbCollider->minOverlap - epsilon));
//	}
//	else // 튕겨나갈 때
//	{
//		// 일단 overlap된 만큼 separateAxis 방향으로 밀어내고, 그 다음에 rb->velocity 방향으로 overlap * rb->restitution_coefficient 만큼 이동시킴 (여기서 반발계수 단순 곱하는 건 좀 이상한데?)
//		rb->GetOwner()->transform->Translate(rbCollider->bestSeparateAxis * rbCollider->minOverlap);
//		rb->GetOwner()->transform->Translate(rb->velocity.Normalize() * rbCollider->minOverlap * rb->restitution_coefficient);
//	}
//
//	if (rearrange_other_too == true)
//	{
//		if (Math::Approximate(otherRb->restitution_coefficient, 0.0f))
//		{
//			otherRb->GetOwner()->transform->Translate(other->bestSeparateAxis * (other->minOverlap - epsilon));
//		}
//		else
//		{
//			otherRb->GetOwner()->transform->Translate(other->bestSeparateAxis * other->minOverlap);
//			otherRb->GetOwner()->transform->Translate(otherRb->velocity.Normalize() * other->minOverlap * otherRb->restitution_coefficient);
//		}
//	}
//
//
//
//	// obsolete
//	//if (Math::Approximate(moveDir.x, 0.0f) && Math::Approximate(moveDir.y, 0.0f))
//	//{
//	//	// 위아래에서 충돌한 경우
//	//	if (overlap.y <= overlap.x && overlap.y > epsilon)
//	//	{
//	//		// 아래에서 충돌
//	//		if (rbCenter.y > otherCenter.y)
//	//		{
//	//			rb->velocity.y = -rb->velocity.y * rb->bottomElasticity;
//	//			rb->GetOwner()->transform->Translate(0, (overlap.y - epsilon), 0);
//	//		}
//	//		// 위에서 충돌
//	//		else if (rbCenter.y <= otherCenter.y)
//	//		{
//	//			rb->velocity.y = -rb->velocity.y * rb->topElasticity;
//	//			rb->GetOwner()->transform->Translate(0, -(overlap.y - epsilon), 0);
//	//		}
//	//	}
//	//	// 좌우에서 충돌한 경우
//	//	else if (overlap.y > overlap.x && overlap.x > epsilon)
//	//	{
//	//		// 좌에서 충돌
//	//		if (rbCenter.x > otherCenter.x)
//	//		{
//	//			rb->velocity.x = -rb->velocity.x * rb->sideElasticity;
//	//			rb->GetOwner()->transform->Translate((overlap.x - epsilon), 0, 0);
//	//		}
//	//		// 우에서 충돌
//	//		else if (rbCenter.x <= otherCenter.x)
//	//		{
//	//			rb->velocity.x = -rb->velocity.x * rb->sideElasticity;
//	//			rb->GetOwner()->transform->Translate(-(overlap.x - epsilon), 0, 0);
//	//		}
//	//	}
//	//}
//}





void Scene::LateUpdate()
{
	for (auto& p : object_manager->objects)
	{
		Object* obj = p.second;

		if (obj->GetParentEnable() == false || obj->GetStarted() == false) continue;

		obj->LateUpdateObject();
	}

	object_manager->AddWaitingObjectsToScene();
}

void Scene::WriteDeathNote()
{
	while (!death_note.empty())
	{
		Object* victim = death_note.front();
		death_note.pop();

		timerFunctionManager->DeleteTimerFunction(victim);
		eventHandler->DeleteAllEventListener(victim);

		object_manager->DestroyObject(victim);
	}
}


DOGE_NAMESPACE_END