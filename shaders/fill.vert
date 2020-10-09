#version 450

in layout(location=0) vec4 vert;
in layout(location=1) vec3 stu;

uniform mat4 mvpMat;

out vec3 fstu;

void main(void)
{
    vec4 pos = vert+vec4(noise3(0)*0.1,0.);
    gl_Position = mvpMat*pos;

    fstu=stu;
}
