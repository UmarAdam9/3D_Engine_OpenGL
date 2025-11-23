#include "imGui/imgui.h"
#include "imGui/imgui_impl_glfw.h"
#include "imGui/imgui_impl_opengl3.h"

#include<iostream>
#include<vector>
#include <algorithm> // Required for std::max_element

#include<GL/glad.h>
#include<GL/glfw3.h>
#include<math.h>
#define GLM_ENABLE_EXPERIMENTAL
#include<GL/glm/glm.hpp>
#include<GL/glm/gtc/matrix_transform.hpp>
#include<GL/glm/gtc/type_ptr.hpp>
#include<GL/glm/gtx/rotate_vector.hpp>
#include<GL/glm/gtx/vector_angle.hpp>

#include"GL_graphicsLib/shaderClass.h"
#include"GL_graphicsLib/VAO.h"
#include"GL_graphicsLib/VBO.h"
#include"GL_graphicsLib/EBO.h"
#include"GL_graphicsLib/camera.h"
#include"GL_graphicsLib/Texture.h"

using namespace glm;


enum RenderType
{
    DRAW_TRIANGLES,
    DRAW_LINES,
    DRAW_TRIANGLES_INDEX,
    DRAW_2D
};





class Renderer
{
public:

    /*****GL_TRIANGLES_INDEX************************************************/
    //vertex and Index buffers for drawing stuff with GL_TRIANGLES
    std::vector<float>local_vertex_buffer;
    std::vector<GLuint>local_index_buffer;
    int index_counter = 0;
    VAO VAO1;
	GLuint VBO1;
	shader shaderProgram;

    /*****GL_LINE******************************************************/
    //vertex buffer for drawing stuff with GL_LINES
    std::vector<float>local_line_vertex_buffer;
    VAO VAO_line;
	GLuint VBO_line;
	shader shaderProgram_line;


    /*****GL_TRIANGLES********************************************/
    //vertex and Index buffers for drawing stuff with GL_TRIANGLES
    std::vector<float>local_vertex_buffer_without_indices;
    VAO VAO_triangles;
	GLuint VBO_triangles;
	shader shaderProgram_triangles;


    /*****2D Renderer********************************************/
    //vertex and Index buffers for drawing 2D stuff
    std::vector<float>local_vertex_buffer_2D;
    VAO VAO_2D;
	GLuint VBO_2D;
	shader shaderProgram_2D;
    float z_coord2D;


