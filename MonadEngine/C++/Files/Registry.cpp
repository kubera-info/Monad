// ##########################################################################
// ### Copyright © Wlodzimierz O. Kubera. Licensed under the MIT License. ###
// ##########################################################################

// Me
#include "stdafx.h"
#include "Registry.h"

// STD
#include <stdexcept>

using namespace std;

namespace Monad::Files
{
    namespace
    {
        constexpr bool DWORDToBool(DWORD dword) noexcept
        {
            return !!dword;
        }

        inline HKEY const InternalRegCreateKeyEx(
            DWORD const options,
            wchar_t const* subKey)
        {
            HKEY retSubKey;
            if (ERROR_SUCCESS != RegCreateKeyEx(
                                     HKEY_CURRENT_USER,
                                     subKey,
                                     0,
                                     NULL,
                                     0,
                                     options,
                                     NULL,
                                     &retSubKey,
                                     NULL))
                throw runtime_error("Reg Create Key Ex");
            return retSubKey;
        }

        LSTATUS InternalRegQueryValueEx(
            HKEY subKey,
            LPCWSTR name,
            LPBYTE data,
            LPDWORD size) noexcept
        {
            return RegQueryValueEx(
                subKey,
                name,
                nullptr,
                nullptr,
                data,
                size);
        }

        void InternalRegSetValueEx(
            HKEY subKey,
            LPCWSTR name,
            DWORD type,
            BYTE const* data,
            DWORD size)
        {
            if (ERROR_SUCCESS != RegSetValueEx(
                                     subKey,
                                     name,
                                     0,
                                     type,
                                     data,
                                     size))
                throw runtime_error("Reg Set Value Ex");
        }
    } // namespace

#pragma region Accessors
    void Registry::SetString(
        wchar_t const* name,
        wstring const& value)
    {
        InternalRegSetValueEx(
            m_subKey,
            name,
            REG_SZ,
            reinterpret_cast<uint8_t const*>(value.c_str()),
            static_cast<DWORD>((value.length() + 1) * sizeof(wchar_t)));
    }

    wstring Registry::GetString(
        wchar_t const* name) const
    {
        if (DWORD dwLength; ERROR_SUCCESS == InternalRegQueryValueEx(
                                                 m_subKey,
                                                 name,
                                                 nullptr,
                                                 &dwLength))
        {
            wstring registryStringValue(dwLength / sizeof(wchar_t) - 1, L'\0');
            if (ERROR_SUCCESS != InternalRegQueryValueEx(
                                     m_subKey,
                                     name,
                                     reinterpret_cast<uint8_t*>(registryStringValue.data()),
                                     &dwLength))
                throw runtime_error("Reg Query Value Ex");
            return registryStringValue;
        }
        return L"";
    }

    void Registry::SetDWORD(
        wchar_t const* name,
        DWORD value)
    {
        /*return ERROR_SUCCESS ==*/InternalRegSetValueEx(
            m_subKey,
            name,
            REG_DWORD,
            reinterpret_cast<uint8_t const*>(&value),
            static_cast<DWORD>(sizeof(DWORD)));
    }

    DWORD Registry::GetDWORD(
        wchar_t const* name,
        DWORD const defaultValue) const noexcept
    {
        if (DWORD dwLength = sizeof DWORD, dwValue = 0; ERROR_SUCCESS !=
                                                        InternalRegQueryValueEx(
                                                            m_subKey,
                                                            name,
                                                            reinterpret_cast<uint8_t*>(&dwValue),
                                                            &dwLength))
            return defaultValue;
        else
            return dwValue;
    }

    void Registry::SetBool(
        wchar_t const* name,
        bool value)
    {
        SetDWORD(
            name,
            value);
    }

    bool Registry::GetBool(
        wchar_t const* name,
        bool const defaultValue) const noexcept
    {
        return DWORDToBool(
            GetDWORD(
                name,
                defaultValue));
    }
#pragma endregion

#pragma region Ctors Dtors
    Registry::Registry(
        DWORD const options,
        wchar_t const* subKey) : m_subKey{
                                     InternalRegCreateKeyEx(
                                         options,
                                         subKey)}
    {}

    Registry::Registry(
        DWORD const options,
        wstring const& subKey) : Registry(options,
                                          subKey.c_str())
    {}

    Registry::~Registry()
    {
        RegCloseKey(m_subKey);
    }
#pragma endregion
} // namespace Monad::Files