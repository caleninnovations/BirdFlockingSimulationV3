#version 330 core

in vec3 vNormal;
in vec3 vFragPos;
in vec3 vBaseColor;

out vec4 FragColor;

uniform vec3 uLightPos;
uniform vec3 uViewPos;

void main() {

    //Ambient Lighting
    float ambientStrength = 0.3;
    vec3 ambient = ambientStrength * vBaseColor;

    //Diffuse Lighting
    vec3 lightDir = normalize(uLightPos - vFragPos);
    float diff = max(dot(vNormal, lightDir), 0.0);
    vec3 diffuse = diff * vBaseColor;
    float brightness = max(dot(vNormal, lightDir), 0.0);

    //Specular
    vec3 viewDir = normalize(uViewPos - vFragPos);
    vec3 halfwayDir = normalize(lightDir + viewDir);
    float spec = pow(max(dot(vNormal, halfwayDir), 0.0), 32.0);
    float specularStrength = 0.5;
    vec3 specular = specularStrength * spec * vec3(1.0);

    //Result
    vec3 resultingColor = ambient + diffuse + specular;
    FragColor = vec4(resultingColor ,1.0);
}