    void init_renderer(int init_size_float)                //allocate space on the GPU
    {

        /*****GL_TRIANGLES_INDEX************************************************/
            local_vertex_buffer.clear();
            local_index_buffer.clear();

            VAO1.Bind();
            glGenBuffers(1,&VBO1);
            glBindBuffer(GL_ARRAY_BUFFER,VBO1);
            glBufferData(GL_ARRAY_BUFFER, init_size_float*sizeof(float) ,nullptr,GL_DYNAMIC_DRAW);

            //vertex Attribute
            glVertexAttribPointer(0,3,GL_FLOAT,GL_FALSE,6*sizeof(float),(void*)0);
            glEnableVertexAttribArray(0);
            glVertexAttribPointer(1,3,GL_FLOAT,GL_FALSE,6*sizeof(float),(void*)(3*sizeof(float)));
            glEnableVertexAttribArray(1);

            shaderProgram = shader("VertexShader.txt","FragmentShader.txt");

            VAO1.Unbind();
         /*****GL_LINES************************************************/
            glLineWidth(1); // Set line width to 3 pixels
            glEnable(GL_LINE_SMOOTH);


            local_line_vertex_buffer.clear();
            VAO_line.Bind();
            glGenBuffers(1,&VBO_line);
            glBindBuffer(GL_ARRAY_BUFFER,VBO_line);
            glBufferData(GL_ARRAY_BUFFER, init_size_float*sizeof(float) ,nullptr,GL_DYNAMIC_DRAW);

            //vertex Attribute
            glVertexAttribPointer(0,3,GL_FLOAT,GL_FALSE,6*sizeof(float),(void*)0);
            glEnableVertexAttribArray(0);
            glVertexAttribPointer(1,3,GL_FLOAT,GL_FALSE,6*sizeof(float),(void*)(3*sizeof(float)));
            glEnableVertexAttribArray(1);

            shaderProgram_line = shader("VertexShader_Line.txt","FragmentShader_Line.txt");
            VAO_line.Unbind();

        /******GL_TRIANGLES************************************************/
            local_vertex_buffer_without_indices.clear();

            VAO_triangles.Bind();
            glGenBuffers(1,&VBO_triangles);
            glBindBuffer(GL_ARRAY_BUFFER,VBO_triangles);
            glBufferData(GL_ARRAY_BUFFER, init_size_float*sizeof(float) ,nullptr,GL_DYNAMIC_DRAW);

            //vertex Attribute
            glVertexAttribPointer(0,3,GL_FLOAT,GL_FALSE,16*sizeof(float),(void*)0);                  //local coordinate :vec3
            glEnableVertexAttribArray(0);
            glVertexAttribPointer(1,3,GL_FLOAT,GL_FALSE,16*sizeof(float),(void*)(3*sizeof(float)));  //position :vec3
            glEnableVertexAttribArray(1);
            glVertexAttribPointer(2,3,GL_FLOAT,GL_FALSE,16*sizeof(float),(void*)(6*sizeof(float)));  //normal :vec3
            glEnableVertexAttribArray(2);
            glVertexAttribPointer(3,3,GL_FLOAT,GL_FALSE,16*sizeof(float),(void*)(9*sizeof(float)));  //Albedo :vec3
            glEnableVertexAttribArray(3);
            glVertexAttribPointer(4,1,GL_FLOAT,GL_FALSE,16*sizeof(float),(void*)(12*sizeof(float)));  //Roughness :float
            glEnableVertexAttribArray(4);
            glVertexAttribPointer(5,3,GL_FLOAT,GL_FALSE,16*sizeof(float),(void*)(13*sizeof(float)));  //base reflectance :vec3
            glEnableVertexAttribArray(5);


            shaderProgram_triangles = shader("VertexShaders_triangles.txt","FragmentShader_triangles.txt");

            VAO_triangles.Unbind();

        /******GL_2D************************************************/
            z_coord2D =0;
            local_vertex_buffer_2D.clear();
            VAO_2D.Bind();
            glGenBuffers(1,&VBO_2D);
            glBindBuffer(GL_ARRAY_BUFFER,VBO_2D);
            glBufferData(GL_ARRAY_BUFFER, init_size_float*sizeof(float) ,nullptr,GL_DYNAMIC_DRAW);

            //vec2 WorldPos , vec2 uvPos, vec3 color , float length , float thickness , float mode


            //vertex Attribute
            glVertexAttribPointer(0,3,GL_FLOAT,GL_FALSE,11*sizeof(float),(void*)0);         //vec3 world pos
            glEnableVertexAttribArray(0);
            glVertexAttribPointer(1,2,GL_FLOAT,GL_FALSE,11*sizeof(float),(void*)(3*sizeof(float)));   //vec2 uv pos
            glEnableVertexAttribArray(1);
            glVertexAttribPointer(2,3,GL_FLOAT,GL_FALSE,11*sizeof(float),(void*)(5*sizeof(float)));   //vec3 color
            glEnableVertexAttribArray(2);
            glVertexAttribPointer(3,1,GL_FLOAT,GL_FALSE,11*sizeof(float),(void*)(8*sizeof(float)));    //float len
            glEnableVertexAttribArray(3);
            glVertexAttribPointer(4,1,GL_FLOAT,GL_FALSE,11*sizeof(float),(void*)(9*sizeof(float)));    //float thickness
            glEnableVertexAttribArray(4);
            glVertexAttribPointer(5,1,GL_FLOAT,GL_FALSE,11*sizeof(float),(void*)(10*sizeof(float)));    //float mode
            glEnableVertexAttribArray(5);


            shaderProgram_2D = shader("VertexShader_2D.txt","FragmentShader_2D.txt");

            VAO_2D.Unbind();

    }


    void Draw(float* vertices , int vert_size , int* indices, int indices_size, vec3 position )	//takes in a vertex data and an index buffer, adds it to the local vertex and index buffer, and also allocates more space on the gpu if needed
    {
        for (int i = 0; i < vert_size; i += 3)
        {
            // Vertex position
            float vx = vertices[i];
            float vy = vertices[i + 1];
            float vz = vertices[i + 2];

            // Append vertex
            local_vertex_buffer.push_back(vx);
            local_vertex_buffer.push_back(vy);
            local_vertex_buffer.push_back(vz);

            // Append collider position
            local_vertex_buffer.push_back(position.x);
            local_vertex_buffer.push_back(position.y);
            local_vertex_buffer.push_back(position.z);
        }

        for(int i=0; i<indices_size ; i++)
            local_index_buffer.push_back(indices[i]+index_counter);

        int maxValue = *std::max_element(local_index_buffer.begin(), local_index_buffer.end());
        index_counter=maxValue+1;

    }


