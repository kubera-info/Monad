// ##########################################################################
// ### Copyright © Wlodzimierz O. Kubera. Licensed under the MIT License. ###
// ##########################################################################

// Me
#include "stdafx.h"
#include "Metallic.h"

// Monad
#include "Kernel/Format.h"

using namespace DirectX;
using namespace std;

namespace Monad::Renderer
{
    ShaderMetallicGeneric::ShaderMetallicGeneric(
        TechniqueName const& technique,
        Mesh mesh,
        CB::PipeColor const& metallic,
        XMFLOAT4 const& dialogFrame) : Shader{
                                           technique,
                                           mesh},
                                       m_cBufferMetallic{
                                           "pipe_color"_constantBuffer,
                                           {metallic.m_diffuseColor,
                                            metallic.m_color,
                                            metallic.m_fresnelColor,
                                            {dialogFrame.x,
                                             dialogFrame.y * Kernel::LANDSCAPE_RATIO,
                                             dialogFrame.z,
                                             dialogFrame.w * Kernel::LANDSCAPE_RATIO}}}
    {}

    ShaderMetallicGeneric::ShaderMetallicGeneric(
        TechniqueName const& technique,
        Mesh mesh) : Shader{
                         technique,
                         mesh},
                     m_cBufferMetallic{"pipe_color"_constantBuffer}
    {}

    ShaderMetallicGeneric::ShaderMetallicGeneric(
        TechniqueName const& technique,
        Mesh mesh,
        Renderer::CB::PipeColor const& metallic) : Shader{
                                                       technique,
                                                       mesh},
                                                   m_cBufferMetallic{"pipe_color"_constantBuffer, metallic}
    {}

    void ShaderMetallic2::OnComputePerWorldFrame(
        XMFLOAT4X4 const& modelSpaceMatrix)
    {
        Shader::OnComputePerWorldFrame(modelSpaceMatrix);

        m_cBufferMetallic.SetMe(GetCurrentConfig().m_config);
    }

    void ShaderMetallic::OnComputePerShadowFrame(
        XMFLOAT4X4 const& modelSpaceMatrix)
    {
        ShaderMetallic2::OnComputePerShadowFrame(modelSpaceMatrix);

        m_cBufferMetallic.SetMe(GetCurrentConfig().m_config);
    }
} // namespace Monad::Renderer