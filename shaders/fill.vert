#version 450

in layout(location=0) vec4 vert;
in layout(location=1) vec3 stu;

uniform mat4 mvpMat;
uniform bool jitter = false;
uniform float jitIntensity = 0.05;

float rand(vec2 co){
  return fract(sin(dot(co.xy ,vec2(12.9898,78.233))) * 43758.5453);
}


out vec3 fstu;

void main(void)
{
    vec4 pos=vert;
    if(jitter)
    {
        vec3 offset=vec3(rand(vert.yz),rand(vert.zx),(vert.xy));
        pos.xyz += offset*jitIntensity;
    }
    gl_Position = mvpMat*pos;

    fstu=stu;
}
