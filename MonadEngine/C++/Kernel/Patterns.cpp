// ##########################################################################
// ### Copyright © Wlodzimierz O. Kubera. Licensed under the MIT License. ###
// ##########################################################################

// Me
#include "stdafx.h"
#include "Patterns.h"

namespace Monad::Kernel
{
    uint32_t GetOptimalMapSize(
        VectorResPair const& resolutions,
        uint32_t const dimensionSize,
        uint32_t const defaultSize) noexcept
    {
        if (auto const optimalValue = std::ranges::find_if(resolutions,
                                                           [=](auto const& searchedSize) noexcept
                                                           { return searchedSize.first <= dimensionSize; });
            resolutions.cend() != optimalValue)
            return optimalValue->second;

        return defaultSize;
    }
} // namespace Monad::Kernel