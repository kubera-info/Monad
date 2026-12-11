// ##########################################################################
// ### Copyright © Wlodzimierz O. Kubera. Licensed under the MIT License. ###
// ##########################################################################

// Me
#include "stdafx.h"
#include "Combine.h"

// STD
#include <ranges>

using namespace DirectX;

namespace Monad::Renderer
{
    void Combine::OnFrameRender(
        XMFLOAT4X4 const& modelSpaceMatrix)
    {
        for (auto const monad : m_renderedObjects)
            monad->OnFrameRenderInternal(modelSpaceMatrix);
    }

    void Combine::AddRenderedObject(
        First* object)
    {
        assert(nullptr != object);
        assert(!contains(object));
        m_renderedObjects.emplace_back(object);
    }

    void Combine::AddRenderedObjects(
        InitializerListMonads objects)
    {
        assert(objects.size() > 1);
#if defined _DEBUG
        // Similar to Release, but performs additional validation (assertions).
        for (auto const& object : objects)
            AddRenderedObject(object);
#else
        m_renderedObjects.append_range(objects);
#endif
    }

    bool Combine::contains(
        First const* object) const noexcept
    {
        assert(nullptr != object);
        return std::ranges::find(m_renderedObjects, object) != m_renderedObjects.cend();
    }
} // namespace Monad::Renderer
