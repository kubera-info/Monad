// ##########################################################################
// ### Copyright © Wlodzimierz O. Kubera. Licensed under the MIT License. ###
// ##########################################################################

// Me
#include "stdafx.h"
#include "Shader0.h"

// STD
#include <ranges>

// Monad
#include "Repository/Repo.h"
#include "Core/DXSample.h"

using namespace DirectX;

namespace Monad
{
    using namespace Kernel;

    namespace Renderer
    {
        HDRGeneric* g_dataHDRGeneric = nullptr;

        HDRGeneric::HDRGeneric(
            ConstantBufferName const& counter,
            BUFFER_TYPE const& cbType) noexcept : CB::HDRInstance(counter,
                                                                  cbType),
                                                  c_me(
                                                      this,
                                                      g_dataHDRGeneric)
        {}

        DirectX::XMFLOAT4X4* g_dataMorphingMatrix = nullptr;

        MorphingMatrix::MorphingMatrix() noexcept : c_me(
                                                        this,
                                                        g_dataMorphingMatrix)
        {
            XMStoreFloat4x4(
                this,
                XMMatrixIdentity());
        }

        LightPosGeneric* g_dataLightPosMatrixGeneric = nullptr;

        LightPosGeneric::LightPosGeneric(
            ConstantBufferName const& counter,
            DirectX::XMFLOAT4 lightPosition) noexcept : CB::LightPosInstance(counter,
                                                                             lightPosition),
                                                        c_me(
                                                            this,
                                                            g_dataLightPosMatrixGeneric)
        {}

        STAGE_MODES g_stageOfRendering;
        uint32_t g_texDepthHeight = 1024, g_texDepthWidth = 2048;

        ShaderGeneric::ShaderGeneric(
            TechniqueName const& technique,
            Mesh mesh) : m_mesh{mesh},
                         m_shaderConfig{
                             std::ranges::to<MapShaders>(
                                 std::views::transform(
                                     g_dxSample->m_techniques.find(technique)->second,
                                     [](auto const& art)
                                     {
                                         return std::make_pair(art.first, g_dxSample->m_fxCollection.GetPipeline(art.second));
                                     }))}
        {
            if (g_dxSample->m_shadows)
                if (auto itConfig = m_shaderConfig.find(STAGE_MODE_WORLD);
                    itConfig != m_shaderConfig.cend())
                    itConfig->second.m_textures.emplace(
                        T0_SHADOW_MAP,
                        g_dxSample->m_shadows->GetDsTexture());
#if defined _DEBUG
            auto const& thisTechnique = g_dxSample->m_techniques.find(technique);
            THROW_EXC_ONEND(
                g_dxSample->m_techniques,
                thisTechnique,
                L"Technique");
#endif
        }

        void ShaderGeneric::OnFrameRender(XMFLOAT4X4 const& modelSpaceMatrix)
        {
            switch (g_stageOfRendering)
            {
                using enum STAGE_MODES;
            case STAGE_MODE_ALPHA_BLENDING:
            case STAGE_MODE_WORLD:
                if (!m_shaderConfig.contains(STAGE_MODE_WORLD) && !m_shaderConfig.contains(STAGE_MODE_ALPHA_BLENDING))
                    return;
                if ((STAGE_MODE_ALPHA_BLENDING == g_stageOfRendering) != m_shaderConfig.at(STAGE_MODE_WORLD).m_config->m_alphaBlending)
                    return;
                m_shaderConfig.at(STAGE_MODE_WORLD).SetMe();
                OnComputePerWorldFrame(modelSpaceMatrix);
                g_dataHDRGeneric->SetMe(m_shaderConfig.at(STAGE_MODE_WORLD).m_config);
                break;
#if MONAD_SHADOW
            case STAGE_MODE_SHADOW:
                if (!m_shaderConfig.contains(STAGE_MODE_SHADOW))
                    return;
                m_shaderConfig.at(STAGE_MODE_SHADOW).SetMe();
                OnComputePerShadowFrame(modelSpaceMatrix);
                break;
#endif
            case STAGE_MODE_CUSTOM:
                if (!m_shaderConfig.contains(STAGE_MODE_CUSTOM))
                    return;
                m_shaderConfig.at(STAGE_MODE_CUSTOM).SetMe();
                OnComputePerSystemFrame(modelSpaceMatrix);
                break;
            }
            m_mesh.Render();
        }

        void ShaderGeneric::OnComputePerShadowFrame(
            XMFLOAT4X4 const&)
        {}

        void ShaderGeneric::OnComputePerWorldFrame(
            XMFLOAT4X4 const&)
        {}

        void ShaderGeneric::OnComputePerSystemFrame(
            DirectX::XMFLOAT4X4 const&)
        {}

        ShaderGeneric::OneConfig& ShaderGeneric::GetCurrentConfig() noexcept
        {
#if defined MONAD_SHADOW
            using enum STAGE_MODES;
            switch (g_stageOfRendering)
            {
            case STAGE_MODE_SHADOW:
                return m_shaderConfig.at(STAGE_MODE_SHADOW);
            case STAGE_MODE_CUSTOM:
                return m_shaderConfig.at(STAGE_MODE_CUSTOM);
            default:
                return m_shaderConfig.at(STAGE_MODE_WORLD);
            }
#else
            return m_shaderConfig.at(STAGE_MODE_WORLD);
#endif
        }

        ShaderGeneric::OneConfig const& ShaderGeneric::GetCurrentConfig() const noexcept
        {
#if defined MONAD_SHADOW
            using enum STAGE_MODES;
            switch (g_stageOfRendering)
            {
            case STAGE_MODE_SHADOW:
                return m_shaderConfig.at(STAGE_MODE_SHADOW);
            case STAGE_MODE_CUSTOM:
                return m_shaderConfig.at(STAGE_MODE_CUSTOM);
            default:
                return m_shaderConfig.at(STAGE_MODE_WORLD);
            }
#else
            return m_shaderConfig.at(STAGE_MODE_WORLD);
#endif
        }
    } // namespace Renderer
} // namespace Monad