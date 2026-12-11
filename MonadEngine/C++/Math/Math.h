// ##########################################################################
// ### Copyright © 2016–2026 by Wlodzimierz O. Kubera. All rights reserved. ###
// ##########################################################################

#pragma once

// Platform
#include <DirectXMath.h>

// STD
#include <optional>
#include <vector>

namespace Monad::Math
{
    /// <summary>
    /// Represents an ellipse or arc discretized into line segments.
    /// </summary>
    struct Ellipse final
    {
        /// <summary>
        /// Constructs an ellipse or arc.
        /// </summary>
        /// <param name="sidesCount">Number of segments used to approximate the ellipse.</param>
        /// <param name="radiusX">Radius along the X axis.</param>
        /// <param name="radiusY">
        /// Optional radius along the Y axis.
        /// If not provided, <paramref name="radiusX"/> is used.
        /// </param>
        /// <param name="angle">Arc angle in radians.</param>
        /// <param name="start">Starting angle in radians.</param>
        Ellipse(
            uint32_t const sidesCount,
            float const radiusX = 1.0f,
            std::optional<float const> const radiusY = std::nullopt,
            float const angle = DirectX::XM_2PI,
            float const start = 0.0f);

        /// <summary>
        /// Returns the vertex at the given index.
        /// </summary>
        DirectX::XMFLOAT2 const& operator[](
            size_t n) const noexcept;

        /// <summary>
        /// Returns the number of segments used by the ellipse.
        /// </summary>
        size_t const GetSidesCount() const noexcept;

        /// <summary>
        /// Horizontal and vertical radii.
        /// </summary>
        float const c_radiusX, c_radiusY;

    private:
        /// <summary>
        /// Computes a single point on the ellipse for the given phase.
        /// </summary>
        /// <param name="phase">Current angle in radians.</param>
        void operator+=(
            float const phase);

        /// <summary>
        /// Precomputed vertex list.
        /// </summary>
        std::vector<DirectX::XMFLOAT2> m_points;
    };
} // namespace Monad::Math
