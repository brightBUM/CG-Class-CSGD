#version 330 core
out vec4 FragColor;

//uniform - special keyword to pass data from cpu to gpu
uniform float time;
uniform sampler2D texSampler_0;
uniform sampler2D texSampler_1;
uniform float mixValue;
in vec2 TexCoords;
in vec3 Normal;
in vec3 FragPos;

uniform float ambientValue;
uniform vec3 lightPos;
uniform vec3 lightCol;
uniform vec3 camPos;
void main()
{
    vec4 texValue = texture(texSampler_0,TexCoords);
    vec4 specularMapValue = texture(texSampler_1,TexCoords);

    //phong lighting = ambient +diffuse + specular

    //ambient light 
    vec3 ambient = texValue.rgb*ambientValue*lightCol;

    //diffuse light  - dot product b/w normal and lightDir
    vec3 A = normalize(Normal);
    vec3 B = normalize(lightPos-FragPos);

    float dotValue = dot(A,B); 
    float diffuseValue = max(dotValue,0.0f);
    vec3 diffuse = diffuseValue*texValue.rgb*lightCol;

    //specular light
    vec3 reflectedLight = reflect(B,Normal);
    vec3 camDir = normalize(camPos-FragPos);
    float dotValue2 = dot(-reflectedLight,camDir); 
    float clampedDotValue = max(dotValue2,0.0);
    float spec = pow(clampedDotValue,32.0f);
    vec3 specular = spec*specularMapValue.r*lightCol;

    //phong lighting - ambient+diffuse+specular

    //gourad shading = phong lighting calculated on the vertex shader
    FragColor = vec4(ambient+diffuse+specular,1.0f);  
    
} 