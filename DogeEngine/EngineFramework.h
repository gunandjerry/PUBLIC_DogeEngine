#pragma once

// Memo
// 1. 클라이언트에 노출되어야 하는 헤더만 포함할 것.
// 2. 특히 노골적으로 노출되어야 하는 클래스는 헤더 파일 내부에서 using키워드를 사용할 것. 여기서 관리하지 않는다.


#ifdef _DEBUG
#ifdef UNICODE
#pragma comment(linker, "/entry:wWinMainCRTStartup /subsystem:console")
#else
#pragma comment(linker, "/entry:WinMainCRTStartup /subsystem:console")
#endif
#endif


// ---------------------- Batch ----------------------
#include "DogeDefines.h"
#include "SerializeFramework.h"
#include "WinAPIFramework.h"
#include "DirectXFramework.h"
#include "PhysXFramework.h"
#include "FMODFramework.h"
#include "AssimpFramework.h"
#include "ImGUIFramework.h"

// ---------------------- Common ----------------------
// Structures
#include "Vector2.h"
#include "Vector3.h"
#include "Vector4.h"
#include "Color.h"
#include "Size.h"
#include "Rect.h"
#include "Quaternion.h"
#include "Matrix.h"
// Engine structures
#include "Animation3D.h"
#include "CustomFont.h" // 얘 여기 맞음?
// Rendering strucutures
#include "Texture.h"
#include "Material.h"
#include "Mesh.h"
#include "Billboard.h"
// Shaders
#include "PixelShader.h"
#include "VertexShader.h"

// ---------------------- Object ----------------------
// Components
#include "Component.h"
#include "Script.h"
#include "ColliderType.h"
#include "Collider2D.h"
#include "BoxCollider2D.h"
#include "CircleCollider2D.h"
#include "Animator3D.h"
#include "AudioManager.h"
#include "Camera.h"
#include "EventManager.h"
#include "FiniteState.h"
#include "FiniteStateMachine.h"
#include "Rigidbody2D.h"
#include "Transform.h"
#include "TextRenderer.h"
#include "MeshRenderer.h"
#include "Light.h"
#include "ParticleSystem.h"
#include "PlayerController.h"
// Object
#include "Object.h"

// ---------------------- Scene ----------------------
#include "EventHandler.h"
#include "TimerFunctionManager.h"
#include "Scene.h"


// ---------------------- Core ----------------------
#include "DebugManager.h"
#include "InputManager.h"
#include "NetworkManager.h"
#include "PhysicsManager.h"
#include "RenderingManager.h"
#include "ResourceManager.h"
#include "SceneManager.h"
#include "SoundManager.h"
#include "TimeManager.h"
#include "WindowManager.h"
#include "Core.h"
#include "EngineInitializationDescription.h"
#include "EngineSettings.h"
// Physics
#include "PhysicsConstant.h"
#include "Physics.h"
#include "CastingResult.h"
#include "CollisionCheck.h"
#include "PhysicsMaterial.h"
#include "ForceMode.h"
#include "CollisionDetectionMode.h"
#include "CollisionInfo.h"

// ---------------------- Utility ----------------------
#include "FileManager.h"
#include "Math.h"
#include "Random.h"
#include "Gizmo.h"