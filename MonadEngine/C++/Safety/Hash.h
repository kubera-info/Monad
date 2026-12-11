// ##########################################################################
// ### Copyright © Wlodzimierz O. Kubera. Licensed under the MIT License. ###
// ##########################################################################

#pragma once

// STD
#include <filesystem>
#include <variant>

// Monad
#include "Kernel/BytesVector.h"
#include "__MonadSafety.h"

//
// The hashing API for assotiative conteiners and encryption's salts
//

namespace Monad::Safety
{
    using PtrString = std::string const*;
    using PtrWString = std::wstring const*;
    using PtrSpanBytes = Kernel::SpanBytes const*;
    using PtrPath = std::filesystem::path const*;
    using InitializerListArgHash = std::initializer_list<std::variant<PtrString, PtrWString, PtrSpanBytes, PtrPath>>;

    namespace SafetyCore
    {
        /// <summary>
        /// A SHA256 hash algorithm + data container
        /// </summary>
        struct SHA256Manager final : SafetyManager
        {
            SHA256Manager();
            SHA256Manager(SHA256Manager const&) = delete;
            SHA256Manager& operator=(SHA256Manager const&) = delete;
            SHA256Manager(SHA256Manager&&) = delete;
            SHA256Manager& operator=(SHA256Manager&&) = delete;
            /// <summary>
            /// Computes a SHA256 hash
            /// </summary>
            /// <param name="buffers">Containter of a binary buffer</param>
            /// <returns>SHA256 hash</returns>
            ArrayKey256Bits HashSource(
                InitializerListArgHash buffers);
        };
    } // namespace SafetyCore
} // namespace Monad::Safety