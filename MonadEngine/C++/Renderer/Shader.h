// ##########################################################################
// ### Copyright © Wlodzimierz O. Kubera. Licensed under the MIT License. ###
// ##########################################################################

#pragma once

// Monad
#include "Kernel/Patterns.h"
#include "Shader0.h"
#include "Tex.h"
#include "Repository/Repo.h"

namespace Monad::Renderer
{
    struct TextureConfig
    {
        size_t m_config;
        Registers::INPUT_RESOURCE m_baseShaderRegister;
        Textures::Texture m_texture;
    };
    using InitializerListTextures = std::initializer_list<TextureConfig>;

    template <typename B>
    struct ShaderTextured : B
    {
    protected:
        /// <summary>
        /// Constructs shader with textures already loaded,
        /// for example from repository,
        /// after they are available.
        /// </summary>
        /// <param name="technique">Shaders</param>
        /// <param name="textures">Container of textures or initializer_list</param>
        /// <param name="startTexSlot">Texture's slot</param>
        /// <param name="mesh">Model</param>
        ShaderTextured(
            TechniqueName const& technique,
            InitializerListTextures textures,
            Mesh mesh) : B{
                             technique,
                             mesh}
        {
            for (auto config : textures)
                this->m_shaderConfig.at(config.m_config).m_textures.emplace(config.m_baseShaderRegister, config.m_texture);
        }
    };
} // namespace Monad::Renderer