#version 330 core

layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aColor;
layout (location = 2) in vec3 aNormal;
layout (location = 3) in mat4 instanceModel;

out vec3 vNormal;
out vec3 vFragPos;
out vec3 vBaseColor;

uniform mat4 uView;
uniform mat4 uProjection;

void main() {
    vec4 worldPos = instanceModel * vec4(aPos,1.0);
    gl_Position = uProjection * uView * worldPos;

    vFragPos = worldPos.xyz;
    vNormal = normalize(mat3(transpose(inverse(instanceModel))) * aNormal);
    vBaseColor = aColor;
}