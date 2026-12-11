// ##########################################################################
// ### Copyright © Wlodzimierz O. Kubera. Licensed under the MIT License. ###
// ##########################################################################

// Me
#include "stdafx.h"
#include "Matrices.h"

// STD
#include <string>

using namespace DirectX;

namespace Monad::Renderer
{
#if defined _XM_NO_INTRINSICS_
    void Dummatrixatrix(
        DirectX::XMMATRIX const& matrix) noexcept
    {
        OutputDebugStringW(L"\n");
        for (size_t row = 0; row < 4; ++row)
        {
            for (size_t col = 0; col < 4; ++col)
            {
                OutputDebugStringW(L" ");
                OutputDebugStringW(std::to_wstring(matrix(row, col)).c_str());
                OutputDebugStringW(L"f");
                if (row != 3 || col != 3)
                    OutputDebugStringW(L",");
            }
            OutputDebugStringW(L"\n");
        }
    }

    void DumpFloat4(
        DirectX::XMFLOAT4 const& vector) noexcept
    {
        OutputDebugStringW(L"\n ");
        OutputDebugStringW(std::to_wstring(vector.x).c_str());
        OutputDebugStringW(L"f, ");
        OutputDebugStringW(std::to_wstring(vector.y).c_str());
        OutputDebugStringW(L"f, ");
        OutputDebugStringW(std::to_wstring(vector.z).c_str());
        OutputDebugStringW(L"f, ");
        OutputDebugStringW(std::to_wstring(vector.w).c_str());
        OutputDebugStringW(L"f\n");
    }
#endif
} // namespace Monad::Renderer