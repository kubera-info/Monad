// ##########################################################################
// ### Copyright © Wlodzimierz O. Kubera. Licensed under the MIT License. ###
// ##########################################################################

// Me
#include "stdafx.h"
#include "GUI.h"

// Monad
#include "Kernel/Format.h"

using namespace DirectX;
using std::wstring;

namespace Monad
{
    using namespace Kernel;
    using namespace Renderer;

    namespace GUI
    {
        Clickable::Clickable(
            std::string const& pageNo,
            Audio::RandomJingle const& clicksSounds) : c_clicksSounds{
                                                           clicksSounds},
                                                       c_pageNo{pageNo}
        {
            Register();
        }

        bool Clickable::OnPointerDownStub()
        {
            if (IsInRegion())
            {
                PlayClickJingle();
                OnClick();
                return false; // Found
            }
            return true;
        }

        inline XMFLOAT4X4 InitializePane(
            XMFLOAT4 const& positionOfCenter)
        {
            XMFLOAT4X4 transformRet;

            XMStoreFloat4x4(&transformRet,
                            XMMatrixScaling(positionOfCenter.z, positionOfCenter.w, 0.065f) * XMMatrixTranslation(positionOfCenter.x, positionOfCenter.y, 0.0f));

            return transformRet;
        }

        Pane::Pane(
            XMFLOAT4 const& positionOfCenter,
            TechniqueName const& technique,
            VectorResourceNames const& textureFilenames,
            MeshName const& meshFilename) : CalculatePosition{
                                                InitializePane(positionOfCenter),
                                                technique,
                                                meshFilename},
                                            m_positionOfCenter{positionOfCenter},
                                            m_textureFilenames{textureFilenames}
        {
        }

        DirectX::XMFLOAT2 const Pane::GetPos() const noexcept
        {
            return {-m_positionOfCenter.x + 0.0675f, m_positionOfCenter.y * INV_LANDSCAPE_RATIO + 0.05f};
        }

        void Pane::OnComputePerWorldFrame(
            XMFLOAT4X4 const& modelSpaceMatrix)
        {
            Super::OnComputePerWorldFrame(modelSpaceMatrix);

            Light();
        }
    } // namespace GUI
} // namespace Monad