// ##########################################################################
// ### Copyright © Wlodzimierz O. Kubera. Licensed under the MIT License. ###
// ##########################################################################

#pragma once

// Platform
#define D3DX12_NO_STATE_OBJECT_HELPERS
#define D3DX12_NO_CHECK_FEATURE_SUPPORT_CLASS
#include "d3dx12.h"

// STD
#include <memory>

// Monad
#include "__MonadRenderer.h"

namespace Monad::Renderer
{
    struct HeapCombine
    {
        HeapCombine(
            PtrD3D12Device const& d3d12Device,
            D3D12_DESCRIPTOR_HEAP_DESC const descriptorHeapType);
        CD3DX12_GPU_DESCRIPTOR_HANDLE const GetGPUDescriptorHandle(
            int32_t const offset) const noexcept;
        CD3DX12_CPU_DESCRIPTOR_HANDLE const GetCPUDescriptorHandle(
            int32_t const offset) const noexcept;
        D3D12_CPU_DESCRIPTOR_HANDLE GetCPUDescriptorHandleForHeapStart() const noexcept;
        uint32_t GetDescriptorSize() const noexcept;
        operator ID3D12DescriptorHeap*() const noexcept;

    private:
        uint32_t const c_descriptorSize;
        Microsoft::WRL::ComPtr<ID3D12DescriptorHeap> m_heap;
    };
    using PtrHeapCombine = std::unique_ptr<HeapCombine>;
} // namespace Monad::Renderer