// ##########################################################################
// ### Copyright © Wlodzimierz O. Kubera. Licensed under the MIT License. ###
// ##########################################################################

// Me
#include "stdafx.h"
#include "Pipeline.h"

// STD
#include <ranges>

// Monad
#include "Core/DXSample.h"
#include "Core/DXSampleHelper.h"
#include "States.h"
#include "Repository/Repo.h"

using namespace std;

namespace Monad
{
    using namespace Kernel;
    using namespace Repositories;

    namespace Renderer
    {
        namespace
        {
            constexpr D3D12_ROOT_SIGNATURE_FLAGS ROOT_SIGNATURE_FLAGS =
                D3D12_ROOT_SIGNATURE_FLAG_ALLOW_INPUT_ASSEMBLER_INPUT_LAYOUT | D3D12_ROOT_SIGNATURE_FLAG_DENY_HULL_SHADER_ROOT_ACCESS | D3D12_ROOT_SIGNATURE_FLAG_DENY_DOMAIN_SHADER_ROOT_ACCESS | D3D12_ROOT_SIGNATURE_FLAG_DENY_GEOMETRY_SHADER_ROOT_ACCESS | D3D12_ROOT_SIGNATURE_FLAG_DENY_AMPLIFICATION_SHADER_ROOT_ACCESS | D3D12_ROOT_SIGNATURE_FLAG_DENY_MESH_SHADER_ROOT_ACCESS;
        }
#pragma region InitD3D12Ranges1
        ShaderConfigGeneric::InitD3D12Ranges1::InitD3D12Ranges1(
#if defined _DEBUG
            wstring const& name,
#endif
            InitializerListInitRanges ranges)
#if defined _DEBUG
            : m_name(name)
#endif
        {
            // These structures are simplified. (assumed m_ranges.size() == rootParameters.size()).
            m_ranges.reserve(ranges.size());
            vector<CD3DX12_ROOT_PARAMETER1> rootParameters;
            rootParameters.reserve(ranges.size());
            for (auto const& oneTuple : ranges)
                rootParameters.emplace_back().InitAsDescriptorTable(
                    1,
                    &m_ranges.emplace_back(
                        oneTuple.m_rangeType,
                        1,
                        oneTuple.m_baseShaderRegister,
                        0,
                        oneTuple.m_rangeFlags),
                    oneTuple.m_shaderVisibility);
            g_dxSample->CreateOneRootSignature(
#if defined _DEBUG
                name,
#endif
                {static_cast<uint32_t>(rootParameters.size()),
                 rootParameters.data(),
                 g_samplers.GetAllSamplersCount(),
                 g_samplers.GetAllSamplersDesc(),
                 ROOT_SIGNATURE_FLAGS},
                m_rootSignature);
        }

        void ShaderConfigGeneric::InitD3D12Ranges1::SetTableParameter(
            D3D12_DESCRIPTOR_RANGE_TYPE const rangeType,
            uint32_t const baseShaderRegister,
            D3D12_GPU_DESCRIPTOR_HANDLE const gpuHandle) const noexcept
        {
            g_dxSample->m_commandList.Get()->SetGraphicsRootDescriptorTable(
                QueryTableParameter(
                    rangeType,
                    baseShaderRegister),
                gpuHandle);
        }

        uint32_t ShaderConfigGeneric::InitD3D12Ranges1::QueryTableParameter(
            D3D12_DESCRIPTOR_RANGE_TYPE const rangeType,
            uint32_t const baseShaderRegister) const noexcept
        {
            for (auto const [index, range] : m_ranges | std::views::enumerate)
                // Range in Root Parameter, it is enough
                if (baseShaderRegister == range.BaseShaderRegister && rangeType == range.RangeType)
                {
                    assert(0 == range.RegisterSpace);
                    __assume(0 == range.RegisterSpace);
                    return static_cast<uint32_t>(index);
                }
#if defined _DEBUG
            OutputDebugStringW(L"Parameter not found: ");
            OutputDebugStringW((
                                   m_name + L" rangeType-" + to_wstring(rangeType) + L" baseShaderRegister-" + to_wstring(baseShaderRegister))
                                   .c_str());
            OutputDebugStringW(L"\n");
#endif
            std::unreachable();
        }
#pragma endregion

#pragma region ShaderConfigGeneric::InitD3D12Ranges1::InitD3D12Range1
        ShaderConfigGeneric::InitD3D12Ranges1::InitD3D12Range1::InitD3D12Range1(
            Registers::INPUT_RESOURCE const baseShaderRegister) noexcept : InitD3D12Range1{
                                                                               D3D12_SHADER_VISIBILITY_PIXEL,
                                                                               D3D12_DESCRIPTOR_RANGE_TYPE_SRV,
                                                                               static_cast<uint32_t>(baseShaderRegister)}
        {}

        ShaderConfigGeneric::InitD3D12Ranges1::InitD3D12Range1::InitD3D12Range1(
            D3D12_SHADER_VISIBILITY const shaderVisibility,
            Registers::CONSTANT_BUFFER const baseShaderRegister) noexcept : InitD3D12Range1{
                                                                                shaderVisibility,
                                                                                D3D12_DESCRIPTOR_RANGE_TYPE_CBV,
                                                                                static_cast<uint32_t>(baseShaderRegister)}
        {}

