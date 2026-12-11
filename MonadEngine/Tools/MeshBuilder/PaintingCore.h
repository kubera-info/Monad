// ##########################################################################
// ### Copyright © Wlodzimierz O. Kubera. Licensed under the MIT License. ###
// ##########################################################################

#pragma once

#include "MeshCore.h"

struct MeshCreatorPainting : CMeshBuilderPlain
{
    MeshCreatorPainting();
    void Up(VERTEXPLAIN const& leftUpper, VERTEXPLAIN const& leftLower, VERTEXPLAIN const& rightUpper, VERTEXPLAIN const& rightLower);
    void Down(VERTEXPLAIN const& leftUpper2, VERTEXPLAIN const& rightUpper2, VERTEXPLAIN const& leftLower2, VERTEXPLAIN const& rightLower2);
    void Left(VERTEXPLAIN const& leftUpper, VERTEXPLAIN const& leftLower2, VERTEXPLAIN const& leftLower, VERTEXPLAIN const& leftUpper2);
    void Right(VERTEXPLAIN const& rightUpper, VERTEXPLAIN const& rightLower, VERTEXPLAIN const& rightLower2, VERTEXPLAIN const& rightUpper2);
    void AddTriangleMetallic(VERTEXPLAIN a, VERTEXPLAIN b, VERTEXPLAIN c, float norm);
};