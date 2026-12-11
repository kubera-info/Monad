// ##########################################################################
// ### Copyright © Wlodzimierz O. Kubera. Licensed under the MIT License. ###
// ##########################################################################

#pragma once

#include <filesystem>

namespace Monad::Files
{
    void SetFileTime(std::filesystem::path const& fileName, SYSTEMTIME const& st);
}