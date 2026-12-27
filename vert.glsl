#version 410 core

layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aOffset;
layout (location = 2) in vec3 aColor;
layout (location = 3) in vec3 aScale;

out vec4 vertexColor; // specify a color output to the fragment shader

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

void main()
{
  gl_Position = projection * view * model * vec4(aPos*aScale + aOffset, 1.0);
  vertexColor = vec4(aColor, 1.0);//vec4((aPos+0.5), 1.0); // set the output variable to a dark-red color
}