    void DrawLine(vec3 p0,vec3 p1,vec3 col,vec3 col2)
    {
        local_line_vertex_buffer.push_back(p0.x);
        local_line_vertex_buffer.push_back(p0.y);
        local_line_vertex_buffer.push_back(p0.z);

        local_line_vertex_buffer.push_back(col.x);
        local_line_vertex_buffer.push_back(col.y);
        local_line_vertex_buffer.push_back(col.z);

        local_line_vertex_buffer.push_back(p1.x);
        local_line_vertex_buffer.push_back(p1.y);
        local_line_vertex_buffer.push_back(p1.z);

        local_line_vertex_buffer.push_back(col2.x);
        local_line_vertex_buffer.push_back(col2.y);
        local_line_vertex_buffer.push_back(col2.z);


    }


    void Draw(float* vertices , int vert_size,float* normals,vec3 position,vec3 albedo , float roughness , vec3 reflectance)
    {
          for (int i = 0; i < vert_size; i += 3)
          {
            //Vertex position
            float vx = vertices[i];
            float vy = vertices[i + 1];
            float vz = vertices[i + 2];

            //Append vertex
            local_vertex_buffer_without_indices.push_back(vx);
            local_vertex_buffer_without_indices.push_back(vy);
            local_vertex_buffer_without_indices.push_back(vz);

            //Append collider position
            local_vertex_buffer_without_indices.push_back(position.x);
            local_vertex_buffer_without_indices.push_back(position.y);
            local_vertex_buffer_without_indices.push_back(position.z);

            //Normals
            local_vertex_buffer_without_indices.push_back(normals[i]);
            local_vertex_buffer_without_indices.push_back(normals[i+1]);
            local_vertex_buffer_without_indices.push_back(normals[i+2]);

            //Albedo
            local_vertex_buffer_without_indices.push_back(albedo.x);
            local_vertex_buffer_without_indices.push_back(albedo.y);
            local_vertex_buffer_without_indices.push_back(albedo.z);

            //roughness
            local_vertex_buffer_without_indices.push_back(roughness);

            //Albedo
            local_vertex_buffer_without_indices.push_back(reflectance.x);
            local_vertex_buffer_without_indices.push_back(reflectance.y);
            local_vertex_buffer_without_indices.push_back(reflectance.z);

          }

    }


