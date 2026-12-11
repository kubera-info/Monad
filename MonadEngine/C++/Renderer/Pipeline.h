// ##########################################################################
// ### Copyright © Wlodzimierz O. Kubera. Licensed under the MIT License. ###
// ##########################################################################

#pragma once

// Platform
#define D3DX12_NO_STATE_OBJECT_HELPERS
#define D3DX12_NO_CHECK_FEATURE_SUPPORT_CLASS
#include <d3dx12.h>

// STD
#include <memory>

// Boost
#include <flat_map>

// Monad
#include "__MonadRenderer.h"
#include "Kernel/Templates.h"

namespace Monad::Renderer
{
    // =========================================================================
    // FlatMapTechnique
    // =========================================================================

    using FlatMapTechnique = std::flat_map<size_t, FXName>;
    using ParamListStates = std::initializer_list<std::pair<size_t, std::string>>;

    // =========================================================================
    // Shader Configuration
    // =========================================================================

    struct ShaderConfigGeneric
    {
        // ---------------------------------------------------------------------
        // Root Signature Builder
        // ---------------------------------------------------------------------

        struct InitD3D12Ranges1 final
        {
            struct InitD3D12Range1
            {
                friend InitD3D12Ranges1;

                /// <summary>
                /// Shader Resource View
                /// </summary>
                /// <param name="baseShaderRegister">ID of resurce view</param>
                InitD3D12Range1(
                    Registers::INPUT_RESOURCE const baseShaderRegister) noexcept;
                /// <summary>
                /// Constant Buffer View
                /// </summary>
                /// <param name="shaderVisibility">VS/PS</param>
                /// <param name="index">The ID of block</param>
                InitD3D12Range1(
                    D3D12_SHADER_VISIBILITY const shaderVisibility,
                    Registers::CONSTANT_BUFFER const baseShaderRegister) noexcept;

            private:
                InitD3D12Range1(
                    D3D12_SHADER_VISIBILITY const shaderVisibility,
                    D3D12_DESCRIPTOR_RANGE_TYPE const rangeType,
                    uint32_t const baseShaderRegister) noexcept;

                D3D12_SHADER_VISIBILITY const m_shaderVisibility;
                D3D12_DESCRIPTOR_RANGE_TYPE const m_rangeType;
                uint32_t const m_baseShaderRegister;
                D3D12_DESCRIPTOR_RANGE_FLAGS const m_rangeFlags;
            };
            using InitializerListInitRanges = std::initializer_list<InitD3D12Range1>;
            InitD3D12Ranges1(
#if defined _DEBUG
                std::wstring const& name,
#endif
                InitializerListInitRanges ranges);
            void SetTableParameter(
                D3D12_DESCRIPTOR_RANGE_TYPE const rangeType,
                uint32_t const baseShaderRegister,
                D3D12_GPU_DESCRIPTOR_HANDLE const gpuHandle) const noexcept;
            uint32_t QueryTableParameter(
                D3D12_DESCRIPTOR_RANGE_TYPE const rangeType,
                uint32_t const baseShaderRegister) const noexcept;

            PtrRootSignature m_rootSignature;

            std::vector<CD3DX12_DESCRIPTOR_RANGE1> m_ranges;
#if defined _DEBUG
        private:
            std::wstring m_name;
#endif
        };

        // ---------------------------------------------------------------------
        // ShaderConfigGeneric interface
        // ---------------------------------------------------------------------

    public:
        using MapRootSignatures = Kernel::UnorderedMapString<InitD3D12Ranges1>;
        ShaderConfigGeneric(
            std::string const& vs,
            std::string const& ps,
            bool pAlphaBlending) noexcept;
        void insert(
            std::string const& leadingTechID,
            InitD3D12Ranges1::InitializerListInitRanges ranges);
        void CreateGraphicsPipelineStateGeneric(
            FXName const& id);
        void SetMe() const noexcept;
        uint32_t QueryTableParameter(
            Registers::CONSTANT_BUFFER baseShaderRegister) const noexcept;
        uint32_t QueryTableParameter(
            Registers::INPUT_RESOURCE baseShaderRegister) const noexcept;
        void SetTableParameter(
            Registers::CONSTANT_BUFFER baseShaderRegister,
            D3D12_GPU_DESCRIPTOR_HANDLE const gpuHandle) const noexcept;
        void SetTableParameter(
            Registers::INPUT_RESOURCE baseShaderRegister,
            D3D12_GPU_DESCRIPTOR_HANDLE const gpuHandle) const noexcept;
        void SetTableParameter(
            uint32_t tableID,
            D3D12_GPU_DESCRIPTOR_HANDLE const gpuHandle) const noexcept;

    protected:
        std::string m_vs, m_ps;

    public:
        bool m_alphaBlending;

    private:
        Microsoft::WRL::ComPtr<ID3D12PipelineState> m_pipelineState;

    protected:
        virtual D3D12_GRAPHICS_PIPELINE_STATE_DESC const CreateGraphicsPipelineStateDesc(
            FXName const& id) = 0;

    public:
        InitD3D12Ranges1* m_parametersDef = nullptr;
        struct FlatMapVectorTextures : std::flat_map<
                                           Registers::INPUT_RESOURCE,
                                           Textures::Texture>
        {
            using std::flat_map<
                Registers::INPUT_RESOURCE,
                Textures::Texture>::flat_map;
            void SetMe(
                ShaderConfigGeneric const* shaderConfig) const;
        };
    };

    // =========================================================================
    // Shader maps
    // =========================================================================

    struct MapFX : std::flat_map<FXName, std::shared_ptr<ShaderConfigGeneric>>
    {
        using std::flat_map<FXName, std::shared_ptr<ShaderConfigGeneric>>::flat_map;
        using InitializerListFXes = std::initializer_list<value_type>;

        ShaderConfigGeneric* GetPipeline(
            FXName const& id);
    };

    // =========================================================================
    // Utility
    // =========================================================================

    /// <summary>
    /// A helper set that checks whether an identifier belongs
    /// to a known class group.
    /// </summary>
    struct SetIfThis : std::set<std::string>
    {
        using set::set;

        const_iterator IfClass(
            std::string const& id) const noexcept;
    };
} // namespace Monad::Renderer

// =========================================================================
// Application-side specialization
// =========================================================================

namespace Monad::App
{
    struct ShaderConfig final : Renderer::ShaderConfigGeneric
    {
        using ShaderConfigGeneric::ShaderConfigGeneric;

    private:
        D3D12_GRAPHICS_PIPELINE_STATE_DESC const CreateGraphicsPipelineStateDesc(
            FXName const& id) final;
    };
} // namespace Monad::App