#include<glad/glad.h>
#include<GLFW/glfw3.h>
#include<iostream>  
#include<glm/glm.hpp>
#include<vector>
#include"Shader.h"
#include"Common_Lib.h"
#include"Camera.h"
#include"Mesh.h"  
#include"SphereData.hpp"

#define STB_IMAGE_IMPLEMENTATION
#include<stb_image.h>

#define Width 1200
#define Height 1200 
#define Gravity -9.8f
#define PI 3.14
#define Log(x) std::cout<<x<<std::endl;


#pragma region GlobalVariables

const float Rad2Deg = 57.29f;
const float Deg2Rad = 0.01745f;
float red, green, blue;
bool flipColor;
float angleinDegrees = 0.0f;
float mixValue = 0.0f;
int pointIndex = -1;

glm::vec3 redColor = glm::vec3(1.0f, 0.0f, 0.0f);  // 0 to 1
glm::vec3 orangeColor = glm::vec3(1.0f, 0.5f, 0.0f);
glm::vec3 whiteColor = glm::vec3(1.0f, 1.0f, 1.0f);
glm::vec3 parrotGreenColor = glm::vec3(0.267f, 0.902f, 0.271f);
glm::vec3 blueColor = glm::vec3(0.0f, 0.0f, 11.0f);

double worldX, worldY,prevX,prevY;
std::vector<glm::vec3> points;

double currentFrameTime = 0.0f;
double prevFrameTime = 0.0f;
double delta = 0.0f;
int frameCounter = 0;
float timer = 0.0f;

//mouse
glm::vec2 mousePrev = glm::vec2(0.0f);
glm::vec2 mouseCurrent = glm::vec2(0.0f);
glm::vec2 mouseDelta = glm::vec2(0.0f);

//light
glm::vec3 lightPos;
glm::vec3 lightCol = glm::vec3(1.0f);
float lightSpeed = 25.0f;
#pragma endregion

#pragma region FwdDeclaration

void cursor_position_callback(GLFWwindow* window, double xpos, double ypos)
{
    //Log("mouse screen pos : " << xpos << " , "<<ypos);
   
    worldX = xpos;
    worldY = ypos;

}
void mouse_button_callback(GLFWwindow* window, int button, int action, int mods)
{
}

void key_callback(GLFWwindow* window, int key, int scancode, int action, int mods)
{
    if (key == GLFW_KEY_SPACE && action == GLFW_PRESS)
    {
        mixValue = mixValue == 1 ? 0 : 1;

        /* mixValue += 0.1f;
         if (mixValue > 1.0f)
             mixValue = 0.0f;*/
    }
   
}
void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
    glViewport(0, 0, width, height);
}
void LoadTexture(unsigned int& texture, const char* path)
{
    int width, height, nrChannels;

    unsigned char* data = stbi_load(path, &width, &height, &nrChannels, 0);
    Log("nrChannels in texture : " << nrChannels);
    //generating texture object
    glGenTextures(1, &texture);

    //selecting/binding the current texture
    glBindTexture(GL_TEXTURE_2D, texture);
    //wrap settings 
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    //creating the 2D texture and passing the data into it 
    if (data)
    {
        Log("Loaded Texture : " << path);
        switch (nrChannels)
        {
        case 3:
            glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
            break;
        case 4:
            glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);
            break;
        default:
            break;
        }
        glGenerateMipmap(GL_TEXTURE_2D);
    }
    else
    {
        Log("Failed to Load Texture : " << path);

    }


    //unloading the data object;
    stbi_image_free(data);
}
void LoadCubeMapTexture(unsigned int& texture, std::vector<std::string> texture_faces)
{
    //generating texture object
    glGenTextures(1, &texture);

    //selecting/binding the current texture
    glBindTexture(GL_TEXTURE_CUBE_MAP, texture);

    int width, height, nrChannels;

    unsigned char* data;

    for (int i = 0;i < texture_faces.size();i++)
    {
        data = stbi_load(texture_faces[i].c_str(), &width, &height, &nrChannels, 0);
        if (data)
        {
            glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_X+i, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
            Log("Loaded Texture : " << texture_faces[i].c_str());
                
        }
        else
        {
            Log("Failed to Load Texture : " << texture_faces[i].c_str());
        }
        stbi_image_free(data);
    }

    //filters
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
   
    //wrap settings 
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);
}
void FPSCounter(GLFWwindow* window)
{
    prevFrameTime = currentFrameTime;
    currentFrameTime = glfwGetTime();
    delta = currentFrameTime - prevFrameTime;
    frameCounter++;
    timer += delta;
    if (timer >= 1.0f)
    {
        std::string title = "CG Class | FPS : " +
            std::to_string(frameCounter) + " | delta : " + std::to_string(delta);
        glfwSetWindowTitle(window, title.c_str());
        frameCounter = 0;
        timer = 0;
    }
}
void CameraInputs(Camera &cam,GLFWwindow* window)
{
    //camera inputs
    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
    {
        cam.ProcessKeyboard(FORWARD, delta);
    }
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
    {
        cam.ProcessKeyboard(BACKWARD, delta);
    }
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
    {
        cam.ProcessKeyboard(LEFT, delta);
    }
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
    {
        cam.ProcessKeyboard(RIGHT, delta);
    }
    if (glfwGetKey(window, GLFW_KEY_Q) == GLFW_PRESS)
    {
        cam.ProcessKeyboard(DOWN, delta);
    }
    if (glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS)
    {
        cam.ProcessKeyboard(UP, delta);
    }

    double mouseDeltaX = worldX - prevX;
    double mouseDeltaY = prevY - worldY;
    prevX = worldX;
    prevY = worldY;
    cam.ProcessMouseMovement(mouseDeltaX, mouseDeltaY);
   

    if (glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_2) == GLFW_PRESS)
    {

        
    }
}
void LightInput(GLFWwindow* window)
{
    if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS)
    {
        lightPos.y += 0.1f*delta*lightSpeed;
    }
    if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS)
    {
        lightPos.y -= 0.1f * delta * lightSpeed;

    }
    if (glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS)
    {
        lightPos.x -= 0.1f * delta * lightSpeed;

    }
    if (glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS)
    {
        lightPos.x += 0.1f * delta * lightSpeed;

    }
}
#pragma endregion


