//#include "EffectManager.h"
//#include "Core.h"
//
//DOGE_NAMESPACE_BEGIN
//
//ComPtr<ID2D1Effect> EffectManager::GetColorMatrixEffect(Color color)
//{
//    ComPtr<ID2D1Effect> colorMatrixEffect;
//    ComPtr<ID2D1DeviceContext> deviceContext = static_cast<DG::D2DRenderer*>(DG::Core::GetInstance().mainRenderer.get())->GetDeviceContext();
//
//    deviceContext->CreateEffect(CLSID_D2D1ColorMatrix, &colorMatrixEffect);
//    D2D1_MATRIX_5X4_F matrix = D2D1::Matrix5x4F(
//        color.r, 0, 0, 0,
//        0, color.g, 0, 0,
//        0, 0, color.b, 0,
//        0, 0, 0, color.a,
//        0, 0, 0, 0
//    );
//    colorMatrixEffect->SetValue(D2D1_COLORMATRIX_PROP_COLOR_MATRIX, matrix); // 색조 매트릭스 적용
//    colorMatrixEffect->SetValue(D2D1_COLORMATRIX_PROP_CLAMP_OUTPUT, TRUE); // 0 ~ 1 클램핑
//
//    return colorMatrixEffect;
//}
//
//DOGE_NAMESPACE_END