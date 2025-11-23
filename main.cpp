#include "imGui/imgui.h"
#include "imGui/imgui_impl_glfw.h"
#include "imGui/imgui_impl_opengl3.h"

#include<iostream>
#include<vector>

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

#include "Renderer.h"
#include "Collider.h"

using namespace glm;
using namespace std;


/**
    1. add pbrt
    2. add line rendering                                                            [DONE]
    3. create default grid                                                           [DONE]
    4. bake image to a frame buffer and render in an ImGui window                    [DONEish]
    5. nicer camera (mouse wheel zoom) and origin as point of rotation
    6. 2D Anti-aliasing                                                              [DONE]
    7. Encapsulate the Frame Buffer Code
    8. Mouse Selection and editing


**/


int width=1000;
int height=800;

float rectangleVertices[] ={
	// Coords    // texCoords
	 1.0f, -1.0f,  1.0f, 0.0f,
	-1.0f, -1.0f,  0.0f, 0.0f,
	-1.0f,  1.0f,  0.0f, 1.0f,

	 1.0f,  1.0f,  1.0f, 1.0f,
	 1.0f, -1.0f,  1.0f, 0.0f,
	-1.0f,  1.0f,  0.0f, 1.0f
};




camera camera_1(1000,800,glm::vec3(-25.0f,10.0f,50.0f));

// 36 vertices * 3 components (x, y, z)
float cubeVertices_noIndex[] = {
     // Front face (z = +2.5)
    -2.5f, -2.5f,  2.5f,
     2.5f, -2.5f,  2.5f,
     2.5f,  2.5f,  2.5f,
     2.5f,  2.5f,  2.5f,
    -2.5f,  2.5f,  2.5f,
    -2.5f, -2.5f,  2.5f,

    // Back face (z = -2.5)
     2.5f, -2.5f, -2.5f,
    -2.5f, -2.5f, -2.5f,
    -2.5f,  2.5f, -2.5f,
    -2.5f,  2.5f, -2.5f,
     2.5f,  2.5f, -2.5f,
     2.5f, -2.5f, -2.5f,

    // Left face (x = -2.5)
    -2.5f, -2.5f, -2.5f,
    -2.5f, -2.5f,  2.5f,
    -2.5f,  2.5f,  2.5f,
    -2.5f,  2.5f,  2.5f,
    -2.5f,  2.5f, -2.5f,
    -2.5f, -2.5f, -2.5f,

    // Right face (x = +2.5)
     2.5f, -2.5f,  2.5f,
     2.5f, -2.5f, -2.5f,
     2.5f,  2.5f, -2.5f,
     2.5f,  2.5f, -2.5f,
     2.5f,  2.5f,  2.5f,
     2.5f, -2.5f,  2.5f,

    // Top face (y = +2.5)
    -2.5f,  2.5f,  2.5f,
     2.5f,  2.5f,  2.5f,
     2.5f,  2.5f, -2.5f,
     2.5f,  2.5f, -2.5f,
    -2.5f,  2.5f, -2.5f,
    -2.5f,  2.5f,  2.5f,

    // Bottom face (y = -2.5)
    -2.5f, -2.5f, -2.5f,
     2.5f, -2.5f, -2.5f,
     2.5f, -2.5f,  2.5f,
     2.5f, -2.5f,  2.5f,
    -2.5f, -2.5f,  2.5f,
    -2.5f, -2.5f, -2.5f
};

float cubeNormals[] = {
    // Front (+Z)
     0.0f,  0.0f,  1.0f,
     0.0f,  0.0f,  1.0f,
     0.0f,  0.0f,  1.0f,
     0.0f,  0.0f,  1.0f,
     0.0f,  0.0f,  1.0f,
     0.0f,  0.0f,  1.0f,

    // Back (-Z)
     0.0f,  0.0f, -1.0f,
     0.0f,  0.0f, -1.0f,
     0.0f,  0.0f, -1.0f,
     0.0f,  0.0f, -1.0f,
     0.0f,  0.0f, -1.0f,
     0.0f,  0.0f, -1.0f,

    // Left (-X)
    -1.0f,  0.0f,  0.0f,
    -1.0f,  0.0f,  0.0f,
    -1.0f,  0.0f,  0.0f,
    -1.0f,  0.0f,  0.0f,
    -1.0f,  0.0f,  0.0f,
    -1.0f,  0.0f,  0.0f,

    // Right (+X)
     1.0f,  0.0f,  0.0f,
     1.0f,  0.0f,  0.0f,
     1.0f,  0.0f,  0.0f,
     1.0f,  0.0f,  0.0f,
     1.0f,  0.0f,  0.0f,
     1.0f,  0.0f,  0.0f,

    // Top (+Y)
     0.0f,  1.0f,  0.0f,
     0.0f,  1.0f,  0.0f,
     0.0f,  1.0f,  0.0f,
     0.0f,  1.0f,  0.0f,
     0.0f,  1.0f,  0.0f,
     0.0f,  1.0f,  0.0f,

    // Bottom (-Y)
     0.0f, -1.0f,  0.0f,
     0.0f, -1.0f,  0.0f,
     0.0f, -1.0f,  0.0f,
     0.0f, -1.0f,  0.0f,
     0.0f, -1.0f,  0.0f,
     0.0f, -1.0f,  0.0f
};





