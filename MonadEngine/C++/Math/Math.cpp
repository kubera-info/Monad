// ##########################################################################
// ### Copyright © Wlodzimierz O. Kubera. Licensed under the MIT License. ###
// ##########################################################################

// Me
#include "stdafx.h"
#include "Math.h"

using namespace DirectX;

namespace Monad::Math
{
    Ellipse::Ellipse(
        uint32_t const sidesCount,
        float const radiusX,
        std::optional<float const> const radiusY,
        float const angle,
        float const start) : c_radiusX(radiusX),
                             c_radiusY(
                                 radiusY.has_value()
                                     ? *radiusY
                                     : radiusX)
    {
        m_points.reserve(sidesCount + 1); // +1 for the last point
        float phase = start;
        float const step = angle / sidesCount;
        for (uint32_t ind = 0; ind < sidesCount; ++ind)
        {
            *this += phase;
            phase += step;
        }
        if (XM_2PI == angle && 0.0f == start && !m_points.empty())
            m_points.push_back(operator[](0));
        else
            *this += phase;
    }

    XMFLOAT2 const& Ellipse::operator[](
        size_t n) const noexcept
    {
#if defined _DEBUG
        return m_points.at(n);
#else
        return m_points[n];
#endif
    }

    size_t const Ellipse::GetSidesCount() const noexcept
    {
        return static_cast<uint32_t>(m_points.size()) - 1;
    }

    void Ellipse::operator+=(
        float const phase)
    {
        float sinVal, cosVal;
        XMScalarSinCosEst(
            &sinVal,
            &cosVal,
            phase);
        m_points.emplace_back(
            cosVal * c_radiusX,
            -sinVal * c_radiusY);
    }
} // namespace Monad::Math