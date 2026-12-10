#version 460 core
out vec4 FragColor;

uniform samplerCube cubemap;
in vec3 TexCoords;

void main()
{
    FragColor = texture(cubemap,TexCoords);
    
} 