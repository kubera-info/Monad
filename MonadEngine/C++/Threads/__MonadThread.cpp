// ##########################################################################
// ### Copyright © Wlodzimierz O. Kubera. Licensed under the MIT License. ###
// ##########################################################################

// Me
#include "stdafx.h"
#include "__MonadThread.h"

// Monad
#include "Exceptions/Exceptions.h"

using namespace std;

namespace Monad::Threads
{
    namespace
    {
        wstring const UNNAMED_THREAD = L"Unnamed Thread";
    }
    wstring GetThreadName()
    {
        LPWSTR threadNameBuffer = nullptr;
        if (SUCCEEDED(GetThreadDescription(
                GetCurrentThread(),
                &threadNameBuffer)))
        {
            wstring threadName = threadNameBuffer;
            LocalFree(threadNameBuffer);
            return threadName.empty() ? UNNAMED_THREAD : threadName;
        }
        else
            return UNNAMED_THREAD;
    }
} // namespace Monad::Threads