//had to make an external function because it was giving linking errors when i tried to to use glfwgetkey() inside the camera class
void scroll_callback(GLFWwindow* window, double xoffset, double yoffset)
{
    // Handle scroll input here
    // yoffset will be positive for scrolling up, negative for scrolling down
    // xoffset will be for horizontal scrolling, if supported by the device

    if(yoffset>0) //forward
    {
        camera_1.Position+= camera_1.speed * camera_1.Orientation;
    }

    else if(yoffset<0)
    {
        camera_1.Position+= camera_1.speed * -camera_1.Orientation;
    }
}

void Input(camera &c,GLFWwindow* window){

if(glfwGetKey(window,GLFW_KEY_W)==GLFW_PRESS) //forward
{
    c.Position+= c.speed * c.Orientation;
}
if(glfwGetKey(window,GLFW_KEY_A)==GLFW_PRESS) //left
{
    c.Position+= c.speed * -glm::normalize(glm::cross(c.Orientation,c.Up));
}
if(glfwGetKey(window,GLFW_KEY_S)==GLFW_PRESS) //Back
{
    c.Position+= c.speed * -c.Orientation;
}
if(glfwGetKey(window,GLFW_KEY_D)==GLFW_PRESS) //Right
{
    c.Position+= c.speed * glm::normalize(glm::cross(c.Orientation,c.Up));
}
if(glfwGetKey(window,GLFW_KEY_R)==GLFW_PRESS) //Up
{
    c.Position+= c.speed * c.Up;
}
if(glfwGetKey(window,GLFW_KEY_F)==GLFW_PRESS)  //Down
{
    c.Position+= c.speed * -c.Up;
}

if(glfwGetKey(window,GLFW_KEY_L)==GLFW_PRESS)  //Down
{
  c.Orientation = glm::rotate(c.Orientation, glm::radians(-3.14f/12.0f), c.Up);}

if(glfwGetKey(window,GLFW_KEY_J)==GLFW_PRESS)  //Down
{
  c.Orientation = glm::rotate(c.Orientation, glm::radians(3.14f/12.0f), c.Up);
}

if(glfwGetKey(window,GLFW_KEY_I)==GLFW_PRESS)  //Down
{
  c.Orientation = glm::rotate(c.Orientation, glm::radians(3.14f/12.0f), glm::normalize(glm::cross(c.Orientation,c.Up)));
}
if(glfwGetKey(window,GLFW_KEY_K)==GLFW_PRESS)  //Down
{
  c.Orientation = glm::rotate(c.Orientation, glm::radians(3.14f/12.0f), -glm::normalize(glm::cross(c.Orientation,c.Up)));
}

// Handles mouse inputs
	if (glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_LEFT) == GLFW_PRESS)
	{
		// Hides mouse cursor
		glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_HIDDEN);

		// Prevents camera from jumping on the first click
		if (c.firstClick)
		{
			glfwSetCursorPos(window, (width / 2), (height / 2));
			c.firstClick = false;
		}

		// Stores the coordinates of the cursor
		double mouseX;
		double mouseY;
		// Fetches the coordinates of the cursor
		glfwGetCursorPos(window, &mouseX, &mouseY);

		// Normalizes and shifts the coordinates of the cursor such that they begin in the middle of the screen
		// and then "transforms" them into degrees
		float rotX = c.senstivity * (float)(mouseY - (height / 2)) / height;
		float rotY = c.senstivity * (float)(mouseX - (width / 2)) / width;

		// Calculates upcoming vertical change in the Orientation
		glm::vec3 newOrientation = glm::rotate(c.Orientation, glm::radians(-rotX), glm::normalize(glm::cross(c.Orientation, c.Up)));

		// Decides whether or not the next vertical Orientation is legal or not
		if (abs(glm::angle(newOrientation, c.Up) - glm::radians(90.0f)) <= glm::radians(85.0f))
		{
			c.Orientation = newOrientation;
		}

		// Rotates the Orientation left and right
		c.Orientation = glm::rotate(c.Orientation, glm::radians(-rotY), c.Up);

		// Sets mouse cursor to the middle of the screen so that it doesn't end up roaming around
		glfwSetCursorPos(window, (width / 2), (height / 2));
	}
	else if (glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_LEFT) == GLFW_RELEASE)
	{
		// Unhides cursor since camera is not looking around anymore
		glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
		// Makes sure the next time the camera looks around it doesn't jump
		c.firstClick = true;
	}





}

