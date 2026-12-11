// ##########################################################################
// ### Copyright © Wlodzimierz O. Kubera. Licensed under the MIT License. ###
// ##########################################################################

#pragma once

// Platform
#include <Windows.h>

// STD
#include <string>

//
// A wrapper for the Windows Registry API.
//

#define ROOT_REG L"SOFTWARE\\"

namespace Monad::Files
{
    /// <summary>
    /// Windows Registry reader and writer, wrapping the system API.
    /// </summary>
    struct Registry
    {
    protected:
        Registry(
            DWORD const options,
            wchar_t const* subKey);
        Registry(
            DWORD const options,
            std::wstring const& subKey);
        ~Registry();

    public:
        void SetString(
            wchar_t const* name,
            std::wstring const& value);

        std::wstring GetString(
            wchar_t const* name) const;

        void SetDWORD(
            wchar_t const* name,
            DWORD value);

        DWORD GetDWORD(
            wchar_t const* name,
            DWORD const defaultValue) const noexcept;

        void SetBool(
            wchar_t const* name,
            bool value);

        bool GetBool(
            wchar_t const* name,
            bool const defaultValue) const noexcept;

    private:
        Registry() = delete;
        Registry(Registry const&) = delete;
        Registry& operator=(Registry const&) = delete;
        Registry(Registry&&) = delete;
        Registry& operator=(Registry&&) = delete;

        HKEY const m_subKey;
    };
} // namespace Monad::Files
