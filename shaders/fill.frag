#version 430
#define CLIP_COUNT 6

uniform vec4 fillColor = vec4(0.,1.,1.,1.);

out vec4 outColor;

void main(void)
{
    outColor=fillColor;
}
