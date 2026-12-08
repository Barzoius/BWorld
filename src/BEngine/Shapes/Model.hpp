#pragma once

#include "IndexedMesh.hpp"

#define TINYOBJLOADER_IMPLEMENTATION
#include "Utils/tiny_obj_loader.h"

class Model final
{
public:
    static IndexedMesh make(const std::string& path)
    {
        using type = DVS::VertexLayout::ElementType;

        tinyobj::ObjReader reader;

        tinyobj::ObjReaderConfig config;
        config.triangulate = true;

        if (!reader.ParseFromFile(path, config))
        {
            throw std::runtime_error(reader.Error());
        }

        const auto& attrib = reader.GetAttrib();
        const auto& shapes = reader.GetShapes();

        
        size_t indexCount = 0;

        for (const auto& shape : shapes)
            indexCount += shape.mesh.indices.size();

        DVS::VertexBuffer vertices{
            DVS::get_universal_layout(),
            indexCount
        };

        std::vector<unsigned short> indices;
        indices.reserve(indexCount);

        size_t vertexIndex = 0;

        for (const auto& shape : shapes)
        {
            for (const auto& index : shape.mesh.indices)
            {
                
                vertices[vertexIndex].attribute<type::Position3D>() =
                {
                    attrib.vertices[3 * index.vertex_index + 0],
                    attrib.vertices[3 * index.vertex_index + 1],
                    attrib.vertices[3 * index.vertex_index + 2]
                };

                vertices[vertexIndex].attribute<type::Float3Color>() =
                {
                    1.0f, 1.0f, 1.0f
                };

                indices.push_back(static_cast<unsigned int>(vertexIndex));

                ++vertexIndex;
            }
        }

        return
        {
            std::move(vertices),
            std::move(indices)
        };
    }
};
