// ##########################################################################
// ### Copyright © Wlodzimierz O. Kubera. Licensed under the MIT License. ###
// ##########################################################################

#pragma once

// Platform
#include <Windows.h>
#include <mmsystem.h>

// Monad
#include "Safety/SafetyManager.h"

namespace Monad::Files
{
    /// <summary>
    /// A vector capable of compressing and decompressing data.
    /// </summary>
    struct VectorBytesArchive final : Kernel::VectorBytes
    {
        using VectorBytes::VectorBytes;

        /// <summary>
        /// Header of an asset file (not encrypted).
        /// </summary>
        /// <param name="X">Meta-bits configuration describing storage properties.</param>
        /// <returns>Final FOURCC value</returns>
        static consteval DWORD MND_MAKE_FOURCC(uint8_t const X) noexcept { return MAKEFOURCC('M', 'N', 'D', '0' | X); }

        struct FileMeta
        {
            FOURCC m_type = 0;
            Safety::ArrayKey256Bits m_checksum{};
            uint32_t m_sizeOfArchive = 0, m_sizeOfSource = 0;
        };

        inline FileMeta& GetHeader() noexcept
        {
            return *reinterpret_cast<FileMeta*>(data());
        }
        inline FileMeta const& GetHeader() const noexcept
        {
            return *reinterpret_cast<FileMeta const*>(data());
        }
        bool Hash(
            Safety::SafetyState& cipher, std::filesystem::path const& key);
        void Decompress(
            Kernel::VectorBytes& outputBuffer) const;
        void DecompressAndClear(
            Kernel::VectorBytes& outputBuffer);
        template <typename V>
        inline VectorBytesArchive(
            V const& inputBuffer,
            Safety::SafetyState& cipher,
            std::filesystem::path const& key)
        {
            Initialize(
                reinterpret_cast<uint8_t const*>(inputBuffer.data()),
                inputBuffer.size() * sizeof V::value_type,
                cipher,
                key);
        }
        inline bool IsFlag(
            uint8_t const flag) const noexcept;
        static inline bool IsCompressed(
            std::filesystem::path const& key) noexcept;
        bool IsCompressed() const noexcept;
        constexpr static inline FOURCC Flag(
            uint8_t ch3) noexcept
        {
            return (static_cast<FOURCC>(static_cast<uint8_t>(ch3) << 24));
        }
        void ValidateBufferIn();
        void ValidateBufferOut(
            Safety::SafetyState& cipher,
            std::filesystem::path const& key);

    private:
        void Initialize(
            uint8_t const* buffer,
            size_t bufferSize,
            Safety::SafetyState& cipher,
            std::filesystem::path const& key);
        inline void ResizeWithPadding(
            size_t newSize);
        inline void Resize(
            size_t newSize);
        inline void CalcMyHash(
            Safety::SafetyState& cipher,
            std::filesystem::path const& key);
        inline void DecompressLZMA(
            Kernel::VectorBytes& outputBuffer) const;
        uint8_t const* Data() const noexcept;
        uint8_t* Data() noexcept;

        Safety::ArrayKey256Bits CalcHash(
            Safety::SafetyState& cipher,
            std::filesystem::path const& key);
    };
} // namespace Monad::Files
