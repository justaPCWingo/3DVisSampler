#version 440

// from Graphics and Shaders Theory and Practice: 2nd addition, pg 384
layout(location=0) in vec4 pos;

const float SQRT_3 = 1.73205;

out vec3 fPos;

uniform mat4 vpMat;
uniform mat4 rotMat;

uniform vec3 vUp;
uniform vec3 vRight;

void main()
{
        vec3 stp;

    //assume perspective projection, but ortho is easy to add
        //grab pos.
        fPos=((rotMat*pos).xyz+1.)/2.; //normalize vertex space

        gl_Position=vpMat*vec4((vec3(0.,0.,pos.z)//-offs.z)
                          +vRight*pos.x
                          +vUp*pos.y),1.);
        //gl_Position.z-=offs.z;
        //gl_Position=mvpMat*pos;
}
