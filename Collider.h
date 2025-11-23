#include<iostream>
#include<vector>
#include<GL/glm/glm.hpp>
#include<GL/glm/gtc/matrix_transform.hpp>
#include<GL/glm/gtc/type_ptr.hpp>
#include<GL/glm/gtx/rotate_vector.hpp>
#include<GL/glm/gtx/vector_angle.hpp>




using namespace glm;

struct Collider{

std::vector<float>vertices;
std::vector<GLuint>indices;
vec3 position;

std::vector<float>vertsWithPos;

Collider(vec3 pos , std::vector<float>verts,std::vector<GLuint>ind)
{
    vertices = verts;
    position=pos;
    indices=ind;
    vertsWithPos.resize(vertices.size()*2);
}

void CreateVertsWithPos()
{
    vertsWithPos.clear();

    for (size_t i = 0; i < vertices.size(); i += 3)
    {
        // Vertex position
        float vx = vertices[i];
        float vy = vertices[i + 1];
        float vz = vertices[i + 2];

        // Append vertex
        vertsWithPos.push_back(vx);
        vertsWithPos.push_back(vy);
        vertsWithPos.push_back(vz);

        // Append collider position
        vertsWithPos.push_back(position.x);
        vertsWithPos.push_back(position.y);
        vertsWithPos.push_back(position.z);
    }
}

Collider(){}
};

std::vector<float> CubeGenerator()
{
    std::vector<float> verts = {
        // Front face
        -1.5f, -1.5f,  1.5f,  // 0
         1.5f, -1.5f,  1.5f,  // 1
         1.5f,  1.5f,  1.5f,  // 2
        -1.5f,  1.5f,  1.5f,  // 3

        // Back face
        -1.5f, -1.5f, -1.5f,  // 4
         1.5f, -1.5f, -1.5f,  // 5
         1.5f,  1.5f, -1.5f,  // 6
        -1.5f,  1.5f, -1.5f   // 7
    };

    return verts;
}
std::vector<GLuint> PlaneIndices()
{
    std::vector<GLuint> indices = {
         0,1,2,
         0,2,3
    };

    return indices;
}



std::vector<float> PlaneGenerator()
{
    std::vector<float> verts = {
        // Front face
        -5.5f, 0,   5.5f,
        -5.5f, 0,  -5.5f,
         5.5f, 0,  -5.5f,
         5.5f, 0,  5.5f,

    };

    return verts;
}
std::vector<GLuint> CubeIndices()
{
    std::vector<GLuint> indices = {
         // Front face
    0, 1, 2,
    0, 2, 3,

    // Right face
    1, 5, 6,
    1, 6, 2,

    // Back face
    5, 4, 7,
    5, 7, 6,

    // Left face
    4, 0, 3,
    4, 3, 7,

    // Top face
    3, 2, 6,
    3, 6, 7,

    // Bottom face
    4, 5, 1,
    4, 1, 0

    };

    return indices;
}


