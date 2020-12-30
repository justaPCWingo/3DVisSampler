#version 450

// from Graphics and Shaders Theory and Practice: 2nd addition, pg 384
layout(location=0) in vec4 vPos;

const float SQRT_3 = 1.73205;

out vec3 fPos;

uniform mat4 mvpMat;



void main()
{
    //assume perspective projection, but ortho is easy to add
        //grab pos.
        fPos=(vPos.xyz+1.)/2.; //normalize vertex space

        gl_Position=mvpMat*vPos;
}
