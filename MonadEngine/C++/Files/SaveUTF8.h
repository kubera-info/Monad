// ##########################################################################
// ### Copyright © Wlodzimierz O. Kubera. Licensed under the MIT License. ###
// ##########################################################################

#pragma once

// Platform
#include <Windows.h>

// STD
#include <filesystem>
#include <string>

// Monad
#include "Op.h"

namespace Monad::Files
{
    /// <summary>
    /// Save a UTF8 text to a clear file.
    /// This subroutine uses DACL
    /// </summary>
    /// <param name="path">Output file path</param>
    /// <param name="utf8Buffer">UTF8 string</param>
    /// <returns>File handle</returns>
    HANDLE SaveStringAsWithDACL(
        std::filesystem::path const& path,
        std::string const& utf8Buffer);

    /// <summary>
    /// Save a UTF8 text to a clear file.
    /// </summary>
    /// <param name="path">Output file path</param>
    /// <param name="utf8Buffer">UTF8 string</param>
    /// <returns>File handle</returns>
    template <typename V>
    void SaveStringAs(
        std::filesystem::path const& path,
        V const& buffer)
    {
        Files::SmartHandleFile{
            path,
            GENERIC_READ | GENERIC_WRITE,
            0,
            NULL,
            CREATE_ALWAYS,
            0}
            .Write(buffer);
    }
} // namespace Monad::Files
