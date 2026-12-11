// ##########################################################################
// ### Copyright © Wlodzimierz O. Kubera. Licensed under the MIT License. ###
// ##########################################################################

#pragma once

// Monad
#include "Kernel/Templates.h"
#include "Shader0.h"
#include "Renderer/ConstantBuffers.h"

namespace Monad::Renderer
{
    struct ShaderNoLight : ShaderGeneric
    {
    protected:
        ShaderNoLight(
            TechniqueName const& technique,
            Mesh mesh);
        void OnComputePerWorldFrame(
            DirectX::XMFLOAT4X4 const& modelSpaceMatrix) override;
#if defined MONAD_SHADOW
        void OnComputePerShadowFrame(
            DirectX::XMFLOAT4X4 const& modelSpaceMatrix) override;
#endif

    protected:
        CB::ModelInstance m_cBufferModel;
#if defined MONAD_SHADOW
        CB::ShadowInstance m_cBufferShadow;
#endif
    };

    struct Shader : ShaderNoLight
    {
    protected:
        Shader(
            TechniqueName const& technique,
            Mesh mesh);
        void OnComputePerWorldFrame(
            DirectX::XMFLOAT4X4 const& modelSpaceMatrix) override;
        void Light() const noexcept;
    };
} // namespace Monad::Renderer