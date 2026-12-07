#version 330 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aNormal;
layout (location = 2) in vec2 aTex;

uniform mat4 model;
uniform mat4 view;
uniform mat4 proj;
uniform sampler2D texSampler_0;
uniform sampler2D texSampler_1;
uniform float mixValue;
uniform float ambientValue;
uniform vec3 lightPos;
uniform vec3 lightCol;
uniform vec3 camPos;

vec3 Color;
vec2 TexCoords;
vec3 Normal;
vec3 FragPos;

out vec4 outputColor;
void main()
{
    gl_Position = proj*view*model*vec4(aPos.x, aPos.y, aPos.z, 1.0);
    FragPos = vec3(model * vec4(aPos, 1.0));

    TexCoords = aTex;
    Normal = aNormal;

    vec4 texValue = texture(texSampler_0,TexCoords);
    vec4 specularMapValue = texture(texSampler_1,TexCoords);

    //phong lighting = ambient +diffuse + specular

    //ambient light 
    vec3 ambient = ambientValue*lightCol*texValue.rgb;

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
    vec3 specular = spec*specularMapValue.rgb*lightCol;

    outputColor = vec4(ambient+diffuse+specular,1.0f);
}