#version 450

in layout(location=0) vec4 vert;
//in layout(location=1) uint index;

uniform mat4 mvpMat;
uniform float xOffset=0.;
uniform float yOffset=0.;
uniform float zOffset=0.;
uniform bool isOutline = false;

vec3 ToTexPos(vec3 vert)
{
    return (vert+1.)/2.;
}

out vec3 fstu;

void main(void)
{
    vec4 pos=vec4(vert.xyz,1.);
    switch(int(vert.w))
    {
    case 0:
        pos.x+=xOffset;
        break;
    case 1:
        pos.y+=yOffset;
        break;
    case 2:
        pos.z+=zOffset;
        break;
    }

    gl_Position = mvpMat*pos;
//    if(isOutline)
//        gl_Position.z-=0.001;

    fstu=ToTexPos(pos.xyz);
}
