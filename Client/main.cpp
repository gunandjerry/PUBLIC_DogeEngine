#include "DogeEngine.h"
#include "Client.h"

void AddDllPathTest()
{
    // Debug 또는 Release 경로 설정
#ifdef _DEBUG
    const char* dllPath = "./DLL/Debug";
#else
    const char* dllPath = "./DLL/Release";
#endif

    // DLL 경로를 추가
    if (!SetDllDirectoryA(dllPath))
    {
        std::cerr << "Failed to set DLL directory: " << dllPath << std::endl;
    }
    else
    {
        std::cout << "DLL directory set to: " << dllPath << std::endl;
    }
}


// <24-10-13> 3D 애니메이션 버그
//Sole mesh model->제대로 작동
//Multi mesh model->정점 위치 이상해짐
//원인 후보 1. 예컨대 머리 / 몸통 메쉬로 구분된 상태라면, 두 메쉬에 든 본 데이터는 똑같은데, 오브젝트 공간의 원점은 각각 머리의 중심, 몸통의 중심이다보니 offsetTransform 변환을 가했을 때 위치가 이상한 곳으로 가는 것

// 확인된것
// 1. Transform->GetPosition() 문제 아님 / 3D 버전으로 고쳤음
// 2. 자식 오브젝트로부터 부모 오브젝트 해제해도 그대로임 -> 애초에 리소스 로드할 때 메쉬 덩어리가 나눠지는 순간 본이 이상하게 박히는 것 같음
// 3. 헤드, 바디 오브젝트의 로컬 포지션은 모두 0,0,0 -> 정점, 본 데이터 자체가 상/하위 포지션에 위치함
// 4. 메쉬마다 정점 스키닝 되는 거 맞고, 머리, 몸통 정점 전부 최소 하나 이상의 본의 영향을 받는다는 것도 확인


// <ToDo>
// - 컴포넌트 delete?
// - Component/Camera에 ScreenToWorldPoint() 같은 게 있어도 될까? 카메라 컴포넌트 클래스와 범용 카메라 클래스 구분 검토


int APIENTRY wWinMain(_In_ HINSTANCE hInstance, _In_opt_ HINSTANCE hPrevInstance, _In_ LPWSTR lpCmdLine, _In_ int nCmdShow)
{
    AddDllPathTest(); // WinMain에 써서 안 되나봐
    
    DogeEngine::EngineInitializationDescription desc{};
    desc.debug_mode = true;
    desc.width = 1600;
    desc.height = 960;
    desc.window_title = L"Nobody here but us chicken!";
    DogeEngine::Core& core = DogeEngine::Core::CreateCore(hInstance, desc);
    core.GetWindowManager().SetMainWindowPositionCenter();
    SceneManager::LoadScene<SampleScene>();

    core.RunGame();
    

    //#include <crtdbg.h>
    //_CrtSetReportMode(_CRT_WARN, _CRTDBG_MODE_DEBUG);
    //_CrtDumpMemoryLeaks();
}