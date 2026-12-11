// ##########################################################################
// ### Copyright © Wlodzimierz O. Kubera. Licensed under the MIT License. ###
// ##########################################################################

// Me
#include "stdafx.h"
#include "Timestamp.h"

// STD
#include <iostream>

using namespace std;
namespace fs = std::filesystem;

namespace Monad::Files
{
    namespace
    {
        FILETIME GetCurrentFTime(
            SYSTEMTIME const& st) noexcept
        {
            FILETIME ft;
            SystemTimeToFileTime(&st, &ft);

            return ft;
        }

        BOOL SetFileTime(
            HANDLE file,
            SYSTEMTIME const& st) noexcept
        {
            FILETIME const ft(GetCurrentFTime(st));

            return SetFileTime(file, // sets last-Write time for file
                               &ft, &ft, &ft);
        }
    } // namespace

    void SetFileTime(
        fs::path const& fileName,
        SYSTEMTIME const& st)
    {
        FILETIME ft;
        CREATEFILE2_EXTENDED_PARAMETERS
        par_c = {
            sizeof(CREATEFILE2_EXTENDED_PARAMETERS),
            FILE_ATTRIBUTE_NORMAL,
            FILE_FLAG_BACKUP_SEMANTICS};

        SystemTimeToFileTime(&st, &ft);
        if (HANDLE const file = CreateFile2(fileName.c_str(),
                                            GENERIC_WRITE,
                                            FILE_SHARE_READ,
                                            OPEN_EXISTING,
                                            &par_c);
            INVALID_HANDLE_VALUE != file)
        {
            if (FALSE == SetFileTime(file, // sets last-Write time for file
                                     &ft, &ft, &ft))
            {
                THROW_EXC_GETLASTERROR(Monad::Exceptions::IOError, L"SetFileTime");
            }
        }
        else
            THROW_EXC_GETLASTERROR(Monad::Exceptions::IOError, L"CreateFile2");
    }
} // namespace Monad::Files