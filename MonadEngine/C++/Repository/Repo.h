// ##########################################################################
// ### Copyright © Wlodzimierz O. Kubera. Licensed under the MIT License. ###
// ##########################################################################

#pragma once

// Platform
#include "Modules/Xbox-ATG-Samples/Kits/CPUTK/OSLockable.h"

// STD
#include <mutex>
#include <string>

// Monad
#include "Exceptions/Exceptions.h"
#include "Fonts/FontMeta.h"
#include "Kernel/BytesVector.h"
#include "Kernel/Templates.h"
#include "Renderer/__MonadRenderer.h"
#include "Renderer/Mesh.h"
#include "Renderer/Tex.h"
#include "Kernel/Events.h"
#include "Tools/Convert.h"

namespace Monad::Repositories
{
    template <typename V, typename M = Kernel::UnorderedMapString<V>>
    struct MapMember : M
    {
        using M::M;

        ATG::CriticalSectionLockable m_lockInsert;

        /// <summary>
        /// Gets element by name
        /// </summary>
        /// <param name="filename">The name of the object</param>
        /// <returns>Refernce to object from repo</returns>
        V& GetMember(
            std::string const& filename)
        {
            if (filename.empty())
                THROW_EXC(
                    Exceptions::NotInitialized,
                    HRESULT_FROM_WIN32(ERROR_INVALID_PARAMETER),
                    L"Map Get Member: " + Tools::UTF8ToUnicode(filename));
            auto object(this->find(filename));
            THROW_EXC_ONEND(
                *this,
                object,
                L"Map Get Member: " + Tools::UTF8ToUnicode(filename));
            return object->second;
        }

        /// <summary>
        /// Gets element by name
        /// </summary>
        /// <param name="filename">The name of the object</param>
        /// <returns>Refernce to object from repo</returns>
        V const& GetMember(
            std::string const& filename) const
        {
            if (filename.empty())
                THROW_EXC(
                    Exceptions::NotInitialized,
                    HRESULT_FROM_WIN32(ERROR_INVALID_PARAMETER),
                    L"Map Get Member: " + Tools::UTF8ToUnicode(filename));
            auto const object(this->find(filename));
            THROW_EXC_ONEND(
                *this,
                object,
                L"Map Get Member: " + Tools::UTF8ToUnicode(filename));
            return object->second;
        }

        V& GetMember(
            std::string_view const filename)
        {
            return GetMember(std::string(filename));
        }

        V const& GetMember(
            std::string_view const filename) const
        {
            return GetMember(std::string(filename));
        }

        template <class... _Mappedty>
        void Insert(
            std::string&& filename,
            _Mappedty&&... internalType)
        {
            std::lock_guard const lg(m_lockInsert);
            this->UnsafeInsert(
                std::move(filename),
                std::forward<_Mappedty>(internalType)...);
        }

        template <class... _Mappedty>
        void Insert(
            std::string const& filename,
            _Mappedty&&... internalType)
        {
            std::lock_guard const lg(m_lockInsert);
            this->UnsafeInsert(
                filename,
                std::forward<_Mappedty>(internalType)...);
        }

        template <class... _Mappedty>
        void UnsafeInsert(
            std::string&& filename,
            _Mappedty&&... internalType)
        {
            if (!this->try_emplace(
                         std::move(filename),
                         std::forward<_Mappedty>(internalType)...)
                     .second)
                THROW_EXC(
                    Exceptions::ClassAlreadyExists,
                    HRESULT_FROM_WIN32(ERROR_ALREADY_EXISTS),
                    L"Map Try Emplace: " + Tools::UTF8ToUnicode(filename));
        }

        template <class... _Mappedty>
        void UnsafeInsert(
            std::string const& filename,
            _Mappedty&&... internalType)
        {
            if (!this->try_emplace(
                         filename,
                         std::forward<_Mappedty>(internalType)...)
                     .second)
                THROW_EXC(
                    Exceptions::ClassAlreadyExists,
                    HRESULT_FROM_WIN32(ERROR_ALREADY_EXISTS),
                    L"Map Try Emplace: " + Tools::UTF8ToUnicode(filename));
        }
    };

    template <typename V, typename M = Kernel::UnorderedMapString<V>>
    struct MapMemberD3DAssets : MapMember<V, M>, Kernel::EventClearD3DAssetsStub
    {
        MapMemberD3DAssets()
        {
            Register();
        }

        bool OnClearD3DAssetsStub() noexcept final
        {
            this->m_lockInsert.lock();
            this->clear();
            this->m_lockInsert.unlock();
            return true;
        }
    };

    struct RepositoryGeneric
    {
        RepositoryGeneric();
        void AddGhostTexture();
        void OnClearD3DAssets() noexcept;

    private:
        Kernel::Me<RepositoryGeneric> const c_me;

    public:
        struct MapMembersTextures : MapMemberD3DAssets<Renderer::Textures::Texture>
        {
            Renderer::Textures::Texture& LoadEmoji(std::string const& filename);
        } m_shaderResources;
        MapMemberD3DAssets<Renderer::Mesh> m_meshes;
        MapMemberD3DAssets<Renderer::VectorBytesBytecode> m_ps;
        MapMemberD3DAssets<Renderer::ConfigVS> m_vs;
        Fonts::MapFonts m_dialogFonts;
    } extern* g_repositoryGeneric;
} // namespace Monad::Repositories