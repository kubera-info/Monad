// ##########################################################################
// ### Copyright © Wlodzimierz O. Kubera. Licensed under the MIT License. ###
// ##########################################################################

#pragma once

// Platform
#include <bcrypt.h>
#include <Windows.h>

// STD
#include <array>
#include <atomic>

namespace Monad
{
    namespace Safety
    {
        constexpr size_t g_keySizeBytes = 32;
        using ArrayKey256Bits = std::array<uint8_t, g_keySizeBytes>;

        namespace SafetyCore
        {
            struct SafetyManager
            {
            protected:
                SafetyManager(
                    wchar_t const* algorithm,
                    DWORD flags,
                    LPCWCHAR length);
                ~SafetyManager();
                SafetyManager() = delete;
                SafetyManager(SafetyManager const&) = delete;
                SafetyManager& operator=(SafetyManager const&) = delete;
                SafetyManager(SafetyManager&&) = delete;
                SafetyManager& operator=(SafetyManager&&) = delete;
                inline BCRYPT_ALG_HANDLE GetAlgorithmHandle(
                    wchar_t const* algorithm,
                    DWORD flags);

                BCRYPT_ALG_HANDLE const m_algorithm;

                struct SafetyProperty final
                {
                    SafetyProperty(
                        SafetyManager& algorithm,
                        wchar_t const* property);
                    SafetyProperty(
                        DWORD explicitSize = 0) noexcept;
                    PBYTE Factory() const;
                    DWORD Size() const noexcept;

                private:
                    uint32_t InitSafetyProperty(
                        SafetyManager& algorithm,
                        wchar_t const* pszProperty);

                    uint32_t m_size;
                } const m_property;

                struct SafetyPropertyInstance final
                {
                    SafetyPropertyInstance(
                        SafetyProperty const& propFactory);
                    ~SafetyPropertyInstance();
                    SafetyPropertyInstance() = delete;
                    SafetyPropertyInstance(SafetyPropertyInstance const&) = delete;
                    SafetyPropertyInstance& operator=(SafetyPropertyInstance const&) = delete;
                    SafetyPropertyInstance(SafetyPropertyInstance&&) = delete;
                    SafetyPropertyInstance& operator=(SafetyPropertyInstance&&) = delete;
                    PBYTE Data() const noexcept;
                    uint32_t Size() const noexcept;

                private:
                    PBYTE m_byteBuffer;
                };
            };
        } // namespace SafetyCore
    } // namespace Safety
    namespace Files
    {
        struct VectorBytesArchive;
    }
} // namespace Monad