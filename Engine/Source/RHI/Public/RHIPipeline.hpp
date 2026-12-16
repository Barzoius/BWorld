#pragma once

enum class CullMode
{
    NONE,
    FRONT,
    BACK
};

enum class Topology
{
    POINT_LIST,
    LINE_LIST,
    TRIANGLE_LIST,
    TRIANGLE_STRIP
};

enum class PipelineType
{
    GRAPHICS,
    COMPUTE,
    MESH
};


class RHIPipeline
{

};