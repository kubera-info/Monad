// ##########################################################################
// ### Copyright © Wlodzimierz O. Kubera. Licensed under the MIT License. ###
// ##########################################################################

#pragma once

// Platform
#include <Windows.h>

// STD
#include <filesystem>

namespace Monad::System
{
    /// <summary>
    /// Name of the Windows NT native system library.
    /// </summary>
    constexpr wchar_t const
        *g_Ntdll = L"Ntdll.dll",
        *g_Kernel32 = L"kernel32.dll";

    /// <summary>
    /// Base class for loading and accessing dynamic libraries (DLLs).
    /// Provides a thin wrapper over LoadLibrary / GetProcAddress.
    /// </summary>
    struct LibraryGeneric
    {
    protected:
        /// <summary>
        /// Loads a dynamic library from a given directory.
        /// </summary>
        /// <param name="folder">
        /// Directory containing the DLL.
        /// </param>
        /// <param name="fileName">
        /// Name of the DLL file.
        /// </param>
        /// <param name="release">
        /// Release on a dtor, only if a reference was obtained via LoadLibraryEx().
        /// </param>
        inline LibraryGeneric(
            std::filesystem::path const& folder,
            wchar_t const* fileName,
            bool const release = true);

        /// <summary>
        /// Frees the loaded library.
        /// </summary>
        ~LibraryGeneric();

        LibraryGeneric() = delete;
        LibraryGeneric(LibraryGeneric const&) = delete;
        LibraryGeneric& operator=(LibraryGeneric const&) = delete;
        LibraryGeneric(LibraryGeneric&&) = delete;
        LibraryGeneric& operator=(LibraryGeneric&&) = delete;

        /// <summary>
        /// Retrieves the address of an exported function from the loaded module.
        /// </summary>
        /// <param name="procedureName">
        /// Name of the exported symbol (ANSI string).
        /// </param>
        /// <returns>
        /// Pointer to the requested function.
        /// The result must be cast to the appropriate function signature.
        /// </returns>
        FARPROC WINAPI GetProcAddress(
            char const* procedureName) const noexcept;

    private:
        /// <summary>
        /// Handle to the loaded module.
        /// </summary>
        HMODULE const c_lib;
        bool const c_release;
    };

    /// <summary>
    /// Loads a DLL from the system directory.
    /// </summary>
    struct SystemLibrary : LibraryGeneric
    {
        /// <summary>
        /// Constructs a system library loader.
        /// </summary>
        /// <param name="fileName">
        /// Name of the system DLL (without path).
        /// </param>
        SystemLibrary(
            wchar_t const* fileName,
            bool const release = true);
    };

    /// <summary>
    /// Loads a DLL from the application's binary directory.
    /// </summary>
    struct LocalLibrary : LibraryGeneric
    {
        /// <summary>
        /// Constructs a loader for a local (application) DLL.
        /// </summary>
        /// <param name="fileName">
        /// Name of the DLL located in the application directory.
        /// </param>
        LocalLibrary(
            wchar_t const* fileName);
    };
} // namespace Monad::System