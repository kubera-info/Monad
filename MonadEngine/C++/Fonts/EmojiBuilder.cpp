// ##########################################################################
// ### Copyright © Wlodzimierz O. Kubera. Licensed under the MIT License. ###
// ##########################################################################

// Me
#include "stdafx.h"
#include "EmojiBuilder.h"

// Monad
#include "Core/DXSample.h"
#include "__MonadFont.h"
#include "Renderer/__MonadRenderer.h"

namespace Monad
{
    using namespace GUI;

    namespace Fonts
    {
        ShaderEmoji::ShaderEmoji(
            std::string const& emojiName) : ShaderTextured{
                                                "emoji"_technique,
                                                {{Renderer::STAGE_MODES::STAGE_MODE_WORLD, T1_FONT,
                                                  Repositories::g_repositoryGeneric->m_shaderResources.LoadEmoji(emojiName)}},
                                                {}},
                                            m_emojiName{emojiName}
        {
            if (auto itShadowConfig =
                    m_shaderConfig.find(Renderer::STAGE_MODES::STAGE_MODE_SHADOW);
                m_shaderConfig.cend() != itShadowConfig)
                itShadowConfig->second.m_textures.emplace(
                    T1_FONT,
                    Repositories::g_repositoryGeneric->m_shaderResources.GetMember(
                        emojiName));
        }

        void ShaderEmoji::AddEmoji(
            DirectX::XMFLOAT4 const& rect)
        {
            m_emojiToRender.AddQuad(
                {{rect.x, rect.y}, {0.0f, 0.0f}},
                {{GetRight(rect), rect.y}, {1.0f, 0.0f}},
                {{GetRight(rect), GetBottom(rect)}, {1.0f, 1.0f}},
                {{rect.x, GetBottom(rect)}, {0.0f, 1.0f}});
        }

        void ShaderEmoji::Commit()
        {
            m_mesh = m_emojiToRender.Commit();
            m_emojiToRender.ClearAndShrink();
        }
    } // namespace Fonts
} // namespace Monad