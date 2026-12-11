// ##########################################################################
// ### Copyright © Wlodzimierz O. Kubera. Licensed under the MIT License. ###
// ##########################################################################

#pragma once

// Monad
#include "ShaderMatrix.h"
#include "ConstantBuffers.h"

namespace Monad::Renderer
{
    /// <summary>
    /// Base class for metallic-surface shaders.
    /// Provides shared functionality for shaders rendering metallic materials.

    /// </summary>
    struct ShaderMetallicGeneric : Shader
    {
        using Shader::Shader;
        ShaderMetallicGeneric(
            TechniqueName const& technique,
            Mesh mesh,
            CB::PipeColor const& metallic,
            DirectX::XMFLOAT4 const& dialogFrame);

        ShaderMetallicGeneric(
            TechniqueName const& technique,
            Mesh mesh);

        ShaderMetallicGeneric(
            TechniqueName const& technique,
            Mesh mesh,
            CB::PipeColor const& metallic);

    protected:
        CB::PipeColorInstance m_cBufferMetallic;
    };

    /// <summary>
    /// A shader for metallic surface (cursors)
    /// </summary>
    struct ShaderMetallic2 : ShaderMetallicGeneric
    {
        using ShaderMetallicGeneric::ShaderMetallicGeneric;

    protected:
        void OnComputePerWorldFrame(
            DirectX::XMFLOAT4X4 const& modelSpaceMatrix) override;
    };

    /// <summary>
    /// A shader for metallic surface (Dialog's borders and horizontal rule)
    /// </summary>
    struct ShaderMetallic : ShaderMetallic2
    {
        using ShaderMetallic2::ShaderMetallic2;

    private:
        void OnComputePerShadowFrame(
            DirectX::XMFLOAT4X4 const& modelSpaceMatrix) final;
    };
} // namespace Monad::Renderer