    void DrawLine2D(vec2 p1, vec2 p2, vec3 col, float thickness)
    {
    //==============previous code====================//
//        vec2 dir = p2 -p1;
//        vec2 normal = vec2(-1*dir.y,dir.x);
//
//        vec2 v1 = p1-thickness/2*normal;
//        vec2 v2 = p1+thickness/2*normal;
//        vec2 v3 = p2+thickness/2*normal;
//        vec2 v4 = p2-thickness/2*normal;
//
//        //vertex.x,vertex.y,color
//        local_vertex_buffer_2D.push_back(v1.x);
//        local_vertex_buffer_2D.push_back(v1.y);
//        local_vertex_buffer_2D.push_back(col.x);
//        local_vertex_buffer_2D.push_back(col.y);
//        local_vertex_buffer_2D.push_back(col.z);
//        local_vertex_buffer_2D.push_back(0.0f);
//
//
//        local_vertex_buffer_2D.push_back(v2.x);
//        local_vertex_buffer_2D.push_back(v2.y);
//        local_vertex_buffer_2D.push_back(col.x);
//        local_vertex_buffer_2D.push_back(col.y);
//        local_vertex_buffer_2D.push_back(col.z);
//        local_vertex_buffer_2D.push_back(0.0f);
//
//
//        local_vertex_buffer_2D.push_back(v3.x);
//        local_vertex_buffer_2D.push_back(v3.y);
//        local_vertex_buffer_2D.push_back(col.x);
//        local_vertex_buffer_2D.push_back(col.y);
//        local_vertex_buffer_2D.push_back(col.z);
//        local_vertex_buffer_2D.push_back(0.0f);
//
//
//
//        //vertex.x,vertex.y,color
//        local_vertex_buffer_2D.push_back(v1.x);
//        local_vertex_buffer_2D.push_back(v1.y);
//        local_vertex_buffer_2D.push_back(col.x);
//        local_vertex_buffer_2D.push_back(col.y);
//        local_vertex_buffer_2D.push_back(col.z);
//        local_vertex_buffer_2D.push_back(0.0f);
//
//
//        local_vertex_buffer_2D.push_back(v3.x);
//        local_vertex_buffer_2D.push_back(v3.y);
//        local_vertex_buffer_2D.push_back(col.x);
//        local_vertex_buffer_2D.push_back(col.y);
//        local_vertex_buffer_2D.push_back(col.z);
//        local_vertex_buffer_2D.push_back(0.0f);
//
//        local_vertex_buffer_2D.push_back(v4.x);
//        local_vertex_buffer_2D.push_back(v4.y);
//        local_vertex_buffer_2D.push_back(col.x);
//        local_vertex_buffer_2D.push_back(col.y);
//        local_vertex_buffer_2D.push_back(col.z);
//        local_vertex_buffer_2D.push_back(0.0f);
        //=========================================//

        //vec2 WorldPos , vec2 uvPos, vec3 color , float length , float thickness , float mode
        vec2 dir = p2 -p1;
        float line_len = length(dir);
        vec2 normal = vec2(-1*dir.y,dir.x);
        normal = normalize(normal);

        vec2 v1 = p1-normal;
        vec2 v2 = p1+normal;
        vec2 v3 = p2+normal;
        vec2 v4 = p2-normal;

        for(int i=0;i<6;i++)
        {
            vec2 WorldPos;
            vec2 uv;

            switch(i)
            {
                case 0:
                {
                    uv.x =  -1*line_len/2;
                    uv.y = -1;

                    WorldPos.x = v1.x;
                    WorldPos.y = v1.y;


                    break;
                }

                case 1:
                {
                    uv.x = -line_len/2;
                    uv.y = 1;

                    WorldPos.x = v2.x;
                    WorldPos.y = v2.y;


                    break;
                }

                case 2:
                {
                    uv.x = line_len/2;
                    uv.y = 1;

                    WorldPos.x = v3.x;
                    WorldPos.y = v3.y;

                    break;
                }

                case 3:
                {
                    uv.x =  -line_len/2;
                    uv.y = -1;

                    WorldPos.x = v1.x;
                    WorldPos.y = v1.y;

                    break;
                }

                case 4:
                {
                    uv.x = line_len/2;
                    uv.y = 1;

                    WorldPos.x = v3.x;
                    WorldPos.y = v3.y;


                    break;
                }

                case 5:
                {
                    uv.x = line_len/2;
                    uv.y = -1;

                    WorldPos.x = v4.x;
                    WorldPos.y = v4.y;

                    break;
                }

            }


            local_vertex_buffer_2D.push_back(WorldPos.x);
            local_vertex_buffer_2D.push_back(WorldPos.y);
            local_vertex_buffer_2D.push_back(z_coord2D);
            local_vertex_buffer_2D.push_back(uv.x);
            local_vertex_buffer_2D.push_back(uv.y);
            local_vertex_buffer_2D.push_back(col.x);
            local_vertex_buffer_2D.push_back(col.y);
            local_vertex_buffer_2D.push_back(col.z);
            local_vertex_buffer_2D.push_back(line_len);
            local_vertex_buffer_2D.push_back(thickness);
            local_vertex_buffer_2D.push_back(0.0f);
        }
        z_coord2D+=0.1;
    }

       void DrawCircle2D(vec2 center, float radius, vec3 col, float thickness)
    {

        for(int i=0;i<6;i++)
        {
            vec2 WorldPos;
            vec2 uv;

            switch(i)
            {
                case 0:
                {
                    uv.x =  -1;
                    uv.y = -1;

                    WorldPos.x = -1;
                    WorldPos.y = -1;


                    break;
                }

                case 1:
                {
                    uv.x = -1;
                    uv.y = 1;

                    WorldPos.x = -1;
                    WorldPos.y = 1;


                    break;
                }

                case 2:
                {
                    uv.x = 1;
                    uv.y = 1;

                    WorldPos.x = 1;
                    WorldPos.y = 1;

                    break;
                }

                case 3:
                {
                    uv.x =  -1;
                    uv.y = -1;

                    WorldPos.x = -1;
                    WorldPos.y = -1;

                    break;
                }

                case 4:
                {
                    uv.x = 1;
                    uv.y = 1;

                    WorldPos.x = 1;
                    WorldPos.y = 1;


                    break;
                }

                case 5:
                {
                    uv.x = 1;
                    uv.y = -1;

                    WorldPos.x = 1;
                    WorldPos.y = -1;

                    break;
                }

            }


            local_vertex_buffer_2D.push_back(WorldPos.x*radius + center.x);
            local_vertex_buffer_2D.push_back(WorldPos.y*radius+ center.y);
            local_vertex_buffer_2D.push_back(z_coord2D);
            local_vertex_buffer_2D.push_back(uv.x*2);
            local_vertex_buffer_2D.push_back(uv.y*2);
            local_vertex_buffer_2D.push_back(col.x);
            local_vertex_buffer_2D.push_back(col.y);
            local_vertex_buffer_2D.push_back(col.z);
            local_vertex_buffer_2D.push_back(radius);
            local_vertex_buffer_2D.push_back(thickness);
            local_vertex_buffer_2D.push_back(1.0f);
        }
        z_coord2D+=0.1;
    }




