#version 440

// from Graphics and Shaders Theory and Practice: 2nd addition, pg 384
layout(location=0) in vec4 pos;

const float SQRT_3 = 1.73205;

out vec3 fPos;

uniform mat4 vpMat;
uniform mat4 invRotMat;

uniform vec3 vUp;
uniform vec3 vRight;

void main()
{
    vec3 stp;

    //grab pos.
    //normalize vertex space, and only include rotation into textureSpace
    fPos=((invRotMat*pos).xyz+1.)/2.;

    gl_Position=vpMat*vec4((vec3(0.,0.,pos.z)
                            +vRight*pos.x
                            +vUp*pos.y),1.);

}
