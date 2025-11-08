#version 330 core
layout (location = 0) in vec3 aPos;

out vec3 fColor;
uniform mat4 model;
uniform mat4 projection;

void main()
{
    fColor = vec3(1.f,1.f,1.f);
    gl_Position = projection * model * vec4(aPos.x, aPos.y, 0.0, 1.0);
}