int main(void)
{

#pragma region WindowCreation
    GLFWwindow* window;

    /* Initialize the library */
    if (!glfwInit())
        return -1;

    /* Create a windowed mode window and its OpenGL context */
    window = glfwCreateWindow(Width, Height, "CG_class_csgd", NULL, NULL);
    if (!window)
    {
        glfwTerminate();
        return -1;
    }

    /* Make the window's context current */
    glfwMakeContextCurrent(window);

    //key press callback
    glfwSetKeyCallback(window, key_callback);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

    //mousepress and cursor pos
    glfwSetCursorPosCallback(window, cursor_position_callback);
    glfwSetMouseButtonCallback(window, mouse_button_callback);
    glfwSetInputMode(window, GLFW_STICKY_KEYS, GLFW_TRUE);
    //glad loader
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        std::cout << "Failed to initialize GLAD" << std::endl;
        return -1;
    }
    glfwSwapInterval(1);
#pragma endregion

#pragma region ShaderSetup

    //triangle winding order - clockwise /anti clockwise point orientation

    float vertices[] = {
        //pos              //col            //texCoords - (u,v)  or (s,t)
       0.5f,  0.5f, 0.0f,  1.0f,0.0f,0.0f,  1.0f,1.0f,  // top right - 0 
       0.5f, -0.5f, 0.0f,  0.0f,1.0f,0.0f,  1.0f,0.0f,  // bottom right - 1
      -0.5f, -0.5f, 0.0f,  1.0f,1.0f,1.0f,  0.0f,0.0f,  // bottom left - 2
      -0.5f,  0.5f, 0.0f,  0.0f,0.0f,1.0f,  0.0f,1.0f,  // top left - 3
    };
    unsigned int indices[] = {  // note that we start from 0!
        0, 1, 3,   // first triangle
        1, 2, 3,   // second triangle
    };


    std::vector<float> cubeVertices = {
        // ===== FRONT FACE =====
        //    position           uv
        -0.5f, -0.5f,  0.5f,     0.0f, 0.0f,
         0.5f, -0.5f,  0.5f,     1.0f, 0.0f,
         0.5f,  0.5f,  0.5f,     1.0f, 1.0f,
        -0.5f,  0.5f,  0.5f,     0.0f, 1.0f,

        // ===== BACK FACE =====
        -0.5f, -0.5f, -0.5f,     1.0f, 0.0f,
         0.5f, -0.5f, -0.5f,     0.0f, 0.0f,
         0.5f,  0.5f, -0.5f,     0.0f, 1.0f,
        -0.5f,  0.5f, -0.5f,     1.0f, 1.0f,

        // ===== LEFT FACE =====
        -0.5f, -0.5f, -0.5f,     0.0f, 0.0f,
        -0.5f, -0.5f,  0.5f,     1.0f, 0.0f,
        -0.5f,  0.5f,  0.5f,     1.0f, 1.0f,
        -0.5f,  0.5f, -0.5f,     0.0f, 1.0f,

        // ===== RIGHT FACE =====
         0.5f, -0.5f, -0.5f,     1.0f, 0.0f,
         0.5f, -0.5f,  0.5f,     0.0f, 0.0f,
         0.5f,  0.5f,  0.5f,     0.0f, 1.0f,
         0.5f,  0.5f, -0.5f,     1.0f, 1.0f,

         // ===== TOP FACE =====
         -0.5f,  0.5f,  0.5f,     0.0f, 1.0f,
          0.5f,  0.5f,  0.5f,     1.0f, 1.0f,
          0.5f,  0.5f, -0.5f,     1.0f, 0.0f,
         -0.5f,  0.5f, -0.5f,     0.0f, 0.0f,

         // ===== BOTTOM FACE =====
         -0.5f, -0.5f,  0.5f,     0.0f, 0.0f,
          0.5f, -0.5f,  0.5f,     1.0f, 0.0f,
          0.5f, -0.5f, -0.5f,     1.0f, 1.0f,
         -0.5f, -0.5f, -0.5f,     0.0f, 1.0f
    };

    std::vector<unsigned int> cubeIndices = {
        // FRONT
        0, 1, 2,  2, 3, 0,

        // BACK
        4, 5, 6,  6, 7, 4,

        // LEFT
        8, 9, 10, 10, 11, 8,

        // RIGHT
        12, 13, 14, 14, 15, 12,

        // TOP
        16, 17, 18, 18, 19, 16,

        // BOTTOM
        20, 21, 22, 22, 23, 20
    };

    //cube - pos,normal,uv
    std::vector<float> cubeVertices2 = {
        // ===== FRONT FACE (normal: 0, 0, 1) =====
    //    position              normal           uv
    -0.5f, -0.5f,  0.5f,    0.0f, 0.0f, 1.0f,    0.0f, 0.0f,
     0.5f, -0.5f,  0.5f,    0.0f, 0.0f, 1.0f,    1.0f, 0.0f,
     0.5f,  0.5f,  0.5f,    0.0f, 0.0f, 1.0f,    1.0f, 1.0f,
    -0.5f,  0.5f,  0.5f,    0.0f, 0.0f, 1.0f,    0.0f, 1.0f,

    // ===== BACK FACE (normal: 0, 0, -1) =====
    -0.5f, -0.5f, -0.5f,    0.0f, 0.0f, -1.0f,   1.0f, 0.0f,
     0.5f, -0.5f, -0.5f,    0.0f, 0.0f, -1.0f,   0.0f, 0.0f,
     0.5f,  0.5f, -0.5f,    0.0f, 0.0f, -1.0f,   0.0f, 1.0f,
    -0.5f,  0.5f, -0.5f,    0.0f, 0.0f, -1.0f,   1.0f, 1.0f,

    // ===== LEFT FACE (normal: -1, 0, 0) =====
    -0.5f, -0.5f, -0.5f,    -1.0f, 0.0f, 0.0f,   0.0f, 0.0f,
    -0.5f, -0.5f,  0.5f,    -1.0f, 0.0f, 0.0f,   1.0f, 0.0f,
    -0.5f,  0.5f,  0.5f,    -1.0f, 0.0f, 0.0f,   1.0f, 1.0f,
    -0.5f,  0.5f, -0.5f,    -1.0f, 0.0f, 0.0f,   0.0f, 1.0f,

    // ===== RIGHT FACE (normal: 1, 0, 0) =====
     0.5f, -0.5f, -0.5f,    1.0f, 0.0f, 0.0f,    1.0f, 0.0f,
     0.5f, -0.5f,  0.5f,    1.0f, 0.0f, 0.0f,    0.0f, 0.0f,
     0.5f,  0.5f,  0.5f,    1.0f, 0.0f, 0.0f,    0.0f, 1.0f,
     0.5f,  0.5f, -0.5f,    1.0f, 0.0f, 0.0f,    1.0f, 1.0f,

     // ===== TOP FACE (normal: 0, 1, 0) =====
     -0.5f,  0.5f,  0.5f,    0.0f, 1.0f, 0.0f,    0.0f, 1.0f,
      0.5f,  0.5f,  0.5f,    0.0f, 1.0f, 0.0f,    1.0f, 1.0f,
      0.5f,  0.5f, -0.5f,    0.0f, 1.0f, 0.0f,    1.0f, 0.0f,
     -0.5f,  0.5f, -0.5f,    0.0f, 1.0f, 0.0f,    0.0f, 0.0f,

     // ===== BOTTOM FACE (normal: 0, -1, 0) =====
     -0.5f, -0.5f,  0.5f,    0.0f, -1.0f, 0.0f,   0.0f, 0.0f,
      0.5f, -0.5f,  0.5f,    0.0f, -1.0f, 0.0f,   1.0f, 0.0f,
      0.5f, -0.5f, -0.5f,    0.0f, -1.0f, 0.0f,   1.0f, 1.0f,
     -0.5f, -0.5f, -0.5f,    0.0f, -1.0f, 0.0f,   0.0f, 1.0f
    };

    std::vector<float> planeVertices = {
     -0.5f, 0.0f,  0.5f,    0.0f, 1.0f, 0.0f,   0.0f, 0.0f,//0
      0.5f, 0.0f,  0.5f,    0.0f, 1.0f, 0.0f,   1.0f, 0.0f,//1
      0.5f, 0.0f, -0.5f,    0.0f, 1.0f, 0.0f,   1.0f, 1.0f,//2
     -0.5f, 0.0f, -0.5f,    0.0f, 1.0f, 0.0f,   0.0f, 1.0f //3
    };

    std::vector<unsigned int> planeIndices = {
        0, 1, 2,  
        2, 3, 0
    };

    std::vector<float> pyramidVertices = {

        //bottom face
     -0.5f, -0.5f,  0.5f,    0.0f, 1.0f, 0.0f,   0.0f, 0.0f,//0
      0.5f, -0.5f,  0.5f,    0.0f, 1.0f, 0.0f,   1.0f, 0.0f,//1
      0.5f, -0.5f, -0.5f,    0.0f, 1.0f, 0.0f,   1.0f, 1.0f,//2
     -0.5f, -0.5f, -0.5f,    0.0f, 1.0f, 0.0f,   0.0f, 1.0f, //3

      0.0f,  0.5f,  0.0f,    0.0f, 1.0f, 0.0f,   0.5f, 0.5f //4
    };
    //sphere
    auto sphereData = GenerateSphere(1.0f, 8, 8);

    //skybox vertices
    float skyboxVertices[] = {
        // positions          
        -1.0f,  1.0f, -1.0f,
        -1.0f, -1.0f, -1.0f,
         1.0f, -1.0f, -1.0f,
         1.0f, -1.0f, -1.0f,
         1.0f,  1.0f, -1.0f,
        -1.0f,  1.0f, -1.0f,

        -1.0f, -1.0f,  1.0f,
        -1.0f, -1.0f, -1.0f,
        -1.0f,  1.0f, -1.0f,
        -1.0f,  1.0f, -1.0f,
        -1.0f,  1.0f,  1.0f,
        -1.0f, -1.0f,  1.0f,

         1.0f, -1.0f, -1.0f,
         1.0f, -1.0f,  1.0f,
         1.0f,  1.0f,  1.0f,
         1.0f,  1.0f,  1.0f,
         1.0f,  1.0f, -1.0f,
         1.0f, -1.0f, -1.0f,

        -1.0f, -1.0f,  1.0f,
        -1.0f,  1.0f,  1.0f,
         1.0f,  1.0f,  1.0f,
         1.0f,  1.0f,  1.0f,
         1.0f, -1.0f,  1.0f,
        -1.0f, -1.0f,  1.0f,

        -1.0f,  1.0f, -1.0f,
         1.0f,  1.0f, -1.0f,
         1.0f,  1.0f,  1.0f,
         1.0f,  1.0f,  1.0f,
        -1.0f,  1.0f,  1.0f,
        -1.0f,  1.0f, -1.0f,

        -1.0f, -1.0f, -1.0f,
        -1.0f, -1.0f,  1.0f,
         1.0f, -1.0f, -1.0f,
         1.0f, -1.0f, -1.0f,
        -1.0f, -1.0f,  1.0f,
         1.0f, -1.0f,  1.0f
    };

