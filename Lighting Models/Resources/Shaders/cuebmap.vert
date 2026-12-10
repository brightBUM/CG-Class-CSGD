#version 460 core
layout (location = 0) in vec3 aPos;

uniform mat4 model;
uniform mat4 view;
uniform mat4 proj;
out vec3 textureCoord;

void main()
{
    textureCoord = aPos;
    gl_Position = proj*view*vec4(aPos, 1.0);

}