        ShaderConfigGeneric::InitD3D12Ranges1::InitD3D12Range1::InitD3D12Range1(
            D3D12_SHADER_VISIBILITY const shaderVisibility,
            D3D12_DESCRIPTOR_RANGE_TYPE const rangeType,
            uint32_t const baseShaderRegister) noexcept : m_shaderVisibility(shaderVisibility),
                                                          m_rangeType(rangeType),
                                                          m_baseShaderRegister(baseShaderRegister),
                                                          m_rangeFlags(D3D12_DESCRIPTOR_RANGE_FLAG_NONE)
        {}
#pragma endregion

#pragma region ShaderConfigGeneric
        ShaderConfigGeneric::ShaderConfigGeneric(
            string const& vs,
            string const& ps,
            bool alphaBlending) noexcept : m_vs{vs},
                                           m_ps{ps},
                                           m_alphaBlending{alphaBlending}
        {}

        void ShaderConfigGeneric::insert(
            string const& leadingTechID,
            InitD3D12Ranges1::InitializerListInitRanges ranges)
        {
#if defined _DEBUG
            if (!g_dxSample->m_rootSignatures.contains(leadingTechID))
            {
                OutputDebugStringW(L"\nNew rootSiganture: ");
                OutputDebugStringA(leadingTechID.c_str());
                OutputDebugStringW(L"\n");
            }
#endif
            m_parametersDef = &g_dxSample->m_rootSignatures.try_emplace(
                                                               leadingTechID,
#if defined _DEBUG
                                                               Monad::Tools::UTF8ToUnicode(leadingTechID),
#endif
                                                               ranges)
                                   .first->second;
        }

        void ShaderConfigGeneric::CreateGraphicsPipelineStateGeneric(
            FXName const& id)
        {
            if (!m_pipelineState)
            {
                auto const psoDesc = CreateGraphicsPipelineStateDesc(
                    id);
                THROW_EXC_D3D(g_dxSample->m_device->CreateGraphicsPipelineState(&psoDesc, IID_PPV_ARGS(&m_pipelineState)), L"Pipeline State");
#if defined _DEBUG
                wstring const name = L"Pipeline-State-" + Monad::Tools::UTF8ToUnicode(id);
                SetName(m_pipelineState.Get(), name.data());
#endif
            }
        }

        void ShaderConfigGeneric::SetMe() const noexcept
        {
            assert(m_pipelineState);
            assert(nullptr != m_parametersDef);
            assert(m_parametersDef->m_rootSignature);
            g_dxSample->m_commandList.SetMe(
                m_pipelineState.Get(),
                m_parametersDef->m_rootSignature.Get());
        }

        uint32_t ShaderConfigGeneric::QueryTableParameter(
            Registers::CONSTANT_BUFFER baseShaderRegister) const noexcept
        {
            assert(m_parametersDef);
            return m_parametersDef->QueryTableParameter(
                D3D12_DESCRIPTOR_RANGE_TYPE_CBV,
                static_cast<uint32_t>(baseShaderRegister));
        }

        uint32_t ShaderConfigGeneric::QueryTableParameter(
            Registers::INPUT_RESOURCE baseShaderRegister) const noexcept
        {
            assert(m_parametersDef);
            return m_parametersDef->QueryTableParameter(
                D3D12_DESCRIPTOR_RANGE_TYPE_SRV,
                static_cast<uint32_t>(baseShaderRegister));
        }

        void ShaderConfigGeneric::SetTableParameter(
            Registers::CONSTANT_BUFFER baseShaderRegister,
            D3D12_GPU_DESCRIPTOR_HANDLE const gpuHandle) const noexcept
        {
            assert(m_parametersDef);
            m_parametersDef->SetTableParameter(
                D3D12_DESCRIPTOR_RANGE_TYPE_CBV,
                static_cast<uint32_t>(baseShaderRegister),
                gpuHandle);
        }
        void ShaderConfigGeneric::SetTableParameter(
            Registers::INPUT_RESOURCE baseShaderRegister,
            D3D12_GPU_DESCRIPTOR_HANDLE const gpuHandle) const noexcept
        {
            assert(m_parametersDef);
            m_parametersDef->SetTableParameter(
                D3D12_DESCRIPTOR_RANGE_TYPE_SRV,
                static_cast<uint32_t>(baseShaderRegister),
                gpuHandle);
        }
        void ShaderConfigGeneric::SetTableParameter(
            uint32_t tableID,
            D3D12_GPU_DESCRIPTOR_HANDLE const gpuHandle) const noexcept
        {
            g_dxSample->m_commandList.Get()->SetGraphicsRootDescriptorTable(
                tableID,
                gpuHandle);
        }
#pragma endregion

#pragma region MapFX
        void ShaderConfigGeneric::FlatMapVectorTextures::SetMe(
            ShaderConfigGeneric const* shaderConfig) const
        {
            for (auto const& [baseShaderRegister, texture] : *this)
                texture.SetMe(shaderConfig, baseShaderRegister);
        }
#pragma endregion

#pragma region MapFX
        ShaderConfigGeneric* MapFX::GetPipeline(
            FXName const& id)
        {
            auto& tech = operator[](id);
            tech->CreateGraphicsPipelineStateGeneric(id);
            return tech.get();
        }
#pragma endregion

#pragma region SetIfThis
        SetIfThis::const_iterator SetIfThis::IfClass(
            std::string const& id) const noexcept
        {
            return contains(id) ? cbegin() : cend();
        }
#pragma endregion
    } // namespace Renderer
} // namespace Monad