#pragma region  CubeBuffers

    std::vector<unsigned int> pyramidIndices = {
        0, 1, 2,
        2, 3, 0,
        1,2,4,
        2,3,4,
        3,0,4,
        0,1,4
    };

    std::vector<Attribute> posNormalUVAttribute =
    {
        {3,0},{3,3,},{2,6}
    };
    std::vector<Attribute> posUVAttribute =
    {
        {3,0},{2,3}
    };


#pragma region BuildMeshes

    Mesh cube(cubeVertices2, cubeIndices);
    cube.LinkAttributes(posNormalUVAttribute);

    Mesh plane(planeVertices, planeIndices);
    plane.LinkAttributes(posNormalUVAttribute);

    Mesh pyramid(pyramidVertices, pyramidIndices);
    pyramid.LinkAttributes(posNormalUVAttribute);

    auto sphereData = GenerateSphere(1.0f, 12, 12);
    Mesh sphere(sphereData.vertices, sphereData.indices);
    sphere.LinkAttributes(posNormalUVAttribute);

    Mesh lightCube(cubeVertices, cubeIndices);
    lightCube.LinkAttributes(posUVAttribute);
#pragma endregion


    Shader defaultShader("Resources/Shaders/default.vert", "Resources/Shaders/default.frag");
    Shader lightShader("Resources/Shaders/light.vert", "Resources/Shaders/light.frag");
