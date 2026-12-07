#include<glad/glad.h>
#include<GLFW/glfw3.h>
#include<iostream>  
#include<glm/glm.hpp>
#include<vector>
#include"Shader.h"
#include"Common_Lib.h"
#include"Camera.h"
#include"SphereData.hpp"

#define STB_IMAGE_IMPLEMENTATION
#include<stb_image.h>

#define Width 800
#define Height 800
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
float xPos = -2.5f;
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

    if (key == GLFW_KEY_A && action == GLFW_PRESS)
    {
        xPos -= 0.1f;
        Log("z value : " << xPos);
    }
    if (key == GLFW_KEY_D && action == GLFW_PRESS)
    {
        xPos += 0.1f;
        Log("z value : " << xPos);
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
    stbi_set_flip_vertically_on_load(true);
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


    float cubeVertices[] = {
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

    unsigned int cubeIndices[] = {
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
    float cubeVertices2[] = {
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

    float planeVertices[] = {
     -0.5f, 0.0f,  0.5f,    0.0f, 1.0f, 0.0f,   0.0f, 0.0f,//0
      0.5f, 0.0f,  0.5f,    0.0f, 1.0f, 0.0f,   1.0f, 0.0f,//1
      0.5f, 0.0f, -0.5f,    0.0f, 1.0f, 0.0f,   1.0f, 1.0f,//2
     -0.5f, 0.0f, -0.5f,    0.0f, 1.0f, 0.0f,   0.0f, 1.0f //3
    };

    unsigned int planeIndices[] = {
        0, 1, 2,  
        2, 3, 0
    };

    //sphere

    auto sphereData = GenerateSphere(1.0f, 8, 8);

#pragma region  CubeBuffers

    //VBO - vertex buffer object
    // VAO - vertex attribute object
    // EBO - element buffer object (element/index)
    //binding = selecting
    unsigned int VBO, VAO, EBO;
    glGenBuffers(1, &VBO);
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &EBO);

    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(cubeVertices2), cubeVertices2, GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(cubeIndices), cubeIndices, GL_STATIC_DRAW);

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



    Shader defaultShader("Resources/Shaders/default.vert", "Resources/Shaders/default.frag");
    Shader lightShader("Resources/Shaders/light.vert", "Resources/Shaders/light.frag");
    Shader gouradShader("Resources/Shaders/gourad.vert", "Resources/Shaders/gourad.frag");
#pragma endregion

#pragma region  TextureSetup


    //texture loading
    unsigned int texture_0, texture_1, specularMap;

    LoadTexture(texture_0, "Resources/Textures/brick.jpg");
    LoadTexture(texture_1, "Resources/Textures/minecraft blocks/diamond_ore.png");
    LoadTexture(specularMap, "Resources/Textures/minecraft blocks/diamond_ore_s.png");

    defaultShader.use();
    defaultShader.SetInt("texSampler_0", 0);
    defaultShader.SetInt("texSampler_1", 1);

    

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, texture_0);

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
    float radius = 0.5f;
    std::cout << "starting game loop - lighting models" << std::endl;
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

        glActiveTexture(GL_TEXTURE1);
        glBindTexture(GL_TEXTURE_2D, specularMap);

        glBindVertexArray(VAO);
        glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, 0);
#pragma endregion

#pragma region Cube2 Render
        model = glm::mat4(1.0f); //identity matrix
        model = glm::translate(model, glm::vec3(2.0f, 0.0f, 0.0f));
        //model = glm::rotate(model, (float)glfwGetTime(), glm::vec3(1.0f, 1.0f, 0.0f));
        model = glm::scale(model, glm::vec3(1.0f));

        gouradShader.use();
        gouradShader.SetInt("texSampler_0", 0);
        gouradShader.SetInt("texSampler_1", 1);
        gouradShader.SetFloat("time", (float)glfwGetTime());
        gouradShader.SetFloat("mixValue", mixValue);
        gouradShader.SetFloat("ambientValue", 0.15f);
        gouradShader.SetMat4("model", model);
        gouradShader.SetMat4("view", view);
        gouradShader.SetMat4("proj", proj);
        gouradShader.SetVec3("lightPos", lightPos);
        gouradShader.SetVec3("lightCol", lightCol);
        //defaultShader.SetVec3
        //glDrawArrays(GL_TRIANGLES, 0, 6);

        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, texture_0);

        glActiveTexture(GL_TEXTURE1);
        glBindTexture(GL_TEXTURE_2D, specularMap);

        glBindVertexArray(VAO);
        glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, 0);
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
        defaultShader.SetVec3("camPos", cam.Position);
        defaultShader.SetVec3("lightCol", lightCol);
        //defaultShader.SetVec3
        //glDrawArrays(GL_TRIANGLES, 0, 6);

        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, texture_1);

        glBindVertexArray(planeVAO);
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
#pragma endregion

#pragma region SphereRender
        model = glm::mat4(1.0f); //identity matrix
        model = glm::translate(model, glm::vec3(-4.0f, 0.0f, 0.0f));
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
        defaultShader.SetVec3("camPos", cam.Position);
        defaultShader.SetVec3("lightCol", lightCol);
        //defaultShader.SetVec3
        //glDrawArrays(GL_TRIANGLES, 0, 6);

        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, texture_1);

        glBindVertexArray(sphereVAO);
        glDrawElements(GL_TRIANGLES, sphereData.indices.size(), GL_UNSIGNED_INT, 0);
#pragma endregion

#pragma region SphereRender2
        model = glm::mat4(1.0f); //identity matrix
        model = glm::translate(model, glm::vec3(-6.0f, 0.0f, 0.0f));
        //model = glm::rotate(model, (float)glfwGetTime(), glm::vec3(1.0f, 1.0f, 0.0f));
        model = glm::scale(model, glm::vec3(1.0f));

        gouradShader.use();
        gouradShader.SetFloat("time", (float)glfwGetTime());
        gouradShader.SetFloat("mixValue", mixValue);
        gouradShader.SetFloat("ambientValue", 0.15f);
        gouradShader.SetMat4("model", model);
        gouradShader.SetMat4("view", view);
        gouradShader.SetMat4("proj", proj);
        gouradShader.SetVec3("lightPos", lightPos);
        gouradShader.SetVec3("camPos", cam.Position);
        gouradShader.SetVec3("lightCol", lightCol);
        //defaultShader.SetVec3
        //glDrawArrays(GL_TRIANGLES, 0, 6);

        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, texture_1);

        glBindVertexArray(sphereVAO);
        glDrawElements(GL_TRIANGLES, sphereData.indices.size(), GL_UNSIGNED_INT, 0);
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

        glBindVertexArray(lightVAO);
        glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, 0);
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