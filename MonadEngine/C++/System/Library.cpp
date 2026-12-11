// ##########################################################################
// ### Copyright © Wlodzimierz O. Kubera. Licensed under the MIT License. ###
// ##########################################################################

// Me
#include "stdafx.h"
#include "Library.h"

// STD
#include <assert.h>

// Monad
#include "Exceptions/Exceptions.h"
#include "Files/Folder.h"

namespace fs = std::filesystem;

namespace Monad::System
{
    namespace
    {
        HMODULE const Validate(
            fs::path const& path,
            bool const release)
        {
            if (release)
            {
                HMODULE const lib = ::LoadLibraryEx(
                    path.c_str(),
                    nullptr,
                    LOAD_WITH_ALTERED_SEARCH_PATH);
                if (nullptr == lib)
                    throw std::runtime_error("LoadLibraryEx() failed");
                return lib;
            }
            else
            {
                HMODULE const lib = ::GetModuleHandle(
                    path.c_str());
                if (nullptr == lib)
                    throw std::runtime_error("GetModuleHandle() failed");
                return lib;
            }
        }
    } // namespace
#pragma region LibraryGeneric
    inline LibraryGeneric::LibraryGeneric(
        fs::path const& folder,
        wchar_t const* fileName,
        bool const release) : c_lib(Validate((folder / fileName), release)),
                              c_release(release)
    {}

    LibraryGeneric::~LibraryGeneric()
    {
        if (c_release)
            FreeLibrary(c_lib);
    }

    FARPROC WINAPI LibraryGeneric::GetProcAddress(
        char const* procedureName) const noexcept
    {
        return ::GetProcAddress(c_lib, procedureName);
    }
#pragma endregion

#pragma region SystemLibrary
    SystemLibrary::SystemLibrary(
        wchar_t const* fileName,
        bool const release) : LibraryGeneric(Files::GetFolderSystem(),
                                             fileName,
                                             release)
    {}
#pragma endregion

#pragma region LocalLibrary
    LocalLibrary::LocalLibrary(
        wchar_t const* fileName) : LibraryGeneric(Files::GetFolderBin(),
                                                  fileName,
                                                  true)
    {}
#pragma endregion
} // namespace Monad::System