#pragma region LightBuffers
    unsigned int lightVBO, lightVAO, lightEBO;
    glGenBuffers(1, &lightVBO);
    glGenVertexArrays(1, &lightVAO);
    glGenBuffers(1, &lightEBO);

    glBindVertexArray(lightVAO);
    glBindBuffer(GL_ARRAY_BUFFER, lightVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(cubeVertices), cubeVertices, GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, lightEBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(cubeIndices), cubeIndices, GL_STATIC_DRAW);


    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    //texcoord
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    glBindVertexArray(0);

#pragma endregion

#pragma region PlaneBuffers


    unsigned int planeVBO, planeVAO, planeEBO;
    glGenBuffers(1, &planeVBO);
    glGenVertexArrays(1, &planeVAO);
    glGenBuffers(1, &planeEBO);

    glBindVertexArray(planeVAO);
    glBindBuffer(GL_ARRAY_BUFFER, planeVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(planeVertices), planeVertices, GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, planeEBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(planeIndices), planeIndices, GL_STATIC_DRAW);

    //pos
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    //normal
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    //texcoord
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float)));
    glEnableVertexAttribArray(2);

    glBindVertexArray(0);

#pragma endregion

#pragma region SphereBuffer
    unsigned int sphereVBO, sphereVAO, sphereEBO;
    glGenBuffers(1, &sphereVBO);
    glGenVertexArrays(1, &sphereVAO);
    glGenBuffers(1, &sphereEBO);

    glBindVertexArray(sphereVAO);
    glBindBuffer(GL_ARRAY_BUFFER, sphereVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(float)* sphereData.vertices.size(), sphereData.vertices.data(), GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, sphereEBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(unsigned int)*sphereData.indices.size(), sphereData.indices.data(), GL_STATIC_DRAW);

    //pos
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    //normal
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    //texcoord
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float)));
    glEnableVertexAttribArray(2);

    glBindVertexArray(0);
