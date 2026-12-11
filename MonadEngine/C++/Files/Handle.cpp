// ##########################################################################
// ### Copyright © Wlodzimierz O. Kubera. Licensed under the MIT License. ###
// ##########################################################################

// Me
#include "stdafx.h"
#include "Handle.h"

// Monad
#include "Exceptions/Exceptions.h"
#include "System/__MonadSystem.h"

namespace fs = std::filesystem;
using namespace std;

namespace Monad::Files
{
    namespace
    {
        inline bool IsDirectory(WIN32_FIND_DATA const& findFileData) noexcept
        {
            return findFileData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY;
        }

        inline bool IsSpecialDirectory(wchar_t const* cFileName) noexcept
        {
            constexpr wstring_view oneDot = L".", twoDots = L"..";
            return oneDot == cFileName || twoDots == cFileName;
        }
    } // namespace
#pragma region FileHandle
    FileHandle::FileHandle(
        Kernel::VectorPath const& searchFolders) : m_searchFolders{searchFolders}
    {}

    FileHandle::FileHandle(
        Kernel::VectorPath&& searchFolders) noexcept : m_searchFolders{move(searchFolders)}
    {}

    void FileHandle::Run()
    {
        WIN32_FIND_DATA findFileData{};
        for (auto const& folder : m_searchFolders)
        {
            struct SmartHandleIterator final : System::SmartHandleGeneric
            {
                inline SmartHandleIterator(
                    HANDLE const findFile) noexcept : SmartHandleGeneric{findFile}
                {}
                SmartHandleIterator() = delete;
                SmartHandleIterator(SmartHandleIterator const&) = delete;
                SmartHandleIterator(SmartHandleIterator&&) = delete;
                inline ~SmartHandleIterator()
                {
                    Close();
                }

                void Close() noexcept final
                {
                    if (INVALID_HANDLE_VALUE != m_handle)
                        FindClose(m_handle);
                }
            } handle{FindFirstFile(
                folder.c_str(),
                &findFileData)};

            if (INVALID_HANDLE_VALUE != handle)
                do
                    if (IsDirectory(findFileData))
                    {
                        if (!IsSpecialDirectory(findFileData.cFileName))
                            OnFindDirectory(folder.parent_path(), findFileData);
                    }
                    else
                        OnFindFile(folder.parent_path(), findFileData);
                while (FindNextFile(
                           handle,
                           &findFileData) != FALSE);

            auto const dwError = GetLastError();
            switch (dwError)
            {
            [[unlikely]]
            case ERROR_NO_MORE_FILES:
                OnNoMoreFiles(folder);
                break;
            [[unlikely]]
            case ERROR_FILE_NOT_FOUND:
                OnNoFilesFound(folder);
                break;
            [[likely]]
            default:
                OnFindError(folder);
            }
        }
    }

    void FileHandle::OnNoFilesFound(
        [[maybe_unused]] fs::path const& selectedFolder)
    {
    }

    void FileHandle::OnNoMoreFiles(
        [[maybe_unused]] fs::path const& selectedFolder)
    {
    }

    void FileHandle::OnFindError(
        fs::path const& selectedFolder)
    {
        THROW_EXC_GETLASTERROR(Exceptions::IOError, L"Cannot Find Files: " + selectedFolder.wstring());
    }
#pragma endregion
} // namespace Monad::Files
