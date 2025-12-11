#pragma once
// 여기다 적고 매크로 이름을 D3D_SHADER_MACRO 구조체 배열에 넣어서 D3DCompile 함수 macro 매개변수에 전달
//D3D_SHADER_MACRO shader_macro[] = {
//		{ "MAX_DIRECTIONAL_LIGHT", std::to_string(MAX_DIRECTIONAL_LIGHT).c_str() },
//		{ "MAX_BONE_WEIGHT_NUM", std::to_string(MAX_BONE_WEIGHT_NUM).c_str() },
//		{ "MAX_BONE_NUM", std::to_string(MAX_BONE_NUM).c_str() },
//		{ NULL, NULL } // 마지막에 NULL로 종료
//	};


// 아니면 비쥬얼 스튜디오에선 FXC 컴파일러를 쓰는데 hlsl 파일 Properties - Preprocessor Definitions에 "MAX_DIRECTIONAL_LIGHT=30"처럼 써줘도 됨.
// ㄴ 이것도 안 되는데?

// 왜 안 되는 지 모르겠고 일단 ShaderStructures.fxh 파일에도 써둠




#define MAX_DIRECTIONAL_LIGHT 12
#define MAX_BONE_WEIGHT_NUM 12 // 하나의 정점에 가중치를 둘 수 있는 본 개수
#define MAX_BONE_NUM 255 // 하나의 메쉬 안에 있을 수 있는 최대 본 개수


#define SHADOW_MAP_SIZE 8192.0f


#define DEFERRED_RENDER_TARGET_NUM 6 // 최대 8개