// ##########################################################################
// ### Copyright © Wlodzimierz O. Kubera. Licensed under the MIT License. ###
// ##########################################################################

// Me
#include "stdafx.h"
#include "Console.h"

// Platform
#include <Windows.h>

namespace Monad::System
{
    void MndOutputDebugString([[maybe_unused]] wchar_t const* text) noexcept
    {
        OutputDebugStringW(L"Monad(a) Engine: ");
        OutputDebugStringW(text);
        OutputDebugStringW(L"\n");
    }
} // namespace Monad::System