    void Render(RenderType renderType, camera camera_1)		                 //Actually calls glDrawElements
    {
        switch(renderType)
        {
            case DRAW_TRIANGLES_INDEX:
            {
                //Bind VAO
                VAO1.Bind();
                //create index buffer
                EBO EBO1(&local_index_buffer[0],local_index_buffer.size()*sizeof(GLuint));
                //bind VBO
                glBindBuffer(GL_ARRAY_BUFFER,VBO1);
                //Bind index buffer
                EBO1.Bind();
                //populate the allocated memory with local vertex buffer
                glBufferSubData(GL_ARRAY_BUFFER, 0, local_vertex_buffer.size()*sizeof(float) ,&local_vertex_buffer[0]);
                //Activate shader
                shaderProgram.Activate();
                //send camera for camera multiplication
                camera_1.Create_and_Send_Matrix(45.0f,0.1f,1000.0f,shaderProgram,"camMatrix",glm::mat4(1.0f));
                //glDrawArrays(GL_TRIANGLES,0,3);
                glDrawElements(GL_TRIANGLES,local_index_buffer.size(),GL_UNSIGNED_INT,nullptr);


                local_vertex_buffer.clear();
                local_index_buffer.clear();
                index_counter=0;

                break;
            }

            case DRAW_LINES:
            {

                //Bind VAO
                VAO_line.Bind();
                //Activate shader
                shaderProgram_line.Activate();
                //Bind VBO
                glBindBuffer(GL_ARRAY_BUFFER,VBO_line);
                //populate the allocated memory with local vertex buffer
                glBufferSubData(GL_ARRAY_BUFFER, 0, local_line_vertex_buffer.size()*sizeof(float) ,&local_line_vertex_buffer[0]);
                //send camera for camera multiplication
                camera_1.Create_and_Send_Matrix(45.0f,0.1f,1000.0f,shaderProgram_line,"camMatrix",glm::mat4(1.0f));
                //glDrawArrays(GL_TRIANGLES,0,3);
                glDrawArrays(GL_LINES,0,local_line_vertex_buffer.size());


                local_line_vertex_buffer.clear();
                break;
            }

            case DRAW_TRIANGLES:
            {
                //Bind VAO
                VAO_triangles.Bind();
                //bind VBO
                glBindBuffer(GL_ARRAY_BUFFER,VBO_triangles);
                //populate the allocated memory with local vertex buffer
                glBufferSubData(GL_ARRAY_BUFFER, 0, local_vertex_buffer_without_indices.size()*sizeof(float) ,&local_vertex_buffer_without_indices[0]);
                //Activate shader
                shaderProgram_triangles.Activate();
                //send camera for camera multiplication
                camera_1.Create_and_Send_Matrix(45.0f,0.1f,1000.0f,shaderProgram_triangles,"camMatrix",glm::mat4(1.0f));
                //glDrawArrays(GL_TRIANGLES,0,3);
                glDrawArrays(GL_TRIANGLES,0,local_vertex_buffer_without_indices.size());


                local_vertex_buffer_without_indices.clear();
                break;
            }

            case  DRAW_2D:
            {
                VAO_2D.Bind();
                glBindBuffer(GL_ARRAY_BUFFER,VBO_2D);
                glBufferSubData(GL_ARRAY_BUFFER, 0, local_vertex_buffer_2D.size()*sizeof(float) ,&local_vertex_buffer_2D[0]);
                shaderProgram_2D.Activate();
                camera_1.Create_and_Send_Matrix(45.0f,0.1f,1000.0f,shaderProgram_2D,"camMatrix",glm::mat4(1.0f));
                glDrawArrays(GL_TRIANGLES,0,local_vertex_buffer_2D.size());

                local_vertex_buffer_2D.clear();
                z_coord2D=0;
                break;

            }


        }

    }





};