#pragma endregion

#pragma region skyBoxBuffers
    unsigned int skyVBO, skyVAO;
    glGenBuffers(1, &skyVBO);
    glBindBuffer(GL_ARRAY_BUFFER,skyVBO);

    glGenVertexArrays(1, &skyVAO);
    glBindVertexArray(skyVAO);

    glBufferData(GL_ARRAY_BUFFER, sizeof(skyboxVertices), skyboxVertices, GL_STATIC_DRAW);

    //pos
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glBindVertexArray(0);

#pragma endregion

    Shader defaultShader("Resources/Shaders/default.vert", "Resources/Shaders/default.frag");
    Shader lightShader  ("Resources/Shaders/light.vert",   "Resources/Shaders/light.frag");
    Shader gouradShader ("Resources/Shaders/gourad.vert",  "Resources/Shaders/gourad.frag");
    Shader cubeMapShader("Resources/Shaders/cubemap.vert", "Resources/Shaders/cubemap.frag");

#pragma endregion

#pragma region  TextureSetup

    //cubemap texture 
    unsigned int cubeMapTexture;
    std::vector<std::string> faces = 
    {
        "Resources/Textures/skybox/right.jpg",
        "Resources/Textures/skybox/left.jpg",
        "Resources/Textures/skybox/top.jpg",
        "Resources/Textures/skybox/bottom.jpg",
        "Resources/Textures/skybox/front.jpg",
        "Resources/Textures/skybox/back.jpg"
    };

    stbi_set_flip_vertically_on_load(false);


    LoadCubeMapTexture(cubeMapTexture, faces);
    Log("Loaded cubeMap textures successfully \n");
    cubeMapShader.SetInt("cubemap", 0);

    stbi_set_flip_vertically_on_load(true);

    //texture loading
    unsigned int texture_0, texture_1,sphereTexture;

    LoadTexture(texture_0, "Resources/Textures/brick.jpg");
    LoadTexture(texture_1, "Resources/Textures/container2.png");
    LoadTexture(sphereTexture,"Resources/Textures/earth.png");

    defaultShader.use();
    defaultShader.SetInt("texSampler_0", 0);
    //defaultShader.SetInt("texSampler_1", 1);

   /* glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, texture_0);*/

   /* glActiveTexture(GL_TEXTURE1);
    glBindTexture(GL_TEXTURE_2D, texture_1);*/

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
#pragma endregion

    Camera cam(glm::vec3(0.0f,0.0f,-1.0f), glm::vec3(0.0f, 1.0f, 0.0f), 0.0f, 0.0f);

