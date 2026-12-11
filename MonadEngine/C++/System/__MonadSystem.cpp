// ##########################################################################
// ### Copyright © Wlodzimierz O. Kubera. Licensed under the MIT License. ###
// ##########################################################################

// Me
#include "stdafx.h"
#include "__MonadSystem.h"

namespace Monad::System
{
    /// <summary>
    /// Lightweight RAII wrapper for Windows HANDLE.
    /// Automatically closes the handle when leaving scope.
    /// </summary>
    SmartHandleGeneric::SmartHandleGeneric(
        HANDLE handle) noexcept : m_handle(handle)
    {}

    SmartHandleGeneric::SmartHandleGeneric(SmartHandleGeneric&& Source) noexcept : m_handle(Source.m_handle)
    {
        Source.m_handle = nullptr;
    }

    SmartHandleGeneric& SmartHandleGeneric::operator=(SmartHandleGeneric&& Source) noexcept
    {
        if (this != &Source)
        {
            m_handle = Source.m_handle;
            Source.m_handle = nullptr;
        }
        return *this;
    }

    SmartHandleGeneric::operator HANDLE const() const noexcept
    {
        return m_handle;
    }

    SmartHandleGeneric::operator bool() const noexcept
    {
        return nullptr != m_handle;
    }

    HANDLE SmartHandleGeneric::Detach() noexcept
    {
        auto handle = m_handle;
        m_handle = nullptr;
        return handle;
    }

    SmartHandle::~SmartHandle()
    {
        Close();
    }

    void SmartHandle::Close() noexcept
    {
        if (operator bool())
            if (FALSE == CloseHandle(m_handle))
                OutputDebugStringW(
                    L"CloseHandle() failed");
    }

} // namespace Monad::System