float thickness =0.2;
float radius = 5.0f;
int main()
{
      //==Window viewing stuff=======================================
   //initialize glfw
    glfwInit();
   //Tell GLFW which version we are using and compatibility (core)
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR,3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR,3);
    glfwWindowHint(GLFW_OPENGL_PROFILE,GLFW_OPENGL_CORE_PROFILE);
    //Create a window by using a GLFwindow object
    GLFWwindow *window =glfwCreateWindow(width,height,"3D Engine",NULL,NULL);
     //Make the created window the current window
    glfwMakeContextCurrent(window);
    //Load glad to configure OpenGL
    gladLoadGL();
    //viewport
    glViewport(0, 0, width, height);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    //================================================================


    //=====Timing Logic===============================================
    double prevTime=glfwGetTime();
    double currentTime=0.0f;
    double Time=0.0f;




    //=====ImGUI init=================================================
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO(); (void)io;
    ImGui::StyleColorsDark();
    ImGui_ImplGlfw_InitForOpenGL(window,true);
    ImGui_ImplOpenGL3_Init("#version 330");


    //======App variables here========================================
    float bg_r=0.0f;
    float bg_g=0.0f;
    float bg_b=0.0f;
    float bg_a=1.0f;

    int cube_max=6;


    vector<Collider>collider_arr;

    //instantiate renderer
    Renderer myRenderer;
    myRenderer.init_renderer(4000);
    //Depth buffer (like painters Algorithm)
    glEnable(GL_DEPTH_TEST);

    glfwSetScrollCallback(window, scroll_callback);


    Collider gizmo(vec3(0.0,2.5,0.0),CubeGenerator(),CubeIndices());

    float lineLen=100;
    int grid_scale=5;
    vec3 gridCol(0.3);


   //Make the Shaders for Frame Buffer=========================================
    shader framebufferProgram("VertexShader_FrameBuffer.txt", "FragmentShader_FrameBuffer.txt");

    //Frame Buffer code===========================================================
    //create an unsigned int
    unsigned int FBO;
    //generate a framebuffer
    glGenFramebuffers(1,&FBO);
    //Bind the framebuffer
    glBindFramebuffer(GL_FRAMEBUFFER,FBO);

    //Now create a texture to wrap on the frame buffer
    unsigned int framebufferTexture;
    glGenTextures(1,&framebufferTexture);
    glBindTexture(GL_TEXTURE_2D,framebufferTexture);
    glTexImage2D(GL_TEXTURE_2D,0,GL_RGB,width,height,0,GL_RGB,GL_UNSIGNED_BYTE,NULL); //Properly study this from the docs??


    //set the parameters
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER,GL_NEAREST);    //specifies to openGl that it should use nearest neighbor algorithm to handle when texture is minimized.
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER,GL_NEAREST);    //specifies to openGl that it should use nearest neighbor algorithm to handle when texture is magnified.
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S,GL_CLAMP_TO_EDGE);  //specifies to openGl that it should clamp the texture to the edge of the screen.
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T,GL_CLAMP_TO_EDGE);  //specifies to openGl that it should clamp the texture to the edge of the screen.


    //Attach the texture to the framebuffer
    glFramebufferTexture2D(GL_FRAMEBUFFER,GL_COLOR_ATTACHMENT0,GL_TEXTURE_2D,framebufferTexture,0);


    //Texture can be accessed from shader!!


    //NOW create a renderbuffer(what is that?) to store the depth and stencil buffer
    unsigned int RBO;
    glGenRenderbuffers(1,&RBO);
    glBindRenderbuffer(GL_RENDERBUFFER,RBO);
    glRenderbufferStorage(GL_RENDERBUFFER,GL_DEPTH24_STENCIL8,width,height);
    glFramebufferRenderbuffer(GL_FRAMEBUFFER,GL_DEPTH_STENCIL_ATTACHMENT,GL_RENDERBUFFER,RBO); //this attaches the renderbuffer to the frambuffer..?


    //some error checkng also but naah
    auto fboStatus = glCheckFramebufferStatus(GL_FRAMEBUFFER);
    if (fboStatus != GL_FRAMEBUFFER_COMPLETE)
    std::cout << "Framebuffer error: " << fboStatus << std::endl;


    //make its VAO and VBOs

    unsigned int rectVAO, rectVBO;

    glGenVertexArrays(1, &rectVAO);
    glGenBuffers(1, &rectVBO);

    glBindVertexArray(rectVAO);
    glBindBuffer(GL_ARRAY_BUFFER, rectVBO);

    glBufferData(GL_ARRAY_BUFFER, sizeof(rectangleVertices), &rectangleVertices, GL_STATIC_DRAW); //this is new... nevermind its in the VBO constructor

    //Link attribte stuff

    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)0);

    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)(2 * sizeof(float)));

    // send texture to the fragment shader
    framebufferProgram.Activate();
    glUniform1i(glGetUniformLocation(framebufferProgram.ID, "screenTexture"), 0);

    //=====================================================









    while(!glfwWindowShouldClose(window)){
    // Timing (this strategy new )
    currentTime=glfwGetTime();
    Time=currentTime-prevTime;

   // Bind the custom framebuffer before clearing the screen etc
    glBindFramebuffer(GL_FRAMEBUFFER, FBO);

    //clear screen with desired color
     glClearColor(bg_r,bg_g,bg_b,bg_a);
     glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
     // Enable depth testing since it's disabled when drawing the framebuffer rectangle
     glEnable(GL_DEPTH_TEST);
     if(!io.WantCaptureMouse)
     {
        //camera input
        Input(camera_1,window);
     }
     //init ImGui new frame=============
     ImGui_ImplOpenGL3_NewFrame();
     ImGui_ImplGlfw_NewFrame();
     ImGui::NewFrame();
     //================================

     /** All of the OpenGL rendering here **/
     //----------------Draw Grid and Gizmo ----------------
      //draw the gizmo
      myRenderer.Draw(cubeVertices_noIndex ,sizeof(cubeVertices_noIndex)/sizeof(float) ,cubeNormals,gizmo.position,vec3(0.8,0.8,0.8 ),0,vec3(1));
      //draw lines
      myRenderer.DrawLine(vec3(-lineLen,0,0),vec3(lineLen,0,0),vec3(0.9,0.2,0),gridCol);
     // myRenderer.DrawLine(vec3(0,-lineLen,0),vec3(0,lineLen,0),vec3(0,0,1),gridCol);
      myRenderer.DrawLine(vec3(0,0,-lineLen),vec3(0,0,lineLen),vec3(0.3,0.8,0.0),gridCol);

      for(int i=0;i<21  ;i++)
      {
        myRenderer.DrawLine(vec3(-lineLen,0,-i*grid_scale),vec3(lineLen,0,-i*grid_scale),gridCol,gridCol);
        myRenderer.DrawLine(vec3(-lineLen,0,i*grid_scale),vec3(lineLen,0,i*grid_scale),gridCol,gridCol);

        myRenderer.DrawLine(vec3(i*grid_scale,0,-lineLen),vec3(i*grid_scale,0,lineLen),gridCol,gridCol);
        myRenderer.DrawLine(vec3(-i*grid_scale,0,-lineLen),vec3(-i*grid_scale,0,lineLen),gridCol,gridCol);
      }


      //Draw 2D lines
      myRenderer.DrawLine2D(vec2(-1,6),vec2(4,6),vec3(1.0f, 0.5f, 0.2f),thickness);
      myRenderer.DrawLine2D(vec2(4,6),vec2(4,11),vec3(1.0f, 0.5f, 0.2f),thickness);
      myRenderer.DrawLine2D(vec2(4,11),vec2(-1,11),vec3(1.0f, 0.5f, 0.2f),thickness);
      myRenderer.DrawLine2D(vec2(-1,11),vec2(-1,6),vec3(1.0f, 0.5f, 0.2f),thickness);


      myRenderer.DrawLine2D(vec2(8,6),vec2(11,11),vec3(1.0f, 0.5f, 0.2f),thickness);
      myRenderer.DrawLine2D(vec2(11,11),vec2(14,6),vec3(1.0f, 0.5f, 0.2f),thickness);
      myRenderer.DrawLine2D(vec2(14,6),vec2(8,6),vec3(1.0f, 0.5f, 0.2f),thickness);


      myRenderer.DrawLine2D(vec2(-5,6),vec2(-9,11),vec3(1.0f, 0.5f, 0.2f),thickness);
      myRenderer.DrawLine2D(vec2(-9,6),vec2(-5,11),vec3(1.0f, 0.5f, 0.2f),thickness);
      myRenderer.DrawCircle2D(vec2(-14,8.5),radius,vec3(1.0f, 0.5f, 0.2f),thickness);



    //render all the colliders in the array
    for(int i=0;i<collider_arr.size();i++)
    myRenderer.Draw(&collider_arr[i].vertices[0],collider_arr[i].vertices.size(),(int*)&collider_arr[i].indices[0],collider_arr[i].indices.size(),collider_arr[i].position);

    //call Render
    myRenderer.Render(DRAW_LINES,camera_1);
    myRenderer.Render(DRAW_TRIANGLES_INDEX,camera_1);
    myRenderer.Render(DRAW_TRIANGLES,camera_1);
    myRenderer.Render(DRAW_2D,camera_1);



     // Bind the default framebuffer and draw the textured rectangle over the screen==================
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
    // Draw the framebuffer rectangle
//    framebufferProgram.Activate();
//    glBindVertexArray(rectVAO);
//    glDisable(GL_DEPTH_TEST); // prevents framebuffer rectangle from being discarded
//    glBindTexture(GL_TEXTURE_2D, framebufferTexture);
//    glDrawArrays(GL_TRIANGLES, 0, 6);
    //=============================================









     /** All of the ImGui rendereing here **/
     ImGui::Begin("Gizmo Controls");
     ImGui::SliderFloat("X",&gizmo.position.x,-20.0f,20.0f);
     ImGui::SliderFloat("Y",&gizmo.position.y,-20.0f,20.0f);
     ImGui::SliderFloat("Z",&gizmo.position.z,-20.0f,20.0f);

     if (ImGui::Button(" generate cube ")) // Create a button
     {
        collider_arr.push_back(Collider(gizmo.position,CubeGenerator(),CubeIndices()));
     }

     if(ImGui::Button(" generate plane "))
     {
        collider_arr.push_back(Collider(gizmo.position,PlaneGenerator(),PlaneIndices()));
     }
     ImGui::SliderFloat("thickness",&thickness,0.0f,0.8f);
     ImGui::SliderFloat("radius",&radius,0.0f,10.0f);

     ImGui::End();


     ImGui::Begin("Objects");

        ImGui::BeginChild("Objects List");

        for(int i=0;i<collider_arr.size();i++)
        {
           char heading[20];
           sprintf(heading,"collider %d",i);
            if (ImGui::CollapsingHeader(heading))
            {
                 ImGui::PushID(i); //for unique x ,y,z
                 ImGui::SliderFloat("X",&collider_arr[i].position.x,-20.0f,20.0f);
                 ImGui::SliderFloat("Y",&collider_arr[i].position.y,-20.0f,20.0f);
                 ImGui::SliderFloat("Z",&collider_arr[i].position.z,-20.0f,20.0f);
                 ImGui::PopID(); //for unique x ,y,z
            }
        }

         ImGui::EndChild();




     ImGui::End();

     ImGui::Begin("Scene");

      ImGui::GetWindowDrawList()->AddImage
      ((void *)framebufferTexture,
       ImVec2(ImGui::GetCursorScreenPos()),
       ImVec2(ImGui::GetCursorScreenPos().x + 800,
              ImGui::GetCursorScreenPos().y + 800),
       ImVec2(0, 1),
       ImVec2(1, 0)
       );
      ImGui::End();

    //========================================================







     //call ImGui Render
     ImGui::Render();
     ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

    //Swap the Buffers
       glfwSwapBuffers(window);
    //Take care of events
      glfwPollEvents();
    }
    //==========================================================================================================
      ImGui_ImplOpenGL3_Shutdown();
      ImGui_ImplGlfw_Shutdown();
      ImGui::DestroyContext();



    return 0;
}