#pragma region RenderLoop

    //glPointSize(8.0f);
    //glLineWidth(8.0f);
    //glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);

    std::cout << "starting game loop - basic shapes" << std::endl;
    glEnable(GL_DEPTH_TEST);

    /* Loop until the user closes the window */
    while (!glfwWindowShouldClose(window))
    {
        /* Render here */
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        glClearColor(red, green, blue, 1.0f);

        //Log("time : "<< glfwGetTime());
        FPSCounter(window);
        
        CameraInputs(cam, window);
        LightInput(window);
        
        //view matrix
        glm::mat4 view = cam.GetViewMatrix();
        //view = glm::rotate(view, (float)glfwGetTime(), glm::vec3(0.0f, 0.0f, 1.0f));

        glm::mat4 proj = glm::mat4(1.0f);
        proj = glm::perspective(glm::radians(45.0f), (float)Width / (float)Height, 0.1f, 100.0f);


#pragma region SkyBoxRender
        cubeMapShader.use();
        glDepthFunc(GL_LEQUAL);
        cubeMapShader.SetMat4("view", view);
        cubeMapShader.SetMat4("proj", proj);
        cubeMapShader.SetInt("cubemap", 0);

        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_CUBE_MAP, cubeMapTexture);

        glBindVertexArray(skyVAO);
        glDrawArrays(GL_TRIANGLES, 0, 36);
        glDepthFunc(GL_LESS);
#pragma endregion


        //cube render
#pragma region Cube Render
        glm::mat4 model = glm::mat4(1.0f); //identity matrix
        model = glm::translate(model, glm::vec3(0.0f, 0.0f, 0.0f));
        //model = glm::rotate(model, (float)glfwGetTime(), glm::vec3(1.0f, 1.0f, 0.0f));
        model = glm::scale(model, glm::vec3(1.0f));

        defaultShader.use();
        defaultShader.SetFloat("time", (float)glfwGetTime());
        defaultShader.SetFloat("mixValue", mixValue);
        defaultShader.SetFloat("ambientValue", 0.15f);
        defaultShader.SetMat4("model", model);
        defaultShader.SetMat4("view", view);
        defaultShader.SetMat4("proj", proj);
        defaultShader.SetVec3("lightPos", lightPos);
        defaultShader.SetVec3("lightCol", lightCol);
        //defaultShader.SetVec3
        //glDrawArrays(GL_TRIANGLES, 0, 6);

        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, texture_0);

        cube.Render();
#pragma endregion

