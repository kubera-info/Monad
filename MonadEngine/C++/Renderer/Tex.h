// ##########################################################################
// ### Copyright © Wlodzimierz O. Kubera. Licensed under the MIT License. ###
// ##########################################################################

#pragma once

// Monad
#include "Pipeline.h"

namespace Monad::Renderer::Textures
{
    /// <summary>
    /// A class for a texture implementation
    /// </summary>
    struct Texture final
    {
        Texture() = default;
        Texture(
            D3D12_RESOURCE_DESC const& sourceFormat);
        Texture(
            uint32_t dx,
            uint32_t dy,
            DXGI_FORMAT format,
            D3D12_RESOURCE_FLAGS resourceFlags);
        Texture(
            OptionalUInt id,
            uint32_t dx,
            uint32_t dy,
            DXGI_FORMAT format,
            D3D12_RESOURCE_FLAGS resourceFlags,
            uint32_t sampleCount = 1,
            D3D12_RESOURCE_STATES resourceState = D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE,
            D3D12_CLEAR_VALUE* clearValue = nullptr);
        Texture(
            uint32_t dx,
            DXGI_FORMAT format,
            D3D12_RESOURCE_FLAGS resourceFlags);
        Texture(
            ShaderResourceName const& filename);
        Texture(
            Kernel::SpanConstBytes const sourceDDS);
        void SetMe(
            ShaderConfigGeneric const* shaderConfig,
            Registers::INPUT_RESOURCE baseShaderRegister) const;

        template <typename V>
        void UpdateTexture1D(
            V const& source,
            ID3D12Resource* textureUploadHeap)
        {
            auto const sizeOfTexture = static_cast<LONG_PTR>(source.size() * sizeof(V::value_type));
            UpdateTextureInternal({source.data(),
                                   sizeOfTexture,
                                   sizeOfTexture},
                                  textureUploadHeap);
        }

        template <typename V>
        inline void UpdateTexture1D(
            V const& source,
            PtrResource const& textureUploadHeap)
        {
            UpdateTexture1D(
                source,
                textureUploadHeap.Get());
        }

        uint32_t GetOnHeapID() const noexcept;

        PtrResource m_resource;

    private:
        Texture(
            uint8_t const* source,
            size_t sourceSize);
        void CreateShaderResourceView(
            D3D12_RESOURCE_DESC const& resourceDesc);
        void UpdateTextureInternal(
            D3D12_SUBRESOURCE_DATA const& textureData,
            ID3D12Resource* textureUploadHeap);

        OptionalUInt m_onHeapID;
    };
} // namespace Monad::Renderer::Textures