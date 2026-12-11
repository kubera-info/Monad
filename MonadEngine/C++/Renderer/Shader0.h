// ##########################################################################
// ### Copyright © 2016–2026 by Wlodzimierz O. Kubera. All rights reserved. ###
// ##########################################################################

#pragma once

// STD
#include <flat_map>

// Monad
#include "Kernel/Templates.h"
#include "ConstantBuffers.h"
#include "First.h"
#include "Mesh.h"

using namespace std::string_literals;

namespace Monad::Renderer
{
    // =========================================================================
    // Rendering stage
    // =========================================================================

    enum STAGE_MODES : size_t
    {
        STAGE_MODE_WORLD,
        STAGE_MODE_SHADOW,
        STAGE_MODE_CUSTOM,
        STAGE_MODE_ALPHA_BLENDING
    };

    extern STAGE_MODES g_stageOfRendering;

    // =========================================================================
    // Shader base class
    // =========================================================================

    /// <summary>
    /// Base shader class.
    /// Owns a mesh and controls rendering passes.
    /// </summary>
    struct ShaderGeneric : First
    {
        /// <summary>
        /// Constructs shader from a mesh file.
        /// </summary>
        ShaderGeneric(
            TechniqueName const& technique,
            Mesh mesh);

        /// <summary>
        /// Called by renderer each frame.
        /// Dispatches correct rendering path.
        /// </summary>
        void OnFrameRender(
            DirectX::XMFLOAT4X4 const& modelSpaceMatrix) override;

        /// <summary>
        /// Shadow-pass rendering.
        /// </summary>
        virtual void OnComputePerShadowFrame(
            DirectX::XMFLOAT4X4 const& modelSpaceMatrix);

        /// <summary>
        /// World-pass rendering.
        /// </summary>
        virtual void OnComputePerWorldFrame(
            DirectX::XMFLOAT4X4 const& modelSpaceMatrix);

        virtual void OnComputePerSystemFrame(
            DirectX::XMFLOAT4X4 const& modelSpaceMatrix);

    protected:
        Mesh m_mesh;
        struct OneConfig
        {
            OneConfig(ShaderConfigGeneric* config)
                : m_config(config)
            {}
            ShaderConfigGeneric* m_config;
            ShaderConfigGeneric::FlatMapVectorTextures m_textures;
            void SetMe()
            {
                m_config->SetMe();
                m_textures.SetMe(m_config);
            }
        };
        using MapShaders = std::flat_map<size_t, OneConfig>;
        MapShaders m_shaderConfig;
        /// <summary>
        /// Returns currently active shader configuration.
        /// </summary>
        OneConfig const& GetCurrentConfig() const noexcept;
        OneConfig& GetCurrentConfig() noexcept;
    };

    // =========================================================================
    // Global constant buffers
    // =========================================================================

    /// <summary>
    /// Global HDR constant buffer.
    /// </summary>
    struct HDRGeneric final : CB::HDRInstance
    {
        HDRGeneric(
            ConstantBufferName const& counter,
            BUFFER_TYPE const& cbType) noexcept;

    private:
        Kernel::Me<HDRGeneric> const c_me;
    };

    extern HDRGeneric* g_dataHDRGeneric;

    /// <summary>
    /// Global morphing matrix used for animated transforms.
    /// </summary>
    struct MorphingMatrix final : DirectX::XMFLOAT4X4
    {
        MorphingMatrix() noexcept;

        Kernel::Me<DirectX::XMFLOAT4X4> const c_me;
    };

    extern DirectX::XMFLOAT4X4* g_dataMorphingMatrix;

    /// <summary>
    /// Global light position buffer.
    /// </summary>
    struct LightPosGeneric final : CB::LightPosInstance
    {
        LightPosGeneric(
            ConstantBufferName const& counter,
            DirectX::XMFLOAT4 lightPosition) noexcept;

    private:
        Kernel::Me<LightPosGeneric> const c_me;
    };

    extern LightPosGeneric* g_dataLightPosMatrixGeneric;
} // namespace Monad::Renderer