#pragma region Cube2 Render
        model = glm::mat4(1.0f); //identity matrix
        model = glm::translate(model, glm::vec3(2.0f, 0.0f, 0.0f));
        //model = glm::rotate(model, (float)glfwGetTime(), glm::vec3(1.0f, 1.0f, 0.0f));
        model = glm::scale(model, glm::vec3(1.0f));

        defaultShader.use();
        defaultShader.SetFloat("time", (float)glfwGetTime());
        defaultShader.SetFloat("mixValue", mixValue);
        defaultShader.SetFloat("ambientValue", 0.15f);
        defaultShader.SetMat4("model", model);
        defaultShader.SetMat4("view", view);
        defaultShader.SetMat4("proj", proj);
        defaultShader.SetVec3("lightPos", lightPos);
        defaultShader.SetVec3("lightCol", lightCol);
        //defaultShader.SetVec3
        //glDrawArrays(GL_TRIANGLES, 0, 6);

        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, texture_1);

        cube.Render();
#pragma endregion

#pragma region PlaneRender

        model = glm::mat4(1.0f); //identity matrix
        model = glm::translate(model, glm::vec3(-2.0f, 0.0f, 0.0f));
        //model = glm::rotate(model, (float)glfwGetTime(), glm::vec3(1.0f, 1.0f, 0.0f));
        model = glm::scale(model, glm::vec3(1.0f));

        defaultShader.use();
        defaultShader.SetFloat("time", (float)glfwGetTime());
        defaultShader.SetFloat("mixValue", mixValue);
        defaultShader.SetFloat("ambientValue", 0.15f);
        defaultShader.SetMat4("model", model);
        defaultShader.SetMat4("view", view);
        defaultShader.SetMat4("proj", proj);
        defaultShader.SetVec3("lightPos", lightPos);
        defaultShader.SetVec3("lightCol", lightCol);

        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, texture_1);

        plane.Render();
#pragma endregion

#pragma region PyramidRender

        model = glm::mat4(1.0f); //identity matrix
        model = glm::translate(model, glm::vec3(-4.0f, 0.0f, 0.0f));
        //model = glm::rotate(model, (float)glfwGetTime(), glm::vec3(1.0f, 1.0f, 0.0f));
        model = glm::scale(model, glm::vec3(2.0f));

        defaultShader.use();
        defaultShader.SetFloat("time", (float)glfwGetTime());
        defaultShader.SetFloat("mixValue", mixValue);
        defaultShader.SetFloat("ambientValue", 0.15f);
        defaultShader.SetMat4("model", model);
        defaultShader.SetMat4("view", view);
        defaultShader.SetMat4("proj", proj);
        defaultShader.SetVec3("lightPos", lightPos);
        defaultShader.SetVec3("lightCol", lightCol);
        //defaultShader.SetVec3
        //glDrawArrays(GL_TRIANGLES, 0, 6);

        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, texture_0);

        pyramid.Render();
#pragma endregion

#pragma region SphereRender

        model = glm::mat4(1.0f); //identity matrix
        model = glm::translate(model, glm::vec3(4.0f, 0.0f, 0.0f));
        //model = glm::rotate(model, (float)glfwGetTime(), glm::vec3(1.0f, 1.0f, 0.0f));
        model = glm::scale(model, glm::vec3(1.0f));

        defaultShader.use();
        defaultShader.SetFloat("time", (float)glfwGetTime());
        defaultShader.SetFloat("mixValue", mixValue);
        defaultShader.SetFloat("ambientValue", 0.15f);
        defaultShader.SetMat4("model", model);
        defaultShader.SetMat4("view", view);
        defaultShader.SetMat4("proj", proj);
        defaultShader.SetVec3("lightPos", lightPos);
        defaultShader.SetVec3("lightCol", lightCol);
        //defaultShader.SetVec3
        //glDrawArrays(GL_TRIANGLES, 0, 6);

        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, sphereTexture);

        sphere.Render();
#pragma endregion

#pragma region LightRender

        //light render
        model = glm::mat4(1.0f); //identity matrix
        model = glm::translate(model, lightPos);
        model = glm::scale(model, glm::vec3(0.2f));

        lightShader.use();
        lightShader.SetMat4("model", model);
        lightShader.SetMat4("view", view);
        lightShader.SetMat4("proj", proj);
        lightShader.SetVec3("objectColor", glm::vec3(1.0f));
        lightShader.SetVec3("lightCol", lightCol);

        lightCube.Render();
#pragma endregion
        /* Swap front and back buffers */
        glfwSwapBuffers(window);

        /* Poll for and process events */
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
#pragma endregion

}