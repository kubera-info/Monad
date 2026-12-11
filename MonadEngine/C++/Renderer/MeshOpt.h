// ##########################################################################
// ### Copyright © Wlodzimierz O. Kubera. Licensed under the MIT License. ###
// ##########################################################################

#pragma once

// Platform
#include <DirectXMath.h>
#include <meshoptimizer.h>

// Monad
#include "Kernel/BytesVector.h"

namespace Monad::Renderer
{
    template <typename I>
    struct OptimizedMesh
    {
        Kernel::VectorNoCtor<I> m_indices;
        Kernel::VectorBlock m_vertices;
    };

    OptimizedMesh<uint16_t> OptimizeMesh(
        Kernel::SpanIndices16 const& sourceIndices,
        Kernel::SpanBlock const& sourceVertices,
        bool const omitPosition3 = false);

    OptimizedMesh<uint32_t> OptimizeMesh(
        Kernel::SpanIndices32 const& sourceIndices,
        Kernel::SpanBlock const& sourceVertices,
        bool const omitPosition3 = false);
} // namespace Monad::Renderer