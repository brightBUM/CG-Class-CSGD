#version 330 core
out vec4 FragColor;

//uniform - special keyword to pass data from cpu to gpu
uniform float time;

in vec4 outputColor;

void main()
{
    //gourad shading = phong lighting calculated on the vertex shader
    FragColor = vec4(outputColor);  
    
} 